-- Pentax K10D Authentic 4-Tab Multi-Page Main Menu + Set-up/System Sub-Screens + M42 Lenses
-- All screens share 05_theme.lua chrome, palette, scrollbar, and i18n strings.

local MENU_PAGE_SIZE = 5
local menu_built_page = 0

local tabs = {
  {
    key = 'rec', name = 'Rec Mode', short = 'REC', accent = T.rec,
    items = {
      { name = 'File Format',         sid = 0x51, vals = {'JPEG', 'RAW', 'RAW+JPEG'}, idx = 1, offset = 0 },
      { name = 'RAW File Format',     sid = 0x5b, vals = {'PEF', 'DNG'}, idx = 2, offset = 0 },
      { name = 'Recorded Pixels',     sid = 0x52, vals = {'10M (3872x2592)', '6M (3008x2000)', '2M (1824x1216)'}, idx = 1, offset = 0 },
      { name = 'Quality Level',       sid = 0x53, vals = {'*** Best', '** Better', '* Good'}, idx = 1, offset = 0 },
      { name = 'Color Space',         sid = 0x54, vals = {'sRGB', 'AdobeRGB'}, idx = 1, offset = 0 },
      { name = 'Image Tone',          sid = 0x55, vals = {'Bright', 'Natural'}, idx = 2, offset = 0 },
      { name = 'Image Tone & Tune',   action = 'image_tone',   vals = {'Sat/Sharp/Con ->'}, idx = 1 },
      { name = 'SAFOX AF Point',      action = 'af_points',    vals = {'11-Pt Diagram ->'}, idx = 1 },
      { name = 'Exposure Bracketing', action = 'aeb_cfg',      vals = {'AEB Setup ->'}, idx = 1 },
      { name = 'Interval Shooting',   action = 'interval_cfg', vals = {'Timelapse ->'}, idx = 1 },
      { name = 'Shake Reduction',     sid = 0x62, vals = {'Off', 'On (In-Body)'}, idx = 2, offset = 0 },
      { name = 'Film Recipes & LUT',  action = 'lut',     vals = {'Open ->'}, idx = 1 },
      { name = 'M42 Manual Lenses',   action = 'm42',     vals = {'Configure ->'}, idx = 1 },
      { name = 'Digital Preview',     action = 'preview', vals = {'Open ->'}, idx = 1 },
      { name = 'Aspect Ratio',        aspect = true, vals = {'3:2 Full', '4:3 Medium', '4:5 Portrait', '1:1 Square', '16:9 Cinema', '65:24 XPan'}, idx = 1 },
      { name = 'B&W Lens Filter',     bw_shoot = true, vals = {'Off', 'Yellow #8', 'Orange #21', 'Red #25', 'Green #11', 'Blue #47'}, idx = 1 },
      { name = 'High-ISO NR',         nr_cfg = true, vals = {'Auto (ISO>=1600)', 'Off', '4-Pass Fast', '16-Pass Col-4'}, idx = 1 },
      { name = 'Anamorphic De-Squeeze', desq_shoot = true, vals = {'1.00x (Off)', '1.33x', '1.50x', '1.80x', '2.00x Scope'}, idx = 1 },
    }
  },
  {
    key = 'play', name = 'Playback', short = 'PLAY', accent = T.play,
    items = {
      { name = 'DCIM Photo Gallery',  action = 'shots',      vals = {'Open ->'}, idx = 1 },
      { name = '4-Up Index Grid',     action = 'thumb_grid',  vals = {'Open Grid ->'}, idx = 1 },
      { name = 'Compare 2-Up',        action = 'compare_2up', vals = {'Side-by-Side ->'}, idx = 1 },
      { name = 'RAW Develop',         action = 'raw_dev',     vals = {'Develop RAW ->'}, idx = 1 },
      { name = 'Digital Filter',      action = 'play_filter', vals = {'Apply Filter ->'}, idx = 1 },
      { name = 'Slideshow',           action = 'slideshow',   vals = {'Start ->'}, idx = 1 },
      { name = 'Instant Review',      sid = 0x70, vals = {'1 sec', '3 sec', '5 sec', 'Off'}, idx = 1, offset = 0 },
      { name = 'Histogram Display',   sid = 0x71, vals = {'Off', 'Brightness', 'RGB'}, idx = 2, offset = 0 },
      { name = 'Bright/Dark Area',    sid = 0x72, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Auto Image Rotation', sid = 0xc9, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Slideshow Interval',  sid = 0x7f, vals = {'3 sec', '5 sec', '10 sec', '30 sec'}, idx = 1, offset = 0 },
      { name = 'Quick Zoom',          sid = 0x7e, vals = {'Off', '4x', '8x', '12x', '20x'}, idx = 2, offset = 0 },
      { name = '2x2 Contact Sheet',   action = 'contact_sheet', vals = {'Build 2x2 JPG ->'}, idx = 1 },
      { name = 'Film Roll Journal',   action = 'roll_log',      vals = {'SHOTLOG.TXT ->'}, idx = 1 },
      { name = '4-Look Film Proof',   action = 'proof_sheet',   vals = {'Color+BW Proof ->', 'BW 4-Filter ->'}, idx = 1 },
    }
  },
  {
    key = 'setup', name = 'Set-up', short = 'SETUP', accent = T.setup,
    items = {
      { name = 'LCD Brightness',      sid = 0x98, vals = {'-7','-6','-5','-4','-3','-2','-1','0','+1','+2','+3','+4','+5','+6','+7'}, idx = 8, offset = 0 },
      { name = 'USB Connection',      usb = true, vals = {'CDC Serial (REPL)', 'Mass Storage (SD)', 'Off'}, idx = 1 },
      { name = 'Date Adjustment',     action = 'datetime',     vals = {'Set Date ->'}, idx = 1 },
      { name = 'World Time',          action = 'world_time',   vals = {'Home / Dest ->'}, idx = 1 },
      { name = 'Language',            sid = 0xa9, vals = {'English','Francais','Deutsch','Espanol','Portugues','Italiano','Japanese'}, idx = 1, offset = 0 },
      { name = 'Initial Setup',       action = 'setup_wiz',    vals = {'Wizard ->'}, idx = 1 },
      { name = 'Beep / Sound',        sid = 0x90, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Auto Power Off',      sid = 0x9d, vals = {'1 min', '3 min', '5 min', '10 min', '30 min', 'Off'}, idx = 2, offset = 0 },
      { name = 'Memory (Power-Off)',  action = 'memory_cfg',   vals = {'Checklist ->'}, idx = 1 },
      { name = 'Video Out',           sid = 0xaa, vals = {'NTSC', 'PAL'}, idx = 1, offset = 0 },
      { name = 'Dust Removal',        action = 'dust_removal', vals = {'Sensor Shake ->'}, idx = 1 },
      { name = 'Format SD Card',      action = 'format_sd',    vals = {'Format Card ->'}, idx = 1 },
      { name = 'Reset All Settings',  action = 'reset_cfg',    vals = {'Factory Reset ->'}, idx = 1 },
      { name = 'SD Lua Scripts',      action = 'sd',           vals = {'Browse C:\\ ->'}, idx = 1 },
      { name = 'Hardware Diagnostics',action = 'diag',         vals = {'MMIO / Bus ->'}, idx = 1 },
      { name = 'Switch Test',         action = 'switch_test',  vals = {'Live Keys ->'}, idx = 1 },
      { name = 'Memory Stats',        action = 'mem_stats',    vals = {'RAM / Pools ->'}, idx = 1 },
      { name = 'Firmware & About',    action = 'about',        vals = {'System Info ->'}, idx = 1 },
      { name = 'Bootloader Unlock',   action = 'boot_unlock',  vals = {'Rev 10 Rescue ->'}, idx = 1 },
    }
  },
  {
    key = 'custom', name = 'Custom Setting', short = 'C-FN', accent = T.custom,
    items = {
      { name = 'EV Steps',            sid = 0xb2, vals = {'1/2 EV', '1/3 EV'}, idx = 2, offset = 0 },
      { name = 'Sensitivity Steps',   sid = 0xb3, vals = {'1 EV', 'As EV Steps'}, idx = 2, offset = 0 },
      { name = 'Bracket Order',       sid = 0xb4, vals = {'0 - +', '- 0 +', '+ 0 -'}, idx = 1, offset = 0 },
      { name = 'Auto EV Comp',        sid = 0xb5, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'Link AE & AF Point',  sid = 0xb6, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'AE-L with AF Lock',   sid = 0xbc, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'Flash in Wireless',   sid = 0xbf, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'Focus Confirm (MF)',  sid = 0xc4, vals = {'Off', 'On (SAFOX)'}, idx = 2, offset = 0 },
      { name = 'Catch-in Focus',      sid = 0xc5, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'Using Aperture Ring', sid = 0xd2, vals = {'Prohibited', 'Permitted'}, idx = 2, offset = 0 },
      { name = 'Preview Method',      sid = 0xcc, vals = {'Optical', 'Digital'}, idx = 2, offset = 0 },
      { name = 'SR Focal Length',     action = 'sr_focal',  vals = {'Input mm ->'}, idx = 1 },
      { name = 'AF Micro-Adjust',     action = 'af_adjust', vals = {'Lens Trim ->'}, idx = 1 },
      { name = 'Custom Buttons',      action = 'btn_cfg',   vals = {'Unused Keys ->'}, idx = 1 },
      { name = 'Save Settings',       action = 'save_nv',   vals = {'Save ->'}, idx = 1 },
    }
  }
}

-- System sub-screen state
local dt_edit = { year = 2026, month = 1, day = 1, hour = 12, minute = 0, field = 1, msg = '' }
local fmt_confirm = false
local fmt_msg = ''
local reset_confirm = false
local reset_msg = ''
local dust_confirm = false
local dust_msg = ''

-- Stock-backed 71-city World Time (CameraSettingsStore 0x96, 0xa5..0xa8 + ROM 0x1001c2f4 / DAT_105a8eb0)
local world_state = { row = 1, msg = '' }
function world_state.fmt_utc(utc_sec, dst)
  local s = (utc_sec or 0) + (dst and 3600 or 0)
  local sign = (s >= 0) and '+' or '-'
  local a = math.abs(s)
  local h = a // 3600
  local m = (a % 3600) // 60
  if m == 0 then return string.format('UTC%s%d', sign, h) end
  return string.format('UTC%s%d:%02d', sign, h, m)
end
function world_state.city_idx(sid, def_idx)
  local v = cam.setting_get(sid)
  if not v or v < 0 or v > 70 then return def_idx end
  return v
end
function world_state.step_city(sid, delta)
  local cur = world_state.city_idx(sid, 0)
  local nxt = (cur + delta) % 71
  cam.setting_set(sid, nxt)
  cam.rtc_hw_sync()
  return nxt
end

-- Cleared-RTC / First-Run Initial Setup Wizard (Language -> Hometown Timezone -> Date & Time)
-- Packed into a single table local to respect Lua 5.4's 200-local chunk limit.
local setup_wiz = {
  step = 1, from_boot = false, tz_row = 1,
  langs = {'English','Francais','Deutsch','Espanol','Portugues','Italiano','Japanese'},
  msg = '',
}
function setup_wiz.save_clock_sd(y, mo, da, hr, mi)
  if cam.write_sd_file then
    pcall(cam.write_sd_file, 'C:\\PENTH4X\\CLOCK.TXT', string.format('%04d-%02d-%02d %02d:%02d\n', y, mo, da, hr, mi))
  end
end
function setup_wiz.try_restore_clock_sd()
  if not cam.read_sd_file then return false end
  local s = cam.read_sd_file('C:\\PENTH4X\\CLOCK.TXT')
  if not s then return false end
  local y, mo, da, hr, mi = string.match(s, '(%d%d%d%d)%-(%d%d)%-(%d%d)%s+(%d%d):(%d%d)')
  y, mo, da, hr, mi = tonumber(y), tonumber(mo), tonumber(da), tonumber(hr), tonumber(mi)
  if y and y >= 2006 and y <= 2099 and mo and mo >= 1 and mo <= 12 and da and da >= 1 and da <= 31 and hr and hr <= 23 and mi and mi <= 59 then
    return cam.rtc_set(y, mo, da, hr, mi, 0) and true or false
  end
  return false
end
function setup_wiz.open(from_boot, start_step)
  setup_wiz.step = start_step or 1
  setup_wiz.from_boot = from_boot and true or false
  setup_wiz.tz_row = 1
  setup_wiz.msg = ''
  local rt = cam.rtc_table()
  local yr = (rt and rt.year and rt.year > 2006) and rt.year or 2026
  dt_edit.year   = yr
  dt_edit.month  = (rt and rt.month and rt.month >= 1 and rt.month <= 12) and rt.month or 1
  dt_edit.day    = (rt and rt.day and rt.day >= 1 and rt.day <= 31) and rt.day or 1
  dt_edit.hour   = (rt and rt.year and rt.year > 2006 and rt.hour) or 12
  dt_edit.minute = (rt and rt.year and rt.year > 2006 and rt.minute) or 0
  dt_edit.field  = 1
  dt_edit.msg    = ''
end
function setup_wiz.draw()
  chrome.begin()
  local step_titles = { '1/3 LANG', '2/3 CITY', '3/3 CLOCK' }
  chrome.header('INITIAL SETUP', step_titles[setup_wiz.step] or '', T.setup, T.warn)
  chrome.body(T.setup)
  if setup_wiz.step == 1 then
    ui.label('Select camera display language:', 34, 82, T.info, 16)
    local cur = (cam.setting_get(0xa9) or 0) + 1
    if cur < 1 or cur > #setup_wiz.langs then cur = 1 end
    for i, nm in ipairs(setup_wiz.langs) do
      local y = 116 + (i - 1) * 40
      local sel = (i == cur)
      ui.box(34, y, 572, 34, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
      ui.label(nm, 52, y + 8, sel and T.white or T.text, 16)
      if sel then ui.label('SELECTED', 488, y + 9, T.sel_fg, 14) end
    end
    chrome.footer('U/D/Dial: Language  |  OK: Next (Timezone)  |  MENU: Skip')
  elseif setup_wiz.step == 2 then
    local hc_i = world_state.city_idx(0xa5, 62)
    local hdst = (cam.setting_get(0xa7) or 0) ~= 0
    local hc = cam.world_city_info(hc_i)
    ui.label('Select your hometown city & daylight saving:', 34, 86, T.info, 16)
    local rows = {
      { lbl = 'Hometown City', val = string.format('%s (%s)', hc.name, world_state.fmt_utc(hc.utc_sec, false)) },
      { lbl = 'Daylight Saving', val = hdst and 'On (+1h DST)' or 'Off' },
    }
    for i, r in ipairs(rows) do
      local y = 132 + (i - 1) * 68
      local sel = (i == setup_wiz.tz_row)
      ui.box(34, y, 572, 54, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border, 6, sel and 2 or 1)
      ui.label(r.lbl, 50, y + 17, sel and T.sel_fg or T.text, 16)
      ui.label(sel and ('< ' .. r.val .. ' >') or r.val, 260, y + 17, sel and T.white or T.value, 16)
    end
    ui.box(34, 286, 572, 82, T.card, T.border_hi, 6, 1)
    ui.label(string.format('City #%d / 71  |  Effective Offset: %s', hc_i + 1, world_state.fmt_utc(hc.utc_sec, hdst)), 50, 304, T.text, 16)
    ui.label('Tip: Use Front/Rear E-Dial to jump 5 cities at a time.', 50, 336, T.muted, 14)
    chrome.footer('U/D: Row  |  L/R/Dial: Change  |  OK: Next (Date/Time)  |  MENU: Back')
  else
    ui.label('Set current local date & time (writes hardware RTC):', 34, 82, T.info, 16)
    local fields = {
      { lbl = 'YEAR',  val = string.format('%04d', dt_edit.year),   x = 34,  w = 112 },
      { lbl = 'MONTH', val = string.format('%02d', dt_edit.month),  x = 160, w = 96 },
      { lbl = 'DAY',   val = string.format('%02d', dt_edit.day),    x = 270, w = 96 },
      { lbl = 'HOUR',  val = string.format('%02d', dt_edit.hour),   x = 396, w = 96 },
      { lbl = 'MIN',   val = string.format('%02d', dt_edit.minute), x = 506, w = 96 },
    }
    for i, f in ipairs(fields) do
      local sel = (i == dt_edit.field)
      ui.label(f.lbl, f.x + 10, 126, sel and T.value or T.muted, 14)
      ui.box(f.x, 152, f.w, 66, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 6, sel and 3 or 1)
      ui.label(f.val, f.x + 22, 174, sel and T.white or T.text, 20)
    end
    local hc = cam.world_city_info(world_state.city_idx(0xa5, 62))
    local hdst = (cam.setting_get(0xa7) or 0) ~= 0
    local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
    ui.box(34, 244, 572, 68, T.card, T.border, 6, 1)
    ui.label(string.format('%04d-%02d has %d days  |  %s (%s)',
      dt_edit.year, dt_edit.month, md, hc.name, world_state.fmt_utc(hc.utc_sec, hdst)), 48, 256, T.text, 14)
    ui.label('Press OK to save your clock and finish initial setup.', 48, 282, T.ok, 14)
    if setup_wiz.msg ~= '' then
      ui.box(34, 326, 572, 42, T.card, T.warn, 6, 1)
      ui.label(setup_wiz.msg, 48, 338, T.warn, 14)
    end
    chrome.footer('L/R: Field  |  U/D/Dial: Adjust  |  OK: Finish & Save  |  MENU: Back')
  end
  ui.render()
end
function setup_wiz.handle(ev)
  if setup_wiz.step == 1 then
    if ev.menu then
      screen = setup_wiz.from_boot and 'info' or 'menu'; on_draw(); return
    end
    if ev.up or ev.down or ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local d = (ev.up or ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1
      local n = #setup_wiz.langs
      local cur = (cam.setting_get(0xa9) or 0)
      local nxt = (cur + d) % n
      cam.setting_set(0xa9, nxt)
      built_screen = nil
      on_draw(); return
    end
    if ev.ok then setup_wiz.step = 2; on_draw(); return end
    return
  elseif setup_wiz.step == 2 then
    if ev.menu then setup_wiz.step = 1; on_draw(); return end
    if ev.up or ev.down then setup_wiz.tz_row = (setup_wiz.tz_row == 1) and 2 or 1; on_draw(); return end
    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then
      local big = (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0)
      local neg = ev.left or (ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)
      local d = (neg and -1 or 1) * (big and 5 or 1)
      if setup_wiz.tz_row == 1 then
        world_state.step_city(0xa5, d)
      else
        local cur = (cam.setting_get(0xa7) or 0) ~= 0
        cam.setting_set(0xa7, cur and 0 or 1)
        cam.rtc_hw_sync()
      end
      on_draw(); return
    end
    if ev.ok then setup_wiz.step = 3; on_draw(); return end
    return
  else
    if ev.menu then setup_wiz.step = 2; on_draw(); return end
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
      local ok = cam.rtc_set(dt_edit.year, dt_edit.month, dt_edit.day, dt_edit.hour, dt_edit.minute, 0)
      if ok then
        setup_wiz.save_clock_sd(dt_edit.year, dt_edit.month, dt_edit.day, dt_edit.hour, dt_edit.minute)
        local bs = chrome.battery_status(true)
        if bs.ok_write then cam.settings_save() end
        screen = setup_wiz.from_boot and 'info' or 'menu'
        built_screen = nil; on_draw(); return
      else
        setup_wiz.msg = 'RTC save failed - try again'
        on_draw(); return
      end
    end
    return
  end
end

local function get_item_idx(it)
  if it.usb then
    local m = cam.usb_mode()
    if m == 'cdc' then return 1 elseif m == 'msc' then return 2 else return 3 end
  end
  if it.iso_ext then
    return it.idx
  end
  if it.desq_shoot then
    return (lab and lab.desq_i) or it.idx or 1
  end
  if it.sid then
    local raw = cam.setting_get(it.sid)
    if raw then
      local v = (raw - (it.offset or 0)) + 1
      if v >= 1 and v <= #it.vals then return v end
    end
  end
  return it.idx
end

local function step_item(it, delta)
  local n = #it.vals
  local cur = get_item_idx(it)
  local nxt = ((cur - 1 + delta) % n) + 1
  it.idx = nxt
  if it.usb then
    cam.usb_mode(nxt == 1 and 'cdc' or (nxt == 2 and 'msc' or 'off'))
    return
  end
  if it.iso_ext then
    -- Keep stock NOR sid 0x0f (0=AUTO, 1..5=100..1600) valid for stock 1.31 compatibility
    local stock_map = { 0, 1, 1, 2, 3, 4, 5, 5, 5, 5 }
    if it.sid then cam.setting_set(it.sid, stock_map[nxt] or 0) end
    if on_aspect_changed then on_aspect_changed() end
    return
  end
  if it.desq_shoot then
    if lab then lab.desq_i = nxt end
    if m42_cfg and m42_cfg.sync_from_desq then m42_cfg.sync_from_desq() end
    if nxt > 1 and tabs[1] and tabs[1].items[15] then tabs[1].items[15].idx = 1 end
    if save_m42_state then save_m42_state(true) end
    if on_aspect_changed then on_aspect_changed() end
    return
  end
  if it.aspect or it.bw_shoot or it.nr_cfg then
    if it.aspect and nxt > 1 and lab then
      lab.desq_i = 1
      if m42_cfg and m42_cfg.sync_from_desq then m42_cfg.sync_from_desq() end
    end
    if on_aspect_changed then on_aspect_changed() end
    return
  end
  if it.sid then
    local val = (nxt - 1) + (it.offset or 0)
    cam.setting_set(it.sid, val)
    if it.sid == 0x98 then cam.set_lcd_brightness(val) end
    if it.sid == 0xa9 then built_screen = nil end -- force full redraw for live i18n switch!
    if it.sid >= 0xb1 and it.sid <= 0xd7 then cam.sync_companion() end
  end
end

-- ---- Date & Time (Hardware RTC, in-place LVGL widget reuse) ----
local function draw_datetime()
  local now_str = cam.rtc_now()
  local vals = {
    string.format('%04d', dt_edit.year),
    string.format('%02d', dt_edit.month),
    string.format('%02d', dt_edit.day),
    string.format('%02d', dt_edit.hour),
    string.format('%02d', dt_edit.minute),
  }
  local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
  local lp = cam.calendar_is_leap(dt_edit.year) and 'Leap Year' or 'Standard Year'
  local cal_txt = string.format('%04d-%02d has %d days (%s)', dt_edit.year, dt_edit.month, md, lp)
  local msg_txt = dt_edit.msg or ''

  if built_screen == 'datetime' and dt_edit.ui then
    local u = dt_edit.ui
    if u.badge_lbl and u.badge_txt ~= now_str then
      ui.set_text(u.badge_lbl, now_str); u.badge_txt = now_str
    end
    for i = 1, 5 do
      local f = u.fields[i]
      local sel = (i == dt_edit.field)
      if f.sel ~= sel then
        ui.set_color(f.lbl, sel and T.value or T.muted)
        ui.set_box(f.box, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, sel and 3 or 1)
        ui.set_color(f.val, sel and T.white or T.text)
        f.sel = sel
      end
      if f.vtxt ~= vals[i] then
        ui.set_text(f.val, vals[i]); f.vtxt = vals[i]
      end
    end
    if u.cal_txt ~= cal_txt then
      ui.set_text(u.cal_lbl, cal_txt); u.cal_txt = cal_txt
    end
    if u.msg_txt ~= msg_txt then
      if msg_txt ~= '' then
        ui.set_box(u.msg_box, T.card, T.ok, 1)
      else
        ui.set_box(u.msg_box, T.surface, T.surface, 0)
      end
      ui.set_text(u.msg_lbl, msg_txt)
      u.msg_txt = msg_txt
    end
    ui.render()
    return
  end

  chrome.begin()
  local blbl = chrome.header('DATE & TIME', now_str, T.setup, T.info, 210)
  chrome.body(T.setup)
  local fields = {
    { lbl = 'YEAR',  x = 34,  w = 112 },
    { lbl = 'MONTH', x = 160, w = 96 },
    { lbl = 'DAY',   x = 270, w = 96 },
    { lbl = 'HOUR',  x = 396, w = 96 },
    { lbl = 'MIN',   x = 506, w = 96 },
  }
  local ufields = {}
  for i, f in ipairs(fields) do
    local sel = (i == dt_edit.field)
    local hl = ui.label(f.lbl, f.x + 10, 118, sel and T.value or T.muted, 14)
    local bx = ui.box(f.x, 144, f.w, 66, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 6, sel and 3 or 1)
    local vl = ui.label(vals[i], f.x + 22, 166, sel and T.white or T.text, 20)
    ufields[i] = { lbl = hl, box = bx, val = vl, sel = sel, vtxt = vals[i] }
  end
  ui.box(34, 236, 572, 46, T.card, T.border, 6, 1)
  local clbl = ui.label(cal_txt, 48, 250, T.info, 16)
  local mbox = ui.box(34, 298, 572, 44, (msg_txt ~= '') and T.card or T.surface, (msg_txt ~= '') and T.ok or T.surface, 6, (msg_txt ~= '') and 1 or 0)
  local mlbl = ui.label(msg_txt, 48, 312, T.ok, 14)
  chrome.footer('L/R: Field  |  U/D/Dial: Adjust  |  OK: Save  |  MENU: ' .. tr('back'))
  dt_edit.ui = {
    badge_lbl = blbl, badge_txt = now_str,
    fields = ufields,
    cal_lbl = clbl, cal_txt = cal_txt,
    msg_box = mbox, msg_lbl = mlbl, msg_txt = msg_txt,
  }
  built_screen = 'datetime'
  ui.render()
end

-- ---- World Time (Stock 71-City Table + Home/Dest + Independent DST, in-place reuse) ----
local function draw_world_time()
  local dest_on = (cam.setting_get(0x96) or 0) ~= 0
  local hc_i    = world_state.city_idx(0xa5, 62)
  local dc_i    = world_state.city_idx(0xa6, 43)
  local hdst    = (cam.setting_get(0xa7) or 0) ~= 0
  local ddst    = (cam.setting_get(0xa8) or 0) ~= 0
  local hc      = cam.world_city_info(hc_i)
  local dc      = cam.world_city_info(dc_i)
  local ac      = dest_on and dc or hc
  local adst    = hdst
  if dest_on then adst = ddst end
  local badge   = string.format('%s %s', ac.name, world_state.fmt_utc(ac.utc_sec, adst))
  local rows = {
    { lbl = 'Active Location',  val = dest_on and 'Destination' or 'Hometown' },
    { lbl = 'Hometown City',    val = string.format('%s (%s)', hc.name, world_state.fmt_utc(hc.utc_sec, false)) },
    { lbl = 'Hometown DST',     val = hdst and 'On (+1h DST)' or 'Off' },
    { lbl = 'Destination City', val = string.format('%s (%s)', dc.name, world_state.fmt_utc(dc.utc_sec, false)) },
    { lbl = 'Destination DST',  val = ddst and 'On (+1h DST)' or 'Off' },
  }
  local ht = cam.rtc_time_for_city(hc_i, hdst)
  local dt = cam.rtc_time_for_city(dc_i, ddst)
  local home_txt = string.format('%sHometown: %04d-%02d-%02d %02d:%02d  %s (%s)',
    (not dest_on) and '* ' or '  ',
    ht.year or 2006, ht.month or 1, ht.day or 1, ht.hour or 0, ht.minute or 0,
    hc.name, world_state.fmt_utc(hc.utc_sec, hdst))
  local dest_txt = string.format('%sDest:     %04d-%02d-%02d %02d:%02d  %s (%s)',
    dest_on and '* ' or '  ',
    dt.year or 2006, dt.month or 1, dt.day or 1, dt.hour or 0, dt.minute or 0,
    dc.name, world_state.fmt_utc(dc.utc_sec, ddst))

  if built_screen == 'world_time' and world_state.ui then
    local u = world_state.ui
    if u.badge_lbl and u.badge_txt ~= badge then
      ui.set_text(u.badge_lbl, badge); u.badge_txt = badge
    end
    for i = 1, 5 do
      local r = rows[i]
      local rw = u.rows[i]
      local sel = (i == world_state.row)
      local vtxt = sel and ('< ' .. r.val .. ' >') or r.val
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_color(rw.lbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.vlbl, sel and T.white or T.value)
        rw.sel = sel
      end
      if rw.vtxt ~= vtxt then
        ui.set_text(rw.vlbl, vtxt); rw.vtxt = vtxt
      end
    end
    if u.home_txt ~= home_txt then ui.set_text(u.home_lbl, home_txt); u.home_txt = home_txt end
    if u.dest_txt ~= dest_txt then ui.set_text(u.dest_lbl, dest_txt); u.dest_txt = dest_txt end
    if u.dest_on ~= dest_on then
      ui.set_color(u.home_lbl, (not dest_on) and T.white or T.text)
      ui.set_color(u.dest_lbl, dest_on and T.white or T.info)
      u.dest_on = dest_on
    end
    ui.render()
    return
  end

  chrome.begin()
  local blbl = chrome.header('WORLD TIME', badge, T.setup, T.info, 236)
  chrome.body(T.setup)
  local urows = {}
  for i, r in ipairs(rows) do
    local y = 76 + (i - 1) * 48
    local sel = (i == world_state.row)
    local bx = ui.box(24, y, 592, 42, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    local nl = ui.label(r.lbl, 38, y + 11, sel and T.sel_fg or T.text, 16)
    local vtxt = sel and ('< ' .. r.val .. ' >') or r.val
    local vl = ui.label(vtxt, 270, y + 11, sel and T.white or T.value, 16)
    urows[i] = { box = bx, lbl = nl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  ui.box(24, 326, 592, 82, T.card, T.border_hi, 6, 1)
  local hlbl = ui.label(home_txt, 36, 340, (not dest_on) and T.white or T.text, 14)
  local dlbl = ui.label(dest_txt, 36, 370, dest_on and T.white or T.info, 14)
  chrome.footer('U/D: Row  |  L/R: +/-1  |  Dial: +/-5 Cities  |  MENU: ' .. tr('back'))
  world_state.ui = {
    badge_lbl = blbl, badge_txt = badge,
    rows = urows,
    home_lbl = hlbl, home_txt = home_txt,
    dest_lbl = dlbl, dest_txt = dest_txt,
    dest_on = dest_on,
  }
  built_screen = 'world_time'
  ui.render()
end

-- ---- Format SD Card ----
local function draw_format_sd()
  local sdi = cam.sd_info()
  local det = string.format('Volume: %s   |   Free: %s',
    (sdi.label ~= '' and sdi.label or '(unlabeled)'), fmt_sd_pair(sdi.free_kb, sdi.total_kb))
  chrome.confirm_dialog('FORMAT SD CARD', 'SD CARD',
    'All photos and files on the SD card will be permanently erased.',
    'Formats the card for use in this camera.',
    det, fmt_confirm, tr('format'), T.danger, fmt_msg)
end

-- ---- Reset All Settings ----
local function draw_reset_cfg()
  chrome.confirm_dialog('RESET ALL SETTINGS', 'RESET',
    'Restore all camera settings to Pentax K10D factory defaults?',
    'Resets Rec, Playback, Set-up, and Custom settings to defaults.',
    'Date/time, SD card photos, and saved lens profiles are preserved.',
    reset_confirm, tr('reset'), T.warn, reset_msg)
end

-- ---- Dust Removal / Sensor Cleaning ----
local function draw_dust_removal()
  local sr = cam.sr_info()
  local fl_idx = (cam.setting_get(0x60) or 13) + 1
  local fl_tbl = {8,10,12,15,18,20,24,28,35,40,45,50,55,58,65,75,85,100,120,135,150,200,250,300,400,500,600,800}
  local fl_mm = fl_tbl[fl_idx] or 58
  local det = string.format('Shake Reduction active  |  Manual lens focal length: %dmm', fl_mm)
  chrome.confirm_dialog('DUST REMOVAL', 'SENSOR',
    'Vibrate the image sensor to shake off loose dust?',
    'Hold the camera steady while dust removal runs.',
    det, dust_confirm, 'Start', T.setup, dust_msg)
end

-- ---- Slice #46: Live Single-Sector Bootloader Unlock / Re-Lock (0x100F0000 Rev 10 Rescue) ----
dt_edit.boot = { confirm = false, msg = '' }
function dt_edit.boot_draw()
  local bs = cam.boot_status and cam.boot_status() or { state = 'unknown', sha_short = '?', wordsum = 0 }
  local det = string.format('0x100F0000 SHA: %s  |  Sum: 0x%08X', bs.sha_short or '?', bs.wordsum or 0)
  if bs.state == 'stock' then
    chrome.confirm_dialog('BOOTLOADER UNLOCK', 'LOCKED 1.31',
      'Install Rev 10 Hardened Rescue Bootloader into 0x100F0000?',
      'Backs up C:\\BOOTBLK.BIN, then live-flashes 1 sector (~0.4s, no reboot).',
      det, dt_edit.boot.confirm, 'Unlock', T.warn, dt_edit.boot.msg)
  elseif bs.state == 'rev10' then
    chrome.confirm_dialog('BOOTLOADER UNLOCKED', 'REV 10 ACTIVE',
      'Rev 10 Rescue Bootloader is ACTIVE! Re-lock back to Stock 1.31?',
      'Optional: restores exact factory 1.31 boot block (0 other sectors touched).',
      det, dt_edit.boot.confirm, 'Re-Lock', T.ok, dt_edit.boot.msg)
  else
    chrome.confirm_dialog('BOOTLOADER STATUS', 'CUSTOM / UNKNOWN',
      'Unrecognized 0x100F0000 boot block detected -- modification refused.',
      'PentH4X only patches verified Stock 1.31 <-> Rev 10 boot blocks.',
      det, false, 'Locked', T.danger, dt_edit.boot.msg)
  end
end

-- ---- Firmware & System About + Slice #38 In-Camera EXIF Artist Editor ----
dt_edit.artist = {
  open = false,
  alpha = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .-',
  chars = { 1 },
  cur = 1,
}

function dt_edit.artist_begin()
  local ed = dt_edit.artist
  local cur_s = (cam.artist and cam.artist()) or ''
  ed.chars = {}
  for i = 1, math.min(#cur_s, 24) do
    local ch = string.upper(string.sub(cur_s, i, i))
    local pos = string.find(ed.alpha, ch, 1, true)
    ed.chars[#ed.chars + 1] = pos or 37 -- space fallback
  end
  if #ed.chars == 0 then ed.chars = { 1 } end
  ed.cur = #ed.chars
  ed.open = true
end

function dt_edit.artist_str()
  local ed = dt_edit.artist
  local out = {}
  for i = 1, #ed.chars do
    local idx = ed.chars[i] or 1
    out[i] = string.sub(ed.alpha, idx, idx)
  end
  return table.concat(out)
end

function dt_edit.artist_save()
  local s = string.gsub(dt_edit.artist_str(), '^%s*(.-)%s*$', '%1')
  if cam.artist then cam.artist(s) end
  cam.write_sd_file('C:\\ARTIST.TXT', s .. '\n')
  dt_edit.artist.open = false
end

function dt_edit.artist_draw()
  local ed = dt_edit.artist
  local s = dt_edit.artist_str()
  local trim = string.gsub(s, '^%s*(.-)%s*$', '%1')
  local ci = ed.chars[ed.cur] or 1
  local n_a = #ed.alpha
  local prev_c = string.sub(ed.alpha, ((ci - 2) % n_a) + 1, ((ci - 2) % n_a) + 1)
  local cur_c  = string.sub(ed.alpha, ci, ci)
  local next_c = string.sub(ed.alpha, (ci % n_a) + 1, (ci % n_a) + 1)
  local prev_title = (trim ~= '') and ('PENTAX K10D  -  ' .. trim) or 'PENTAX K10D  -  IMGPxxxx.JPG'

  if built_screen == 'artist_ed' and ed.ui and ed.ui.n == #ed.chars and ed.ui.cur == ed.cur then
    local u = ed.ui
    local ch_disp = (cur_c == ' ') and '_' or cur_c
    if u.cur_lbl then ui.set_text(u.cur_lbl, ch_disp) end
    ui.set_text(u.prev_w, prev_c == ' ' and 'SPC' or prev_c)
    ui.set_text(u.cur_w,  cur_c  == ' ' and 'SPC' or cur_c)
    ui.set_text(u.next_w, next_c == ' ' and 'SPC' or next_c)
    ui.set_text(u.preview, prev_title)
    ui.render()
    return
  end

  chrome.begin()
  chrome.header('EXIF PHOTOGRAPHER CREDIT', string.format('%d / 24 chars', #ed.chars), T.setup, T.value)
  chrome.body(T.setup)

  -- Live string display with highlighted cursor cell
  ui.box(24, 86, 592, 86, T.card, T.sel_bd, 6, 2)
  ui.label('C:\\ARTIST.TXT  ->  EXIF 0x013B Artist Tag:', 38, 96, T.muted, 14)
  local vis_start = math.max(1, ed.cur - 15)
  local vis_end = math.min(#ed.chars, vis_start + 17)
  local cur_tile_lbl = nil
  for i = vis_start, vis_end do
    local slot = i - vis_start
    local x = 36 + slot * 31
    local sel = (i == ed.cur)
    local cidx = ed.chars[i] or 1
    local ch = string.sub(ed.alpha, cidx, cidx)
    if ch == ' ' then ch = '_' end
    ui.box(x, 122, 28, 38, sel and T.sel_bg or T.surface, sel and T.white or T.border_hi, 4, sel and 2 or 1)
    local lbl = ui.label(ch, x + 7, 130, sel and T.sel_fg or T.text, 18)
    if sel then cur_tile_lbl = lbl end
  end

  -- Active character wheel preview (prev / CURRENT / next)
  ui.box(24, 188, 592, 66, T.card_alt, T.border, 6, 1)
  ui.label('ACTIVE CHARACTER (UP / DOWN):', 38, 211, T.muted, 14)
  local pw = ui.label(prev_c == ' ' and 'SPC' or prev_c, 344, 210, T.muted, 16)
  ui.box(396, 198, 56, 46, T.sel_bg, T.white, 6, 2)
  local cw = ui.label(cur_c == ' ' and 'SPC' or cur_c, cur_c == ' ' and 406 or 416, 210, T.sel_fg, 20)
  local nw = ui.label(next_c == ' ' and 'SPC' or next_c, 474, 210, T.muted, 16)

  -- Live Gallery Print & EXIF preview card
  ui.box(24, 270, 592, 118, T.card, T.border_hi, 6, 1)
  ui.label('GALLERY PRINT & EXIF PREVIEW:', 38, 284, T.info, 14)
  local pv = ui.label(prev_title, 38, 314, T.value, 18)
  ui.label('Embedded in all JPEGs, DNG/PEF RAWs, Gallery Prints & Diptychs.', 38, 352, T.muted, 14)

  chrome.footer('U/D:Char | L/R:Move/Add | DEL:Bksp | G:Clear | OK:Save | MENU:Cancel')
  ed.ui = { n = #ed.chars, cur = ed.cur, cur_lbl = cur_tile_lbl, prev_w = pw, cur_w = cw, next_w = nw, preview = pv }
  built_screen = 'artist_ed'
  ui.render()
end

local function draw_about()
  if dt_edit.artist.open then dt_edit.artist_draw(); return end
  chrome.begin()
  local art = (cam.artist and cam.artist()) or ''
  chrome.header('FIRMWARE & SYSTEM INFO', art ~= '' and art or 'PENTAX K10D', T.setup, T.value)
  chrome.body(T.setup)
  local m = cam.mem_info()
  local hs = cam.hw_sensors()
  local sdi = cam.sd_info()
  local us = cam.usb_stats()
  local info_rows = {
    { 'Firmware',     'K10D PentH4X ' .. cam.fw_version() .. '  (LVGL 9.2 + Lua 5.4)' },
    { 'Architecture', 'Fujitsu FR60Lite (MB91683) + Milbeaut M-4 PRIME' },
    { 'Memory',       string.format('Lua %s | Heap %s / %s | %d pools', fmt_bytes(m.lua_bytes or 0), fmt_bytes(m.heap_cur or 0), fmt_bytes(m.sys_heap_bytes or 0), m.rtos_pools or 0) },
    { 'Storage (SD)', (sdi.total_kb or 0) > 0 and string.format('%s  %s free', sdi.label ~= '' and sdi.label or 'FAT', fmt_sd_pair(sdi.free_kb, sdi.total_kb)) or 'No SD Card' },
    { 'Shutter Count',string.format('%d actuations  |  Body Temp: %d C', hs.shutter_count or 0, hs.temp_c or 0) },
    { 'USB 2.0 HDC',  string.format('%s (%s)  |  Uptime: %d s', string.upper(us.mode or 'off'), us.configured and 'HOST' or 'WAIT', (cam.uptime_ms() or 0) // 1000) },
  }
  for i, r in ipairs(info_rows) do
    local y = 80 + (i - 1) * 54
    ui.box(24, y, 592, 46, (i % 2 == 0) and T.card or T.card_alt, T.border, 5, 1)
    ui.label(r[1], 38, y + 14, T.muted, 14)
    ui.label(r[2], 174, y + 14, (i == 1) and T.value or T.text, 14)
  end
  chrome.footer('OK / MENU: ' .. tr('back') .. '  |  RAW: Edit EXIF Artist')
  ui.render()
end

-- ---- Unified Scrollable Multi-Page Main 4-Tab Menu ----
local function draw_menu()
  local t = tabs[tab_idx]
  local total = #t.items
  local total_pages = (total + MENU_PAGE_SIZE - 1) // MENU_PAGE_SIZE
  local page = ((row_idx - 1) // MENU_PAGE_SIZE) + 1
  local first_i = (page - 1) * MENU_PAGE_SIZE + 1
  local last_i = math.min(total, first_i + MENU_PAGE_SIZE - 1)

  if built_screen == 'menu' and menu_built_tab == tab_idx and menu_built_page == page then
    for slot = 1, (last_i - first_i + 1) do
      local i = first_i + slot - 1
      local it = t.items[i]
      local rw = menu_rows_ui[slot]
      local sel = (i == row_idx)
      local val = it.vals[get_item_idx(it)] or '?'
      local vtxt = (sel and not it.action) and ('< ' .. val .. ' >') or val
      if rw.sel ~= sel then
        local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
        local bd = sel and T.sel_bd or T.border
        ui.set_box(rw.box, bg, bd, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.vlbl, sel and T.sel_fg or (it.action and T.info or T.value))
        rw.sel = sel
      end
      if rw.vtxt ~= vtxt then
        ui.set_text(rw.vlbl, vtxt)
        rw.vtxt = vtxt
      end
    end
    ui.render()
    return
  end

  chrome.begin()
  -- Top K10D 4-tab bar (unified 54px height at y=8, bold 20px tab labels!)
  for i, tb in ipairs(tabs) do
    local x = 12 + (i - 1) * 155
    local w = (i == 4) and 151 or 149
    local active = (i == tab_idx)
    local bg = active and tb.accent or T.chrome_bg
    local bd = active and T.white or T.border
    ui.box(x, 8, w, 54, bg, bd, 6, active and 2 or 1)
    if not active then
      ui.box(x + 2, 14, 5, 42, tb.accent, tb.accent, 2, 0)
    end
    local tlbl = tr(tb.key)
    local tsz = (#tlbl > 8) and 18 or 20
    local ty = (tsz == 18) and 25 or 23
    ui.label(tlbl, x + (active and 10 or 13), ty, active and T.white or T.muted, tsz)
    if active and total_pages > 1 then
      ui.label(string.format('%d/%d', page, total_pages), x + w - 34, 27, T.white, 16)
    end
  end
  -- Main menu body panel + scrollbar (5 big legible 60px rows per page!)
  chrome.body(t.accent)
  chrome.scrollbar(page, total_pages, t.accent)
  menu_rows_ui = {}
  local row_w = (total_pages > 1) and 580 or 592
  for slot = 1, (last_i - first_i + 1) do
    local i = first_i + slot - 1
    local it = t.items[i]
    local y = 78 + (slot - 1) * 68
    local sel = (i == row_idx)
    local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
    local bd = sel and T.sel_bd or T.border
    local bx = ui.box(24, y, row_w, 60, bg, bd, 6, sel and 2 or 1)
    local nsz = (#it.name > 18) and 20 or 24
    local ny = (nsz == 24) and (y + 16) or (y + 19)
    local nl = ui.label(it.name, 36, ny, sel and T.sel_fg or T.text, nsz)
    local val = it.vals[get_item_idx(it)] or '?'
    local vtxt = (sel and not it.action) and ('< ' .. val .. ' >') or val
    local vsz = (#vtxt > 14) and 20 or 24
    local vy = (vsz == 24) and (y + 16) or (y + 19)
    local vl = ui.label(vtxt, 336, vy, sel and T.sel_fg or (it.action and T.info or T.value), vsz)
    menu_rows_ui[slot] = { box = bx, nlbl = nl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  local mr = keymap_short('menu_raw')
  local me = keymap_short('menu_erase')
  local mft = 'L/R:Tab U/D:Row OK:Set'
    .. (mr and (' | RAW:' .. mr) or '')
    .. (me and (' | DEL:' .. me) or '')
    .. ' | AEL:Diag'
  chrome.footer(mft)
  built_screen = 'menu'
  menu_built_tab = tab_idx
  menu_built_page = page
  ui.render()
end

-- ---- M42 Manual Lens Profiles, SD Catalog (C:\LENSES.TXT), Fast-Glass EV Bias & Anamorphic Adapters ----
local m42_lenses = {
  { name = 'Helios 44-2 58mm f/2.0',    fl = '58mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       biases = {0,0,0,0,0,0,0},   min_i = 1, stop_i = 2 },
  { name = 'Yashica ML 50mm f/1.4',     fl = '50mm', stops = {'1.4','2.0','2.8','4.0','5.6','8.0','11','16'}, biases = {0,0,0,0,0,0,0,0}, min_i = 1, stop_i = 1 },
  { name = 'Super-Takumar 55mm f/1.8',  fl = '55mm', stops = {'1.8','2.8','4.0','5.6','8.0','11','16'},       biases = {0,0,0,0,0,0,0},   min_i = 1, stop_i = 2 },
  { name = 'SMC Takumar 35mm f/2.0',    fl = '35mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       biases = {0,0,0,0,0,0,0},   min_i = 1, stop_i = 2 },
  { name = 'Jupiter-9 85mm f/2.0',      fl = '85mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       biases = {0,0,0,0,0,0,0},   min_i = 1, stop_i = 2 },
}
local m42_idx = 1
local ev_steps = 0
local ev_labels = {'-2.0','-1.7','-1.3','-1.0','-0.7','-0.3','0.0','+0.3','+0.7','+1.0','+1.3','+1.7','+2.0'}
local tv_table = {'1/1000','1/500','1/250','1/125','1/60','1/30','1/15','1/8','1/4','1/2'}
local mf_locked = false

local m42_cfg = {
  adapters = {
    { name = 'None (1.00x)',              short = '',               desq_i = 1 },
    { name = '1.33x Anamorphic',          short = '1.33x',          desq_i = 2 },
    { name = '1.50x Anamorphic',          short = '1.50x',          desq_i = 3 },
    { name = '1.80x Anamorphic',          short = '1.80x',          desq_i = 4 },
    { name = 'Kowa Prominar 8Z (2.00x)',  short = 'Prominar 8Z 2x', desq_i = 5 },
    { name = 'B&L CinemaScope I (2.00x)', short = 'B&L Scope I 2x', desq_i = 5 },
  },
  adapter_i = 1,
  row = 1, -- 0 = Anamorphic Adapter, 1..#m42_lenses = Taking Lens
  src = 'BUILT-IN',
  dirty = false,
  page_size = 5,
  ev3_lut = {
    [-9]='-3.0',[-8]='-2.7',[-7]='-2.3',[-6]='-2.0',[-5]='-1.7',[-4]='-1.3',[-3]='-1.0',[-2]='-0.7',[-1]='-0.3',
    [0]='0.0',[1]='+0.3',[2]='+0.7',[3]='+1.0',[4]='+1.3',[5]='+1.7',[6]='+2.0',[7]='+2.3',[8]='+2.7',[9]='+3.0',
  },
  desq_num = { [0]=1, [1]=4, [2]=3, [3]=9, [4]=2 },
  desq_den = { [0]=1, [1]=3, [2]=2, [3]=5, [4]=1 },
  sr_fl = {8,10,12,15,18,20,24,28,35,40,45,50,55,58,65,75,85,100,120,135,150,200,250,300,400,500,600,800},
  nd_mode = false,
  nd_tv_i = 5,
  nd_stop_i = 6,
  nd_tvs = {
    { lbl = '1/2000s', sec = 1/2000 }, { lbl = '1/1000s', sec = 1/1000 },
    { lbl = '1/500s',  sec = 1/500  }, { lbl = '1/250s',  sec = 1/250  },
    { lbl = '1/125s',  sec = 1/125  }, { lbl = '1/60s',   sec = 1/60   },
    { lbl = '1/30s',   sec = 1/30   }, { lbl = '1/15s',   sec = 1/15   },
    { lbl = '1/8s',    sec = 1/8    }, { lbl = '1/4s',    sec = 1/4    },
    { lbl = '1/2s',    sec = 0.5    }, { lbl = '1.0s',    sec = 1.0    },
    { lbl = '2.0s',    sec = 2.0    }, { lbl = '4.0s',    sec = 4.0    },
  },
  nd_stops = {
    { lbl = 'ND2 (1 stop)',    short = 'ND2  (1st)',  st = 1  },
    { lbl = 'ND4 (2 stops)',   short = 'ND4  (2st)',  st = 2  },
    { lbl = 'ND8 (3 stops)',   short = 'ND8  (3st)',  st = 3  },
    { lbl = 'ND16 (4 stops)',  short = 'ND16 (4st)',  st = 4  },
    { lbl = 'ND64 (6 stops)',  short = 'ND64 (6st)',  st = 6  },
    { lbl = 'ND1000 (10 st)',  short = 'ND1000 (10)', st = 10 },
    { lbl = 'ND32000 (15 st)', short = 'ND32K (15)',  st = 15 },
  },
}

function m42_cfg.fmt_ev(t)
  local v = math.max(-9, math.min(9, t or 0))
  return m42_cfg.ev3_lut[v] or '0.0'
end

function m42_cfg.adapter()
  return m42_cfg.adapters[m42_cfg.adapter_i] or m42_cfg.adapters[1]
end

function m42_cfg.ev_bias(lens)
  local l = lens or m42_lenses[m42_idx]
  if not l or not l.biases then return 0 end
  return l.biases[l.stop_i] or 0
end

function m42_cfg.set_ev_bias(lens, delta)
  local l = lens or m42_lenses[m42_idx]
  if not l then return end
  if not l.biases then
    l.biases = {}
    for k = 1, #l.stops do l.biases[k] = 0 end
  end
  local cur = l.biases[l.stop_i] or 0
  local nxt = (delta == 0) and 0 or math.max(-9, math.min(9, cur + delta))
  if nxt ~= cur then
    l.biases[l.stop_i] = nxt
    m42_cfg.dirty = true
  end
end

function m42_cfg.desq_h(base_h, desq_idx)
  local di = math.max(0, math.min(4, desq_idx or 0))
  if di == 0 then return base_h end
  if base_h == 2592 then
    return ({ [1]=1936, [2]=1728, [3]=1440, [4]=1296 })[di] or 2592
  end
  local num = m42_cfg.desq_num[di] or 1
  local den = m42_cfg.desq_den[di] or 1
  local h = ((base_h * den + (num // 2)) // num)
  h = ((h + 8) // 16) * 16
  if h < 240 then h = 240 end
  return h
end

function m42_cfg.sync_from_desq()
  local cur_a = m42_cfg.adapter()
  if cur_a.desq_i == lab.desq_i then return end
  for i, a in ipairs(m42_cfg.adapters) do
    if a.desq_i == lab.desq_i then m42_cfg.adapter_i = i; return end
  end
  m42_cfg.adapter_i = 1
end

function m42_cfg.parse_ev_third(s)
  if not s then return 0 end
  local v = tonumber(s)
  if not v then return 0 end
  local t = math.floor(v * 3 + 0.5)
  if t < -9 then t = -9 elseif t > 9 then t = 9 end
  return t
end

function m42_cfg.load_catalog()
  local path = 'C:\\LENSES.TXT'
  local txt = cam.read_sd_file(path)
  if not txt then
    path = 'C:\\LUA\\LENSES.TXT'
    txt = cam.read_sd_file(path)
  end
  if not txt then m42_cfg.src = 'BUILT-IN'; return end
  local parsed = {}
  for line in string.gmatch(txt, '[^\r\n]+') do
    local s = string.match(line, '^%s*(.-)%s*$')
    if s and s ~= '' and string.sub(s, 1, 1) ~= '#' then
      local fields = {}
      local pos = 1
      while true do
        local p = string.find(s, '|', pos, true)
        if not p then
          fields[#fields + 1] = string.match(string.sub(s, pos), '^%s*(.-)%s*$')
          break
        end
        fields[#fields + 1] = string.match(string.sub(s, pos, p - 1), '^%s*(.-)%s*$')
        pos = p + 1
      end
      local nm = fields[1]
      local fl_n = tonumber(string.match(fields[2] or '', '(%d+)'))
      local stops = {}
      if fields[3] and fields[3] ~= '' then
        for st in string.gmatch(fields[3], '[^,]+') do
          local t = string.match(st, '^%s*(.-)%s*$')
          if t and t ~= '' then stops[#stops + 1] = t end
        end
      end
      if nm and nm ~= '' and fl_n and fl_n >= 8 and fl_n <= 800 and #stops >= 1 then
        local biases = {}
        local bi = 1
        if fields[4] and fields[4] ~= '' then
          for bs in string.gmatch(fields[4], '[^,]+') do
            biases[bi] = m42_cfg.parse_ev_third(string.match(bs, '^%s*(.-)%s*$'))
            bi = bi + 1
          end
        end
        for k = 1, #stops do if not biases[k] then biases[k] = 0 end end
        parsed[#parsed + 1] = {
          name = string.sub(nm, 1, 36),
          fl = tostring(fl_n) .. 'mm',
          stops = stops,
          biases = biases,
          min_i = 1,
          stop_i = 1,
        }
        if #parsed >= 24 then break end
      end
    end
  end
  if #parsed > 0 then
    m42_lenses = parsed
    m42_idx = math.max(1, math.min(#m42_lenses, m42_idx))
    m42_cfg.src = path
    m42_cfg.dirty = false
  end
end

function m42_cfg.save_catalog()
  local lines = { '# PentH4X Manual Lens Catalog: Name|FocalMM|StopsCSV|EvBiasCSV' }
  for _, l in ipairs(m42_lenses) do
    local fl_n = tonumber(string.match(l.fl or '50mm', '(%d+)')) or 50
    local bs = {}
    for k = 1, #l.stops do
      bs[k] = m42_cfg.fmt_ev((l.biases and l.biases[k]) or 0)
    end
    lines[#lines + 1] = string.format('%s|%d|%s|%s', l.name, fl_n, table.concat(l.stops, ','), table.concat(bs, ','))
  end
  if cam.write_sd_file('C:\\LENSES.TXT', table.concat(lines, '\n') .. '\n') then
    m42_cfg.src = 'C:\\LENSES.TXT'
    m42_cfg.dirty = false
  end
end

local function load_m42_state()
  m42_cfg.load_catalog()
  local txt = cam.read_sd_file('C:\\M42.TXT')
  if not txt then return end
  local li, si = string.match(txt, 'lens=(%d+)%s+stop=(%d+)')
  if li and si then
    local l = tonumber(li)
    local s = tonumber(si)
    if l and l >= 1 and l <= #m42_lenses then
      m42_idx = l
      if s and s >= m42_lenses[l].min_i and s <= #m42_lenses[l].stops then
        m42_lenses[l].stop_i = s
      end
    end
  end
  local ai = string.match(txt, 'adapter=(%d+)')
  if ai then
    local a = tonumber(ai)
    if a and a >= 1 and a <= #m42_cfg.adapters then
      m42_cfg.adapter_i = a
      lab.desq_i = m42_cfg.adapters[a].desq_i
    end
  end
end

local function save_m42_state(skip_companion)
  local l = m42_lenses[m42_idx]
  local a = m42_cfg.adapter()
  lab.desq_i = a.desq_i
  local b = m42_cfg.ev_bias(l)
  if not skip_companion then
    -- Sync K10D Shake Reduction focal length (sid 0x60) to closest stock table entry
    local fl_n = tonumber(string.match(l.fl or '50mm', '(%d+)')) or 50
    local best_i, best_d = 12, 9999
    for i, mm in ipairs(m42_cfg.sr_fl) do
      local d = math.abs(mm - fl_n)
      if d < best_d then best_d = d; best_i = i end
    end
    cam.setting_set(0x60, best_i - 1)
    cam.sync_companion()
  end
  cam.write_sd_file('C:\\M42.TXT', string.format('lens=%d stop=%d adapter=%d desq=%s bias=%s name=%s F=%s\n',
    m42_idx, l.stop_i, m42_cfg.adapter_i, lab_desq[lab.desq_i] or '1.00x', m42_cfg.fmt_ev(b), l.name, l.stops[l.stop_i]))
  if m42_cfg.dirty then m42_cfg.save_catalog() end
end

function m42_cfg.fmt_dist(m)
  if not m or m <= 0 or m > 999 then return 'INF' end
  if m >= 100 then return string.format('%d m', math.floor(m + 0.5)) end
  local cm = math.floor(m * 100 + 0.5)
  if cm >= 1000 then
    local dm = math.floor(m * 10 + 0.5)
    return string.format('%d.%d m', dm // 10, dm % 10)
  end
  return string.format('%d.%02d m', cm // 100, cm % 100)
end

function m42_cfg.draw_dof_card()
  local l = m42_lenses[m42_idx] or m42_lenses[1]
  local fl = tonumber(string.match(l.fl or '58mm', '(%d+)')) or 58
  local fnum = tonumber(l.stops[l.stop_i] or '2.8') or 2.8
  local eq_fl = math.floor(fl * 1.53 + 0.5)
  -- Authentic Pentax K10D APS-C (23.5x15.7mm) Circle of Confusion = 0.019 mm
  local H_mm = (fl * fl) / (fnum * 0.019) + fl
  local H_m  = H_mm / 1000.0
  local zone_near = H_m * 0.5

  chrome.begin()
  chrome.header('HYPERFOCAL & DOF CARD', string.format('%dmm (%dmm eq)  F%s', fl, eq_fl, l.stops[l.stop_i]), T.pro, T.value)
  chrome.body(T.pro)

  -- Top lens + hyperfocal zone-focus banner
  ui.box(24, 76, 592, 66, T.card, T.sel_bd, 6, 2)
  ui.label(string.sub(l.name, 1, 32) .. '  @  < F' .. l.stops[l.stop_i] .. ' >', 38, 84, T.white, 18)
  ui.label('Hyperfocal H: ' .. m42_cfg.fmt_dist(H_m) .. '   |   Zone Focus: ' .. m42_cfg.fmt_dist(zone_near) .. ' -> INF   (CoC 0.019mm)', 38, 114, T.ok, 14)

  -- Table header
  ui.box(24, 152, 592, 28, T.surface, T.border_hi, 4, 1)
  ui.label('SUBJECT', 42, 159, T.muted, 14)
  ui.label('NEAR SHARP', 180, 159, T.muted, 14)
  ui.label('FAR SHARP', 336, 159, T.muted, 14)
  ui.label('TOTAL DOF', 488, 159, T.muted, 14)

  local dists = { 1.0, 1.5, 2.0, 3.0, 5.0, 10.0 }
  for i, s_m in ipairs(dists) do
    local y = 186 + (i - 1) * 37
    local s_mm = s_m * 1000.0
    local dn_m = (H_mm * s_mm) / (H_mm + (s_mm - fl)) / 1000.0
    local is_inf = (s_mm >= H_mm)
    local df_m = is_inf and -1 or ((H_mm * s_mm) / (H_mm - (s_mm - fl)) / 1000.0)
    local dof_s = is_inf and 'INFINITE' or m42_cfg.fmt_dist(df_m - dn_m)
    ui.box(24, y, 592, 32, (i % 2 == 0) and T.card or T.card_alt, is_inf and T.ok or T.border, 4, 1)
    ui.label(m42_cfg.fmt_dist(s_m), 42, y + 7, T.value, 16)
    ui.label(m42_cfg.fmt_dist(dn_m), 180, y + 7, T.text, 16)
    ui.label(is_inf and 'INF' or m42_cfg.fmt_dist(df_m), 336, y + 7, is_inf and T.ok or T.text, 16)
    ui.label(dof_s, 488, y + 7, is_inf and T.ok or T.info, 14)
  end

  chrome.footer('U/D: Lens | L/R: F-Stop | GREEN: ND Calc | RAW: Back')
  built_screen = nil
  ui.render()
end

function m42_cfg.fmt_time(sec)
  if sec < 0.45 then
    local den = math.max(2, math.floor(1.0 / sec + 0.5))
    return string.format('1/%ds', den)
  elseif sec < 60.0 then
    local t10 = math.floor(sec * 10 + 0.5)
    return string.format('%d.%ds', t10 // 10, t10 % 10)
  elseif sec < 3600.0 then
    local ts = math.floor(sec + 0.5)
    return string.format('%dm %02ds', ts // 60, ts % 60)
  else
    local tm = math.floor(sec / 60 + 0.5)
    return string.format('%dh %02dm', tm // 60, tm % 60)
  end
end

function m42_cfg.draw_nd_card()
  local tv = m42_cfg.nd_tvs[m42_cfg.nd_tv_i] or m42_cfg.nd_tvs[5]
  local nd = m42_cfg.nd_stops[m42_cfg.nd_stop_i] or m42_cfg.nd_stops[6]
  local mult = 1 << nd.st
  local out_sec = tv.sec * mult
  local bulb_tag = (out_sec > 30.0) and '  [USE BULB]' or '  [IN-CAMERA Tv]'
  local iso_tbl = { 100, 125, 160, 200, 250, 320, 400, 500, 640, 800, 1000, 1250, 1600 }
  local iso_i = (cam.setting_get and cam.setting_get(0x55) or 3) + 1
  local iso_v = iso_tbl[iso_i] or 200

  chrome.begin()
  chrome.header('ND FILTER & EXPOSURE', nd.short, T.pro, T.value)
  chrome.body(T.pro)

  -- Hero calculation box
  ui.box(24, 76, 592, 74, T.card, T.sel_bd, 6, 2)
  ui.label('Base Tv: < ' .. tv.lbl .. ' >   +   < ' .. nd.lbl .. ' >  (' .. tostring(mult) .. 'x)', 38, 84, T.white, 16)
  ui.label('EXPOSURE:  ' .. m42_cfg.fmt_time(out_sec) .. bulb_tag, 38, 114, (out_sec > 30.0) and T.value or T.ok, 20)

  -- Quick 5-filter comparison table for current Base Tv
  local quick = { 3, 4, 5, 6, 7 } -- ND8, ND16, ND64, ND1000, ND32000
  for i, qi in ipairs(quick) do
    local f = m42_cfg.nd_stops[qi]
    local m2 = 1 << f.st
    local es = tv.sec * m2
    local y = 160 + (i - 1) * 33
    local sel = (qi == m42_cfg.nd_stop_i)
    ui.box(24, y, 592, 29, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 4, sel and 2 or 1)
    ui.label(f.lbl, 40, y + 6, sel and T.sel_fg or T.text, 14)
    ui.label(string.format('%dx', m2), 255, y + 6, sel and T.white or T.muted, 14)
    ui.label(m42_cfg.fmt_time(es), 360, y + 6, sel and T.white or T.value, 16)
    ui.label((es > 30.0) and 'Bulb Mode' or 'Auto / M', 492, y + 6, sel and T.sel_fg or ((es > 30.0) and T.warn or T.ok), 14)
  end

  -- Sunny-16 Field Reference Card (live camera ISO!)
  ui.box(24, 332, 592, 78, T.surface, T.border_hi, 6, 1)
  ui.label(string.format('SUNNY-16 DAYLIGHT RULE  (Live ISO %d  ->  Base 1/%ds):', iso_v, iso_v), 38, 342, T.value, 14)
  ui.label('F16 Bright Sun   |   F11 Light Cloud   |   F8 Overcast', 38, 366, T.text, 14)
  ui.label('F5.6 Open Shade  |   F4 Heavy Cloud    |   F2.8 Sunset / Dusk', 38, 386, T.info, 14)

  chrome.footer('U/D: Base Tv | L/R: ND Filter | GREEN: DoF Card | RAW: Exit')
  built_screen = nil
  ui.render()
end

local function draw_m42_menu()
  if m42_cfg.dof_mode then
    if m42_cfg.nd_mode then m42_cfg.draw_nd_card() else m42_cfg.draw_dof_card() end
    return
  end
  local total = #m42_lenses
  local ps = m42_cfg.page_size
  local total_pages = math.max(1, (total + ps - 1) // ps)
  local active_lens_i = (m42_cfg.row >= 1) and m42_cfg.row or m42_idx
  local page = ((active_lens_i - 1) // ps) + 1
  local first_i = (page - 1) * ps + 1
  local last_i = math.min(total, first_i + ps - 1)
  local adpt = m42_cfg.adapter()
  local adpt_sel = (m42_cfg.row == 0)
  local atxt = adpt_sel and ('< ' .. adpt.name .. ' >') or adpt.name
  local acol = adpt_sel and T.white or ((m42_cfg.adapter_i > 1) and T.value or T.muted)
  local cur_l = m42_lenses[m42_idx]
  local cur_b = m42_cfg.ev_bias(cur_l)
  local di = math.max(0, (adpt.desq_i or 1) - 1)
  local out_h = m42_cfg.desq_h(2592, di)
  local sum = string.sub(string.format('%s F%s | Bias %sEV | %s -> 3872x%d',
    cur_l.fl, cur_l.stops[cur_l.stop_i], m42_cfg.fmt_ev(cur_b),
    (adpt.short ~= '') and adpt.short or '1.00x', out_h), 1, 68)

  if built_screen == 'm42' and m42_cfg.ui and m42_cfg.ui.page == page
      and m42_cfg.ui.total == total and m42_cfg.ui.src == m42_cfg.src then
    local u = m42_cfg.ui
    if u.adpt_sel ~= adpt_sel then
      ui.set_box(u.adpt_box, adpt_sel and T.sel_bg or T.card, adpt_sel and T.sel_bd or T.pro, adpt_sel and 2 or 1)
      ui.set_color(u.adpt_nlbl, adpt_sel and T.sel_fg or T.pro)
      u.adpt_sel = adpt_sel
    end
    if u.adpt_col ~= acol then ui.set_color(u.adpt_vlbl, acol); u.adpt_col = acol end
    if u.adpt_txt ~= atxt then ui.set_text(u.adpt_vlbl, atxt); u.adpt_txt = atxt end

    for slot = 1, (last_i - first_i + 1) do
      local i = first_i + slot - 1
      local l = m42_lenses[i]
      local rw = u.rows[slot]
      local sel = (m42_cfg.row == i)
      local is_act = (i == m42_idx)
      local ntxt = (is_act and '* ' or '  ') .. string.sub(l.name, 1, 26)
      local ftxt = sel and ('< F' .. l.stops[l.stop_i] .. ' >') or ('F' .. l.stops[l.stop_i])
      local b = m42_cfg.ev_bias(l)
      local btxt = 'EV ' .. m42_cfg.fmt_ev(b)
      local bcol = sel and T.white or ((b ~= 0) and T.warn or T.muted)
      if rw.sel ~= sel or rw.act ~= is_act then
        local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
        local bd = sel and T.sel_bd or (is_act and T.info or T.border)
        ui.set_box(rw.box, bg, bd, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.flbl, sel and T.white or T.value)
        rw.sel = sel; rw.act = is_act
      end
      if rw.ntxt ~= ntxt then ui.set_text(rw.nlbl, ntxt); rw.ntxt = ntxt end
      if rw.ftxt ~= ftxt then ui.set_text(rw.flbl, ftxt); rw.ftxt = ftxt end
      if rw.btxt ~= btxt then ui.set_text(rw.blbl, btxt); rw.btxt = btxt end
      if rw.bcol ~= bcol then ui.set_color(rw.blbl, bcol); rw.bcol = bcol end
    end
    if u.sum_txt ~= sum then ui.set_text(u.sum_lbl, sum); u.sum_txt = sum end
    ui.render()
    return
  end

  chrome.begin()
  chrome.header('MANUAL LENSES & ANAMORPHIC', m42_cfg.src, T.pro, T.value)
  chrome.body(T.pro)
  if total_pages > 1 then chrome.scrollbar(page, total_pages, T.pro) end
  local rw_w = (total_pages > 1) and 580 or 592

  -- Row 0: Decoupled Anamorphic Adapter selector
  local abox = ui.box(24, 76, rw_w, 42, adpt_sel and T.sel_bg or T.card, adpt_sel and T.sel_bd or T.pro, 5, adpt_sel and 2 or 1)
  local anlbl = ui.label('Anamorphic Adapter', 38, 88, adpt_sel and T.sel_fg or T.pro, 16)
  local avlbl = ui.label(atxt, 286, 88, acol, 16)

  -- Rows 1..5: Scrollable Taking Lens catalog with F-Stop + per-stop fast-glass EV Bias
  local urows = {}
  for slot = 1, (last_i - first_i + 1) do
    local i = first_i + slot - 1
    local l = m42_lenses[i]
    local y = 126 + (slot - 1) * 48
    local sel = (m42_cfg.row == i)
    local is_act = (i == m42_idx)
    local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
    local bd = sel and T.sel_bd or (is_act and T.info or T.border)
    local bx = ui.box(24, y, rw_w, 42, bg, bd, 5, sel and 2 or 1)
    local ntxt = (is_act and '* ' or '  ') .. string.sub(l.name, 1, 26)
    local nl = ui.label(ntxt, 34, y + 11, sel and T.sel_fg or T.text, 16)
    local ftxt = sel and ('< F' .. l.stops[l.stop_i] .. ' >') or ('F' .. l.stops[l.stop_i])
    local fl = ui.label(ftxt, 348, y + 11, sel and T.white or T.value, 16)
    local b = m42_cfg.ev_bias(l)
    local btxt = 'EV ' .. m42_cfg.fmt_ev(b)
    local bcol = sel and T.white or ((b ~= 0) and T.warn or T.muted)
    local bl = ui.label(btxt, 474, y + 12, bcol, 14)
    urows[slot] = { box = bx, nlbl = nl, flbl = fl, blbl = bl, sel = sel, act = is_act, ntxt = ntxt, ftxt = ftxt, btxt = btxt, bcol = bcol }
  end

  -- Bottom summary strip showing effective lens + bias + desqueezed output resolution
  ui.box(24, 372, rw_w, 38, T.card, T.border_hi, 5, 1)
  local slbl = ui.label(sum, 38, 383, T.info, 14)

  chrome.footer('U/D:Row | L/R:F-Stop | RAW:DoF Card | Rear:EV | OK:Save')
  m42_cfg.ui = {
    page = page, total = total, src = m42_cfg.src,
    adpt_box = abox, adpt_nlbl = anlbl, adpt_vlbl = avlbl, adpt_sel = adpt_sel, adpt_txt = atxt, adpt_col = acol,
    rows = urows, sum_lbl = slbl, sum_txt = sum,
  }
  built_screen = 'm42'
  ui.render()
end
