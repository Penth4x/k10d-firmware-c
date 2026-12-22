function on_draw()
  if screen == 'splash' then draw_splash()
  elseif screen == 'info' then draw_info()
  elseif screen == 'fn' then draw_fn()
  elseif screen == 'sd' then draw_sd_browser()
  elseif screen == 'm42' then draw_m42_menu()
  elseif screen == 'lut' then draw_lut_menu()
  elseif screen == 'lab' then draw_lab()
  elseif screen == 'shots' then draw_shots()
  elseif screen == 'photo' then draw_photo_view()
  elseif screen == 'preview' then draw_preview()
  elseif screen == 'diag' then draw_diag()
  elseif screen == 'datetime' then draw_datetime()
  elseif screen == 'format_sd' then draw_format_sd()
  else draw_menu() end
end

local function capture_single_frame(cap_ev)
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
  local c0 = cam.mmio_read16(0x40100402) or 0
  local c4 = cam.mmio_read16(0x4010040a) or 0
  local c8 = cam.mmio_read16(0x40100412) or 0
  local desc = string.format('%s %s F%s CCM=%03X/%03X/%03X',
    recipes[recipe_idx].tag, lens.fl or '58mm', f_str, c0, c4, c8)
  local ok, jpath, jsz, jw, jh, jerr = cam.capture_jpeg({
    iso = iso_val, exp_num = 1, exp_den = exp_den,
    fnum_x10 = f_num_x10, focal_mm = focal_mm, desc = desc,
  })
  local ev_tag = (ev_labels[cap_ev + 7] or '0.0') .. 'EV'
  local rec = string.format('#%04d %s | %s F%s %s ISO%d %s | %s %s (%dx%d)\n',
    shot_count, cam.rtc_now(), lens.name, f_str, tv_str, iso_val,
    ev_tag, recipes[recipe_idx].tag, ok and (jpath or 'JPG') or (jerr or 'ERR'), jw or 0, jh or 0)
  cam.append_sd_file('C:\\SHOTLOG.TXT', rec)
  return ok, jpath, jsz, jw, jh, jerr, c0, c4, c8
end

local function trigger_shutter_capture()
  if drive_mode == 2 then
    local ok1, p1 = capture_single_frame(math.max(-6, ev_steps - 3))
    local ok2, p2 = capture_single_frame(ev_steps)
    local ok3, p3 = capture_single_frame(math.min(6, ev_steps + 3))
    if ok1 or ok2 or ok3 then
      last_shot_msg = string.format('AEB 3-SHOT DCIM JPEG SAVED -> %s', tostring(p3 or p2 or p1))
    else
      last_shot_msg = 'AEB CAPTURE ERROR (enable FRN_CAP_MODEL=1 in QEMU)'
    end
    return
  elseif drive_mode == 3 then
    local ok1, p1 = capture_single_frame(math.max(-6, ev_steps - 2))
    local ok2, p2 = capture_single_frame(ev_steps)
    local ok3, p3 = capture_single_frame(math.min(6, ev_steps + 2))
    if ok1 or ok2 or ok3 then
      last_shot_msg = string.format('TIMELAPSE 3x DCIM JPEG -> %s', tostring(p3 or p2 or p1))
    else
      last_shot_msg = 'TIMELAPSE CAPTURE ERROR (enable FRN_CAP_MODEL=1 in QEMU)'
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

function on_tick()
  -- Splash dismisses immediately when boot init finishes; no artificial wait ticks.
end

function on_input(ev)
  if screen == 'splash' then
    screen = ev.menu and 'menu' or 'info'
    on_draw()
    return
  end
  if ev.shutter_full then
    trigger_shutter_capture()
    if screen ~= 'preview' then screen = 'info' end
    on_draw()
    return
  end
  if ev.prv then
    screen = (screen == 'lut') and 'info' or 'lut'
    on_draw()
    return
  end
  if ev.disp then
    screen = (screen == 'preview') and 'info' or 'preview'
    on_draw()
    return
  end
  if ev.ael then
    screen = (screen == 'diag') and 'info' or 'diag'
    on_draw()
    return
  end
  if ev.erase then
    if screen == 'shots' or screen == 'photo' then screen = 'info' else load_shot_log(); screen = 'shots' end
    on_draw()
    return
  end
  if screen == 'preview' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.right then prev_assist_idx = (prev_assist_idx % #prev_assist_names) + 1; on_draw(); return end
    if ev.left  then prev_assist_idx = ((prev_assist_idx - 2) % #prev_assist_names) + 1; on_draw(); return end
    if ev.ok    then lab.desq_i = (lab.desq_i % #lab_desq) + 1; on_draw(); return end
    if ev.down  then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if ev.up    then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      ev_steps = math.max(-6, math.min(6, ev_steps + d))
      on_draw()
      return
    end
    if ev.green then drive_mode = (drive_mode % 3) + 1; on_draw(); return end
    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end
    if ev.shutter_full then trigger_shutter_capture(); on_draw(); return end
    return
  end
  if screen == 'lut' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.right then lab_msg = ''; apply_lab_hw(); screen = 'lab'; on_draw(); return end
    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if ev.ok then save_recipe_state(); screen = 'info'; on_draw(); return end
    return
  end
  if screen == 'lab' then
    if ev.menu or ev.info then screen = 'lut'; apply_recipe_hw(); on_draw(); return end
    if ev.down then lab_row = (lab_row % 5) + 1; on_draw(); return end
    if ev.up   then lab_row = ((lab_row - 2) % 5) + 1; on_draw(); return end
    if ev.right or ev.left or (ev.front_dial and ev.front_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      if lab_row == 1 then lab.r = math.max(-4, math.min(4, lab.r + d))
      elseif lab_row == 2 then lab.g = math.max(-4, math.min(4, lab.g + d))
      elseif lab_row == 3 then lab.b = math.max(-4, math.min(4, lab.b + d))
      elseif lab_row == 4 then lab.warm = math.max(-4, math.min(4, lab.warm + d))
      elseif lab_row == 5 then lab.desq_i = ((lab.desq_i - 1 + d) % #lab_desq) + 1 end
      apply_lab_hw()
      on_draw()
      return
    end
    if ev.ok then save_lab_lut(); on_draw(); return end
    return
  end
  if screen == 'photo' then
    if ev.menu or ev.info or ev.ok then load_shot_log(); screen = 'shots'; on_draw(); return end
    if ev.up   then photo_view_mode = (photo_view_mode % 3) + 1; on_draw(); return end
    if ev.down then photo_view_mode = ((photo_view_mode - 2) % 3) + 1; on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      redev_idx = ((redev_idx - 1 + d) % #recipes) + 1
      on_draw()
      return
    end
    if ev.green then
      -- Authentic Pentax In-Camera PRIME CCM Re-Development -> Hardware JPEG Encode -> C:\DCIM\100PENTX\IMGPxxxx.JPG!
      local rr = recipes[redev_idx]
      cam.prime_set_ccm(1, rr.ccm)
      photo_hist = cam.layer_a_redevelop()
      photo_rgb  = cam.layer_a_rgb_stats()
      local desc = string.format('RE-DEV %s CCM=%03X/%03X/%03X', rr.tag, rr.ccm[1], rr.ccm[5], rr.ccm[9])
      local jok, jpath, jsz, jerr = cam.save_layer_a_jpeg({ desc = desc })
      if jok then
        photo_path = jpath
        photo_bytes = jsz or 0
        photo_kind = 'jpg'
        photo_dev_msg = string.format('RE-DEV -> %s (%d KB) [%s]', jpath, (photo_bytes // 1024), rr.name)
      else
        photo_dev_msg = 'RE-DEV ERR: ' .. tostring(jerr or 'JPEG encode failed')
      end
      apply_recipe_hw()
      on_draw()
      return
    end
    if ev.left  and shot_sel > 1 then open_shot_photo(shot_sel - 1); on_draw(); return end
    if ev.right and shot_sel < #shot_lines then open_shot_photo(shot_sel + 1); on_draw(); return end
    return
  end
  if screen == 'shots' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.down and shot_sel > 1 then shot_sel = shot_sel - 1; on_draw(); return end
    if ev.up   and shot_sel < #shot_lines then shot_sel = shot_sel + 1; on_draw(); return end
    if ev.ok or ev.right then
      if open_shot_photo(shot_sel) then on_draw(); return end
    end
    return
  end
  if screen == 'datetime' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.right then dt_edit.field = (dt_edit.field % 5) + 1; on_draw(); return end
    if ev.left  then dt_edit.field = ((dt_edit.field - 2) % 5) + 1; on_draw(); return end
    if ev.up or ev.down or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.down or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if dt_edit.field == 1 then dt_edit.year = math.max(2005, math.min(2099, dt_edit.year + d))
      elseif dt_edit.field == 2 then dt_edit.month = ((dt_edit.month - 1 + d) % 12) + 1
      elseif dt_edit.field == 3 then
        local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
        dt_edit.day = ((dt_edit.day - 1 + d) % md) + 1
      elseif dt_edit.field == 4 then dt_edit.hour = (dt_edit.hour + d) % 24
      elseif dt_edit.field == 5 then dt_edit.minute = (dt_edit.minute + d) % 60 end
      local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
      if dt_edit.day > md then dt_edit.day = md end
      on_draw(); return
    end
    if ev.ok then
      local ok, ts = cam.rtc_set(dt_edit.year, dt_edit.month, dt_edit.day, dt_edit.hour, dt_edit.minute, 0)
      dt_edit.msg = ok and ('RTC updated -> ' .. tostring(ts)) or 'RTC write failed'
      on_draw(); return
    end
    return
  end
  if screen == 'format_sd' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then fmt_confirm = not fmt_confirm; on_draw(); return end
    if ev.ok then
      if not fmt_confirm then
        screen = 'menu'; on_draw(); return
      end
      local ok = cam.format_sd()
      fmt_msg = ok and 'SD Card formatted (FAT clean)!' or 'Format failed!'
      fmt_confirm = false
      on_draw(); return
    end
    return
  end
  if ev.raw then
    screen = (screen == 'm42') and 'info' or 'm42'
    on_draw()
    return
  end
  if screen == 'm42' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then m42_idx = (m42_idx % #m42_lenses) + 1; on_draw(); return end
    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then m42_idx = ((m42_idx - 2) % #m42_lenses) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) then
      local l = m42_lenses[m42_idx]
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      l.stop_i = l.stop_i + d
      if l.stop_i < l.min_i then l.stop_i = l.min_i elseif l.stop_i > #l.stops then l.stop_i = #l.stops end
      on_draw()
      return
    end
    if ev.ok then save_m42_state(); screen = 'info'; on_draw(); return end
    return
  end
  if ev.green then
    scan_sd_scripts()
    sd_msg = ''
    screen = (screen == 'sd') and 'menu' or 'sd'
    on_draw()
    return
  end
  if screen == 'sd' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if #sd_files > 0 then
      if ev.down or (ev.rear_dial and ev.rear_dial > 0) then sd_idx = (sd_idx % #sd_files) + 1; on_draw(); return end
      if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then sd_idx = ((sd_idx - 2) % #sd_files) + 1; on_draw(); return end
      if ev.ok then
        local ok, err = cam.run_sd_script(sd_files[sd_idx].path)
        if not ok then sd_msg = 'ERR: ' .. tostring(err); on_draw() end
        return
      end
    end
    return
  end
  if ev.fn then
    screen = (screen == 'fn') and 'info' or 'fn'
    on_draw()
    return
  end
  if ev.menu then
    screen = (screen == 'menu') and 'info' or 'menu'
    on_draw()
    return
  end
  if ev.info then
    screen = (screen == 'info') and 'menu' or 'info'
    on_draw()
    return
  end
  if screen == 'info' then
    if ev.green then drive_mode = (drive_mode % 3) + 1; on_draw(); return end
    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end
    if ev.shutter_full then
      trigger_shutter_capture()
      on_draw()
      return
    end
    if ev.front_dial and ev.front_dial ~= 0 then
      local l = m42_lenses[m42_idx]
      local d = (ev.front_dial < 0) and -1 or 1
      l.stop_i = l.stop_i + d
      if l.stop_i < l.min_i then l.stop_i = l.min_i elseif l.stop_i > #l.stops then l.stop_i = #l.stops end
      on_draw()
      return
    end
    if ev.rear_dial and ev.rear_dial ~= 0 then
      local d = (ev.rear_dial < 0) and -1 or 1
      ev_steps = ev_steps + d
      if ev_steps < -6 then ev_steps = -6 elseif ev_steps > 6 then ev_steps = 6 end
      on_draw()
      return
    end
    if ev.lever then on_draw(); return end
  end
  if screen == 'fn' then
    if ev.up    then fn_sel = 'up';    on_draw(); return end
    if ev.down  then fn_sel = 'down';  on_draw(); return end
    if ev.left  then fn_sel = 'left';  on_draw(); return end
    if ev.right then fn_sel = 'right'; on_draw(); return end
    if ev.ok or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local it = fn_items[fn_sel]
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      step_item(it, d)
      cam.sync_companion()
      on_draw()
    end
    return
  end
  if screen ~= 'menu' then return end
  local items = tabs[tab_idx].items
  if ev.down or (ev.rear_dial and ev.rear_dial > 0) then
    row_idx = (row_idx % #items) + 1
    on_draw()
  elseif ev.up or (ev.rear_dial and ev.rear_dial < 0) then
    row_idx = ((row_idx - 2) % #items) + 1
    on_draw()
  elseif ev.right then
    tab_idx = (tab_idx % #tabs) + 1
    row_idx = 1
    on_draw()
  elseif ev.left then
    tab_idx = ((tab_idx - 2) % #tabs) + 1
    row_idx = 1
    on_draw()
  elseif ev.ok or (ev.front_dial and ev.front_dial ~= 0) then
    local act = items[row_idx].action
    if act == 'shots' then
      load_shot_log()
      screen = 'shots'
      on_draw()
      return
    elseif act == 'preview' then
      screen = 'preview'
      on_draw()
      return
    elseif act == 'datetime' then
      local rt = cam.rtc_table()
      dt_edit.year   = (rt.year and rt.year >= 2005) and rt.year or 2026
      dt_edit.month  = (rt.month and rt.month >= 1) and rt.month or 1
      dt_edit.day    = (rt.day and rt.day >= 1) and rt.day or 1
      dt_edit.hour   = rt.hour or 0
      dt_edit.minute = rt.minute or 0
      dt_edit.field  = 1
      dt_edit.msg    = ''
      screen = 'datetime'
      on_draw()
      return
    elseif act == 'format_sd' then
      fmt_confirm = false
      fmt_msg = ''
      screen = 'format_sd'
      on_draw()
      return
    elseif act == 'save_nv' then
      local ok = cam.settings_save()
      cam.sync_companion()
      items[row_idx].vals = { ok and 'Saved OK!' or 'Save Err' }
      on_draw()
      return
    end
    local d = (ev.front_dial and ev.front_dial < 0) and -1 or 1
    step_item(items[row_idx], d)
    on_draw()
  end
end

function ui_goto(scr, t, r)
  if scr then screen = scr end
  if t and t >= 1 and t <= #tabs then tab_idx = t end
  if r and r >= 1 and r <= #tabs[tab_idx].items then row_idx = r end
  ui.clear()
  on_draw()
  return screen
end

-- Show boot splash ONLY while real SD/profile/LUT initialization is running, then dismiss immediately when ready!
if cam.load_bmp_layer_a('C:\\SPLASH.BMP') then splash_has_bmp = true end
splash_step = 1; draw_splash()
load_m42_state()
splash_step = 2; draw_splash()
load_lab_lut()
load_recipe_state()
splash_step = 3; draw_splash()
load_shot_log()
screen = 'info'
on_draw()
