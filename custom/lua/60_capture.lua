-- Lua-Orchestrated Milbeaut M-4 Hardware Capture Pipeline!
-- Calls composable thin C hardware drivers stage-by-stage so any SD script can hook
-- or replace any step:
--   1. cam.prime_deint()              -> 0x400D0000 2-field CCD deinterlace (3936x2624 12-bit RAW)
--   2. cam.prime_write_dcim_raw()     -> Adobe DNG 1.1+ / TIFF-EP PEF RAW (when File Format = RAW or RAW+JPEG)
--   3. cam.prime_b2y({wb,ba,gm})      -> 0x40100000/0x40128000 B2Y develop (live WB + 2D fine-tune + Q8 CCM)
--   4. cam.prime_jpeg_encode({w,h,q}) -> 0x40030000 Hardware JPEG encoder
--   5. cam.prime_write_dcim_jpeg()    -> EXIF 2.21 APP1 packaging + C:\DCIM\100PENTX\IMGPxxxx.JPG
--   6. cam.prime_decode_last_layer_a()-> 0x40030000 Hardware JPEG decode -> Layer A quick-review

local CAP_RES_TABLE = {
  [0] = { w = 3872, h = 2592, tag = '10M' },
  [1] = { w = 3008, h = 2000, tag = '6M'  },
  [2] = { w = 1824, h = 1216, tag = '2M'  },
}
local last_captured_path = nil
-- last_ccd_seq is declared earlier in 50_preview_splash.lua so capture & PRV share it!

-- User-overridable hook: SD scripts can replace capture_single_frame() or add pre/post hooks!
-- Optional opts table: { wait_ms = N, skip_wait = bool, tag = 'ASTRO' }
function capture_single_frame(cap_ev, opts)
  opts = opts or {}
  local fmt_idx  = cam.setting_get(0x51) or 0 -- 0=JPEG, 1=RAW, 2=RAW+JPEG
  -- Slice #43: USB OTG (MSC) Safe-Return Guard!
  -- While USB Mass Storage holds raw SD block I/O, SDFS is intentionally unmounted.
  -- If a phone/PC is actively mounted (configured), refuse cleanly so host FAT is never corrupted;
  -- if the OTG cable was already unplugged, automatically reclaim SD to CDC and shoot seamlessly!
  if cam.usb_mode and cam.usb_mode() == 'msc' then
    local us = cam.usb_stats and cam.usb_stats() or nil
    if us and us.configured then
      return false, nil, 0, 0, 0, 'USB OTG active - eject host or PLAY->G first', fmt_idx, nil
    end
    cam.usb_mode('cdc')
  end
  local sdi = cam.sd_info()
  if not sdi or not sdi.mounted then
    return false, nil, 0, 0, 0, 'No SD card inserted', fmt_idx, nil
  end
  if sdi.write_protected then
    return false, nil, 0, 0, 0, 'SD card locked (write-protected)', fmt_idx, nil
  end
  local min_kb = (fmt_idx == 2) and 16384 or ((fmt_idx == 1) and 15360 or 512)
  if (sdi.total_kb or 0) > 0 and (sdi.free_kb or 0) < min_kb then
    return false, nil, 0, 0, 0, 'SD card full (insufficient free space)', fmt_idx, nil
  end

  shot_count = shot_count + 1
  local lens = m42_lenses[m42_idx]
  local ae_live = cam.ae_info and cam.ae_info() or nil
  local is_smart = ae_live and (ae_live.smart_lens == true or ((ae_live.lens_id or 0) ~= 0))
  local f_str, f_num_x10, focal_mm, lens_fl_lbl, lens_base_name
  if is_smart then
    f_num_x10 = (ae_live.fnum_x10 and ae_live.fnum_x10 > 0) and ae_live.fnum_x10 or 0
    f_str = (m42_cfg.format_fnum and m42_cfg.format_fnum(f_num_x10)) or '--'
    focal_mm = (ae_live.lens_focal_mm and ae_live.lens_focal_mm > 0) and ae_live.lens_focal_mm or 0
    lens_fl_lbl = (focal_mm > 0) and (tostring(focal_mm) .. 'mm') or string.format('K#%02X', ae_live.lens_id or 0)
    lens_base_name = (focal_mm > 0) and string.format('Pentax K-Mount %dmm', focal_mm) or string.format('Pentax K-Mount #%02X', ae_live.lens_id or 0)
  else
    f_str = lens.stops[lens.stop_i]
    f_num_x10 = math.floor((tonumber(f_str) or 2.8) * 10 + 0.5)
    focal_mm = tonumber(string.match(lens.fl or '58mm', '(%d+)')) or 58
    lens_fl_lbl = lens.fl or '58mm'
    lens_base_name = lens.name
  end
  local iso_i = get_item_idx(fn_items.right)
  local iso_auto = (iso_i == 1)
  local ar = auto_iso.ranges[auto_iso.idx] or auto_iso.ranges[2]
  local iso_val = iso_auto and math.max(ar.lo, math.min(ar.hi, 200)) or (tonumber(string.match(fn_items.right.vals[iso_i] or 'ISO 200', '(%d+)')) or 200)
  local iso_step = iso_auto and 2 or (iso_i - 2)
  local bias_ev = is_smart and 0 or m42_cfg.ev_bias(lens)
  local eff_ev = math.max(-9, math.min(9, (cap_ev or 0) + bias_ev))
  local exp_num, exp_den = 1, 250
  if ae_live and (ae_live.tv_num or 0) > 0 and (ae_live.tv_den or 0) > 0 then
    exp_num, exp_den = ae_live.tv_num, ae_live.tv_den
  else
    local tv_i = 2 + lens.stop_i + (iso_step - 2) + (eff_ev // 3)
    if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
    local tv_str = tv_table[tv_i]
    exp_num, exp_den = 1, tonumber(string.match(tv_str, '1/(%d+)')) or 250
    local whole_sec = tonumber(string.match(tv_str, '^(%d+)"$'))
    if whole_sec and whole_sec > 0 then exp_num, exp_den = whole_sec, 1 end
  end

  local raw_idx  = cam.setting_get(0x5b) or 1 -- 0=PEF, 1=DNG
  local sz_idx   = cam.setting_get(0x52) or 0
  local q_idx    = cam.setting_get(0x53) or 0
  local wb_idx   = (get_item_idx(fn_items.left) - 1)
  local res      = CAP_RES_TABLE[sz_idx] or CAP_RES_TABLE[0]
  local desq_idx = math.max(0, math.min(4, (lab.desq_i or 1) - 1))
  local asp_i    = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  local asp_tbl  = (rdev and rdev.aspect_presets) or { {name='3:2 Full',w=3872,h=2592} }
  local asp_p    = asp_tbl[asp_i] or asp_tbl[1]
  local use_asp  = (fmt_idx ~= 1 and asp_i > 1 and cam.prime_crop ~= nil)
  local out_w    = use_asp and asp_p.w or res.w
  local out_h    = use_asp and asp_p.h or m42_cfg.desq_h(res.h, desq_idx)
  local prev_w   = 1824
  local prev_h   = m42_cfg.desq_h(1216, desq_idx)
  local rec_nm   = recipes[recipe_idx].name
  local bw_f     = math.max(0, math.min(5, ((tabs[1].items[16] and tabs[1].items[16].idx) or 1) - 1))
  local bw_tag   = ({ '', ' BW:Y8', ' BW:O21', ' BW:R25', ' BW:G11', ' BW:B47' })[bw_f + 1] or ''
  -- Slice #45 / #60: Proto #2 High-ISO NR mode (1=Auto ISO>=1600, 2=Off, 3=4-Pass Fast, 4=16-Pass Col-4)
  -- Slice #60 fix: NEVER run High-ISO NR in RAW-only mode (fmt_idx == 1) -- raw 12-bit DNG/PEF data is
  -- untouched by NR, so skipping NR avoids wasting time on a throwaway embedded preview JPEG!
  local nr_i     = (tabs[1].items[17] and tabs[1].items[17].idx) or 1
  local nr_mode  = 0
  if fmt_idx ~= 1 then
    if nr_i == 1 then
      nr_mode = (iso_val >= 1600) and 2 or 0  -- Slice #67: Auto uses 0.5s Fast HW NR; Raw NR is strictly opt-in!
    elseif nr_i == 3 then nr_mode = 2
    elseif nr_i == 4 then nr_mode = 3 end
  end
  local nr_tag   = (nr_mode == 3) and ' NR:16P' or ((nr_mode == 2) and ' NR:4P' or '')
  local raw_ext  = (raw_idx == 0) and 'PEF' or 'DNG'
  local adpt     = m42_cfg.adapter()
  local adpt_tag = use_asp and (' [' .. asp_p.name .. ']') or ((desq_idx > 0) and (' + ' .. ((adpt.short ~= '') and adpt.short or (lab_desq[lab.desq_i] or '2.00x'))) or '')
  local prog_tag = (opts.tag and opts.tag ~= '') and (' [' .. tostring(opts.tag) .. ']') or ''
  local desc     = string.sub(string.format('%s%s%s%s | %s F%s%s', rec_nm, bw_tag, nr_tag, prog_tag, lens_fl_lbl, f_str, adpt_tag), 1, 63)

  local lens_tag = string.sub(lens_base_name .. ((desq_idx > 0 and adpt.short ~= '') and (' + ' .. adpt.short) or ''), 1, 43)
  local max_ap_x10 = 0
  local fl_min_mm, fl_max_mm = focal_mm, focal_mm
  if not is_smart and lens then
    local wide_s = lens.stops and lens.stops[lens.min_i or 1]
    max_ap_x10 = math.floor((tonumber(wide_s) or 0) * 10 + 0.5)
    local z_lo, z_hi = string.match(lens.name or '', '(%d+)%-(%d+)mm')
    if z_lo and z_hi then
      fl_min_mm, fl_max_mm = tonumber(z_lo) or focal_mm, tonumber(z_hi) or focal_mm
    end
  end
  local meta = {
    w = out_w, h = out_h, iso = iso_val, exp_num = exp_num, exp_den = exp_den,
    fnum_x10 = f_num_x10, focal_mm = focal_mm,
    focal_min_mm = fl_min_mm, focal_max_mm = fl_max_mm,
    max_ap_x10 = max_ap_x10, ev_steps = cap_ev or 0,
    desc = desc, ext = raw_ext, desq_idx = desq_idx, lens = lens_tag,
  }

  local function cap_abort(err_msg, p, w, h, rp)
    cam.sd_led(false)
    if cam.arm_ccd then cam.arm_ccd(true) end
    return false, p, 0, w or out_w, h or out_h, err_msg, fmt_idx, rp
  end

  cam.sd_led(true)
  if not opts.skip_wait then
    -- Stage 0 (Real Silicon / Companion): wait dynamically for Stock Task 7 Sony ICX493AQA
    -- 2-field CCD readout triggered by Companion INT0 (vec 30) on physical/remote shutter release.
    -- Scale timeout to active exposure duration + 4.5s (3.5s..35s) so 5s-30s astro shots never time out!
    local exp_ms = math.floor((exp_num * 1000) / math.max(1, exp_den))
    local wait_ms = tonumber(opts.wait_ms) or math.max(3500, math.min(35000, exp_ms + 4500))
    if cam.ccd_seq and cam.wait_ccd then
      local cur_seq = cam.ccd_seq() or 0
      if cur_seq == last_ccd_seq then
        local got, new_seq = cam.wait_ccd(last_ccd_seq, wait_ms)
        if got then cur_seq = new_seq or cur_seq end
      end
      local dark_seq = (cam.shooting_status and (cam.shooting_status().dark_seq or 0)) or 0
      if (last_ccd_seq > 0 or dark_seq > 0 or opts.require_fresh) and cur_seq == last_ccd_seq then
        return cap_abort('No fresh CCD frame (re-press shutter)', nil, 0, 0, nil)
      end
      last_ccd_seq = cur_seq
      -- Refresh live Companion Tv AFTER the shutter/CCD frame lands so EXIF matches this frame!
      local ae_post = cam.ae_info and cam.ae_info() or nil
      if ae_post and (ae_post.tv_num or 0) > 0 and (ae_post.tv_den or 0) > 0 then
        meta.exp_num, meta.exp_den = ae_post.tv_num, ae_post.tv_den
      end
    end

    -- Stage 1: CCD Deinterlace -> 3936x2624 12-bit packed RGGB RAW in SDRAM
    local ok, _, _, _, err = cam.prime_deint()
    if not ok then
      return cap_abort(err, nil, 0, 0, nil)
    end
    -- Re-arm Task 7 CCD + drop Companion P5.2 BUSY IMMEDIATELY once prime_deint() copies the buffer out!
    if cam.arm_ccd then cam.arm_ccd(true) end
  end

  -- Fast RAW-only burst path (Andrew directive): when shooting RAW-only with Instant Review OFF,
  -- skip ALL processing (no B2Y, no embedded preview JPEG encode) and slam the 12-bit RAW straight
  -- to SD card ASAP! Playback generates our fast ~150 ms 640x480 Filmic preview strictly on demand.
  local ir_idx = get_item_idx(tabs[2].items[7]) -- 1=1s, 2=3s, 3=5s, 4=Off
  local raw_fast_slam = (fmt_idx == 1 and ir_idx == 4)
  local raw_len = 0
  local enc_w = (fmt_idx == 1) and prev_w or out_w
  local enc_h = (fmt_idx == 1) and prev_h or out_h

  if not raw_fast_slam then
    local act_rec = recipes[recipe_idx] or recipes[1]
    local use_k10 = (act_rec.k10_path ~= nil) and recipes.ensure_k10(act_rec.k10_path)
    if use_k10 then
      -- Stage 1b (Slice #22 K10F v3 Binary Recipe): load exact 20.7 KB Milbeaut M-4 B2Y blob!
      cam.k10f_apply_b2y()
      -- Slice #44: Live Shooting Optical B&W Contrast Filter composes cleanly over .K10 stocks!
      if bw_f >= 1 and bw_f <= 5 then
        local bwt = ({ {123,113,20}, {166,77,13}, {200,51,5}, {46,174,36}, {20,92,144} })[bw_f]
        cam.prime_set_ccm(1, { bwt[1],bwt[2],bwt[3], bwt[1],bwt[2],bwt[3], bwt[1],bwt[2],bwt[3] })
      end
      -- In Auto WB (wb_idx == 0), measure real scene Grey-World AWB from 12-bit CCD frame
      -- so .K10 film stocks balance cleanly indoors (tungsten) AND outdoors (daylight)!
      if wb_idx == 0 and cam.lab_analyze_raw and cam.prime_set_awb then
        local sc = cam.lab_analyze_raw()
        if sc and (sc.awb_r or 0) >= 0x80 and (sc.awb_b or 0) >= 0x80 then
          cam.prime_set_awb(sc.awb_r, sc.awb_b)
        end
      end
    elseif cam.lab_analyze_raw and cam.lab_apply_dev then
      -- Always clear any prior .K10 B&W matrix/state before built-in color develop!
      if cam.k10f_clear then cam.k10f_clear() end
      -- Stage 1b (Slice #21 Great-by-Default JPEG Engine): analyze 12-bit RAW scene histogram
      -- (black/midtone/highlight + Grey-World AWB) and load Darktable-style Filmic RGB tone LUTs
      -- (0x4010C000/B000) + skin-protected 12-sector MCAS vibrance (0x40100560) + 5x5 Clarity EE!
      local sc = cam.lab_analyze_raw()
      if sc then
        cam.lab_apply_dev({
          ev         = 0,
          black_pt   = 0,
          contrast   = 0,
          shadows    = 0,
          highlights = 0,
          vibrance   = 0,
          clarity    = 0,
          dct_mode   = nr_mode,
          bw_filter  = bw_f,
          wb         = wb_idx,
          ba         = wb_fine.ba,
          gm         = wb_fine.gm,
        }, sc)
      end
    end

    -- Stage 1b (Slice #68): Fast HW NR (mode 2) uses 0 ms HW Neutral Pedestal (0x40100100..106 + 0x4010C000);
    -- Pre-Demosaic Raw NR + KDC2 (mode 3) is strictly OPT-IN!
    local b2y_raw_va = nil
    if nr_mode == 3 and cam.lab_prepare_high_iso then
      if opts.on_stage and opts.on_stage('Astro 2D Dark Cal & Hot-Pixel Heal...', 'Subtracting sensor dark map (star-safe)', 1) == false then
        return cap_abort('Aborted by user', nil, out_w, out_h, nil)
      end
      if cam.lab_apply_hw_ob then cam.lab_apply_hw_ob(false) end
      local is_bw = (act_rec and act_rec.tag == 'B&W') or (bw_f > 0)
      local hok, rva = cam.lab_prepare_high_iso(nr_mode, iso_val, wb_idx, wb_fine.ba, wb_fine.gm, is_bw)
      if hok and rva and rva ~= 0 then b2y_raw_va = rva end
    elseif cam.lab_apply_hw_ob then
      cam.lab_apply_hw_ob(nr_mode == 2 and iso_val >= 1600, wb_idx, wb_fine.ba, wb_fine.gm)
    end

    -- Stage 2: B2Y Develop honoring live WB preset + 2D B-A/G-M fine-tune + Film Recipe + Filmic LUTs
    if opts.on_stage and opts.on_stage('Hardware B2Y Develop...', 'Milbeaut M-4 demosaic + color matrix', 2) == false then
      return cap_abort('Aborted by user', nil, out_w, out_h, nil)
    end
    ok, _, _, err = cam.prime_b2y({ wb = wb_idx, ba = wb_fine.ba, gm = wb_fine.gm, raw_va = b2y_raw_va })
    if not ok then
      return cap_abort(err, nil, out_w, out_h, nil)
    end

    -- Stage 2-crop (Slice #30): Direct Field Aspect Ratio Crop (65:24 XPan, 1:1, 4:5, 16:9, 4:3)
    -- Keeps full 3:2 12-bit RAW intact in SDRAM Warm Ring while JPEG exports native cropped aspect!
    if use_asp then
      local cok, cw, ch, cerr = cam.prime_crop(asp_p.w, asp_p.h)
      if not cok then return cap_abort(cerr, nil, out_w, out_h, nil) end
      enc_w, enc_h, out_w, out_h = cw, ch, cw, ch
      meta.w, meta.h = cw, ch
    end

    -- Stage 2a (Slice #22): Execute K10F v3 ordered post-B2Y ops (17^3 3D LUT, RESCON KAN, Grain, Vignette, Quartz Date)
    if use_k10 and cam.k10f_run_post then
      cam.k10f_run_post(recipes.rtc_ymd())
    end

    -- Stage 2a-nr (Slice #45): Record-Holder Proto #2 High-ISO NR (4-Pass Fast / Star-Safe Astro Chroma NR)
    if nr_mode > 0 and cam.lab_run_dct then
      if opts.on_stage and opts.on_stage((nr_mode == 3) and 'Astro Chroma NR (Star-Safe)...' or 'Hardware High-ISO NR...', 'Cleaning color noise while preserving stars', 3) == false then
        return cap_abort('Aborted by user', nil, out_w, out_h, nil)
      end
      cam.lab_run_dct(nr_mode, iso_val)
    end

    -- Stage 2b & 3: When full-res 10M anamorphic desqueeze is active, preserve full 3872x2592
    -- for 2-half HW DRI horizontal desqueeze (5152..7744 x 2592); only encode a compact preview if RAW+J needs one!
    if opts.on_stage and opts.on_stage('Hardware JPEG Encode...', string.format('%dx%d Milbeaut M-4 JPEG engine', enc_w, enc_h), 4) == false then
      return cap_abort('Aborted by user', nil, out_w, out_h, nil)
    end
    local full_desq = (desq_idx > 0 and not use_asp and (fmt_idx == 0 or fmt_idx == 2)
                       and res.w == 3872 and cam.prime_write_dcim_desqueeze_jpeg ~= nil)
    if full_desq then
      if fmt_idx == 2 then
        -- Real Milbeaut M-4 JPEG encode is 1:1 (no scaler): encode full 3872x2592 at q=2 for DNG preview
        ok, raw_len, err = cam.prime_jpeg_encode({ w = 3872, h = 2592, quality = 2 })
        if not ok then return cap_abort(err, nil, out_w, out_h, nil) end
        enc_w, enc_h = 3872, 2592
      end
    else
      if desq_idx > 0 and not use_asp then
        ok, _, err = cam.prime_desqueeze(desq_idx)
        if not ok then
          return cap_abort(err, nil, out_w, out_h, nil)
        end
      end
      local enc_q = (fmt_idx == 1) and 1 or q_idx
      ok, raw_len, err = cam.prime_jpeg_encode({ w = enc_w, h = enc_h, quality = enc_q })
      if not ok then
        return cap_abort(err, nil, out_w, out_h, nil)
      end
    end
  end

  local raw_path, raw_sz, frame_num = nil, 0, nil
  if fmt_idx == 1 or fmt_idx == 2 then
    if opts.on_stage and opts.on_stage('Writing 12-bit ' .. raw_ext .. ' to SD...', '15.5 MB uncompressed Bayer RAW', 5) == false then
      return cap_abort('Aborted by user', nil, out_w, out_h, nil)
    end
    meta.preview_raw_len = raw_fast_slam and 0 or raw_len
    meta.preview_w = enc_w
    meta.preview_h = enc_h
    local rok, rp, rsz, fnum, rerr = cam.prime_write_dcim_raw(meta)
    if not rok then
      return cap_abort(rerr, rp, 3936, 2624, nil)
    end
    raw_path, raw_sz, frame_num = rp, rsz or 0, fnum
    if fmt_idx == 1 and not raw_fast_slam then
      -- Instant Review ON in RAW-only mode: decode in-RAM preview JPEG directly to Layer A!
      cam.prime_decode_last_layer_a()
    end
  end

  local jpg_path, jpg_sz = nil, 0
  if fmt_idx == 0 or fmt_idx == 2 then
    if opts.on_stage and opts.on_stage('Writing EXIF JPEG to SD...', 'Packaging EXIF + DCF image file', 6) == false then
      return cap_abort('Aborted by user', nil, out_w, out_h, raw_path)
    end
    -- Stage 4: EXIF 2.21 APP1 packaging + DCF write (paired frame_num in RAW+JPEG mode!)
    meta.frame_num = frame_num
    if desq_idx > 0 and not use_asp and res.w == 3872 and cam.prime_write_dcim_desqueeze_jpeg then
      ok, jpg_path, jpg_sz, out_w, out_h, err = cam.prime_write_dcim_desqueeze_jpeg(desq_idx, q_idx, meta)
    else
      ok, jpg_path, jpg_sz, err = cam.prime_write_dcim_jpeg(raw_len, meta)
    end
    if not ok then
      return cap_abort(err, jpg_path, out_w, out_h, raw_path)
    end
    -- Stage 5: Hardware JPEG Decode -> Layer A instant review
    cam.prime_decode_last_layer_a()
  end
  cam.sd_led(false)
  if cam.arm_ccd then cam.arm_ccd(true) end
  if cam.top_lcd and sdi and (sdi.free_kb or 0) > 0 then
    local est_kb = (fmt_idx == 2) and 20480 or ((fmt_idx == 1) and 16384 or 4096)
    local rem = math.max(1, math.min(999, math.floor((sdi.free_kb or 0) / est_kb)))
    cam.top_lcd(rem, 13)
  end

  local ev_tag = m42_cfg.fmt_ev(eff_ev) .. 'EV'
  local saved_p = (fmt_idx == 1) and raw_path or ((fmt_idx == 2) and (raw_path .. '+' .. (string.match(jpg_path or '', '([^\\]+)$') or 'JPG')) or jpg_path)
  local dim_str = (fmt_idx == 1) and '3936x2624 RAW' or string.format('%dx%d', out_w, out_h)
  local iso_log = iso_auto and string.format('AUTO(%d)', iso_val) or string.format('ISO%d', iso_val)
  local rec = string.format('#%04d %s | %s%s F%s %s %s %s | %s%s | %s (%s)\n',
    shot_count, cam.rtc_now(), lens.name, adpt_tag, f_str, tv_str, iso_log,
    ev_tag, rec_nm, bw_tag, tostring(saved_p), dim_str)
  cam.append_sd_file('C:\\SHOTLOG.TXT', rec)
  local out_sz = (fmt_idx == 1) and raw_sz or jpg_sz
  local out_p  = (fmt_idx == 1) and raw_path or jpg_path
  -- Keep the full 12-bit RAW warm in the 256 MiB SDRAM Ring Buffer (even in JPEG-only mode!)
  -- so Mini Darktable can immediately re-edit / re-develop the last 6 shots straight from RAM.
  if cam.raw_ring_push and out_p then
    cam.raw_ring_push(out_p, meta)
  end
  last_captured_path = out_p
  load_shot_log(true) -- refresh gallery count + SD free space on Status screen
  return true, out_p, out_sz, out_w, out_h, nil, fmt_idx, raw_path
end

function trigger_shutter_capture()
  last_shot_ttl = 25 -- ~3s transient capture toast; auto-clears on tick or navigation
  local drv_i = get_item_idx(fn_items.up)
  if drv_i == 6 or drive_mode == 2 then
    local seq = aeb_build_seq()
    local saved, last_p = 0, nil
    for _, off in ipairs(seq) do
      local ok, p = capture_single_frame(math.max(-6, math.min(6, ev_steps + off)))
      if ok then saved = saved + 1; last_p = p end
    end
    if saved > 0 then
      local nm = string.match(tostring(last_p), '([^\\]+)$') or tostring(last_p)
      last_shot_msg = string.format('AEB %d-shot saved (last: %s)', saved, nm)
    else
      last_shot_msg = 'AEB capture error (check SD free space)'
    end
    return
  elseif drv_i == 7 or drive_mode == 3 then
    local nshots = math.max(1, math.min(10, ivl_cfg.shots or 3))
    local saved, last_p = 0, nil
    for _ = 1, nshots do
      local ok, p = capture_single_frame(ev_steps)
      if ok then saved = saved + 1; last_p = p end
    end
    if saved > 0 then
      local nm = string.match(tostring(last_p), '([^\\]+)$') or tostring(last_p)
      last_shot_msg = string.format('Interval %dx saved (last: %s)', saved, nm)
    else
      last_shot_msg = 'Interval capture error (check SD free space)'
    end
    return
  end

  local ok, path, sz, _, _, err, fmt_idx, raw_path = capture_single_frame(ev_steps)
  if not ok then
    last_shot_msg = 'Capture error: ' .. tostring(err or 'PRIME pipeline inactive')
    return
  end
  local rec_nm = recipes[recipe_idx].name
  local sz_idx = cam.setting_get(0x52) or 0
  local res_tag = (CAP_RES_TABLE[sz_idx] or CAP_RES_TABLE[0]).tag
  if fmt_idx == 1 then
    local nm = string.match(tostring(raw_path), '([^\\]+)$') or tostring(raw_path)
    last_shot_msg = string.format('Saved %s (12-bit RAW, %s)', nm, fmt_bytes(sz))
  elseif fmt_idx == 2 then
    local rnm = string.match(tostring(raw_path), '([^\\]+)$') or tostring(raw_path)
    last_shot_msg = string.format('Saved %s + .JPG (%s, %s) - %s', rnm, res_tag, fmt_bytes(sz), rec_nm)
  else
    local nm = string.match(tostring(path), '([^\\]+)$') or tostring(path)
    last_shot_msg = string.format('Saved %s (%s, %s) - %s', nm, res_tag, fmt_bytes(sz), rec_nm)
  end
end
