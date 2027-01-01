-- Pentax K10D Unified Screen Router & Input Controller (30 Screens)

-- Wire live Lens & Film readout callbacks for the 6-card Fn Compass (15_fn_screens.lua)
fn_items.ext.lens_label = function()
  local hs = cam.hw_sensors and cam.hw_sensors() or nil
  local is_smart = hs and (hs.smart_lens == true or ((hs.lens_id or 0) ~= 0))
  if is_smart then
    local fl = hs.lens_focal_mm or 0
    return (fl > 0) and string.format('KAF %dmm', fl) or string.format('K#%02X', hs.lens_id or 0)
  end
  local l = m42_lenses[m42_idx] or m42_lenses[1]
  return string.match(l.name, '^([^%s]+%s+[^%s]+)') or l.name
end
fn_items.ext.film_label = function()
  local r = recipes[recipe_idx] or recipes[1]
  local nm = string.gsub(r.name, '^Kodak%s+', '')
  nm = string.gsub(nm, '^Fuji%s+', '')
  nm = string.gsub(nm, '^Ilford%s+', '')
  nm = string.gsub(nm, '^Agfa%s+', '')
  nm = string.gsub(nm, '^AGFA%s+', '')
  return nm
end
fn_items.ext.crop_get = function()
  local ai = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  local di = lab.desq_i or 1
  return (di > 1) and (5 + di) or ai
end
fn_items.ext.crop_set = function(m, save_now)
  m = math.max(1, math.min(10, m or 1))
  local cur_ai = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  local cur_di = lab.desq_i or 1
  if m <= 6 then
    if tabs[1].items[15] then tabs[1].items[15].idx = m end
    lab.desq_i = 1
    m42_cfg.sync_from_desq()
  else
    if tabs[1].items[15] then tabs[1].items[15].idx = 1 end
    lab.desq_i = m - 5
    m42_cfg.sync_from_desq()
  end
  if save_now then
    if ((tabs[1].items[15] and tabs[1].items[15].idx) or 1) ~= cur_ai then recipes.save_state(true) end
    if (lab.desq_i or 1) ~= cur_di then save_m42_state(true) end
  end
end
fn_items.ext.crop_label = function()
  local m = fn_items.ext.crop_get()
  local names = { '3:2 Full', '4:3', '4:5', '1:1', '16:9', '65:24 XPan', '1.33x Anam', '1.50x Anam', '1.80x Anam', '2.00x Anam' }
  return names[m] or '3:2 Full'
end
function ui_screen_state()
  return screen, (recipes[recipe_idx] and recipes[recipe_idx].name or ''),
         (rdev and recipes[rdev.rec_i] and recipes[rdev.rec_i].name or ''),
         fn_items.ext.crop_label()
end

function on_draw()
  if screen == 'splash' then draw_splash()
  elseif screen == 'info' then draw_info()
  elseif screen == 'fn' then draw_fn()
  elseif screen == 'wb_tune' then draw_wb_tune()
  elseif screen == 'drive_pick' then draw_drive_pick()
  elseif screen == 'iso_pick' then draw_iso_pick()
  elseif screen == 'flash_pick' then draw_flash_pick()
  elseif screen == 'crop_pick' then fn_items.draw_crop_pick()
  elseif screen == 'programs' then penth4x.draw()
  elseif screen == 'phase_scope' then fn_items.draw_phase_scope()
  elseif screen == 'af_points' then draw_af_points()
  elseif screen == 'image_tone' then draw_image_tone()
  elseif screen == 'aeb_cfg' then draw_aeb_cfg()
  elseif screen == 'interval_cfg' then draw_interval_cfg()
  elseif screen == 'memory_cfg' then draw_memory_cfg()
  elseif screen == 'af_adjust' then draw_af_adjust()
  elseif screen == 'sr_focal' then draw_sr_focal()
  elseif screen == 'btn_cfg' then draw_btn_cfg()
  elseif screen == 'play_filter' then draw_play_filter()
  elseif screen == 'play_palette' then draw_play_palette()
  elseif screen == 'compare_2up' then draw_compare_2up()
  elseif screen == 'slideshow' then draw_slideshow()
  elseif screen == 'raw_dev' then draw_raw_dev()
  elseif screen == 'batch_dev' then rdev.batch.draw()
  elseif screen == 'sd' then draw_sd_browser()
  elseif screen == 'm42' then draw_m42_menu()
  elseif screen == 'lut' then draw_lut_menu()
  elseif screen == 'lab' then draw_lab()
  elseif screen == 'shots' then draw_shots()
  elseif screen == 'thumb_grid' then draw_thumb_grid()
  elseif screen == 'dcim_dirs' then draw_dcim_dirs()
  elseif screen == 'photo' then draw_photo_view()
  elseif screen == 'delete_photo' then draw_delete_photo()
  elseif screen == 'preview' then draw_preview()
  elseif screen == 'liveview' then liveview.draw()
  elseif screen == 'diag' then draw_diag()
  elseif screen == 'switch_test' then hw_tools.draw_switch_test()
  elseif screen == 'mem_stats' then draw_mem_stats()
  elseif screen == 'datetime' then draw_datetime()
  elseif screen == 'world_time' then draw_world_time()
  elseif screen == 'setup_wiz' then setup_wiz.draw()
  elseif screen == 'format_sd' then draw_format_sd()
  elseif screen == 'reset_cfg' then draw_reset_cfg()
  elseif screen == 'dust_removal' then draw_dust_removal()
  elseif screen == 'boot_unlock' then dt_edit.boot_draw()
  elseif screen == 'about' then draw_about()
  else draw_menu() end
end

local idle_ticks = 0
local lcd_dimmed = false
local LCD_T = {
  info_dim = 67,   -- ~8s idle on passive Status ('info') -> dim rear TFT
  info_off = 125,  -- ~15s idle on passive Status ('info') -> turn rear TFT OFF (DSLR!)
  ui_dim   = 125,  -- ~15s idle on menus/playback/Film Lab -> dim rear TFT
  ui_off   = 250,  -- ~30s idle on menus/playback/Film Lab (battery) -> turn rear TFT OFF
  usb_off  = 375,  -- ~45s idle on menus/playback/Film Lab (USB tethered) -> turn rear TFT OFF
  auto_off = { 500, 1500, 2500, 5000, 15000, 0 }, -- 1m, 3m, 5m, 10m, 30m, Off (@ ~120ms/tick)
}

function LCD_T.wake()
  if not cam.lcd_is_on() then
    cam.set_lcd_power(true)
    ui.clear()
  end
  if cam.set_lcd_brightness then cam.set_lcd_brightness(cam.setting_get(0x98) or 7) end
  lcd_dimmed = false
end

function LCD_T.sleep()
  if cam.lcd_is_on() then
    cam.set_lcd_power(false)
  end
  lcd_dimmed = false
  built_screen = nil
end

function on_tick()
  -- DSLR rear-LCD power discipline: passive Status ('info') dims at 8s & turns OFF at 15s;
  -- interactive screens dim at 15s & turn OFF at 30s (battery) / 45s (USB).
  -- Stage-2 Auto-Power-Off cuts Main CPU rail cleanly on battery at setting 0x9d (1m..30m).
  local aoi = (cam.setting_get(0x9d) or 1) + 1
  local lim = LCD_T.auto_off[aoi] or 1500
  local us = cam.usb_stats()
  local on_usb = (us and (us.configured or us.vbus)) and true or false
  if screen ~= 'slideshow' then
    idle_ticks = idle_ticks + 1
    local is_passive = (screen == 'info' or screen == 'splash')
    local dim_lim = is_passive and LCD_T.info_dim or LCD_T.ui_dim
    local off_lim
    if is_passive then
      off_lim = LCD_T.info_off
    elseif on_usb then
      off_lim = LCD_T.usb_off
    else
      off_lim = (lim > 0 and lim < LCD_T.ui_off) and lim or LCD_T.ui_off
    end
    if cam.lcd_is_on() and (not lcd_dimmed) and idle_ticks >= dim_lim then
      if cam.set_lcd_brightness then cam.set_lcd_brightness(0) end
      lcd_dimmed = true
    end
    if off_lim > 0 and cam.lcd_is_on() and idle_ticks >= off_lim then
      LCD_T.sleep()
      return
    elseif (not on_usb) and lim > 0 and (not cam.lcd_is_on()) and idle_ticks >= lim then
      -- Stage 2 (battery only): save settings and enter Companion microamp STOP sleep!
      pcall(function()
        local bs = chrome and chrome.battery_status and chrome.battery_status(false)
        if (not bs) or bs.ok_write then cam.settings_save() end
      end)
      cam.power_off(true)
      return
    end
  else
    idle_ticks = 0
  end

  -- Slice #75: Hardware-driven capture catch-up! MUST run even when rear LCD is OFF so
  -- OVF shooting with a dark rear screen captures every frame with ZERO dropped shots!
  if cam.ccd_seq and screen ~= 'splash' and screen ~= 'setup_wiz' then
    local hw_seq = cam.ccd_seq() or 0
    if hw_seq > last_ccd_seq then
      idle_ticks = 0
      pz.ir_ttl = 0
      if rdev then rdev.prev_dirty = 0 end
      if screen ~= 'preview' then screen = 'info' end
      trigger_shutter_capture()
      if screen == 'preview' and cam.prime_blit_cap_layer_a then
        if cam.prime_blit_cap_layer_a() then prev_is_real = true end
      end
      local ir_idx = get_item_idx(tabs[2].items[7])
      local ir_ticks = ({ 8, 25, 42, 0 })[ir_idx] or 0
      if screen ~= 'preview' and ir_ticks > 0 and #shot_lines > 0
         and not string.match(last_shot_msg or '', 'error')
         and open_shot_by_path(last_captured_path) then
        pz.ir_ttl = ir_ticks
        LCD_T.wake()
        on_draw()
      elseif screen == 'preview' then
        LCD_T.wake()
        on_draw()
      else
        screen = 'info'
        if cam.lcd_is_on() then on_draw() end
      end
      return
    end
  end

  if not cam.lcd_is_on() then return end

  -- Live refresh for Electronic-Shutter Live View (owns its own 45s idle / 120s max safety watchdog!)
  if screen == 'liveview' and liveview.active then
    idle_ticks = 0
    liveview.step()
    return
  elseif screen ~= 'liveview' and liveview.active then
    liveview.close()
  end

  -- Live refresh for read-only Switch Test & SAFOX VIII Phase Scope screens
  if screen == 'switch_test' then
    hw_tools.draw_switch_test()
    return
  end
  if screen == 'phase_scope' then
    -- Zero-lag adaptive polling with circuit-breaker: the companion only refreshes SAFOX VIII RAM
    -- (0x3d000) while S1 (half-press) or AF button is held, and disables CPUCOM IRQ (0xd1.b0=0)
    -- during AF motor drive. When idle, skip cmd 0x60 completely (instant buttons/dials). While held,
    -- poll at ~2.5 Hz (400ms); on release, clear any pause and run 2 trailing polls for AF-S lock.
    local sw = cam.switch_state and cam.switch_state() or nil
    local active = sw and (sw.sws or sw.afstart) or false
    local was_active = fn_items.ps_was_active or false
    fn_items.ps_was_active = active
    if active then
      if fn_items.ps_paused then return end
      fn_items.ps_tail = 2
    elseif was_active then
      -- Released S1/AF: resume if paused during AF motor drive and grab the settled lock waveform.
      fn_items.ps_paused = false
      fn_items.ps_errs = 0
      fn_items.ps_holdoff = 2
      fn_items.ps_tail = 2
      fn_items.ps_tick = 7
      return
    end
    if (not active) and (fn_items.ps_tail or 0) <= 0 then return end
    if (fn_items.ps_holdoff or 0) > 0 then
      fn_items.ps_holdoff = fn_items.ps_holdoff - 1
      return
    end
    fn_items.ps_tick = ((fn_items.ps_tick or 0) + 1) % 8
    if fn_items.ps_tick == 0 then
      if not active then fn_items.ps_tail = (fn_items.ps_tail or 1) - 1 end
      fn_items.draw_phase_scope()
    end
    return
  end

  -- Slice #77: Snappy ~10ms 640x480 single-strip HW B2Y drag (no heavy background 10.2MP
  -- settle_full stalling menu navigation; full 10.2MP runs only on explicit OK: Develop & Save!).
  if screen == 'raw_dev' and rdev.prev_dirty and rdev.prev_dirty > 0 then
    rdev.prev_dirty = rdev.prev_dirty - 1
    if rdev.prev_dirty == 0 then
      rdev.preview()
      on_draw()
      return
    end
  end
  -- Auto-clear transient capture toast banner after ~3 seconds
  if last_shot_ttl > 0 then
    last_shot_ttl = last_shot_ttl - 1
    if last_shot_ttl == 0 and last_shot_msg ~= '' then
      last_shot_msg = ''
      if screen == 'info' or screen == 'preview' then on_draw() end
    end
  end

  -- Boot-time WAL recovery: if power was ever cut mid-sector during lazy RAW thumb embed, restore original TIFF header.
  if cam.lab_recover_raw_journal and not _G._wal_checked then
    _G._wal_checked = true
    cam.lab_recover_raw_journal()
  end

  -- Idle Background Lazy RAW Thumbnail Embedder: when camera is idle (>= 5 s) on Home/Playback/Gallery,
  -- pre-render 1 un-embedded pure 12-bit RAW (newest first) via off-screen HW B2Y 4x4 + Dual-RESCON +
  -- HW JPEG encode (~170 ms) and lazily embed IFD1 + JPEG straight into the .DNG/.PEF file (ZERO 15.5 MB
  -- rewrite, power-loss safe, immediately preemptible on any key/shutter!).
  if idle_ticks >= 50 and (idle_ticks % 10) == 0
     and (screen == 'info' or screen == 'photo' or screen == 'thumb_grid')
     and (cam.lab_embed_raw_thumb or cam.lab_save_raw_thumb) and pz
     and (not cam.usb_mode or cam.usb_mode() ~= 'msc') then
    local bs = chrome.battery_status(false)
    if (not bs) or bs.ok_write then
      if #shot_lines == 0 then load_shot_log() end
      pz.thm_skip = pz.thm_skip or {}
      local target = nil
      for i = #shot_lines, 1, -1 do
        local e = shot_lines[i]
        if e and (e.kind == 'dng' or e.kind == 'pef') and (e.size or 0) > 1000000 and (e.size or 0) <= 15495000
           and not pz.thm_skip[e.path] then
          target = { entry = e, path = e.path }
          break
        end
      end
      if target then
        if cam.ui_preempt_mode then cam.ui_preempt_mode(true) end
        local rok = (cam.raw_ring_has and cam.raw_ring_has(target.path) and cam.raw_ring_load(target.path))
          or (cam.prime_load_raw and cam.prime_load_raw(target.path))
        local aborted = cam.ui_aborted and cam.ui_aborted() or false
        local tok, tlen = false, 0
        if rok and not aborted then
          if cam.lab_embed_raw_thumb then
            tok, tlen = cam.lab_embed_raw_thumb(target.path)
          elseif cam.lab_save_raw_thumb and pz.thm_path_for then
            local tp = pz.thm_path_for(target.path)
            if tp then tok, tlen = cam.lab_save_raw_thumb(tp) end
          end
          aborted = cam.ui_aborted and cam.ui_aborted() or false
        end
        if cam.ui_preempt_mode then cam.ui_preempt_mode(false) end
        if tok then
          if (tlen or 0) > 0 then target.entry.size = (target.entry.size or 0) + tlen end
          pz.thm_skip[target.path] = true
        elseif not aborted then
          pz.thm_skip[target.path] = true
        end
        if tok and screen == 'thumb_grid' then
          pz.thumb_page = -1
          on_draw()
        end
      end
    end
  end
  -- Live Companion telemetry poll on Home ('info') screen: updates real smart-lens aperture,
  -- shutter speed, EV comp, focal length, mode dial & AF lock immediately as Companion packets arrive!
  if screen == 'info' then
    local tel = cam.telemetry and cam.telemetry() or {}
    local ae  = cam.ae_info and cam.ae_info() or {}
    local af  = cam.af_info and cam.af_info() or {}
    local sig = string.format('%s|%d|%d|%d|%d|%d|%d|%d|%d|%s|%s',
      tostring(tel.mode_name or tel.mode_code or ''),
      ae.eff_tvd or 0, ae.eff_avd or 0, ae.fnum_x10 or 0,
      ae.eff_xvd or 0, ae.lens_id or 0, ae.lens_focal_mm or 0, af.af_mask0 or 0,
      tel.sr_switch and 1 or 0, tostring(tel.af_point or ''), tostring(tel.metering or ''))
    if sig ~= (m42_cfg._info_sig or '') then
      m42_cfg._info_sig = sig
      draw_info()
    end
  end
  -- Instant Review auto-return timer (Playback menu setting 0x70: Off / 1s / 3s / 5s):
  -- turn rear LCD back OFF when Instant Review finishes (DSLR behavior: no 3-min glow after every shot!)
  if screen == 'photo' and pz.ir_ttl and pz.ir_ttl > 0 then
    pz.ir_ttl = pz.ir_ttl - 1
    if pz.ir_ttl == 0 then
      screen = 'info'
      LCD_T.sleep()
      return
    end
  end
  -- Playback Slideshow interval timer (CameraSettingsStore 0x7f)
  if screen == 'slideshow' and not pz.ss_paused and #shot_lines > 0 then
    pz.ss_tick = pz.ss_tick + 1
    local max_t = slideshow_interval_ticks()
    if pz.ss_tick >= max_t then
      pz.ss_tick = 0
      pz.ss_idx = (pz.ss_idx % #shot_lines) + 1
      slideshow_load_current()
      on_draw()
    elseif (pz.ss_tick % 4) == 0 then
      on_draw()
    end
  end
end

local function toggle_selected_protect()
  local entry = shot_lines[shot_sel]
  if not entry then return end
  local nxt = not entry.protected
  if cam.set_file_protect(entry.path, nxt) then
    entry.protected = nxt
    photo_protected = nxt
    photo_dev_msg = nxt and ('PROTECTED: ' .. entry.name) or ('UNPROTECTED: ' .. entry.name)
    built_screen = nil
  end
end

local function run_custom_action(act)
  if not act or act == 'off' then return false end
  if act == 'protect' then
    toggle_selected_protect(); on_draw(); return true
  elseif act == 'raw_dev' then
    if screen == 'photo' then
      local cur = shot_lines[shot_sel]
      local ok_src = cur and ((cur.kind == 'dng' or cur.kind == 'pef') or (cam.raw_ring_has and cam.raw_ring_has(cur.path)))
      if not ok_src then
        photo_dev_msg = 'Film Lab needs a .DNG/.PEF or warm RAM-buffered shot'
        on_draw(); return true
      end
      rdev.open(cur); screen = 'raw_dev'; on_draw(); return true
    end
    load_shot_log(); rdev.open(); screen = 'raw_dev'; on_draw(); return true
  elseif act == 'play_filter' then
    load_shot_log(); pfilt.msg = ''; screen = 'play_filter'; on_draw(); return true
  elseif act == 'compare_2up' then
    load_shot_log(); pz.cmp_a = math.max(1, shot_sel)
    pz.cmp_b = math.max(1, (shot_sel < #shot_lines) and (shot_sel + 1) or 1)
    pz.cmp_side = 1; pz.cmp_key = ''; screen = 'compare_2up'; on_draw(); return true
  elseif act == 'slideshow' then
    load_shot_log(); pz.ss_idx = math.max(1, math.min(#shot_lines, shot_sel))
    pz.ss_paused = false; pz.ss_tick = 0; slideshow_load_current(); screen = 'slideshow'; on_draw(); return true
  elseif act == 'thumb_grid' then
    load_shot_log(); screen = 'thumb_grid'; on_draw(); return true
  elseif act == 'sr_focal' then
    local raw_fl = (cam.setting_get(0x63) or 12) + 1
    sr_fl.idx = math.max(1, math.min(#sr_fl.list, raw_fl))
    sr_fl.msg = ''; screen = 'sr_focal'; on_draw(); return true
  elseif act == 'sd' then
    scan_sd_scripts(); sd_msg = ''; screen = 'sd'; on_draw(); return true
  elseif act == 'lut' then
    recipes.open_picker(screen, recipe_idx); on_draw(); return true
  elseif act == 'm42' then
    m42_cfg.row = m42_idx; m42_cfg.ret_scr = screen; screen = 'm42'; built_screen = nil; on_draw(); return true
  elseif act == 'liveview' then
    local ret = (screen == 'splash') and 'info' or screen
    if not liveview.open(ret) then
      last_shot_msg = liveview.msg or 'Live View unavailable'
      last_shot_ttl = 30
      on_draw()
    end
    return true
  elseif act == 'aeb_cfg' then
    screen = 'aeb_cfg'; on_draw(); return true
  elseif act == 'diag' then
    screen = act; on_draw(); return true
  end
  return false
end

function on_input(ev)
  idle_ticks = 0
  if ev.power_off then
    local bst = cam.boot_status and cam.boot_status() or nil
    if bst and bst.flash_dirty then
      -- SAFETY INTERLOCK: Live boot-block flash failed and 0x100F0000 is not verified!
      -- Refuse power-off so USB CDC-ACM stays alive for cam.boot_restore_sd('C:\\BOOTBLK.BIN')!
      last_shot_msg = 'POWER OFF BLOCKED! 0x100F0000 UNVERIFIED - Restore over USB!'
      last_shot_ttl = 250
      dt_edit.boot.msg = 'DANGER: Boot block unverified! Keep power ON & run cam.boot_restore_sd()!'
      screen = 'boot_unlock'; built_screen = nil; on_draw()
      return
    end
    pcall(function()
      local bs = chrome and chrome.battery_status and chrome.battery_status(false)
      if bs and bs.ok_write then
        local ok = cam.settings_save()
        last_shot_msg = ok and 'Power Off: Settings saved to NOR flash' or 'Power Off: Save failed'
      else
        last_shot_msg = 'Power Off: Low battery - NOR write skipped'
      end
    end)
    last_shot_ttl = 30
    -- Execute stock hardware shutdown (USB off -> LCD panel/backlight off -> Companion power cut)
    cam.power_off()
    screen = 'info'; built_screen = nil; on_draw()
    return
  end
  -- DSLR rear-LCD discipline:
  --   * When LCD is OFF: shutter half/full press, E-dials, AE-L, SR, levers & Optical PRV keep
  --     the rear LCD DARK so you can shoot through the OVF without glare or battery burn!
  --   * Explicit UI buttons (INFO/MENU/PLAY/Fn/RAW/Digital PRV) wake the LCD and act in ONE press!
  --   * When LCD is ON: shutter half-press immediately kills the rear LCD (except in editors/wizards).
  if not cam.lcd_is_on() then
    local prv_digital = ev.prv and (((cam.setting_get and cam.setting_get(0xcc)) or 1) ~= 0)
    local bkt_active = ev.aeb and (keymap_action('bkt_btn') ~= 'off')
    local ui_btn = ev.info or ev.menu or ev.fn or ev.disp or ev.ok or ev.up or ev.down
                   or ev.left or ev.right or ev.raw or ev.green or ev.erase or bkt_active or prv_digital
    if not ui_btn then
      if ev.ael then ae_locked = not ae_locked end
      if not ev.shutter_full then
        return
      end
      -- ev.shutter_full while LCD dark: fall through to capture (only wakes LCD if Instant Review is ON!)
    else
      LCD_T.wake()
      if ev.info then
        screen = 'info'; on_draw(); return
      end
      -- One-press wake + open for dedicated mode buttons; swallow bump-prone nav keys on dark wake
      if not (ev.menu or ev.disp or ev.fn or ev.raw or bkt_active or prv_digital) then
        on_draw()
        return
      end
    end
  else
    if lcd_dimmed then
      if cam.set_lcd_brightness then cam.set_lcd_brightness(cam.setting_get(0x98) or 7) end
      lcd_dimmed = false
    end
    if ev.shutter_half
       and screen ~= 'setup_wiz' and screen ~= 'boot_unlock'
       and screen ~= 'format_sd' and screen ~= 'reset_cfg'
       and screen ~= 'delete_photo' and screen ~= 'raw_dev' and screen ~= 'batch_dev'
       and screen ~= 'phase_scope' and screen ~= 'liveview' then
      pz.ir_ttl = 0
      screen = 'info'
      on_draw()
      return
    end
  end
  if screen == 'splash' then
    screen = ev.menu and 'menu' or 'info'
    on_draw()
    return
  end
  if ev.shutter_full then
    local from_lv = (screen == 'liveview' or liveview.active)
    if from_lv then
      local pre_seq = cam.ccd_seq and (cam.ccd_seq() or 0) or 0
      last_ccd_seq = pre_seq
      liveview.close('info')
      on_draw()
      -- Companion was in Factory Mode 0x80 during the physical shutter press, so it ignored it.
      -- After 0x8c/0x8a/0x81, Companion needs ~600 ms to finish mirror re-cock + normal-mode exit
      -- (plus release of physical SWR if still held) before accepting 0x78/0x79. Retry once if
      -- attempt #1 lands on Companion's 10s meter-sleep boundary (verified 4/4 on Body #1).
      if cam.wait_ccd then cam.wait_ccd(pre_seq, 600) end
      if cam.switch_state and cam.wait_ccd then
        for _ = 1, 8 do
          local sw = cam.switch_state()
          if not (sw and sw.swr) or (cam.ccd_seq and (cam.ccd_seq() or 0) ~= pre_seq) then break end
          cam.wait_ccd(pre_seq, 50)
        end
      end
      if cam.shutter_fire then
        for attempt = 1, 2 do
          if cam.ccd_seq and (cam.ccd_seq() or 0) ~= pre_seq then break end
          if cam.arm_ccd then cam.arm_ccd(true) end
          cam.shutter_fire(1, 800)
          if cam.wait_ccd then cam.wait_ccd(pre_seq, 250) end
          if not cam.ccd_seq or (cam.ccd_seq() or 0) == pre_seq then
            cam.shutter_fire(0, 3500)
          end
          if cam.wait_ccd and cam.wait_ccd(pre_seq, 1800) then break end
        end
      end
    end
    pz.ir_ttl = 0
    if rdev then rdev.prev_dirty = 0 end
    if screen ~= 'preview' then screen = 'info' end
    trigger_shutter_capture()
    if screen == 'preview' and cam.prime_blit_cap_layer_a then
      if cam.prime_blit_cap_layer_a() then prev_is_real = true end
    end
    local ir_idx = get_item_idx(tabs[2].items[7]) -- 1=1s (K10D default), 2=3s, 3=5s, 4=Off
    local ir_ticks = ({ 8, 25, 42, 0 })[ir_idx] or 0
    if screen ~= 'preview' and ir_ticks > 0 and #shot_lines > 0
       and not string.match(last_shot_msg or '', 'error')
       and open_shot_by_path(last_captured_path) then
      pz.ir_ttl = ir_ticks
      LCD_T.wake()
      on_draw()
    elseif screen == 'preview' then
      LCD_T.wake()
      on_draw()
    else
      screen = 'info'
      if cam.lcd_is_on() then on_draw() end
    end
    return
  end
  -- Clear transient capture toast as soon as the user navigates to another view
  if last_shot_msg ~= '' and (ev.menu or ev.fn or ev.disp or ev.erase or ev.prv or ev.raw or ev.green or ev.aeb) then
    last_shot_msg = ''
    last_shot_ttl = 0
  end

  -- Dedicated Top-Left Rear Exposure Bracket (BKT) Button (byte 4 bit 0x80):
  -- Default PentH4X 1-press Electronic-Shutter Live View toggle (rebindable via Custom Buttons).
  if ev.aeb then
    if screen == 'liveview' or liveview.active then
      liveview.close(liveview.ret_scr)
      on_draw()
      return
    end
    if screen ~= 'setup_wiz' and screen ~= 'boot_unlock'
       and screen ~= 'format_sd' and screen ~= 'reset_cfg'
       and screen ~= 'delete_photo' and screen ~= 'batch_dev' then
      pz.ir_ttl = 0
      if run_custom_action(keymap_action('bkt_btn')) then return end
    end
    return
  end

  -- Authentic Pentax K10D [▷] Playback button (byte 2 bit 0x20, QEMU D/V):
  -- Toggles between Playback mode (latest photo) and Shooting Info!
  if ev.disp then
    if screen == 'liveview' or liveview.active then
      liveview.close('info')
    end
    pz.ir_ttl = 0
    if screen == 'photo' or screen == 'thumb_grid' or screen == 'shots'
        or screen == 'dcim_dirs' or screen == 'play_palette'
        or screen == 'compare_2up' or screen == 'slideshow'
        or screen == 'delete_photo' or screen == 'play_filter' or screen == 'raw_dev' or screen == 'batch_dev' then
      pz.zi = 1; pz.px = 0; pz.py = 0
      pz.dir_path = nil; pz.dir_name = 'ALL'
      screen = 'info'
    else
      enter_playback_mode()
    end
    on_draw()
    return
  end

  -- Authentic Pentax K10D PRV (Optical / Digital Preview lever, byte 2 bit 0x04, QEMU W):
  -- In Playback (where PRV is unused on stock K10D), run the configured Playback PRV shortcut!
  if ev.prv then
    if screen == 'liveview' or liveview.active then return end
    if screen == 'raw_dev' then
      rdev.prev_dirty = 0; rdev.full_dirty = 0
      rdev.zoom = ((rdev.zoom or 0) > 0) and 0 or 3
      rdev.loupe = (rdev.zoom > 0)
      if rdev.zoom == 0 then rdev.pan_x = 0; rdev.pan_y = 0; rdev.force_deck = false end
      rdev.preview(); on_draw(); return
    end
    if screen == 'photo' then
      if run_custom_action(keymap_action('play_prv')) then return end
      return
    end
    -- Stock setting 0xCC (Preview Method): 0 = Optical DOF Preview (Companion stops down
    -- lens aperture optically only; do not hijack rear LCD), 1 = Digital Preview (Companion
    -- fires real mechanical mirror + shutter + INT0 -> Task 7 CCD readout, zero SD write!).
    local prv_method = (cam.setting_get and cam.setting_get(0xcc)) or 1
    if prv_method == 0 then
      return
    end
    local ok_p, fresh = capture_digital_preview(true)
    if screen == 'preview' and not fresh then
      screen = 'info'
    elseif ok_p then
      screen = 'preview'
      if fresh then
        last_shot_msg = 'Digital Preview captured (RAM only, 0 SD write)'
        last_shot_ttl = 30
      end
    else
      last_shot_msg = 'Digital Preview: no shutter readout'
      last_shot_ttl = 30
    end
    on_draw()
    return
  end

  -- ---- Playback Mode Palette (Fn during Playback: 3x2 = 6 Tools) ----
  if screen == 'play_palette' then
    if ev.menu or ev.fn then screen = 'photo'; on_draw(); return end
    if ev.raw then rdev.batch.open(); screen = 'batch_dev'; on_draw(); return end
    if ev.green and cam.usb_mode then
      local cur_m = cam.usb_mode()
      local nxt_m = (cur_m == 'msc') and 'cdc' or 'msc'
      cam.usb_mode(nxt_m)
      pz.thumb_page = -1
      load_shot_log(true)
      if nxt_m == 'cdc' and #shot_lines > 0 then
        photo_dev_msg = 'USB OTG closed - SD card returned to camera'
      end
      on_draw(); return
    end
    if ev.right then pz.pal_sel = (pz.pal_sel % 6) + 1; on_draw(); return end
    if ev.left  then pz.pal_sel = ((pz.pal_sel - 2) % 6) + 1; on_draw(); return end
    if ev.down  then pz.pal_sel = ((pz.pal_sel + 2) % 6) + 1; on_draw(); return end
    if ev.up    then pz.pal_sel = ((pz.pal_sel - 4) % 6) + 1; on_draw(); return end
    if ev.ok then
      if pz.pal_sel == 1 then
        local cur = shot_lines[shot_sel]
        local ok_src = cur and ((cur.kind == 'dng' or cur.kind == 'pef') or (cam.raw_ring_has and cam.raw_ring_has(cur.path)))
        if not ok_src then return end
        rdev.open(cur); screen = 'raw_dev'
      elseif pz.pal_sel == 2 then
        pfilt.msg = ''; screen = 'play_filter'
      elseif pz.pal_sel == 3 then
        toggle_selected_protect(); screen = 'photo'
      elseif pz.pal_sel == 4 then
        load_shot_log(); pz.ss_idx = math.max(1, math.min(#shot_lines, shot_sel))
        pz.ss_paused = false; pz.ss_tick = 0; slideshow_load_current(); screen = 'slideshow'
      elseif pz.pal_sel == 5 then
        load_shot_log(); pz.cmp_a = math.max(1, shot_sel); pz.cmp_b = math.max(1, (shot_sel < #shot_lines) and (shot_sel + 1) or 1)
        pz.cmp_side = 1; pz.cmp_key = ''; screen = 'compare_2up'
      else
        load_shot_log(); screen = 'thumb_grid'
      end
      on_draw(); return
    end
    return
  end

  -- ---- Compare 2-Up Side-by-Side Hardware Photo Comparison ----
  if screen == 'compare_2up' then
    if ev.menu then tab_idx = 2; row_idx = 1; pz.cmp_msg = ''; screen = 'menu'; on_draw(); return end
    if ev.info then pz.cmp_msg = ''; screen = 'info'; on_draw(); return end
    if ev.up or ev.down then pz.cmp_side = (pz.cmp_side == 1) and 2 or 1; pz.cmp_msg = ''; on_draw(); return end
    if ev.ok then
      local tmp = pz.cmp_a; pz.cmp_a = pz.cmp_b; pz.cmp_b = tmp
      pz.cmp_key = ''; pz.cmp_msg = ''; on_draw(); return
    end
    if #shot_lines > 0 and (ev.left or ev.right or (ev.rear_dial and ev.rear_dial ~= 0)) then
      local d = (ev.left or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if pz.cmp_side == 1 then
        pz.cmp_a = ((pz.cmp_a - 1 + d) % #shot_lines) + 1
      else
        pz.cmp_b = ((pz.cmp_b - 1 + d) % #shot_lines) + 1
      end
      pz.cmp_msg = ''
      on_draw(); return
    end
    return
  end

  -- ---- Playback Slideshow ----
  if screen == 'slideshow' then
    if ev.menu then tab_idx = 2; row_idx = 1; screen = 'menu'; on_draw(); return end
    if ev.info then screen = 'info'; on_draw(); return end
    if ev.ok then pz.ss_paused = not pz.ss_paused; on_draw(); return end
    if #shot_lines > 0 and (ev.left or ev.right or (ev.rear_dial and ev.rear_dial ~= 0)) then
      local d = (ev.left or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      pz.ss_idx = ((pz.ss_idx - 1 + d) % #shot_lines) + 1
      pz.ss_tick = 0; slideshow_load_current(); on_draw(); return
    end
    return
  end

  -- Authentic Pentax K10D Shutter-Priority exit from Playback (any half-press immediately returns to Shooting Info!)
  if ev.shutter_half and (screen == 'photo' or screen == 'thumb_grid' or screen == 'play_palette'
      or screen == 'compare_2up' or screen == 'slideshow' or screen == 'shots'
      or screen == 'dcim_dirs' or screen == 'play_filter') then
    pz.ir_ttl = 0; pz.zi = 1; pz.px = 0; pz.py = 0
    screen = 'info'; built_screen = nil; on_draw(); return
  end

  -- ---- Playback Photo View (Authentic K10D Rear E-Dial Zoom Hierarchy: 20x <-> 1x <-> Gallery <-> Folders) ----
  if screen == 'photo' then
    -- Authentic Pentax K10D Instant Review interrupts:
    --   - Half-press shutter immediately returns to shooting!
    --   - Any playback interaction (zoom/info/delete/menu/etc.) cancels auto-return so photo stays open.
    if pz.ir_ttl and pz.ir_ttl > 0 then
      if ev.shutter_half then
        pz.ir_ttl = 0; screen = 'info'; built_screen = nil; on_draw(); return
      end
      if ev.rear_dial or ev.front_dial or ev.menu or ev.info or ev.ok or ev.fn
         or ev.erase or ev.left or ev.right or ev.up or ev.down
         or ev.raw or ev.ael or ev.prv or ev.green then
        pz.ir_ttl = 0
      end
    end
    local z = pz.levels[pz.zi] or 1
    -- Rear E-Dial: CW = zoom in (1x..20x), CCW = zoom out (20x..1x -> Gallery!)
    if ev.rear_dial and ev.rear_dial ~= 0 then
      if ev.rear_dial > 0 then
        if photo_has_img and pz.zi < #pz.levels then
          pz.zi = pz.zi + 1
          pz.apply_zoom()
          on_draw()
        end
        return
      else
        if pz.zi > 1 then
          pz.zi = pz.zi - 1
          if pz.zi == 1 then pz.px = 0; pz.py = 0 end
          pz.apply_zoom()
          on_draw()
          return
        else
          -- Zoomed all the way out at 1x -> drop into Gallery Thumbnail Grid!
          load_shot_log(); screen = 'thumb_grid'; on_draw(); return
        end
      end
    end
    -- When zoomed in (>1x): 4-way D-pad pans; Front E-Dial steps prev/next photo keeping zoom (stock K10D!); OK/GREEN resets to 1x
    if z > 1 then
      if ev.menu then pz.zi = 1; pz.px = 0; pz.py = 0; pz.apply_zoom(); tab_idx = 2; row_idx = 1; screen = 'menu'; on_draw(); return end
      if ev.ok or ev.green then pz.zi = 1; pz.px = 0; pz.py = 0; pz.apply_zoom(); on_draw(); return end
      if ev.front_dial and ev.front_dial ~= 0 and #shot_lines > 1 then
        local d = (ev.front_dial < 0) and -1 or 1
        local nxt = shot_sel + d
        if nxt >= 1 and nxt <= #shot_lines then
          local sv_zi, sv_px, sv_py = pz.zi, pz.px, pz.py
          if open_shot_photo(nxt) and photo_has_img then
            pz.zi = sv_zi; pz.px = sv_px; pz.py = sv_py
            pz.apply_zoom()
          end
          on_draw()
        end
        return
      end
      if ev.left  then pz.px = math.max(-100, pz.px - 25); pz.apply_zoom(); on_draw(); return end
      if ev.right then pz.px = math.min( 100, pz.px + 25); pz.apply_zoom(); on_draw(); return end
      if ev.up    then pz.py = math.max(-100, pz.py - 25); pz.apply_zoom(); on_draw(); return end
      if ev.down  then pz.py = math.min( 100, pz.py + 25); pz.apply_zoom(); on_draw(); return end
      return
    end
    -- Authentic Pentax K10D Playback controls at 1x + unused-in-playback shortcuts (RAW/AE-L/PRV):
    if ev.menu then tab_idx = 2; row_idx = 1; screen = 'menu'; on_draw(); return end
    if ev.info then photo_view_mode = (photo_view_mode % 4) + 1; pz.sync_view_overlay(); on_draw(); return end
    if ev.green then pz.toggle_peak(); on_draw(); return end
    if ev.fn   then
      local cur = shot_lines[shot_sel]
      local can_dev = cur and ((cur.kind == 'dng' or cur.kind == 'pef') or (cam.raw_ring_has and cam.raw_ring_has(cur.path)))
      pz.pal_sel = can_dev and 1 or 2
      screen = 'play_palette'; on_draw(); return
    end
    if ev.raw  then run_custom_action(keymap_action('play_raw')); return end
    if ev.ael  then run_custom_action(keymap_action('play_ael')); return end
    if ev.ok then
      local qz = cam.setting_get(0x7e) or 0
      local qz_idx = { [1] = 3, [2] = 4, [3] = 5, [4] = 7 }
      if qz >= 1 and qz <= 4 and photo_has_img then
        pz.zi = qz_idx[qz] or 3; pz.px = 0; pz.py = 0
        cam.layer_a_zoom(pz.levels[pz.zi], 0, 0)
        on_draw()
      end
      return
    end
    if ev.erase_hold and #shot_lines > 0 then
      pz.hold_erase('photo'); on_draw(); return
    end
    if ev.erase_tap and #shot_lines > 0 then
      pz.tap_erase(); on_draw(); return
    end
    if ev.left  and shot_sel > 1 then open_shot_photo(shot_sel - 1); on_draw(); return end
    if ev.right and shot_sel < #shot_lines then open_shot_photo(shot_sel + 1); on_draw(); return end
    return
  end

  -- ---- Bulk Delete Dialog (Delete Selected / Tagged / Older / Newer) ----
  if screen == 'delete_photo' then
    local d = pz.del_dlg
    if ev.menu or ev.info then
      if d.confirm then
        d.confirm = false; d.confirm_yes = false; on_draw(); return
      end
      screen = d.ret or 'thumb_grid'; on_draw(); return
    end
    if d.confirm then
      if ev.left or ev.right or ev.up or ev.down
         or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
        d.confirm_yes = not d.confirm_yes; on_draw(); return
      end
      if ev.ok then
        if not d.confirm_yes then
          d.confirm = false; d.confirm_yes = false; on_draw(); return
        end
        pz.exec_bulk_delete(d.sel)
        on_draw(); return
      end
      return
    end
    if ev.up or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0) then
      d.sel = ((d.sel - 2) % 4) + 1; d.msg = ''; on_draw(); return
    end
    if ev.down or (ev.front_dial and ev.front_dial > 0) or (ev.rear_dial and ev.rear_dial > 0) then
      d.sel = (d.sel % 4) + 1; d.msg = ''; on_draw(); return
    end
    if ev.green then
      pz.del_marks = {}
      d.msg = 'Cleared all deletion tags'
      on_draw(); return
    end
    if ev.ok then
      local t, lk = pz.bulk_targets(d.sel)
      if #t == 0 then
        d.msg = (lk > 0) and 'Matching files are PROTECTED (unlock first)' or 'No matching files to delete'
      else
        d.confirm = true; d.confirm_yes = false; d.msg = ''
      end
      on_draw(); return
    end
    return
  end

  -- ---- DCIM Directory / Folder View (Rear E-Dial Zoomed Out from Gallery) ----
  if screen == 'dcim_dirs' then
    if ev.menu or ev.info then pz.dir_path = nil; pz.dir_name = 'ALL'; screen = 'info'; on_draw(); return end
    if ev.right and pz.dir_sel < #pz.dirs then pz.dir_sel = pz.dir_sel + 1; on_draw(); return end
    if ev.left  and pz.dir_sel > 1 then pz.dir_sel = pz.dir_sel - 1; on_draw(); return end
    if ev.down  and pz.dir_sel + 3 <= #pz.dirs then pz.dir_sel = pz.dir_sel + 3; on_draw(); return end
    if ev.up    and pz.dir_sel - 3 >= 1 then pz.dir_sel = pz.dir_sel - 3; on_draw(); return end
    if ev.ok or (ev.rear_dial and ev.rear_dial > 0) then
      local d = pz.dirs[pz.dir_sel]
      if d then
        pz.dir_path = d.path
        pz.dir_name = d.name
      else
        pz.dir_path = nil
        pz.dir_name = 'ALL'
      end
      shot_sel = 1
      load_shot_log()
      screen = 'thumb_grid'
      on_draw()
      return
    end
    return
  end

  -- ---- 4-Up Thumbnail Index Grid (Gallery View: Rear E-Dial CW -> Photo, CCW -> DCIM Folders!) ----
  if screen == 'thumb_grid' then
    if ev.menu then tab_idx = 2; row_idx = 1; photo_dev_msg = ''; screen = 'menu'; on_draw(); return end
    if ev.info then pz.dir_path = nil; pz.dir_name = 'ALL'; photo_dev_msg = ''; screen = 'info'; on_draw(); return end
    if ev.rear_dial and ev.rear_dial < 0 then load_dcim_dirs(); screen = 'dcim_dirs'; on_draw(); return end
    if ev.rear_dial and ev.rear_dial > 0 and #shot_lines > 0 then if open_shot_photo(shot_sel) then on_draw(); return end end
    if ev.fn   and #shot_lines > 0 then pz.pal_sel = 1; screen = 'play_palette'; on_draw(); return end
    if ev.green then
      if cam.usb_mode and cam.usb_mode() == 'msc' then
        cam.usb_mode('cdc')
        pz.thumb_page = -1
        load_shot_log(true)
        photo_dev_msg = 'USB OTG closed - SD card returned to camera'
        on_draw(); return
      end
    end
    if ev.erase_hold and #shot_lines > 0 then pz.hold_erase('thumb_grid'); on_draw(); return end
    if ev.erase_tap and #shot_lines > 0 then pz.tap_erase(); on_draw(); return end
    if ev.right and shot_sel < #shot_lines then shot_sel = shot_sel + 1; photo_dev_msg = ''; on_draw(); return end
    if ev.left  and shot_sel > 1 then shot_sel = shot_sel - 1; photo_dev_msg = ''; on_draw(); return end
    if ev.down  and shot_sel + 2 <= #shot_lines then shot_sel = shot_sel + 2; photo_dev_msg = ''; on_draw(); return end
    if ev.up    and shot_sel - 2 >= 1 then shot_sel = shot_sel - 2; photo_dev_msg = ''; on_draw(); return end
    if ev.ok    and #shot_lines > 0 then if open_shot_photo(shot_sel) then on_draw(); return end end
    return
  end

  -- ---- DCIM Gallery List ----
  if screen == 'shots' then
    if ev.menu then tab_idx = 2; row_idx = 1; screen = 'menu'; on_draw(); return end
    if ev.info then pz.dir_path = nil; pz.dir_name = 'ALL'; screen = 'info'; on_draw(); return end
    if ev.rear_dial and ev.rear_dial < 0 then load_dcim_dirs(); screen = 'dcim_dirs'; on_draw(); return end
    if ev.rear_dial and ev.rear_dial > 0 and #shot_lines > 0 then if open_shot_photo(shot_sel) then on_draw(); return end end
    if ev.left then screen = 'thumb_grid'; on_draw(); return end
    if ev.fn   and #shot_lines > 0 then pz.pal_sel = 1; screen = 'play_palette'; on_draw(); return end
    if ev.erase_hold and #shot_lines > 0 then pz.hold_erase('shots'); on_draw(); return end
    if ev.erase_tap and #shot_lines > 0 then pz.tap_erase(); on_draw(); return end
    if ev.down and shot_sel < #shot_lines then shot_sel = shot_sel + 1; on_draw(); return end
    if ev.up   and shot_sel > 1 then shot_sel = shot_sel - 1; on_draw(); return end
    if ev.ok or ev.right then
      if open_shot_photo(shot_sel) then on_draw(); return end
    end
    return
  end

  -- ---- Live Preview ----
  if screen == 'preview' then
    if ev.menu or ev.info then screen = 'info'; on_draw(); return end
    if ev.fn    then pz.grid_mode = ((pz.grid_mode or 0) + 1) % 3; on_draw(); return end
    if ev.raw and tabs[1].items[15] then step_item(tabs[1].items[15], 1); on_draw(); return end
    if ev.right then prev_assist_idx = (prev_assist_idx % #prev_assist_names) + 1; on_draw(); return end
    if ev.left  then prev_assist_idx = ((prev_assist_idx - 2) % #prev_assist_names) + 1; on_draw(); return end
    if ev.ok    then lab.desq_i = (lab.desq_i % #lab_desq) + 1; m42_cfg.sync_from_desq(); save_m42_state(true); on_draw(); return end
    if ev.down  then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if ev.up    then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      ev_steps = math.max(-6, math.min(6, ev_steps + d)); on_draw(); return
    end
    if ev.green then ev_steps = 0; ae_locked = false; m42_cfg.sync_companion_ev(); on_draw(); return end
    if ev.ael   then ae_locked = not ae_locked; on_draw(); return end
    if ev.shutter_half then screen = 'info'; on_draw(); return end
    return
  end

  -- ---- 3-Column Hierarchical Film Stock Picker (Type -> Family -> Stock/ISO) ----
  if screen == 'lut' then
    local pk = recipes.picker
    local tree, t, f, it = recipes.picker_cur()
    if ev.menu or ev.info then
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      screen = pk.ret_scr or 'info'; built_screen = nil; on_draw(); return
    end
    if ev.raw then
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      lab_msg = ''; apply_lab_hw(); screen = 'lab'; on_draw(); return
    end
    if ev.green then
      recipes.del_confirm_idx = nil
      local n = recipes.scan_k10()
      recipes.build_tree()
      recipes.status_msg = string.format('Scanned %d .K10 files', n)
      on_draw(); return
    end
    if ev.erase then
      local cur = it and it.r or nil
      if cur and cur.k10_path and not cur.is_rom then
        if recipes.del_confirm_idx == it.idx then
          local sdi = cam.sd_info()
          if sdi and sdi.write_protected then
            recipes.status_msg = 'SD card write-protected!'
          elseif cam.delete_file and cam.delete_file(cur.k10_path) then
            local fn = string.match(cur.k10_path, '([^\\]+)$') or cur.name
            recipes.status_msg = 'Deleted ' .. fn
            recipes.scan_k10()
            recipes.build_tree()
          else
            recipes.status_msg = 'Delete failed!'
          end
          recipes.del_confirm_idx = nil
        else
          recipes.del_confirm_idx = it.idx
          recipes.status_msg = nil
        end
      else
        recipes.del_confirm_idx = nil
        recipes.status_msg = 'Built-in/ROM cannot be erased'
      end
      on_draw(); return
    end
    -- Front E-Dial jumps directly between Film Types (Color Neg / Slide / B&W / Core / SD) from ANY column!
    if ev.front_dial and ev.front_dial ~= 0 then
      local d = (ev.front_dial < 0) and -1 or 1
      pk.type_i = ((pk.type_i - 1 + d) % #tree) + 1
      pk.fam_i = 1; pk.stk_i = 1
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      on_draw(); return
    end
    if ev.right then
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      if pk.col == 1 then
        pk.col = (#t.fams > 1) and 2 or 3
      elseif pk.col == 2 then
        pk.col = 3
      end
      on_draw(); return
    end
    if ev.left then
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      if pk.col == 3 then
        pk.col = (#t.fams > 1) and 2 or 1
      elseif pk.col == 2 then
        pk.col = 1
      end
      on_draw(); return
    end
    if ev.down or ev.up or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ev.up and -1 or (ev.down and 1 or (ev.rear_dial or 1))
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      if pk.col == 1 then
        pk.type_i = ((pk.type_i - 1 + d) % #tree) + 1
        pk.fam_i = 1; pk.stk_i = 1
      elseif pk.col == 2 then
        pk.fam_i = ((pk.fam_i - 1 + d) % #t.fams) + 1
        pk.stk_i = 1
      elseif #f.items > 0 then
        pk.stk_i = ((pk.stk_i - 1 + d) % #f.items) + 1
      end
      on_draw(); return
    end
    if ev.ok then
      recipes.del_confirm_idx = nil; recipes.status_msg = nil
      if pk.col == 1 then
        pk.col = (#t.fams > 1) and 2 or 3
        on_draw(); return
      elseif pk.col == 2 then
        pk.col = 3
        on_draw(); return
      elseif it then
        if pk.for_rdev then
          rdev.rec_i = it.idx
          rdev.gen = (rdev.gen or 0) + 1
          rdev.full_ready_gen = 0
          rdev.prev_dirty = 0
          rdev.msg = 'Film: ' .. it.r.name
          screen = 'raw_dev'; built_screen = nil
          rdev.preview()
          on_draw(); return
        else
          recipe_idx = it.idx
          recipes.save_state()
          last_shot_msg = 'Film: ' .. it.r.name
          last_shot_ttl = 30
          screen = 'info'; built_screen = nil
          on_draw(); return
        end
      end
    end
    return
  end
  if screen == 'lab' then
    if ev.menu or ev.info then screen = 'lut'; apply_recipe_hw(); on_draw(); return end
    if ev.down then lab_row = (lab_row % 4) + 1; on_draw(); return end
    if ev.up   then lab_row = ((lab_row - 2) % 4) + 1; on_draw(); return end
    if ev.right or ev.left or (ev.front_dial and ev.front_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      if lab_row == 1 then lab.r = math.max(-4, math.min(4, lab.r + d))
      elseif lab_row == 2 then lab.g = math.max(-4, math.min(4, lab.g + d))
      elseif lab_row == 3 then lab.b = math.max(-4, math.min(4, lab.b + d))
      elseif lab_row == 4 then lab.warm = math.max(-4, math.min(4, lab.warm + d)) end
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
      local d = (ev.front_dial and ev.front_dial ~= 0) and ev.front_dial or (ev.rear_dial or 1)
      step_item(fn_items.left, d, true); on_draw(); return
    end
    return
  end
  if screen == 'drive_pick' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.down or ev.up or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ev.up and -1 or (ev.down and 1 or (ev.rear_dial or 1))
      step_item(fn_items.up, d); on_draw(); return
    end
    return
  end
  if screen == 'iso_pick' then
    if ev.menu or ev.info or ev.ok then apply_iso_to_hw(); recipes.save_state(true); cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.right or ev.left or (ev.rear_dial and ev.rear_dial ~= 0) or (ev.front_dial and ev.front_dial ~= 0) then
      local d = ev.left and -1 or (ev.right and 1 or ((ev.rear_dial and ev.rear_dial ~= 0) and ev.rear_dial or (ev.front_dial or 1)))
      step_item(fn_items.right, d, true); on_draw(); return
    end
    if ev.down then auto_iso.idx = (auto_iso.idx % #auto_iso.ranges) + 1; on_draw(); return end
    if ev.up   then auto_iso.idx = ((auto_iso.idx - 2) % #auto_iso.ranges) + 1; on_draw(); return end
    return
  end
  if screen == 'flash_pick' then
    if ev.menu or ev.info or ev.ok then cam.sync_companion(); screen = 'fn'; on_draw(); return end
    if ev.down then step_item(fn_items.down, 1); on_draw(); return end
    if ev.up   then step_item(fn_items.down, -1); on_draw(); return end
    if ev.right then flash_ev = math.min(2, flash_ev + 1); on_draw(); return end
    if ev.left  then flash_ev = math.max(-4, flash_ev - 1); on_draw(); return end
    return
  end
  if screen == 'liveview' then
    liveview.on_key(ev)
    return
  end
  if screen == 'phase_scope' then
    if ev.menu or ev.fn or ev.info then screen = 'fn'; built_screen = nil; on_draw(); return end
    if ev.up or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0) then
      fn_items.ps_pair = (((fn_items.ps_pair or 1) - 2) % 7) + 1
      fn_items.draw_phase_scope(); return
    end
    if ev.down or (ev.front_dial and ev.front_dial > 0) or (ev.rear_dial and ev.rear_dial > 0) then
      fn_items.ps_pair = ((fn_items.ps_pair or 1) % 7) + 1
      fn_items.draw_phase_scope(); return
    end
    if ev.left then
      fn_items.ps_pair = (((fn_items.ps_pair or 1) - 2) % 7) + 1
      fn_items.draw_phase_scope(); return
    end
    if ev.right then
      fn_items.ps_pair = ((fn_items.ps_pair or 1) % 7) + 1
      fn_items.draw_phase_scope(); return
    end
    if ev.green then
      fn_items.ps_pair = 1
      fn_items.draw_phase_scope(); return
    end
    if ev.shutter_half or ev.af then
      -- Give the companion ~200ms to finish its initial SAFOX integration + motor drive before polling 0x60,
      -- and arm 2 trailing polls so AF-S lock waveforms always land even after a brief tap.
      fn_items.ps_paused = false
      fn_items.ps_errs = 0
      fn_items.ps_holdoff = 4
      fn_items.ps_tail = 2
      fn_items.ps_tick = 7
      return
    end
    if ev.ok then
      fn_items.ps_paused = false
      fn_items.ps_errs = 0
      fn_items.ps_holdoff = 0
      fn_items.draw_phase_scope(); return
    end
    return
  end
  if screen == 'crop_pick' then
    if ev.menu or ev.info then
      recipes.save_state(true); save_m42_state(true)
      screen = 'fn'; built_screen = nil; on_draw(); return
    end
    local cur = fn_items.ext.crop_get()
    if ev.green then
      fn_items.ext.crop_set(1, false); on_draw(); return
    end
    if ev.left or ev.right then
      local nxt = (cur <= 6) and math.min(10, 6 + math.min(4, cur)) or math.min(6, cur - 6)
      fn_items.ext.crop_set(nxt, false); on_draw(); return
    end
    if ev.down or ev.up or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ev.up and -1 or (ev.down and 1 or ((ev.rear_dial and ev.rear_dial ~= 0) and ev.rear_dial or (ev.front_dial or 1)))
      local nxt = ((cur - 1 + d) % 10) + 1
      fn_items.ext.crop_set(nxt, false); on_draw(); return
    end
    if ev.ok then
      recipes.save_state(true); save_m42_state(true)
      last_shot_msg = 'Framing: ' .. fn_items.ext.crop_label()
      last_shot_ttl = 30
      screen = 'info'; built_screen = nil; on_draw(); return
    end
    return
  end

  -- ---- Set-up System Sub-Screens ----
  if screen == 'setup_wiz' then
    setup_wiz.handle(ev); return
  end
  if screen == 'datetime' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.right then dt_edit.field = (dt_edit.field % 5) + 1; on_draw(); return end
    if ev.left  then dt_edit.field = ((dt_edit.field - 2) % 5) + 1; on_draw(); return end
    if ev.up or ev.down or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.down or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if dt_edit.field == 1 then dt_edit.year = math.max(2006, math.min(2099, dt_edit.year + d))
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
      if ok then setup_wiz.save_clock_sd(dt_edit.year, dt_edit.month, dt_edit.day, dt_edit.hour, dt_edit.minute) end
      dt_edit.msg = ok and ('Date & Time saved to RTC: ' .. tostring(ts)) or 'Date & Time save failed'
      on_draw(); return
    end
    return
  end
  if screen == 'world_time' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then world_state.row = (world_state.row % 5) + 1; on_draw(); return end
    if ev.up   then world_state.row = ((world_state.row - 2) % 5) + 1; on_draw(); return end
    if ev.left or ev.right or ev.ok or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local big = (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0)
      local neg = ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)
      local step = (neg and -1 or 1) * (big and 5 or 1)
      if world_state.row == 1 then
        local cur = (cam.setting_get(0x96) or 0) ~= 0
        cam.setting_set(0x96, cur and 0 or 1)
        cam.rtc_hw_sync()
      elseif world_state.row == 2 then
        world_state.step_city(0xa5, step)
      elseif world_state.row == 3 then
        local cur = (cam.setting_get(0xa7) or 0) ~= 0
        cam.setting_set(0xa7, cur and 0 or 1)
        cam.rtc_hw_sync()
      elseif world_state.row == 4 then
        world_state.step_city(0xa6, step)
      elseif world_state.row == 5 then
        local cur = (cam.setting_get(0xa8) or 0) ~= 0
        cam.setting_set(0xa8, cur and 0 or 1)
        cam.rtc_hw_sync()
      end
      on_draw(); return
    end
    return
  end
  if screen == 'format_sd' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then fmt_confirm = not fmt_confirm; on_draw(); return end
    if ev.ok then
      if not fmt_confirm then screen = 'menu'; on_draw(); return end
      local bs = chrome.battery_status(true)
      local sdi = cam.sd_info()
      if not bs.ok_write then
        fmt_msg = 'Refused: battery too low (need AC or >=Half)!'
        fmt_confirm = false; on_draw(); return
      end
      if sdi and sdi.write_protected then
        fmt_msg = 'Refused: SD card is write-protected!'
        fmt_confirm = false; on_draw(); return
      end
      local ok = cam.format_sd()
      fmt_msg = ok and 'SD Card formatted!' or 'Format failed!'
      fmt_confirm = false; load_shot_log(true); on_draw(); return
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
      reset_msg = ok and 'Factory defaults restored!' or 'Reset failed!'
      reset_confirm = false; built_screen = nil; on_draw(); return
    end
    return
  end
  if screen == 'dust_removal' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.left or ev.right then dust_confirm = not dust_confirm; on_draw(); return end
    if ev.ok then
      if not dust_confirm then screen = 'menu'; on_draw(); return end
      local bs = chrome.battery_status(true)
      if not bs.ok_write then
        dust_msg = 'Refused: battery too low for sensor shake!'
        dust_confirm = false; on_draw(); return
      end
      local ok = cam.dust_removal and cam.dust_removal()
      dust_msg = ok and ('SR Dust Removal complete (' .. cam.rtc_now() .. ')') or 'SR Dust Removal failed (Companion NAK)'
      dust_confirm = false; on_draw(); return
    end
    return
  end
  if screen == 'boot_unlock' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    local bst = cam.boot_status and cam.boot_status() or { state = 'unknown' }
    if (ev.left or ev.right) and (bst.can_unlock or bst.can_relock or bst.flash_dirty) then
      dt_edit.boot.confirm = not dt_edit.boot.confirm; on_draw(); return
    end
    if ev.ok then
      if not dt_edit.boot.confirm then screen = 'menu'; on_draw(); return end
      local bstat = chrome.battery_status(true)
      if not bstat.ok_write then
        dt_edit.boot.msg = 'Refused: battery too low (need AC or >=Half)!'
        dt_edit.boot.confirm = false; on_draw(); return
      end
      local ok, msg
      if bst.flash_dirty then
        ok, msg = cam.boot_restore_sd('C:\\BOOTBLK.BIN')
      elseif bst.can_unlock then
        ok, msg = cam.boot_unlock()
      elseif bst.can_relock then
        ok, msg = cam.boot_relock()
      else
        ok, msg = false, 'Refused: unrecognized 0x100F0000 boot block'
      end
      dt_edit.boot.msg = msg or (ok and 'Done!' or 'Failed!')
      dt_edit.boot.confirm = false; on_draw(); return
    end
    return
  end
  if screen == 'about' then
    if dt_edit.artist.open then
      local ed = dt_edit.artist
      local n_a = #ed.alpha
      if ev.menu or ev.info then ed.open = false; built_screen = nil; on_draw(); return end
      if ev.ok then dt_edit.artist_save(); built_screen = nil; on_draw(); return end
      if ev.up or ev.down or (ev.rear_dial and ev.rear_dial ~= 0) then
        local delta = (ev.rear_dial and ev.rear_dial ~= 0) and ev.rear_dial or (ev.up and 1 or -1)
        ed.chars[ed.cur] = (((ed.chars[ed.cur] or 1) - 1 + delta) % n_a) + 1; on_draw(); return
      end
      if ev.right or (ev.front_dial and ev.front_dial > 0) then
        if ed.cur < #ed.chars then
          ed.cur = ed.cur + 1
        elseif #ed.chars < 24 then
          ed.chars[#ed.chars + 1] = 1
          ed.cur = #ed.chars
        end
        on_draw(); return
      end
      if ev.left or (ev.front_dial and ev.front_dial < 0) then
        if ed.cur > 1 then ed.cur = ed.cur - 1 end
        on_draw(); return
      end
      if ev.erase then
        if #ed.chars > 1 then
          table.remove(ed.chars, ed.cur)
          if ed.cur > #ed.chars then ed.cur = #ed.chars end
        else
          ed.chars = { 37 } -- space (clears to empty on OK)
        end
        on_draw(); return
      end
      if ev.green then
        ed.chars = { 37 }; ed.cur = 1; on_draw(); return
      end
      return
    end
    if ev.raw then dt_edit.artist_begin(); on_draw(); return end
    if ev.menu or ev.info or ev.ok then screen = 'menu'; on_draw(); return end
    return
  end

  -- ---- Batch 2 Shooting, Calibration & Playback Filter Sub-Screens ----
  if screen == 'af_points' then
    if ev.menu or ev.info or ev.ok then screen = 'menu'; on_draw(); return end
    if ev.green then af_sel_pt = 6; on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      af_mode_idx = ((af_mode_idx - 1 + d) % #af_modes) + 1; on_draw(); return
    end
    if ev.right then af_mode_idx = 2; af_sel_pt = (af_sel_pt % 11) + 1; on_draw(); return end
    if ev.left  then af_mode_idx = 2; af_sel_pt = ((af_sel_pt - 2) % 11) + 1; on_draw(); return end
    if ev.up then
      af_mode_idx = 2
      if af_sel_pt >= 9 then af_sel_pt = af_sel_pt - 4
      elseif af_sel_pt >= 4 and af_sel_pt <= 8 then af_sel_pt = math.max(1, math.min(3, af_sel_pt - 4)) end
      on_draw(); return
    end
    if ev.down then
      af_mode_idx = 2
      if af_sel_pt <= 3 then af_sel_pt = af_sel_pt + 4
      elseif af_sel_pt >= 4 and af_sel_pt <= 8 then af_sel_pt = math.max(9, math.min(11, af_sel_pt + 4)) end
      on_draw(); return
    end
    return
  end
  if screen == 'image_tone' then
    if ev.menu or ev.info or ev.ok then apply_tone_hw(); screen = 'menu'; on_draw(); return end
    if ev.green then tone_cfg.sat = 0; tone_cfg.sharp = 0; tone_cfg.con = 0; apply_tone_hw(); on_draw(); return end
    if ev.down then tone_cfg.row = (tone_cfg.row % 4) + 1; on_draw(); return end
    if ev.up   then tone_cfg.row = ((tone_cfg.row - 2) % 4) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if tone_cfg.row == 1 then
        local cur = cam.setting_get(0x55) or 0
        cam.setting_set(0x55, (cur == 0) and 1 or 0)
      elseif tone_cfg.row == 2 then tone_cfg.sat = math.max(-2, math.min(2, tone_cfg.sat + d))
      elseif tone_cfg.row == 3 then tone_cfg.sharp = math.max(-2, math.min(2, tone_cfg.sharp + d))
      elseif tone_cfg.row == 4 then tone_cfg.con = math.max(-2, math.min(2, tone_cfg.con + d)) end
      apply_tone_hw(); on_draw(); return
    end
    return
  end
  if screen == 'programs' then
    local cfg = penth4x._cfg
    if ev.menu or ev.fn then screen = 'fn'; built_screen = nil; on_draw(); return end
    if ev.raw then penth4x.scan(); cfg.msg = string.format('Scanned SD: %d programs', #cfg.list); on_draw(); return end
    if ev.down or (ev.front_dial and ev.front_dial > 0) or (ev.rear_dial and ev.rear_dial > 0) then
      if #cfg.list > 0 then cfg.idx = (cfg.idx % #cfg.list) + 1 end
      on_draw(); return
    end
    if ev.up or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0) then
      if #cfg.list > 0 then cfg.idx = ((cfg.idx - 2) % #cfg.list) + 1 end
      on_draw(); return
    end
    if ev.ok then
      penth4x.run_selected()
      on_draw(); return
    end
    return
  end

  if screen == 'aeb_cfg' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then aeb_cfg.row = (aeb_cfg.row % 4) + 1; on_draw(); return end
    if ev.up   then aeb_cfg.row = ((aeb_cfg.row - 2) % 4) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if aeb_cfg.row == 1 then aeb_cfg.frames = (aeb_cfg.frames == 3) and 5 or 3
      elseif aeb_cfg.row == 2 then aeb_cfg.step_i = ((aeb_cfg.step_i - 1 + d) % #aeb_step_labels) + 1
      elseif aeb_cfg.row == 3 then
        local cur = cam.setting_get(0xb4) or 0
        cam.setting_set(0xb4, (cur + d) % 3)
      end
      on_draw(); return
    end
    if ev.ok then
      drive_mode = 2; cam.setting_set(0x00, 5); cam.sync_companion()
      screen = 'info'; on_draw(); return
    end
    return
  end
  if screen == 'interval_cfg' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then ivl_cfg.row = (ivl_cfg.row % 4) + 1; on_draw(); return end
    if ev.up   then ivl_cfg.row = ((ivl_cfg.row - 2) % 4) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if ivl_cfg.row == 1 then ivl_cfg.shots = math.max(2, math.min(10, ivl_cfg.shots + d))
      elseif ivl_cfg.row == 2 then ivl_cfg.sec_i = ((ivl_cfg.sec_i - 1 + d) % #ivl_secs) + 1
      elseif ivl_cfg.row == 3 then ivl_cfg.delay_i = ((ivl_cfg.delay_i - 1 + d) % #ivl_delays) + 1 end
      on_draw(); return
    end
    if ev.ok then
      drive_mode = 3; cam.setting_set(0x00, 6); cam.sync_companion()
      screen = 'info'; on_draw(); return
    end
    return
  end
  if screen == 'memory_cfg' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then mem_state.row = (mem_state.row % #mem_flags) + 1; on_draw(); return end
    if ev.up   then mem_state.row = ((mem_state.row - 2) % #mem_flags) + 1; on_draw(); return end
    if ev.left or ev.right then
      mem_flags[mem_state.row].on = not mem_flags[mem_state.row].on
      mem_state.msg = ''; on_draw(); return
    end
    if ev.green then
      local defs = { true, true, true, true, false, true, true }
      for i = 1, #mem_flags do mem_flags[i].on = defs[i] end
      mem_state.msg = 'Reset defaults (press OK to save)'; on_draw(); return
    end
    if ev.ok then save_memory_cfg(); on_draw(); return end
    return
  end
  if screen == 'af_adjust' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.green then af_adj.offset = 0; af_adj.msg = 'Reset AF trim to 0'; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      af_adj.offset = math.max(-10, math.min(10, af_adj.offset + d))
      af_adj.msg = ''; on_draw(); return
    end
    if ev.ok then save_af_adj(); on_draw(); return end
    return
  end
  if screen == 'sr_focal' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.green then sr_fl.idx = 13; sr_fl.msg = 'Reset to 50mm'; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      sr_fl.idx = math.max(1, math.min(#sr_fl.list, sr_fl.idx + d))
      sr_fl.msg = ''; on_draw(); return
    end
    if ev.ok then
      local mm = sr_fl.list[sr_fl.idx] or 50
      cam.setting_set(0x63, sr_fl.idx - 1)
      cam.sync_companion()
      m42_lenses[m42_idx].fl = tostring(mm) .. 'mm'
      sr_fl.msg = string.format('Shake Reduction focal length set to %dmm', mm)
      on_draw(); return
    end
    return
  end
  if screen == 'btn_cfg' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down then keymap_cfg.row = (keymap_cfg.row % #keymap_cfg.slots) + 1; on_draw(); return end
    if ev.up   then keymap_cfg.row = ((keymap_cfg.row - 2) % #keymap_cfg.slots) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local s = keymap_cfg.slots[keymap_cfg.row]
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      s.idx = ((s.idx - 1 + d) % #s.opts) + 1
      keymap_cfg.msg = ''; on_draw(); return
    end
    if ev.green then
      for _, s in ipairs(keymap_cfg.slots) do s.idx = s.def end
      keymap_cfg.msg = 'Restored PentH4X unused-button defaults (OK to save)'; on_draw(); return
    end
    if ev.ok then save_keymap_cfg(); on_draw(); return end
    return
  end
  if screen == 'play_filter' then
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then pfilt.idx = (pfilt.idx % #pfilt.list) + 1; pfilt.msg = ''; on_draw(); return end
    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then pfilt.idx = ((pfilt.idx - 2) % #pfilt.list) + 1; pfilt.msg = ''; on_draw(); return end
    if ev.ok then apply_play_filter(); on_draw(); return end
    return
  end
  if screen == 'batch_dev' then
    local bd = rdev.batch
    if bd.running then return end
    if ev.menu or ev.info then screen = 'play_palette'; on_draw(); return end
    if ev.down then bd.row = (bd.row % 5) + 1; on_draw(); return end
    if ev.up   then bd.row = ((bd.row - 2) % 5) + 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if bd.row == 1 then bd.rec_i = ((bd.rec_i - 1 + d) % #recipes) + 1
      elseif bd.row == 2 then bd.aspect_i = ((bd.aspect_i - 1 + d) % #rdev.aspect_presets) + 1
      elseif bd.row == 3 then
        if ev.front_dial and ev.front_dial ~= 0 then bd.q_i = ((bd.q_i - 1 + d) % 3) + 1
        else bd.sz_i = ((bd.sz_i - 1 + d) % 3) + 1 end
      elseif bd.row == 4 then bd.bw_i = ((bd.bw_i - 1 + d) % #rdev.bw_presets) + 1 end
      on_draw(); return
    end
    if ev.ok then bd.run(); on_draw(); return end
    return
  end
  if screen == 'raw_dev' then
    -- Interactive Move / Resize Crop Frame sub-mode (0-ms pure LVGL overlay, zero B2Y lag!)
    if rdev.crop_edit then
      if ev.ok or ev.menu then
        rdev.crop_edit = false
        rdev.gen = (rdev.gen or 0) + 1
        rdev.full_ready_gen = 0
        rdev.msg = rdev.has_crop() and 'Crop frame set (OK on Save to export)' or 'Full 3:2 frame'
        on_draw(); return
      end
      if ev.green then
        rdev.aspect_i = 1; rdev.crop_scale = 100; rdev.crop_cx = 0; rdev.crop_cy = 0
        rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0
        on_draw(); return
      end
      if ev.left  then rdev.crop_cx = math.max(-100, (rdev.crop_cx or 0) - 10); rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; on_draw(); return end
      if ev.right then rdev.crop_cx = math.min( 100, (rdev.crop_cx or 0) + 10); rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; on_draw(); return end
      if ev.up    then rdev.crop_cy = math.max(-100, (rdev.crop_cy or 0) - 10); rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; on_draw(); return end
      if ev.down  then rdev.crop_cy = math.min( 100, (rdev.crop_cy or 0) + 10); rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; on_draw(); return end
      if ev.front_dial and ev.front_dial ~= 0 then
        local d = (ev.front_dial < 0) and -5 or 5
        local was_desq = (rdev.desq_i or 1) > 1
        rdev.crop_scale = math.max(30, math.min(100, (rdev.crop_scale or 100) + d))
        if rdev.crop_scale < 100 then rdev.desq_i = 1 end
        rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0
        if was_desq and rdev.desq_i == 1 then rdev.preview() end
        on_draw(); return
      end
      if ev.rear_dial and ev.rear_dial ~= 0 then
        local d = (ev.rear_dial < 0) and -1 or 1
        local was_desq = (rdev.desq_i or 1) > 1
        rdev.aspect_i = ((rdev.aspect_i - 1 + d) % #rdev.aspect_presets) + 1
        if rdev.aspect_i > 1 then rdev.desq_i = 1 end
        rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0
        if was_desq and rdev.desq_i == 1 then rdev.preview() end
        on_draw(); return
      end
      return
    end

    -- In Before/After Split View, Front E-Dial smoothly glides the split wipe left/right (~1.5ms)!
    if rdev.split_cmp and ev.front_dial and ev.front_dial ~= 0 then
      local step = (ev.front_dial < 0) and -32 or 32
      local nx = math.max(32, math.min(608, (rdev.split_x or 320) + step))
      if nx ~= (rdev.split_x or 320) then
        rdev.split_x = nx
        if cam.lab_split_wipe then cam.lab_split_wipe(nx)
        elseif cam.lab_split_before then cam.lab_split_before(nx) end
        on_draw()
      end
      return
    end

    -- Rear E-Dial = Multi-step HW Zoom (1x -> 2x -> 3x -> 1:1 native pixels)!
    if ev.rear_dial and ev.rear_dial ~= 0 then
      local d = (ev.rear_dial < 0) and -1 or 1
      local nz = math.max(0, math.min(3, (rdev.zoom or 0) + d))
      if nz ~= (rdev.zoom or 0) then
        rdev.zoom = nz
        rdev.loupe = (nz > 0)
        if nz == 0 then rdev.pan_x = 0; rdev.pan_y = 0; rdev.force_deck = false end
        rdev.prev_dirty = 0; rdev.full_dirty = 0
        rdev.preview()
        on_draw()
      end
      return
    end

    if ev.menu then
      if (rdev.zoom or 0) > 0 then
        rdev.zoom = 0; rdev.loupe = false; rdev.pan_x = 0; rdev.pan_y = 0; rdev.force_deck = false
        rdev.preview(); on_draw(); return
      end
      if rdev.mod_open then
        rdev.close_mod(); on_draw(); return
      end
      rdev.prev_dirty = 0; rdev.full_dirty = 0; rdev.loupe = false; rdev.zoom = 0
      if cam.lab_set_preview_loupe then cam.lab_set_preview_loupe(0, 0, 0, 0) end
      if cam.lab_set_preview_crop then cam.lab_set_preview_crop(0, 0, 0, 0) end
      apply_recipe_hw()
      if rdev.last_saved_path and open_shot_by_path(rdev.last_saved_path) then
        rdev.last_saved_path = nil
      else
        screen = (#shot_lines > 0 and photo_has_img) and 'photo' or 'menu'
      end
      on_draw(); return
    end
    if ev.info then
      if (rdev.zoom or 0) > 0 then rdev.force_deck = not rdev.force_deck
      else rdev.preview_only = not rdev.preview_only end
      on_draw(); return
    end
    if ev.prv then
      rdev.prev_dirty = 0; rdev.full_dirty = 0
      rdev.zoom = ((rdev.zoom or 0) > 0) and 0 or 3
      rdev.loupe = (rdev.zoom > 0)
      if rdev.zoom == 0 then rdev.pan_x = 0; rdev.pan_y = 0; rdev.force_deck = false end
      rdev.preview(); on_draw(); return
    end
    if ev.raw then
      local was_dirty = (rdev.prev_dirty or 0) > 0
      rdev.prev_dirty = 0; rdev.full_dirty = 0
      rdev.split_cmp = not rdev.split_cmp
      local z = rdev.zoom or 0
      local desq_idx = (z == 0 and not rdev.has_crop() and (rdev.desq_i or 1) > 1) and ((rdev.desq_i or 1) - 1) or 0
      if was_dirty then
        if rdev.split_cmp and not rdev.split_x then rdev.split_x = 320 end
        rdev.preview()
      elseif rdev.split_cmp then
        if not rdev.split_x then rdev.split_x = 320 end
        -- Layer A already holds the finished (and already-desqueezed!) After frame:
        -- composite off-screen Before directly with ZERO unsqueeze/resqueeze flash!
        if cam.lab_split_before then cam.lab_split_before(rdev.split_x, desq_idx, true)
        else rdev.preview() end
      else
        if not (cam.lab_split_restore_after and cam.lab_split_restore_after()) then
          rdev.preview()
        end
      end
      on_draw(); return
    end
    if ev.green then
      if (rdev.zoom or 0) > 0 and not rdev.force_deck then
        rdev.pan_x = 0; rdev.pan_y = 0; rdev.preview(); on_draw(); return
      end
      rdev.prev_dirty = 0; rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; rdev.auto(); on_draw(); return
    end
    if ev.ael then
      rdev.prev_dirty = 0; rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0
      if rdev.mod_open and rdev.mod_open ~= 'export' then
        rdev.mod_reset(rdev.mod_open)
        rdev.msg = 'Module reset'
        rdev.preview()
      else
        rdev.reset()
      end
      on_draw(); return
    end

    -- While zoomed in (deck hidden), D-Pad smoothly pans the live HW B2Y zoom window; OK resets to 1x!
    if (rdev.zoom or 0) > 0 and not rdev.force_deck then
      if ev.ok then
        rdev.zoom = 0; rdev.loupe = false; rdev.pan_x = 0; rdev.pan_y = 0
        rdev.preview(); on_draw(); return
      end
      local moved = false
      if ev.left  then rdev.pan_x = math.max(-100, (rdev.pan_x or 0) - 20); moved = true end
      if ev.right then rdev.pan_x = math.min( 100, (rdev.pan_x or 0) + 20); moved = true end
      if ev.up    then rdev.pan_y = math.max(-100, (rdev.pan_y or 0) - 20); moved = true end
      if ev.down  then rdev.pan_y = math.min( 100, (rdev.pan_y or 0) + 20); moved = true end
      if moved then rdev.preview(); on_draw(); return end
    end

    -- Slice #79: Inside an open Darktable-style Module (Focused Split-View Settings)
    if rdev.mod_open then
      local mid = rdev.mod_open
      local srows = rdev.mod_rows(mid)
      local max_s = #srows
      if (rdev.sub_row or 1) > max_s then rdev.sub_row = max_s end
      if ev.down then rdev.sub_row = (rdev.sub_row % max_s) + 1; on_draw(); return end
      if ev.up   then rdev.sub_row = ((rdev.sub_row - 2) % max_s) + 1; on_draw(); return end
      local sr = srows[rdev.sub_row]
      if sr and (ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0)) then
        local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
        local k = sr.key
        local dirty_prev = true
        if k == 'pwr' then rdev.mod_toggle(mid)
        elseif k == 'ev' then rdev.ev = math.max(-30, math.min(30, (rdev.ev or 0) + d * 3))
        elseif k == 'wb' then rdev.wb_i = (((rdev.wb_i or 1) - 1 + d) % #fn_items.left.vals) + 1
        elseif k == 'dehaze' then rdev.dehaze_i = (((rdev.dehaze_i or 1) - 1 + d) % #rdev.dehaze_presets) + 1
        elseif k == 'clarity' then rdev.clarity = math.max(-5, math.min(10, (rdev.clarity or 0) + d))
        elseif k == 'dct' then rdev.dct_i = (((rdev.dct_i or 1) - 1 + d) % #rdev.dct_names) + 1
        elseif k == 'contrast' then rdev.contrast = math.max(-10, math.min(15, (rdev.contrast or 0) + d))
        elseif k == 'shadows' then rdev.shadows = math.max(-15, math.min(15, (rdev.shadows or 0) + d))
        elseif k == 'highlights' then rdev.highlights = math.max(-15, math.min(15, (rdev.highlights or 0) + d))
        elseif k == 'black_pt' then rdev.black_pt = math.max(-10, math.min(10, (rdev.black_pt or 0) + d))
        elseif k == 'vibrance' then rdev.vibrance = math.max(-10, math.min(25, (rdev.vibrance or 0) + d))
        elseif k == 'saturation' then rdev.saturation = math.max(-30, math.min(40, (rdev.saturation or 0) + d * 5))
        elseif k == 'brilliance' then rdev.brilliance = math.max(-20, math.min(20, (rdev.brilliance or 0) + d * 2))
        elseif k == 'split' then rdev.split_i = (((rdev.split_i or 1) - 1 + d) % #rdev.split_presets) + 1
        elseif k == 'bw' then rdev.bw_i = (((rdev.bw_i or 1) - 1 + d) % #rdev.bw_presets) + 1
        elseif k == 'grain' then rdev.grain_i = (((rdev.grain_i or 1) - 1 + d) % #rdev.grain_presets) + 1
        elseif k == 'vig' then rdev.vig_i = (((rdev.vig_i or 1) - 1 + d) % #rdev.vig_presets) + 1
        elseif k == 'date' then rdev.date_on = not rdev.date_on
        elseif k == 'desq' then
          rdev.desq_i = (((rdev.desq_i or 1) - 1 + d) % #lab_desq) + 1
          if rdev.desq_i > 1 then rdev.aspect_i = 1; rdev.crop_scale = 100 end
        elseif k == 'crop' then
          local was_desq = (rdev.desq_i or 1) > 1
          rdev.aspect_i = (((rdev.aspect_i or 1) - 1 + d) % #rdev.aspect_presets) + 1
          if rdev.aspect_i > 1 then rdev.desq_i = 1 end
          rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0
          dirty_prev = was_desq
        elseif k == 'size' then rdev.sz_i = (((rdev.sz_i or 1) - 1 + d) % 3) + 1; dirty_prev = false
        elseif k == 'qual' then rdev.q_i  = (((rdev.q_i  or 1) - 1 + d) % 3) + 1; dirty_prev = false
        else dirty_prev = false end
        rdev.msg = ''
        if dirty_prev then
          rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; rdev.prev_dirty = 1
        end
        on_draw(); return
      end
      if ev.ok and sr then
        rdev.prev_dirty = 0; rdev.full_dirty = 0
        local k = sr.key
        if k == 'pwr' then
          rdev.mod_toggle(mid); rdev.preview()
        elseif k == 'colorful' then
          if (rdev.vibrance or 0) == 4 and (rdev.saturation or 0) == 15 and (rdev.brilliance or 0) == 8 then
            rdev.vibrance = 0; rdev.saturation = 0; rdev.brilliance = 0
            rdev.msg = 'Basic Colorful: Reset (0/0/0)'
          else
            rdev.vibrance = 4; rdev.saturation = 15; rdev.brilliance = 8
            rdev.msg = 'Basic Colorful: +15% Vib/Sat, +8% Bril'
          end
          rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; rdev.preview()
        elseif k == 'crop' then
          rdev.zoom = 0; rdev.loupe = false; rdev.pan_x = 0; rdev.pan_y = 0
          rdev.crop_edit = true; rdev.preview()
        elseif k == 'size' or k == 'qual' then
          rdev.sub_row = 3 -- Jump straight to Develop & Save row
        elseif k == 'develop' then run_raw_develop()
        elseif k == 'savek10' then rdev.save_k10()
        elseif k == 'saveraw' and rdev.src_is_ram then rdev.save_ram_dng()
        else
          -- OK on any regular slider inside a module closes back to Module Rack!
          rdev.close_mod()
        end
        on_draw(); return
      end
      return
    end

    -- Top-level 10-Module Rack (L/R toggles module ON/OFF; OK opens focused Split View!)
    local max_r = #rdev.mod_list
    if ev.down then rdev.row = (rdev.row % max_r) + 1; on_draw(); return end
    if ev.up   then rdev.row = ((rdev.row - 2) % max_r) + 1; on_draw(); return end
    local cur_m = rdev.mod_list[rdev.row] or rdev.mod_list[1]
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      if cur_m.id == 'export' then
        rdev.sz_i = (((rdev.sz_i or 1) - 1 + d) % 3) + 1
      elseif cur_m.id == 'film' then
        rdev.rec_i = (((rdev.rec_i or 1) - 1 + d) % #recipes) + 1
        rdev.gen = (rdev.gen or 0) + 1; rdev.full_ready_gen = 0; rdev.prev_dirty = 3
      else
        rdev.mod_toggle(cur_m.id)
        rdev.prev_dirty = 1
      end
      rdev.msg = ''
      on_draw(); return
    end
    if ev.ok then
      rdev.prev_dirty = 0; rdev.full_dirty = 0
      rdev.open_mod(cur_m.id)
      on_draw(); return
    end
    return
  end

  -- ---- M42 Lenses, SD Browser & Diagnostics (opened via Main Menu or Fn U+L) ----
  if screen == 'm42' then
    if ev.menu or ev.info then screen = m42_cfg.ret_scr or 'menu'; m42_cfg.ret_scr = nil; built_screen = nil; on_draw(); return end
    if ev.down then
      m42_cfg.row = (m42_cfg.row >= #m42_lenses) and 1 or (m42_cfg.row + 1)
      m42_idx = m42_cfg.row
      on_draw(); return
    end
    if ev.up then
      m42_cfg.row = (m42_cfg.row <= 1) and #m42_lenses or (m42_cfg.row - 1)
      m42_idx = m42_cfg.row
      on_draw(); return
    end
    local l = m42_lenses[m42_idx]
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) then
      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1
      l.stop_i = math.max(l.min_i, math.min(#l.stops, l.stop_i + d))
      m42_cfg.sync_companion_ev()
      on_draw(); return
    end
    if ev.rear_dial and ev.rear_dial ~= 0 then
      local d = (ev.rear_dial < 0) and -1 or 1
      m42_cfg.set_ev_bias(l, d)
      m42_cfg.sync_companion_ev()
      on_draw(); return
    end
    if ev.green then
      m42_cfg.set_ev_bias(l, 0)
      m42_cfg.sync_companion_ev()
      on_draw(); return
    end
    if ev.ok then save_m42_state(); recipes.save_state(); m42_cfg.sync_companion_ev(true); screen = 'info'; on_draw(); return end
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
  if screen == 'diag' then
    if ev.left  then hw_tools.ret_scr = 'diag'; screen = 'switch_test'; on_draw(); return end
    if ev.right then mem_gc_msg = ''; screen = 'mem_stats'; on_draw(); return end
    if ev.up    then
      local sdi = cam.sd_info()
      if not (sdi and sdi.mounted) then
        hw_tools.backup_msg = 'Diag Dump refused: no SD card!'
      elseif sdi.write_protected then
        hw_tools.backup_msg = 'Diag Dump refused: SD write-protected!'
      else
        local ok, res = cam.dump_diag('C:\\DIAG.TXT')
        if ok then
          hw_tools.backup_msg = string.format('Diag Dump OK: %d B -> C:\\DIAG.TXT', tonumber(res) or 0)
        else
          hw_tools.backup_msg = 'Diag Dump ERR: ' .. tostring(res)
        end
      end
      on_draw(); return
    end
    if ev.down  then
      local bs = chrome.battery_status(true)
      local sdi = cam.sd_info()
      if not bs.ok_write then
        hw_tools.backup_msg = 'Backup refused: low battery!'
      elseif sdi and sdi.write_protected then
        hw_tools.backup_msg = 'Backup refused: SD write-protected!'
      else
        local ok, res = cam.backup_per_unit()
        if ok and type(res) == 'table' then
          hw_tools.backup_msg = string.format('NOR Backup OK: %dKB (PU1:%08X PU2:%08X)',
            (res.total_bytes or 0) // 1024, res.crc_pu1 or 0, res.crc_pu2 or 0)
        else
          hw_tools.backup_msg = 'Backup ERR: ' .. tostring(res)
        end
      end
      on_draw(); return
    end
    if ev.menu or ev.info or ev.ok then hw_tools.backup_msg = ''; screen = 'menu'; on_draw(); return end
    return
  end
  if screen == 'switch_test' then
    if ev.menu then screen = hw_tools.ret_scr or 'diag'; on_draw(); return end
    if ev.green then hw_tools.fdl_acc = 0; hw_tools.rdl_acc = 0 end
    if ev.front_dial and ev.front_dial ~= 0 then hw_tools.fdl_acc = hw_tools.fdl_acc + ev.front_dial end
    if ev.rear_dial and ev.rear_dial ~= 0 then hw_tools.rdl_acc = hw_tools.rdl_acc + ev.rear_dial end
    on_draw(); return
  end
  if screen == 'mem_stats' then
    if ev.left then screen = 'diag'; on_draw(); return end
    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end
    if ev.green then
      local before = (cam.mem_info().lua_bytes or 0)
      collectgarbage('collect')
      local after = (cam.mem_info().lua_bytes or 0)
      local freed = math.max(0, before - after)
      mem_gc_msg = 'GC freed ' .. fmt_bytes(freed)
      on_draw(); return
    end
    if ev.ok then mem_gc_msg = ''; on_draw(); return end
    return
  end

  -- ---- Authentic Pentax K10D Mode Switches (Fn / MENU / INFO) ----
  if ev.fn then
    if screen == 'fn' then
      screen = 'info'
    else
      fn_sel = 'right'
      built_screen = nil
      screen = 'fn'
    end
    on_draw(); return
  end
  if ev.menu then
    screen = (screen == 'menu') and 'info' or 'menu'; on_draw(); return
  end
  if ev.info then
    -- Stock K10D INFO toggle: on Shooting Status ('info') with LCD on, INFO turns the rear screen OFF;
    -- from any other screen, INFO returns to Shooting Status.
    if screen == 'info' then
      LCD_T.sleep()
      return
    end
    screen = 'info'; built_screen = nil; on_draw(); return
  end

  -- ---- Status / Shooting Info Controls ----
  if screen == 'info' then
    if ev.raw then
      -- Dedicated physical RAW button: toggles File Format (JPEG -> RAW -> RAW+JPEG)
      step_item(tabs[1].items[1], 1)
      local ff = tabs[1].items[1].vals[get_item_idx(tabs[1].items[1])]
      local rf = tabs[1].items[2].vals[get_item_idx(tabs[1].items[2])]
      last_shot_msg = 'File Format: ' .. ff .. ((ff ~= 'JPEG') and (' (' .. rf .. ')') or '')
      last_shot_ttl = 30
      cam.sync_companion()
      on_draw(); return
    end
    if ev.ael then
      ae_locked = not ae_locked
      on_draw(); return
    end
    if ev.green then
      ev_steps = 0; ae_locked = false
      m42_cfg.sync_companion_ev(true)
      on_draw(); return
    end
    if ev.erase then
      -- ERASE is unused in Shooting mode -> run user-configurable shortcut (default: Film Recipes!)
      run_custom_action(keymap_action('shoot_erase')); return
    end
    if ev.ok then
      recipes.open_picker('info', recipe_idx); on_draw(); return
    end
    if ev.shutter_half then on_draw(); return end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local hs_now = cam.hw_sensors and cam.hw_sensors() or nil
      local is_smart = hs_now and (hs_now.smart_lens == true or ((hs_now.lens_id or 0) ~= 0))
      if is_smart then
        -- Smart electronic K-mount lens attached: Companion MCU owns both Front & Rear E-Dials
        -- natively (shutter speed / smart-lens aperture / EV comp per Mode Dial & Custom E-Dial).
        -- Never mutate virtual M42 aperture or fake ev_steps; just refresh live Companion HUD!
        m42_cfg._info_sig = ''
        on_draw(); return
      end
      if ev.xvav_held then
        -- Physical +/- EV Compensation button held: either E-Dial adjusts user EV comp ONLY (never F-stop!)
        local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
        ev_steps = math.max(-6, math.min(6, ev_steps + d))
        m42_cfg.sync_companion_ev(true)
        on_draw(); return
      end
      if ev.rear_dial and ev.rear_dial ~= 0 then
        -- Physical Rear E-Dial (under thumb, K10D native aperture dial in M/Av):
        -- adjusts M42 F-stop ONLY (CW = stop down toward f/16, CCW = open up toward f/1.4)
        -- and pushes automatic Natural-Bright-Matte II offset to Companion.
        local d = (ev.rear_dial < 0) and -1 or 1
        local l = m42_lenses[m42_idx]
        l.stop_i = math.max(l.min_i, math.min(#l.stops, l.stop_i + d))
        m42_cfg.sync_companion_ev(true)
        on_draw(); return
      end
      if ev.front_dial and ev.front_dial ~= 0 then
        -- Physical Front E-Dial (under index finger): owned natively by Companion MCU (Tv in M/Tv/TAv,
        -- program shift in P, etc.). Never mutate ev_steps or F-stop here; just refresh live HUD!
        m42_cfg._info_sig = ''
        on_draw(); return
      end
    end
    if ev.lever then on_draw(); return end
    return
  end

  -- ---- Fn Quick Menu Controls (4-Way Compass + U+L Lens, U+R Film, D+L Crop/Desq) ----
  if screen == 'fn' then
    -- Direct diagonal chords: U+L -> Lens Picker, U+R -> 3-Col Film Picker, D+L -> Crop/Desqueeze!
    if ev.up and ev.left then
      fn_sel = 'ul'; m42_cfg.row = m42_idx; m42_cfg.ret_scr = 'fn'
      screen = 'm42'; built_screen = nil; on_draw(); return
    end
    if ev.up and ev.right then
      fn_sel = 'ur'; recipes.open_picker('fn', recipe_idx); on_draw(); return
    end
    if ev.down and ev.left then
      fn_sel = 'dl'; screen = 'crop_pick'; built_screen = nil; on_draw(); return
    end
    if ev.down and ev.right then
      fn_sel = 'dr'; penth4x.scan(); penth4x._cfg.msg = ''; screen = 'programs'; built_screen = nil; on_draw(); return
    end
    -- 2-step D-pad chain also works effortlessly (UP->L=Lens, UP->R=Film, DOWN->L=Crop/Desq, DOWN->R=Phase AF):
    if ev.up then
      if fn_sel == 'up' then screen = 'drive_pick'; built_screen = nil
      elseif fn_sel == 'dl' then fn_sel = 'left'
      elseif fn_sel == 'dr' then fn_sel = 'right'
      else fn_sel = 'up' end
      on_draw(); return
    end
    if ev.down then
      if fn_sel == 'ul' then fn_sel = 'left'
      elseif fn_sel == 'ur' then fn_sel = 'right'
      elseif fn_sel == 'down' then screen = 'flash_pick'; built_screen = nil
      else fn_sel = 'down' end
      on_draw(); return
    end
    if ev.left then
      if fn_sel == 'up' then fn_sel = 'ul'
      elseif fn_sel == 'ur' then fn_sel = 'up'
      elseif fn_sel == 'ul' then
        m42_cfg.row = m42_idx; m42_cfg.ret_scr = 'fn'; screen = 'm42'; built_screen = nil
      elseif fn_sel == 'down' then fn_sel = 'dl'
      elseif fn_sel == 'dr' then fn_sel = 'down'
      elseif fn_sel == 'dl' then
        screen = 'crop_pick'; built_screen = nil
      else fn_sel = 'left' end
      on_draw(); return
    end
    if ev.right then
      if fn_sel == 'up' then fn_sel = 'ur'
      elseif fn_sel == 'ul' then fn_sel = 'up'
      elseif fn_sel == 'ur' then
        recipes.open_picker('fn', recipe_idx)
      elseif fn_sel == 'down' then fn_sel = 'dr'
      elseif fn_sel == 'dr' then
        penth4x.scan(); penth4x._cfg.msg = ''; screen = 'programs'; built_screen = nil
      elseif fn_sel == 'dl' then fn_sel = 'down'
      else fn_sel = 'right' end
      on_draw(); return
    end
    if ev.ok then
      if fn_sel == 'ul' then
        m42_cfg.row = m42_idx; m42_cfg.ret_scr = 'fn'; screen = 'm42'; built_screen = nil; on_draw(); return
      elseif fn_sel == 'ur' then
        recipes.open_picker('fn', recipe_idx); on_draw(); return
      elseif fn_sel == 'dl' then
        screen = 'crop_pick'; built_screen = nil; on_draw(); return
      elseif fn_sel == 'dr' then
        penth4x.scan(); penth4x._cfg.msg = ''; screen = 'programs'; built_screen = nil; on_draw(); return
      end
      local sub = fn_items[fn_sel].sub
      if sub then screen = sub; on_draw(); return end
    end
    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      if fn_sel == 'ul' then
        m42_idx = ((m42_idx - 1 + d) % #m42_lenses) + 1
        m42_cfg.row = m42_idx
        m42_cfg.sync_companion_ev(true)
        on_draw(); return
      elseif fn_sel == 'ur' then
        recipes.open_picker('fn', recipe_idx); on_draw(); return
      elseif fn_sel == 'dl' then
        local nxt = ((fn_items.ext.crop_get() - 1 + d) % 10) + 1
        fn_items.ext.crop_set(nxt, true)
        on_draw(); return
      end
      step_item(fn_items[fn_sel], d)
      if fn_sel == 'right' then apply_iso_to_hw() end
      cam.sync_companion(); on_draw()
    end
    return
  end

  -- ---- Multi-Page Main 4-Tab Menu Controls ----
  if screen ~= 'menu' then return end
  local items = tabs[tab_idx].items
  -- Unused-in-Menu shortcuts (RAW / ERASE / AE-L / GREEN reset highlighted setting)
  if ev.raw   then run_custom_action(keymap_action('menu_raw')); return end
  if ev.erase then run_custom_action(keymap_action('menu_erase')); return end
  if ev.ael   then screen = 'diag'; on_draw(); return end
  if ev.green then
    local it = items[row_idx]
    if it and it.sid then
      local def_v = (it.sid == 0x98) and 7 or 0
      cam.setting_set(it.sid, def_v)
      if it.sid == 0x98 then cam.set_lcd_brightness(def_v) end
      built_screen = nil; on_draw()
    end
    return
  end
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
    elseif act == 'compare_2up' then
      load_shot_log(); pz.cmp_a = 1; pz.cmp_b = math.min(2, math.max(1, #shot_lines))
      pz.cmp_side = 1; pz.cmp_key = ''; screen = 'compare_2up'; on_draw(); return
    elseif act == 'slideshow' then
      load_shot_log(); pz.ss_idx = 1; pz.ss_paused = false; pz.ss_tick = 0
      slideshow_load_current(); screen = 'slideshow'; on_draw(); return
    elseif act == 'sr_focal' then
      local raw_fl = (cam.setting_get(0x63) or 12) + 1
      sr_fl.idx = math.max(1, math.min(#sr_fl.list, raw_fl))
      sr_fl.msg = ''; screen = 'sr_focal'; on_draw(); return
    elseif act == 'switch_test' then
      hw_tools.ret_scr = 'menu'; screen = 'switch_test'; on_draw(); return
    elseif act == 'liveview' then
      if not liveview.open('menu') then
        items[row_idx].vals = { string.sub(liveview.msg or 'Err', 1, 18) }
        on_draw()
      end
      return
    elseif act == 'preview' or act == 'lut' or act == 'm42' or act == 'about'
        or act == 'diag' or act == 'mem_stats' or act == 'af_points' or act == 'image_tone'
        or act == 'aeb_cfg' or act == 'interval_cfg' then
      if act == 'preview' then capture_digital_preview(false) end
      if act == 'mem_stats' then mem_gc_msg = '' end
      if act == 'diag' then hw_tools.backup_msg = '' end
      if act == 'm42' then m42_cfg.row = m42_idx; m42_cfg.ret_scr = 'menu' end
      if act == 'lut' then recipes.open_picker('menu', recipe_idx); on_draw(); return end
      screen = act; on_draw(); return
    elseif act == 'sd' then
      scan_sd_scripts(); sd_msg = ''; screen = 'sd'; on_draw(); return
    elseif act == 'memory_cfg' then
      mem_state.msg = ''; screen = 'memory_cfg'; on_draw(); return
    elseif act == 'af_adjust' then
      af_adj.msg = ''; screen = 'af_adjust'; on_draw(); return
    elseif act == 'btn_cfg' then
      keymap_cfg.msg = ''; screen = 'btn_cfg'; on_draw(); return
    elseif act == 'play_filter' then
      load_shot_log(); pfilt.msg = ''; screen = 'play_filter'; on_draw(); return
    elseif act == 'raw_dev' then
      load_shot_log(); rdev.open(); screen = 'raw_dev'; on_draw(); return
    elseif act == 'datetime' then
      local rt = cam.rtc_table()
      dt_edit.year   = (rt.year and rt.year >= 2006) and rt.year or 2026
      dt_edit.month  = (rt.month and rt.month >= 1) and rt.month or 1
      dt_edit.day    = (rt.day and rt.day >= 1) and rt.day or 1
      dt_edit.hour   = rt.hour or 0
      dt_edit.minute = rt.minute or 0
      dt_edit.field  = 1; dt_edit.msg = ''
      screen = 'datetime'; on_draw(); return
    elseif act == 'world_time' then
      world_state.row = 1; screen = 'world_time'; on_draw(); return
    elseif act == 'setup_wiz' then
      setup_wiz.open(false); screen = 'setup_wiz'; on_draw(); return
    elseif act == 'format_sd' then
      fmt_confirm = false; fmt_msg = ''; screen = 'format_sd'; on_draw(); return
    elseif act == 'reset_cfg' then
      reset_confirm = false; reset_msg = ''; screen = 'reset_cfg'; on_draw(); return
    elseif act == 'dust_removal' then
      dust_confirm = false; dust_msg = ''; screen = 'dust_removal'; on_draw(); return
    elseif act == 'boot_unlock' then
      dt_edit.boot.confirm = false; dt_edit.boot.msg = ''; screen = 'boot_unlock'; on_draw(); return
    elseif act == 'save_nv' then
      local bs = chrome.battery_status(true)
      if not bs.ok_write then
        items[row_idx].vals = { 'Low Battery!' }
        on_draw(); return
      end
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
  idle_ticks = 0
  if scr then screen = scr end
  if t and t >= 1 and t <= #tabs then tab_idx = t end
  if r and r >= 1 and r <= #tabs[tab_idx].items then row_idx = r end
  LCD_T.wake()
  ui.clear()
  on_draw()
  return screen
end

function ui_hud_state()
  local l = m42_lenses[m42_idx] or m42_lenses[1]
  local ae = cam.ae_info and cam.ae_info() or {}
  local tel = cam.telemetry and cam.telemetry() or {}
  local is_smart = (ae.smart_lens == true) or ((ae.lens_id or 0) ~= 0)
  local fstop_str = l and l.stops[l.stop_i] or ''
  if is_smart then
    local sf = m42_cfg.format_fnum and m42_cfg.format_fnum(ae.fnum_x10) or nil
    fstop_str = sf or '--'
  end
  return {
    screen = screen,
    msg = last_shot_msg or '',
    aspect = (tabs[1] and tabs[1].items[15] and tabs[1].items[15].idx) or 1,
    desq = lab.desq_i or 1,
    recipe = recipe_idx or 1,
    smart_lens = is_smart,
    fnum_x10 = ae.fnum_x10 or 0,
    fstop = fstop_str,
    m42_fstop = l and l.stops[l.stop_i] or '',
    focal_mm = is_smart and (ae.lens_focal_mm or 0) or (tonumber(string.match((l and l.fl) or '58mm', '(%d+)')) or 58),
    mode_name = tel.mode_name or '?',
    ev_steps = ev_steps or 0,
  }
end

-- Instant C-level LVGL splash is already on screen before Lua even compiled.
-- Only redraw splash in Lua if the user placed a custom C:\SPLASH.BMP on SD;
-- otherwise load SD profiles cleanly and transition directly into Info / Setup!
if not (cam.input_health and cam.input_health().safe_mode) then
  local bm = cam.boot_root_mask and cam.boot_root_mask() or nil
  local function has(bit) return (bm == nil) or ((bm & bit) ~= 0) end
  if has(0x0004) and cam.load_bmp_layer_a('C:\\SPLASH.BMP') then
    splash_has_bmp = true
    splash_step = 2; draw_splash()
  end
  if has(0x0019) then load_m42_state() end
  if has(0x0020) then load_af_adj() end
  if has(0x0040) then load_memory_cfg() end
  if has(0x0080) then load_keymap_cfg() end
  if has(0x0100) then load_lab_lut() else sync_custom_recipe() end
  if has(0x2E00) then load_recipe_state() end
  if has(0x0400) and cam.dark_cal_load then cam.dark_cal_load() end
  if has(0x5000) then load_shot_log(true) end
  m42_cfg.sync_companion_ev(true)
  if splash_has_bmp then
    splash_step = 4; draw_splash()
  end
end
local rt_boot = cam.rtc_table()
if rt_boot and rt_boot.rtc_cleared then
  -- Slice #53: Avoid nagging Language/Date/Time after reflashing!
  -- 1. Try restoring C:\PENTH4X\CLOCK.TXT automatically (zero wizard!).
  -- 2. Otherwise if NOR already has first_run_a, skip Language/City and jump straight to Step 3 (Clock).
  local bm = cam.boot_root_mask and cam.boot_root_mask() or nil
  if ((bm == nil) or ((bm & 0x0400) ~= 0)) and setup_wiz.try_restore_clock_sd() then
    screen = 'info'
  else
    setup_wiz.open(true, rt_boot.first_run_a and 3 or 1)
    screen = 'setup_wiz'
  end
else
  screen = 'info'
end
if screen == 'setup_wiz' then
  LCD_T.wake()
  on_draw()
elseif cam.lcd_is_on() then
  on_draw()
end
