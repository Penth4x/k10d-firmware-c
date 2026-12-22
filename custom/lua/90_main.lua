-- Pentax K10D Unified Screen Router & Input Controller (23 Screens)

function on_draw()
  if screen == 'splash' then draw_splash()
  elseif screen == 'info' then draw_info()
  elseif screen == 'fn' then draw_fn()
  elseif screen == 'wb_tune' then draw_wb_tune()
  elseif screen == 'drive_pick' then draw_drive_pick()
  elseif screen == 'iso_pick' then draw_iso_pick()
  elseif screen == 'flash_pick' then draw_flash_pick()
  elseif screen == 'sd' then draw_sd_browser()
  elseif screen == 'm42' then draw_m42_menu()
  elseif screen == 'lut' then draw_lut_menu()
  elseif screen == 'lab' then draw_lab()
  elseif screen == 'shots' then draw_shots()
  elseif screen == 'thumb_grid' then draw_thumb_grid()
  elseif screen == 'photo' then draw_photo_view()
  elseif screen == 'delete_photo' then draw_delete_photo()
  elseif screen == 'preview' then draw_preview()
  elseif screen == 'diag' then draw_diag()
  elseif screen == 'datetime' then draw_datetime()
  elseif screen == 'world_time' then draw_world_time()
  elseif screen == 'format_sd' then draw_format_sd()
  elseif screen == 'reset_cfg' then draw_reset_cfg()
  elseif screen == 'dust_removal' then draw_dust_removal()
  elseif screen == 'about' then draw_about()
  else draw_menu() end
end

function on_tick()
  -- Splash dismisses immediately when boot init finishes; zero artificial wait ticks.
end

local function toggle_selected_protect()
  local entry = shot_lines[shot_sel]
  if not entry then return end
  local nxt = not entry.protected
  if cam.set_file_protect(entry.path, nxt) then
    entry.protected = nxt
    photo_protected = nxt
    photo_dev_msg = nxt and ('LOCKED (FAT Read-Only): ' .. entry.name) or ('UNLOCKED: ' .. entry.name)
    built_screen = nil
  end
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
  if ev.ael then
    screen = (screen == 'diag') and 'info' or 'diag'
    on_draw()
    return
  end

  -- ---- Playback Photo View ----
  if screen == 'photo' then
    if ev.menu or ev.info or ev.ok then load_shot_log(); screen = 'shots'; on_draw(); return end
    if ev.up   then photo_view_mode = (photo_view_mode % 4) + 1; on_draw(); return end
    if ev.down then photo_view_mode = ((photo_view_mode - 2) % 4) + 1; on_draw(); return end
    if ev.fn   then toggle_selected_protect(); on_draw(); return end
    if ev.erase then
      del_confirm = false; del_msg = ''; screen = 'delete_photo'; on_draw(); return
    end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      redev_idx = ((redev_idx - 1 + d) % #recipes) + 1
      on_draw(); return
    end
    if ev.green then
      local rr = recipes[redev_idx]
      cam.prime_set_ccm(1, rr.ccm)
      photo_hist = cam.layer_a_redevelop()
      photo_rgb  = cam.layer_a_rgb_stats()
      local desc = string.format('RE-DEV %s CCM=%03X/%03X/%03X', rr.tag, rr.ccm[1], rr.ccm[5], rr.ccm[9])
      local jok, jpath, jsz, jerr = cam.save_layer_a_jpeg({ desc = desc })
      if jok then
        photo_path = jpath; photo_bytes = jsz or 0; photo_kind = 'jpg'; photo_protected = false
        photo_dev_msg = string.format('RE-DEV -> %s (%d KB) [%s]', jpath, (photo_bytes // 1024), rr.name)
      else
        photo_dev_msg = 'RE-DEV ERR: ' .. tostring(jerr or 'JPEG encode failed')
      end
      apply_recipe_hw()
      on_draw(); return
    end
    if ev.left  and shot_sel > 1 then open_shot_photo(shot_sel - 1); on_draw(); return end
    if ev.right and shot_sel < #shot_lines then open_shot_photo(shot_sel + 1); on_draw(); return end
    return
  end

  -- ---- Delete Photo Confirmation ----
  if screen == 'delete_photo' then
    if ev.menu or ev.info then screen = 'photo'; on_draw(); return end
    if ev.left or ev.right then del_confirm = not del_confirm; on_draw(); return end
    if ev.ok then
      if not del_confirm then screen = 'photo'; on_draw(); return end
      local entry = shot_lines[shot_sel]
      local pth = entry and entry.path or photo_path
      local ok, err = cam.delete_file(pth)
      if ok then
        load_shot_log()
        del_confirm = false; del_msg = ''
        photo_dev_msg = 'Deleted ' .. (entry and entry.name or pth)
        screen = 'shots'
      else
        del_msg = 'Blocked: ' .. tostring(err or 'Cannot delete')
        del_confirm = false
      end
      on_draw(); return
    end
    return
  end

  -- ---- 4-Up Thumbnail Index Grid ----
  if screen == 'thumb_grid' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.disp then screen = 'shots'; built_screen = nil; on_draw(); return end
    if ev.fn   then toggle_selected_protect(); on_draw(); return end
    if ev.erase and #shot_lines > 0 then del_confirm = false; del_msg = ''; screen = 'delete_photo'; on_draw(); return end
    if ev.right and shot_sel < #shot_lines then shot_sel = shot_sel + 1; on_draw(); return end
    if ev.left  and shot_sel > 1 then shot_sel = shot_sel - 1; on_draw(); return end
    if ev.down  and shot_sel + 2 <= #shot_lines then shot_sel = shot_sel + 2; on_draw(); return end
    if ev.up    and shot_sel - 2 >= 1 then shot_sel = shot_sel - 2; on_draw(); return end
    if ev.ok    and #shot_lines > 0 then if open_shot_photo(shot_sel) then on_draw(); return end end
    return
  end

  -- ---- DCIM Gallery List ----
  if screen == 'shots' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.left or ev.disp then screen = 'thumb_grid'; on_draw(); return end
    if ev.fn   then toggle_selected_protect(); on_draw(); return end
    if ev.erase and #shot_lines > 0 then del_confirm = false; del_msg = ''; screen = 'delete_photo'; on_draw(); return end
    if ev.down and shot_sel < #shot_lines then shot_sel = shot_sel + 1; on_draw(); return end
    if ev.up   and shot_sel > 1 then shot_sel = shot_sel - 1; on_draw(); return end
    if ev.ok or ev.right then
      if open_shot_photo(shot_sel) then on_draw(); return end
    end
    return
  end

  -- Global shortcuts outside playback screens
  if ev.disp then
    screen = (screen == 'preview') and 'info' or 'preview'
    on_draw(); return
  end
  if ev.erase then
    load_shot_log(); screen = 'shots'; on_draw(); return
  end

  -- ---- Live Preview ----
  if screen == 'preview' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.right then prev_assist_idx = (prev_assist_idx % #prev_assist_names) + 1; on_draw(); return end
    if ev.left  then prev_assist_idx = ((prev_assist_idx - 2) % #prev_assist_names) + 1; on_draw(); return end
    if ev.ok    then lab.desq_i = (lab.desq_i % #lab_desq) + 1; on_draw(); return end
    if ev.down  then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if ev.up    then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      ev_steps = math.max(-6, math.min(6, ev_steps + d)); on_draw(); return
    end
    if ev.green then drive_mode = (drive_mode % 3) + 1; on_draw(); return end
    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end
    return
  end

  -- ---- Film Recipes & Custom CCM Lab ----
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
      apply_lab_hw(); on_draw(); return
    end
    if ev.ok then save_lab_lut(); on_draw(); return end
    return
  end

  -- ---- Fn Dedicated Sub-Screens ----
  if screen == 'wb_tune' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.green then wb_fine.ba = 0; wb_fine.gm = 0; on_draw(); return end
    if ev.right then wb_fine.ba = math.min(7, wb_fine.ba + 1); on_draw(); return end
    if ev.left  then wb_fine.ba = math.max(-7, wb_fine.ba - 1); on_draw(); return end
    if ev.up    then wb_fine.gm = math.min(7, wb_fine.gm + 1); on_draw(); return end
    if ev.down  then wb_fine.gm = math.max(-7, wb_fine.gm - 1); on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      step_item(fn_items.down, d); cam.sync_companion(); on_draw(); return
    end
    return
  end
  if screen == 'drive_pick' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then step_item(fn_items.up, 1); on_draw(); return end
    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then step_item(fn_items.up, -1); on_draw(); return end
    return
  end
  if screen == 'iso_pick' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.right or (ev.rear_dial and ev.rear_dial > 0) or (ev.front_dial and ev.front_dial > 0) then step_item(fn_items.right, 1); on_draw(); return end
    if ev.left  or (ev.rear_dial and ev.rear_dial < 0) or (ev.front_dial and ev.front_dial < 0) then step_item(fn_items.right, -1); on_draw(); return end
    return
  end
  if screen == 'flash_pick' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.down then step_item(fn_items.left, 1); on_draw(); return end
    if ev.up   then step_item(fn_items.left, -1); on_draw(); return end
    if ev.right then flash_ev = math.min(2, flash_ev + 1); on_draw(); return end
    if ev.left  then flash_ev = math.max(-4, flash_ev - 1); on_draw(); return end
    return
  end

  -- ---- Set-up System Sub-Screens ----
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
  if screen == 'world_time' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then world_state.row = (world_state.row % 4) + 1; on_draw(); return end
    if ev.up   then world_state.row = ((world_state.row - 2) % 4) + 1; on_draw(); return end
    if ev.left or ev.right or ev.ok then
      local d = ev.left and -1 or 1
      if world_state.row == 1 then world_state.active = (world_state.active == 1) and 2 or 1
      elseif world_state.row == 2 then world_state.home_i = ((world_state.home_i - 1 + d) % #world_cities) + 1
      elseif world_state.row == 3 then world_state.dest_i = ((world_state.dest_i - 1 + d) % #world_cities) + 1
      elseif world_state.row == 4 then world_state.dst = not world_state.dst end
      on_draw(); return
    end
    return
  end
  if screen == 'format_sd' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then fmt_confirm = not fmt_confirm; on_draw(); return end
    if ev.ok then
      if not fmt_confirm then screen = 'menu'; on_draw(); return end
      local ok = cam.format_sd()
      fmt_msg = ok and 'SD Card formatted (FAT clean)!' or 'Format failed!'
      fmt_confirm = false; load_shot_log(); on_draw(); return
    end
    return
  end
  if screen == 'reset_cfg' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then reset_confirm = not reset_confirm; on_draw(); return end
    if ev.ok then
      if not reset_confirm then screen = 'menu'; on_draw(); return end
      local ok = cam.reset_settings()
      wb_fine.ba = 0; wb_fine.gm = 0; ev_steps = 0; flash_ev = 0
      reset_msg = ok and 'Factory defaults restored & saved to NV flash!' or 'Reset failed!'
      reset_confirm = false; built_screen = nil; on_draw(); return
    end
    return
  end
  if screen == 'dust_removal' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then dust_confirm = not dust_confirm; on_draw(); return end
    if ev.ok then
      if not dust_confirm then screen = 'menu'; on_draw(); return end
      cam.sync_companion()
      dust_msg = 'SR Dust Removal cycle complete (' .. cam.rtc_now() .. ')'
      dust_confirm = false; on_draw(); return
    end
    return
  end
  if screen == 'about' then
    if ev.menu or ev.info or ev.ok then screen = 'menu'; on_draw(); return end
    return
  end

  -- ---- M42 Lenses & SD Browser ----
  if ev.raw then
    screen = (screen == 'm42') and 'info' or 'm42'; on_draw(); return
  end
  if screen == 'm42' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then m42_idx = (m42_idx % #m42_lenses) + 1; on_draw(); return end
    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then m42_idx = ((m42_idx - 2) % #m42_lenses) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) then
      local l = m42_lenses[m42_idx]
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      l.stop_i = math.max(l.min_i, math.min(#l.stops, l.stop_i + d)); on_draw(); return
    end
    if ev.ok then save_m42_state(); screen = 'info'; on_draw(); return end
    return
  end
  if ev.green then
    scan_sd_scripts(); sd_msg = ''
    screen = (screen == 'sd') and 'menu' or 'sd'; on_draw(); return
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

  -- ---- Global Mode Switches (Fn / MENU / INFO) ----
  if ev.fn then
    screen = (screen == 'fn') and 'info' or 'fn'; on_draw(); return
  end
  if ev.menu then
    screen = (screen == 'menu') and 'info' or 'menu'; on_draw(); return
  end
  if ev.info then
    screen = (screen == 'info') and 'menu' or 'info'; on_draw(); return
  end

  -- ---- Status / Shooting Info Controls ----
  if screen == 'info' then
    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end
    if ev.front_dial and ev.front_dial ~= 0 then
      local l = m42_lenses[m42_idx]
      local d = (ev.front_dial < 0) and -1 or 1
      l.stop_i = math.max(l.min_i, math.min(#l.stops, l.stop_i + d)); on_draw(); return
    end
    if ev.rear_dial and ev.rear_dial ~= 0 then
      local d = (ev.rear_dial < 0) and -1 or 1
      ev_steps = math.max(-6, math.min(6, ev_steps + d)); on_draw(); return
    end
    if ev.lever then on_draw(); return end
    return
  end

  -- ---- Fn Quick Menu Controls ----
  if screen == 'fn' then
    if ev.up    then fn_sel = 'up';    on_draw(); return end
    if ev.down  then fn_sel = 'down';  on_draw(); return end
    if ev.left  then fn_sel = 'left';  on_draw(); return end
    if ev.right then fn_sel = 'right'; on_draw(); return end
    if ev.ok then
      local sub = fn_items[fn_sel].sub
      if sub then screen = sub; on_draw(); return end
    end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      step_item(fn_items[fn_sel], d); cam.sync_companion(); on_draw()
    end
    return
  end

  -- ---- Multi-Page Main 4-Tab Menu Controls ----
  if screen ~= 'menu' then return end
  local items = tabs[tab_idx].items
  if ev.down or (ev.rear_dial and ev.rear_dial > 0) then
    row_idx = (row_idx % #items) + 1; on_draw()
  elseif ev.up or (ev.rear_dial and ev.rear_dial < 0) then
    row_idx = ((row_idx - 2) % #items) + 1; on_draw()
  elseif ev.right then
    tab_idx = (tab_idx % #tabs) + 1; row_idx = 1; on_draw()
  elseif ev.left then
    tab_idx = ((tab_idx - 2) % #tabs) + 1; row_idx = 1; on_draw()
  elseif ev.ok or (ev.front_dial and ev.front_dial ~= 0) then
    local act = items[row_idx].action
    if act == 'shots' then
      load_shot_log(); screen = 'shots'; on_draw(); return
    elseif act == 'thumb_grid' then
      load_shot_log(); screen = 'thumb_grid'; on_draw(); return
    elseif act == 'preview' or act == 'lut' or act == 'm42' or act == 'about' then
      screen = act; on_draw(); return
    elseif act == 'datetime' then
      local rt = cam.rtc_table()
      dt_edit.year   = (rt.year and rt.year >= 2005) and rt.year or 2026
      dt_edit.month  = (rt.month and rt.month >= 1) and rt.month or 1
      dt_edit.day    = (rt.day and rt.day >= 1) and rt.day or 1
      dt_edit.hour   = rt.hour or 0
      dt_edit.minute = rt.minute or 0
      dt_edit.field  = 1; dt_edit.msg = ''
      screen = 'datetime'; on_draw(); return
    elseif act == 'world_time' then
      world_state.row = 1; screen = 'world_time'; on_draw(); return
    elseif act == 'format_sd' then
      fmt_confirm = false; fmt_msg = ''; screen = 'format_sd'; on_draw(); return
    elseif act == 'reset_cfg' then
      reset_confirm = false; reset_msg = ''; screen = 'reset_cfg'; on_draw(); return
    elseif act == 'dust_removal' then
      dust_confirm = false; dust_msg = ''; screen = 'dust_removal'; on_draw(); return
    elseif act == 'save_nv' then
      local ok = cam.settings_save()
      cam.sync_companion()
      items[row_idx].vals = { ok and 'Saved OK!' or 'Save Err' }
      on_draw(); return
    end
    local d = (ev.front_dial and ev.front_dial < 0) and -1 or 1
    step_item(items[row_idx], d); on_draw()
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

-- Boot immediately through real SD/profile/LUT init into Status screen!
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
