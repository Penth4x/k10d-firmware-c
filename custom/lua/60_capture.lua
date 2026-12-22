-- Lua-Orchestrated Milbeaut M-4 Hardware Capture Pipeline!
-- Calls composable thin C hardware drivers stage-by-stage so any SD script can hook
-- or replace any step:
--   1. cam.prime_deint()            -> 0x400D0000 2-field CCD deinterlace (3936x2624 12-bit RAW)
--   2. cam.prime_b2y({wb,ba,gm})    -> 0x40100000/0x40128000 B2Y develop (live WB + 2D fine-tune + Q8 CCM)
--   3. cam.prime_jpeg_encode({w,h,quality}) -> 0x40030000 Hardware JPEG encoder
--   4. cam.prime_write_dcim_jpeg()  -> EXIF 2.21 APP1 packaging + C:\DCIM\100PENTX\IMGPxxxx.JPG
--   5. cam.prime_decode_last_layer_a() -> 0x40030000 Hardware JPEG decode -> Layer A quick-review

local CAP_RES_TABLE = {
  [0] = { w = 3872, h = 2592 }, -- 10M
  [1] = { w = 3008, h = 2000 }, -- 6M
  [2] = { w = 1824, h = 1216 }, -- 2M
}

-- User-overridable hook: SD scripts can replace capture_single_frame() or add pre/post hooks!
function capture_single_frame(cap_ev)
  shot_count = shot_count + 1
  local lens = m42_lenses[m42_idx]
  local f_str = lens.stops[lens.stop_i]
  local f_num_x10 = math.floor((tonumber(f_str) or 2.8) * 10 + 0.5)
  local focal_mm = tonumber(string.match(lens.fl or '58mm', '(%d+)')) or 58
  local iso_i = get_item_idx(fn_items.right)
  local iso_val = tonumber(string.match(fn_items.right.vals[iso_i] or 'ISO 200', '(%d+)')) or 200
  local tv_i = 2 + lens.stop_i + (iso_i - 2) + (cap_ev // 3)
  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
  local tv_str = tv_table[tv_i]
  local exp_den = tonumber(string.match(tv_str, '1/(%d+)')) or 250

  local sz_idx = cam.setting_get(0x52) or 0
  local q_idx  = cam.setting_get(0x53) or 0
  local wb_idx = (get_item_idx(fn_items.down) - 1)
  local res = CAP_RES_TABLE[sz_idx] or CAP_RES_TABLE[0]
  local c0 = cam.mmio_read16(0x40100402) or 0
  local c4 = cam.mmio_read16(0x4010040a) or 0
  local c8 = cam.mmio_read16(0x40100412) or 0
  local desc = string.format('%s %s F%s CCM=%03X/%03X/%03X',
    recipes[recipe_idx].tag, lens.fl or '58mm', f_str, c0, c4, c8)

  cam.sd_led(true)
  -- Stage 1: CCD Deinterlace -> 12-bit RAW
  local ok, _, _, _, err = cam.prime_deint()
  if not ok then
    cam.sd_led(false)
    return false, nil, 0, 0, 0, err, c0, c4, c8
  end
  -- Stage 2: B2Y Develop honoring live WB preset + 2D B-A/G-M fine-tune + live Q8 CCM!
  ok, _, _, err = cam.prime_b2y({ wb = wb_idx, ba = wb_fine.ba, gm = wb_fine.gm })
  if not ok then
    cam.sd_led(false)
    return false, nil, 0, 0, 0, err, c0, c4, c8
  end
  -- Stage 3: Hardware JPEG Encode at selected Recorded Pixels & Quality Level
  local raw_len
  ok, raw_len, err = cam.prime_jpeg_encode({ w = res.w, h = res.h, quality = q_idx })
  if not ok then
    cam.sd_led(false)
    return false, nil, 0, 0, 0, err, c0, c4, c8
  end
  -- Stage 4: EXIF 2.21 APP1 packaging + DCF write to C:\DCIM\100PENTX\IMGPxxxx.JPG
  local jpath, jsz
  ok, jpath, jsz, err = cam.prime_write_dcim_jpeg(raw_len, {
    w = res.w, h = res.h, iso = iso_val, exp_num = 1, exp_den = exp_den,
    fnum_x10 = f_num_x10, focal_mm = focal_mm, desc = desc,
  })
  cam.sd_led(false)
  if not ok then
    return false, jpath, 0, res.w, res.h, err, c0, c4, c8
  end
  -- Stage 5: Hardware JPEG Decode -> Layer A instant review
  cam.prime_decode_last_layer_a()

  local ev_tag = (ev_labels[cap_ev + 7] or '0.0') .. 'EV'
  local rec = string.format('#%04d %s | %s F%s %s ISO%d %s | %s %s (%dx%d)\n',
    shot_count, cam.rtc_now(), lens.name, f_str, tv_str, iso_val,
    ev_tag, recipes[recipe_idx].tag, jpath, res.w, res.h)
  cam.append_sd_file('C:\\SHOTLOG.TXT', rec)
  return true, jpath, jsz, res.w, res.h, nil, c0, c4, c8
end

function trigger_shutter_capture()
  local drv_i = get_item_idx(fn_items.up)
  if drv_i == 6 or drive_mode == 2 then
    -- AEB 3-Shot Bracketing (-1 / 0 / +1 EV)
    local ok1, p1 = capture_single_frame(math.max(-6, ev_steps - 3))
    local ok2, p2 = capture_single_frame(ev_steps)
    local ok3, p3 = capture_single_frame(math.min(6, ev_steps + 3))
    if ok1 or ok2 or ok3 then
      last_shot_msg = string.format('AEB 3-SHOT DCIM JPEG SAVED -> %s', tostring(p3 or p2 or p1))
    else
      last_shot_msg = 'AEB CAPTURE ERROR (enable FRN_CAP_MODEL=1 in QEMU)'
    end
    return
  elseif drv_i == 7 or drive_mode == 3 then
    -- 3-Frame Intervalometer Sequence
    local ok1, p1 = capture_single_frame(math.max(-6, ev_steps - 2))
    local ok2, p2 = capture_single_frame(ev_steps)
    local ok3, p3 = capture_single_frame(math.min(6, ev_steps + 2))
    if ok1 or ok2 or ok3 then
      last_shot_msg = string.format('INTERVAL 3x DCIM JPEG -> %s', tostring(p3 or p2 or p1))
    else
      last_shot_msg = 'INTERVAL CAPTURE ERROR (enable FRN_CAP_MODEL=1 in QEMU)'
    end
    return
  end
  local ok, jpath, jsz, jw, jh, jerr, c0, c4, c8 = capture_single_frame(ev_steps)
  if ok then
    last_shot_msg = string.format('CAPTURED %s (%dx%d, %d KB) [CCM %03X/%03X/%03X]',
      jpath, jw or 0, jh or 0, (jsz or 0) // 1024, c0, c4, c8)
  else
    last_shot_msg = 'CAPTURE ERR: ' .. tostring(jerr or 'PRIME pipeline inactive')
  end
end
