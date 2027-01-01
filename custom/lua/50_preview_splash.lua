local prev_assist_idx = 1
local prev_assist_names = { 'CLEAN', 'PEAKING [RED]', 'ZEBRAS [90%+]' }
local prev_aspect_names = { '4:3 FULL', '1.33x 16:9', '1.50x CINE', '1.80x 2.40:1', '2.00x SCOPE' }
local prev_matte_y      = { 44, 60, 80, 106, 120 }
local prev_zoom2x       = false
local prev_is_real      = false
local last_ccd_seq      = 0
function is_preview_real() return prev_is_real end
local drive_mode        = 1 -- 1=SINGLE, 2=AEB3 (-1/0/+1 EV), 3=TL3 (3-Frame Timelapse)
local drive_tags        = { '', 'AEB3 ', 'TL3 ' }

-- Slice #53: Real Digital Preview capture/refresh onto Layer A (ZERO SD card writes!).
-- 1. If a fresh CCD readout arrived from Companion (or after shutter), deinterlace ->
--    Auto-Filmic B2Y -> direct Layer A blit (~250 ms).
-- 2. Otherwise if a real capture/developed frame already sits in SDRAM, show IT (not the
--    fake synthetic test scene!) with live peaking/zebras/2x loupe/histogram.
local function capture_digital_preview(try_wait_ccd)
  if cam.ccd_seq and cam.prime_deint and cam.prime_b2y and cam.prime_blit_cap_layer_a then
    local cur_seq = cam.ccd_seq() or 0
    if try_wait_ccd and cur_seq == last_ccd_seq and cam.wait_ccd then
      local got, ns = cam.wait_ccd(last_ccd_seq, 5000)
      if got then cur_seq = ns or cur_seq end
    end
    if cur_seq ~= last_ccd_seq then
      last_ccd_seq = cur_seq
      if cam.prime_deint() then
        local sc = cam.lab_analyze_raw and cam.lab_analyze_raw() or nil
        if sc and cam.lab_apply_dev then
          cam.lab_apply_dev({
            ev = (sc.auto_ev or 0) + ev_steps * 3,
            black_pt = sc.auto_black or 1,
            contrast = sc.auto_contrast or 8,
            shadows = sc.auto_shadows or 0,
            highlights = sc.auto_highlights or 1,
            vibrance = sc.auto_vibrance or 8,
            clarity = 2,
          }, sc)
        end
        local wb_idx = (get_item_idx(fn_items.left) or 1) - 1
        if cam.prime_b2y({ wb = wb_idx, ba = wb_fine.ba, gm = wb_fine.gm }) then
          if cam.prime_blit_cap_layer_a() then
            prev_is_real = true
            pz.prev_raw_hist = cam.raw_hist and cam.raw_hist() or nil
            if cam.arm_ccd then cam.arm_ccd(true) end
            return true, true
          end
        end
      end
      if cam.arm_ccd then cam.arm_ccd(true) end
    elseif try_wait_ccd then
      -- Physical PRV lever timed out with no new shutter/CCD frame: do NOT silently pretend
      -- the last shot on SD/SDRAM is a fresh Digital Preview!
      if cam.arm_ccd then cam.arm_ccd(true) end
      return false, false
    end
  end
  if cam.prime_blit_cap_layer_a and cam.prime_blit_cap_layer_a() then
    prev_is_real = true
    pz.prev_raw_hist = cam.raw_hist and cam.raw_hist() or nil
    return true, false
  end
  -- Also try loading the latest DCIM shot onto Layer A if SDRAM capture buffer is cold
  if #shot_lines > 0 then
    local last_e = shot_lines[#shot_lines]
    if last_e and last_e.path then
      if last_e.kind == 'jpg' and cam.load_jpeg_layer_a(last_e.path) then
        prev_is_real = true
        pz.prev_raw_hist = nil
        return true, false
      elseif (last_e.kind == 'dng' or last_e.kind == 'pef') and cam.prime_load_raw(last_e.path) then
        local sc = cam.lab_analyze_raw and cam.lab_analyze_raw() or nil
        if cam.lab_preview_raw and cam.lab_preview_raw({
          ev = (sc and sc.auto_ev or 0) + ev_steps * 3,
          black_pt = sc and sc.auto_black or 1,
          contrast = sc and sc.auto_contrast or 8,
          shadows = sc and sc.auto_shadows or 0,
          highlights = sc and sc.auto_highlights or 1,
          vibrance = sc and sc.auto_vibrance or 8,
        }) then
          prev_is_real = true
          pz.prev_raw_hist = cam.raw_hist and cam.raw_hist() or nil
          return true, false
        end
      end
    end
  end
  prev_is_real = false
  pz.prev_raw_hist = nil
  return false, false
end

local function draw_preview()
  local hist
  if prev_is_real and cam.layer_a_preview_real then
    hist = cam.layer_a_preview_real(prev_assist_idx - 1, lab.desq_i - 1, prev_zoom2x)
  else
    hist = cam.layer_a_preview(prev_assist_idx - 1, lab.desq_i - 1, ev_steps, prev_zoom2x)
  end
  local asp_i = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  if asp_i > 1 and cam.lab_aspect_mask then
    cam.lab_aspect_mask(asp_i - 1)
  end
  local gm = pz.grid_mode or 0
  local has_desq_bars = (asp_i == 1 and lab.desq_i > 1)
  built_screen = nil
  ui.frame('preview:' .. tostring(gm) .. ':' .. (prev_zoom2x and '1' or '0') .. ':' .. (has_desq_bars and '1' or '0'))
  ui.set_bg(T.key_trans) -- 0xF81F -> 4-bit hardware alpha 0x0 (transparent Layer A viewport!)
  local lens = m42_lenses[m42_idx]
  local r = recipes[recipe_idx]
  local iso_i = get_item_idx(fn_items.right)
  local iso_step = (iso_i == 1) and 2 or (iso_i - 1)
  local tv_i = 2 + lens.stop_i + (iso_step - 2) + (ev_steps // 3)
  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
  local ev_str = (ev_labels[ev_steps + 7] or '0.0') .. 'EV'
  -- Optional composition grid overlay (Fn toggles: Off / 3x3 Thirds / Golden Ratio Phi)
  if gm == 1 then
    ui.box(213, 44, 1, 380, T.border_hi, T.border_hi, 0, 0)
    ui.box(426, 44, 1, 380, T.border_hi, T.border_hi, 0, 0)
    ui.box(0, 170, 640, 1, T.border_hi, T.border_hi, 0, 0)
    ui.box(0, 297, 640, 1, T.border_hi, T.border_hi, 0, 0)
  elseif gm == 2 then
    ui.box(244, 44, 1, 380, T.value, T.value, 0, 0)
    ui.box(396, 44, 1, 380, T.value, T.value, 0, 0)
    ui.box(0, 189, 640, 1, T.value, T.value, 0, 0)
    ui.box(0, 279, 640, 1, T.value, T.value, 0, 0)
  end
  -- Top frosted-glass HUD bar (T.frost -> 4-bit alpha 0xB over Layer A!)
  ui.box(0, 0, 640, 44, T.frost, T.setup, 0, 1)
  local p_title = prev_zoom2x and 'MF LOUPE [2.0x]' or (prev_is_real and 'DIGITAL PREVIEW' or 'TEST PREVIEW')
  ui.label(p_title, 16, 12, prev_zoom2x and T.ok or T.white, 16)
  local acol = (prev_assist_idx == 2) and T.danger or ((prev_assist_idx == 3) and T.value or T.ok)
  ui.label(prev_assist_names[prev_assist_idx], 208, 12, acol, 16)
  local dcol = (drive_mode == 2) and T.diag or ((drive_mode == 3) and T.ok or T.value)
  ui.label((drive_tags[drive_mode] or '') .. r.tag .. '  ' .. ev_str, 412, 12, dcol, 16)
  -- Dynamic cinema frame-guide bars & aspect badge synced with Field Aspect Ratio / Anamorphic De-Squeeze
  local gy = prev_matte_y[lab.desq_i] or 44
  if asp_i == 1 and lab.desq_i > 1 then
    ui.box(0, gy, 640, 2, T.value, T.value, 0, 0)
    ui.box(0, 480 - gy - 2, 640, 2, T.value, T.value, 0, 0)
  end
  local asp_badge = (asp_i > 1 and tabs[1].items[15]) and string.upper(tabs[1].items[15].vals[asp_i] or '') or prev_aspect_names[lab.desq_i]
  local g_tag = (gm == 1) and ' [3x3]' or ((gm == 2) and ' [PHI]' or '')
  local b_y = (asp_i > 1) and 50 or (gy + 5)
  ui.box(10, b_y, 178, 22, T.frost, T.value, 0, 1)
  ui.label(string.sub(asp_badge .. g_tag, 1, 20), 16, b_y + 3, T.value, 14)
  -- Picture-in-Picture 2x Loupe crop minimap when 2x MF Loupe is active
  if prev_zoom2x then
    ui.box(10, b_y + 28, 84, 60, T.frost, T.muted, 0, 1)
    ui.box(31, b_y + 41, 42, 30, T.frost, T.ok, 0, 2)
    ui.label('2x', 44, b_y + 48, T.ok, 14)
  end
  -- Center SAFOX MF focus confirmation bracket
  ui.box(296, 216, 48, 48, T.key_trans, mf_locked and T.ok or T.value, 0, 2)
  -- Live 16-bin Histogram: true 12-bit RAW histogram on Digital Preview when RAW is live!
  local rhist = (prev_is_real and pz.prev_raw_hist and pz.prev_raw_hist.luma) and pz.prev_raw_hist or nil
  local hbars = rhist and rhist.luma or hist
  local rclip = rhist and ((rhist.clip_pct or 0) > 0) or false
  ui.box(464, 356, 164, 60, T.frost, rclip and T.danger or (rhist and T.ok or T.border_hi), 0, 1)
  ui.label(rhist and (rclip and 'RAW 12b CLIP' or 'RAW 12b') or 'HISTOGRAM', 472, 360, rclip and T.danger or (rhist and T.ok or T.muted), 14)
  for i = 1, 16 do
    local h = (hbars and hbars[i]) or 0
    local bcol = (i == 16 and rclip) and T.danger or ((i >= 14) and T.value or ((i <= 3) and T.info or T.text))
    ui.box(470 + (i - 1) * 9, 412 - h, (h > 0) and 7 or 0, h, bcol, bcol, 0, 0)
  end
  -- Bottom frosted-glass exposure telemetry strip
  ui.box(0, 424, 640, 56, T.frost, T.border, 0, 1)
  local iso_lbl = (iso_i == 1) and 'ISO AUTO' or (fn_items.right.vals[iso_i] or 'ISO 200')
  ui.label(tv_table[tv_i] .. '  F ' .. lens.stops[lens.stop_i] .. '  ' .. iso_lbl .. '  ' .. ev_str .. '  ' .. lens.name, 16, 434, T.white, 16)
  if last_shot_msg ~= '' and last_shot_ttl > 0 then
    ui.label(last_shot_msg, 16, 456, T.ok, 14)
  else
    ui.label('L/R:Peak | Fn:Grid | OK:Desq | PRV:Retake | MENU:Exit', 16, 456, T.muted, 14)
  end
  ui.render()
end

local function draw_splash()
  local pct = math.min(100, splash_step * 25)
  local stages = {
    'Starting Camera Hardware...',
    'Mounting SD Card & Loading Profiles...',
    'Loading Color Profiles & LUT...',
    'Ready - Press any key to continue'
  }
  local stxt = stages[splash_step] or stages[4]
  if built_screen == 'splash' and splash_lbl_ui and splash_bar_ui then
    ui.set_text(splash_lbl_ui, stxt)
    ui.set_bar(splash_bar_ui, pct)
    ui.render()
    return
  end
  ui.clear()
  if splash_has_bmp then
    ui.set_bg(T.key_trans) -- 0xF81F -> transparent alpha over C:\SPLASH.BMP on Layer A!
    ui.box(0, 0, 640, 44, T.frost, T.setup, 0, 1)
    ui.label('PENTH4X   |   FREE YOUR PERSPECTIVES', 16, 12, T.white, 16)
    ui.label('C:\\SPLASH.BMP', 500, 12, T.value, 14)
    ui.box(0, 412, 640, 68, T.frost, T.border_hi, 0, 1)
    splash_lbl_ui = ui.label(stxt, 24, 422, T.text, 14)
    splash_bar_ui = ui.bar(24, 448, 592, 12, pct, T.setup)
    built_screen = 'splash'
    ui.render()
    return
  end
  ui.set_bg(T.bg)
  -- Outer studio frame with subtle gold corner accents
  ui.box(16, 16, 608, 448, T.surface, T.border, 10, 2)
  ui.box(16, 16, 28, 3, T.setup, T.setup, 0, 0)
  ui.box(16, 16, 3, 28, T.setup, T.setup, 0, 0)
  ui.box(596, 16, 28, 3, T.setup, T.setup, 0, 0)
  ui.box(621, 16, 3, 28, T.setup, T.setup, 0, 0)
  ui.box(16, 461, 28, 3, T.setup, T.setup, 0, 0)
  ui.box(16, 436, 3, 28, T.setup, T.setup, 0, 0)
  ui.box(596, 461, 28, 3, T.setup, T.setup, 0, 0)
  ui.box(621, 436, 3, 28, T.setup, T.setup, 0, 0)
  -- Geometric Pentax DSLR Pentaprism + Lens Mount Emblem
  ui.box(276, 44, 88, 22, T.card_alt, T.setup, 4, 2)
  ui.box(242, 62, 156, 88, T.card, T.setup, 10, 2)
  ui.box(254, 72, 20, 8, T.sel_bg, T.sel_bg, 2, 0)
  ui.box(366, 72, 18, 10, T.play, T.ok, 2, 1)
  ui.box(286, 72, 68, 68, T.bg, T.value, 34, 3)
  ui.box(298, 84, 44, 44, T.surface, T.info, 22, 2)
  ui.box(310, 96, 20, 20, T.bg, T.ok, 10, 2)
  ui.box(316, 102, 8, 8, T.value, T.value, 4, 0)
  -- Title & Branding (mathematically centered!)
  ui.label_center('P  E  N  T  H  4  X', 164, T.white, 20)
  ui.label_center('FREE YOUR PERSPECTIVES', 196, T.value, 16)
  ui.box(160, 226, 320, 2, T.setup, T.setup, 0, 0)
  -- Live Boot Telemetry Card
  local lens = m42_lenses[m42_idx]
  local fkb, tkb = cam.sd_free_kb()
  local sd_str = (tkb > 0) and (fmt_sd_pair(fkb, tkb) .. ' free') or 'No SD Card'
  ui.box(64, 244, 512, 120, T.card, T.border, 8, 1)
  ui.label('K10D Open FW ' .. cam.fw_version() .. '  |  FR60 / PRIME  |  LVGL 9 + Lua 5.4', 84, 258, T.text, 14)
  ui.label('Lens: ' .. lens.name .. ' @ F' .. lens.stops[lens.stop_i] .. '   |   LUT: ' .. recipes[recipe_idx].name, 84, 286, T.info, 14)
  ui.label('SD: ' .. sd_str .. '   |   ' .. tostring(#shot_lines) .. ' shots logged', 84, 314, T.ok, 14)
  ui.label('Drop C:\\SPLASH.BMP or C:\\LUA\\MENU.LUA on SD to customize', 84, 340, T.muted, 14)
  -- Animated Boot Progress Bar
  splash_lbl_ui = ui.label(stxt, 64, 380, T.text, 14)
  splash_bar_ui = ui.bar(64, 406, 512, 14, pct, T.setup)
  ui.label_center('Any key to continue  |  MENU: Menus  |  Fn: Quick  |  PLAY: Photos', 432, T.muted, 14)
  built_screen = 'splash'
  ui.render()
end

