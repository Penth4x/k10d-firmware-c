-- Electronic-Shutter Live View + 1:1 Native Focus Peaking (reversible Companion 0x80/0x8a/0x8c/0x81)
-- Placed at 55_liveview.lua with ZERO top-level locals (all state inside global table `liveview`).
liveview = {
  active   = false,
  ret_scr  = 'info',
  mode     = 1,      -- 0=COLOR, 1=MONO+PEAK (fast 480L default), 2=COLOR+PEAK
  zoom     = 0,      -- 0=Full Frame Fit, 1=1:1 100% Native CCD Loupe
  pan_x    = 0,      -- -100..+100
  pan_y    = 0,      -- -100..+100
  iso_i    = 2,      -- index into isos
  exp_i    = 3,      -- index into exps
  auto_ae  = true,   -- closed-loop Auto-AE (ramps pure-analog NuCORE PGA ISO 100..12800 first, then exp 4..250ms)
  ae_i     = 4,      -- current step index in ae_curve
  gain_ev  = 0,      -- -4..+8 half-EV display boost override (0=Auto)
  paused   = false,
  msg      = '',
  msg_ttl  = 0,
  st       = nil,
  isos     = { 100, 200, 400, 800, 1600, 3200, 6400, 12800 },
  exps     = { 4, 10, 15, 25, 40, 65, 100, 150, 250 },
  -- Monotonic ~1-stop AE ladder: climbs pure-analog NuCORE PGA ISO 100..12800 at 15ms (~4 fps!) first,
  -- then extends electronic integration 40..250ms for pitch-dark rooms (+14 stops total with 16x disp gain).
  ae_curve = {
    { 1, 1 }, { 1, 2 }, { 1, 3 }, { 2, 3 }, { 3, 3 }, { 4, 3 }, { 5, 3 },
    { 6, 3 }, { 7, 3 }, { 8, 3 }, { 8, 5 }, { 8, 7 }, { 8, 8 }, { 8, 9 },
  },
  modes    = { [0] = 'COLOR', [1] = 'MONO+PK', [2] = 'CLR+PK' },
  max_open = 120,
  wait_tk  = 0,
}

function liveview.open(ret_screen)
  liveview.ret_scr = ret_screen or 'info'
  liveview.msg = ''
  liveview.msg_ttl = 0
  liveview.paused = false
  liveview.auto_ae = true
  liveview.ae_i = 4
  liveview.iso_i = liveview.ae_curve[4][1]
  liveview.exp_i = liveview.ae_curve[4][2]
  liveview.gain_ev = 0
  if not (cam.lv_open and cam.lv_frame) then
    liveview.active = false
    liveview.msg = 'Live View C backend unavailable'
    return false
  end
  local ok, err = cam.lv_open()
  if not ok then
    liveview.active = false
    liveview.msg = tostring(err or 'Mirror-up failed')
    return false
  end
  liveview.active = true
  liveview.st = nil
  screen = 'liveview'
  built_screen = nil
  -- Grab the very first live frame immediately so Layer A shows the real scene on entry
  liveview.step()
  return true
end

function liveview.close(dest_screen)
  liveview.active = false
  liveview.paused = false
  if cam.lv_close then
    pcall(cam.lv_close)
  end
  if cam.layer_a_clear then
    cam.layer_a_clear()
  end
  if cam.arm_ccd then
    cam.arm_ccd(true)
  end
  built_screen = nil
  if dest_screen then
    screen = dest_screen
  end
end

function liveview.step()
  if not liveview.active or liveview.paused then return end
  if not cam.lv_frame then
    liveview.close(liveview.ret_scr)
    return
  end
  local iso = liveview.isos[liveview.iso_i] or 200
  local exp = liveview.exps[liveview.exp_i] or 15
  local ok, res = cam.lv_frame(iso, exp, liveview.mode, liveview.zoom,
                               liveview.pan_x, liveview.pan_y, liveview.gain_ev)
  if ok and type(res) == 'table' then
    if res.skipped then return end
    liveview.st = res
    -- Closed-loop Auto-AE with generous [180..1050] ADU hysteresis deadband (zero flicker/hunting)
    -- and proportional multi-stop jump so dark rooms brighten in 1-2 frames (<0.5s)!
    if liveview.auto_ae then
      local mg = res.mean_gr or 0
      local hi = (res.hist and res.hist[16]) or 0
      local n_ae = #liveview.ae_curve
      local cur = liveview.ae_i or 4
      local nxt = cur
      if mg < 180 then
        local jump = (mg < 18) and 4 or ((mg < 45) and 3 or ((mg < 95) and 2 or 1))
        nxt = math.min(n_ae, cur + jump)
      elseif mg > 1050 or (hi >= 34 and mg > 550) then
        local drop = (mg > 2600) and 3 or ((mg > 1700) and 2 or 1)
        nxt = math.max(1, cur - drop)
      end
      if nxt ~= cur then
        liveview.ae_i = nxt
        local pair = liveview.ae_curve[nxt]
        if pair then
          liveview.iso_i = pair[1]
          liveview.exp_i = pair[2]
        end
      end
    end
    if liveview.msg_ttl > 0 then
      liveview.msg_ttl = liveview.msg_ttl - 1
      if liveview.msg_ttl == 0 then liveview.msg = '' end
    end
    liveview.draw()
  else
    local reason = tostring(res or 'err')
    if reason == 'timeout' or reason == 'closed' or reason == 'overheat' then
      liveview.close(liveview.ret_scr)
      last_shot_msg = (reason == 'overheat') and 'Live View closed: thermal limit (55C)'
                      or ((reason == 'timeout') and 'Live View auto-closed (safety timer)' or 'Live View closed')
      last_shot_ttl = 40
      on_draw()
    else
      liveview.msg = 'LV: ' .. reason
      liveview.msg_ttl = 6
      liveview.draw()
    end
  end
end

function liveview.draw()
  local st = liveview.st
  local has_msg = (liveview.msg and liveview.msg ~= '') and 1 or 0
  local z_on = (liveview.zoom ~= 0)
  built_screen = nil
  ui.frame('liveview:' .. (z_on and '1' or '0') .. ':' .. tostring(has_msg))
  ui.set_bg(T.key_trans) -- Hardware-transparent Layer B over live 640x480 Layer A

  -- Top frosted-glass HUD bar (0..26 sits cleanly over the top letterbox strip!)
  ui.box(0, 0, 640, 26, T.frost, T.setup, 0, 1)
  local title = z_on and 'LIVE [1:1]' or 'LIVE VIEW'
  ui.label(title, 10, 5, z_on and T.ok or T.white, 14)

  local m_txt = liveview.modes[liveview.mode] or 'COLOR'
  local m_col = (liveview.mode == 0) and T.ok or T.info
  ui.label(m_txt, 102, 5, m_col, 14)

  local iso = liveview.isos[liveview.iso_i] or 200
  local exp = liveview.exps[liveview.exp_i] or 15
  ui.label(liveview.auto_ae and 'A' or 'M', 194, 5, liveview.auto_ae and T.ok or T.warn, 14)
  ui.label(string.format('%dms ISO%d', exp, iso), 212, 5, T.value, 14)

  local fps_txt = '--fps'
  if st and st.total_ms and st.total_ms > 0 then
    fps_txt = string.format('%.1ffps', 1000.0 / st.total_ms)
  end
  ui.label(fps_txt, 362, 5, T.text, 14)

  -- Live body/sensor-bay thermistor readout (cmd 0xc7 every ~2s, hard cutoff at 55C)
  local tc_txt = '--C'
  local tc_col = T.muted
  if st and st.temp_ok and st.temp_c then
    local tc = st.temp_c
    tc_txt = string.format('%dC', tc)
    tc_col = (tc >= 50) and T.danger or ((tc >= 42) and T.warn or T.ok)
  end
  ui.label(tc_txt, 438, 5, tc_col, 14)

  -- Safety auto-close countdown timer (hard 120s open cap)
  local open_s = (st and st.open_sec) or 0
  local rem_s  = math.max(0, liveview.max_open - open_s)
  local t_col  = (rem_s <= 15) and T.danger or ((rem_s <= 30) and T.warn or T.ok)
  ui.label(string.format('OPEN %d:%02d', math.floor(rem_s / 60), rem_s % 60), 512, 5, t_col, 14)

  -- Center focus bracket (in Fit mode) or 1:1 Pan Minimap (in 1:1 Zoom mode)
  if z_on then
    -- Minimap showing exact 1:1 crop box position on the 10 MP sensor
    ui.box(10, 34, 96, 64, T.frost, T.border_hi, 0, 1)
    local bx = 12 + math.floor(((96 - 20) * (liveview.pan_x + 100)) / 200)
    local by = 36 + math.floor(((64 - 14) * (liveview.pan_y + 100)) / 200)
    ui.box(bx, by, 16, 11, T.key_trans, T.ok, 0, 2)
    ui.label('1:1', 14, 80, T.ok, 14)
  else
    ui.box(292, 212, 56, 56, T.key_trans, T.info, 0, 1)
  end

  -- Live Focus Sharpness Meter (top-right pill)
  local sharp = (st and st.sharp) or 0
  local s_w = math.min(92, math.floor((sharp * 92) / 400))
  ui.box(518, 34, 112, 34, T.frost, T.border_hi, 4, 1)
  ui.label(string.format('FOCUS %3d', sharp), 524, 36, T.info, 14)
  ui.box(524, 54, 98, 8, T.bg, T.border, 2, 1)
  ui.box(526, 56, math.max(0, s_w), 4, (sharp >= 150) and T.ok or T.value, T.ok, 1, 0)

  -- Live 16-bin Luma Histogram (bottom-right, fixed 16 slots -> 0 allocs on update)
  local hist = st and st.hist or nil
  ui.box(468, 392, 162, 56, T.frost, T.border_hi, 0, 1)
  for i = 1, 16 do
    local h = (hist and hist[i]) or 0
    if h > 42 then h = 42 end
    local bcol = (i >= 14) and T.value or ((i <= 3) and T.info or T.text)
    ui.box(474 + (i - 1) * 9, 442 - h, (h > 0) and 7 or 0, h, bcol, bcol, 0, 0)
  end

  -- Optional transient status banner (e.g. DNG saved / boost adjusted)
  if has_msg == 1 then
    ui.box(140, 412, 316, 30, T.frost, T.ok, 4, 1)
    ui.label(string.sub(liveview.msg, 1, 34), 150, 418, T.ok, 14)
  end

  -- Bottom frosted-glass shortcut bar (454..479 sits cleanly over bottom letterbox strip!)
  ui.box(0, 454, 640, 26, T.frost, T.setup, 0, 1)
  local hint = z_on
    and 'D-Pad:Pan  OK:Fit  INFO:Mode  GRN:Ctr  RAW:DNG  BKT/MENU:Exit'
    or  'OK:1:1  L/R:Exp  U/D:ISO  GRN:AutoAE  INFO:Mode  RAW:DNG  BKT:Exit'
  ui.label(hint, 12, 459, T.muted, 14)
  ui.render()
end

function liveview.on_key(ev)
  if cam.lv_touch then cam.lv_touch() end

  -- Exit immediately & close shutter on BKT toggle, MENU, PLAY, Fn, or Back
  if ev.aeb or ev.menu or ev.play or ev.fn or ev.disp then
    local dest = ev.play and 'shots' or (ev.menu and 'menu' or liveview.ret_scr)
    liveview.close(dest)
    if dest == 'shots' then load_shot_log() end
    on_draw()
    return
  end

  -- OK toggles Full-Frame Fit <-> 1:1 100% Native CCD Focus Zoom
  if ev.ok then
    liveview.zoom = (liveview.zoom == 0) and 1 or 0
    liveview.msg = (liveview.zoom == 1) and '1:1 Native Focus Zoom (D-Pad pan)' or 'Full-Frame Live View'
    liveview.msg_ttl = 4
    liveview.draw()
    return
  end

  -- INFO cycles COLOR -> COLOR+PEAK -> MONO+PEAK
  if ev.info then
    liveview.mode = (liveview.mode + 1) % 3
    liveview.msg = 'Mode: ' .. (liveview.modes[liveview.mode] or '')
    liveview.msg_ttl = 4
    liveview.draw()
    return
  end

  -- GREEN recenters 1:1 crop (when zoomed), re-enables Auto-AE (when in Manual), or cycles display boost
  if ev.green then
    if liveview.zoom ~= 0 then
      liveview.pan_x = 0; liveview.pan_y = 0
      liveview.msg = '1:1 Crop Centered'
    elseif not liveview.auto_ae then
      liveview.auto_ae = true
      liveview.gain_ev = 0
      liveview.msg = 'Auto AE: ON (ISO 100-12800)'
    else
      liveview.gain_ev = (liveview.gain_ev == 0) and 2 or ((liveview.gain_ev == 2) and 4 or 0)
      liveview.msg = (liveview.gain_ev == 0) and 'Display Gain: AUTO' or string.format('Display Boost: +%d/2 EV', liveview.gain_ev)
    end
    liveview.msg_ttl = 4
    liveview.draw()
    return
  end

  -- RAW saves a silent 10 MP electronic-shutter DNG straight to SD!
  -- Auto-exposes analog ISO/exp_ms when the preview frame is dark/bright (targeting mean_gr ~ 850 ADU),
  -- then runs full 2-pass deint + Field-1 (+143 ms) Gb/B normalization for neutral color balance.
  if ev.raw and cam.prime_write_dcim_raw then
    local iso = liveview.isos[liveview.iso_i] or 200
    local exp = liveview.exps[liveview.exp_i] or 15
    local was_fast = (cam.lv_fast_tg and cam.lv_fast_tg() ~= 976)
    if was_fast then cam.lv_fast_tg(976) end
    local cur_mean = (liveview.st and liveview.st.mean_gr) or 0
    local ae_iso, ae_exp = iso, exp
    if cur_mean > 0 and cam.capture_dark and (cur_mean < 520 or cur_mean > 1500) then
      local target_ev = iso * exp * (850.0 / math.max(cur_mean, 8))
      local t_exp = exp
      local t_iso = target_ev / math.max(t_exp, 1)
      if t_iso > 1600 then
        t_exp = math.min(100, math.max(exp, math.floor(target_ev / 1600 + 0.5)))
        t_iso = target_ev / math.max(t_exp, 1)
      elseif t_iso < 100 then
        t_exp = math.max(4, math.floor(target_ev / 100 + 0.5))
        t_iso = target_ev / math.max(t_exp, 1)
      end
      local steps = { 100, 140, 200, 280, 400, 560, 800, 1100, 1600, 2200, 3200 }
      local best = steps[1]
      for _, s in ipairs(steps) do
        if math.abs(s - t_iso) < math.abs(best - t_iso) then best = s end
      end
      ae_iso, ae_exp = best, t_exp
    end
    if cam.capture_dark and (was_fast or ae_iso ~= iso or ae_exp ~= exp) then
      cam.capture_dark(ae_iso, ae_exp)
    end
    if cam.prime_deint then cam.prime_deint() end
    local normed, rx100 = false, 100
    if cam.prime_norm_f1 then normed, rx100 = cam.prime_norm_f1() end
    local ok, path = cam.prime_write_dcim_raw({
      ext = 'DNG', iso = ae_iso, exp_num = ae_exp, exp_den = 1000,
      desc = string.format('Live View E-Shutter (%dms ISO%d)', ae_exp, ae_iso),
    })
    if ok then
      load_shot_log(true)
      local nm = string.match(tostring(path or 'DNG'), '([^\\]+)$') or 'DNG'
      liveview.msg = string.format('Saved %s (%dms ISO%d)', nm, ae_exp, ae_iso)
    else
      liveview.msg = 'DNG Save Failed'
    end
    liveview.msg_ttl = 6
    liveview.draw()
    return
  end

  -- D-Pad: Pan 1:1 crop when zoomed; adjust Exposure (L/R) & ISO (U/D) in Full Frame
  if liveview.zoom ~= 0 then
    if ev.left  then liveview.pan_x = math.max(-100, liveview.pan_x - 20); liveview.draw(); return end
    if ev.right then liveview.pan_x = math.min( 100, liveview.pan_x + 20); liveview.draw(); return end
    if ev.up    then liveview.pan_y = math.max(-100, liveview.pan_y - 20); liveview.draw(); return end
    if ev.down  then liveview.pan_y = math.min( 100, liveview.pan_y + 20); liveview.draw(); return end
  else
    if ev.left  then liveview.auto_ae = false; liveview.exp_i = math.max(1, liveview.exp_i - 1); liveview.draw(); return end
    if ev.right then liveview.auto_ae = false; liveview.exp_i = math.min(#liveview.exps, liveview.exp_i + 1); liveview.draw(); return end
    if ev.down  then liveview.auto_ae = false; liveview.iso_i = math.max(1, liveview.iso_i - 1); liveview.draw(); return end
    if ev.up    then liveview.auto_ae = false; liveview.iso_i = math.min(#liveview.isos, liveview.iso_i + 1); liveview.draw(); return end
  end

  -- Front E-Dial adjusts electronic exposure; Rear E-Dial adjusts live ISO (works in both Fit & 1:1!)
  if ev.front_dial and ev.front_dial ~= 0 then
    local d = (ev.front_dial > 0) and 1 or -1
    liveview.auto_ae = false
    liveview.exp_i = math.max(1, math.min(#liveview.exps, liveview.exp_i + d))
    liveview.draw()
    return
  end
  if ev.rear_dial and ev.rear_dial ~= 0 then
    local d = (ev.rear_dial > 0) and 1 or -1
    liveview.auto_ae = false
    liveview.iso_i = math.max(1, math.min(#liveview.isos, liveview.iso_i + d))
    liveview.draw()
    return
  end
end
