-- Pentax K10D Authentic 4-Tab Multi-Page Main Menu + Set-up/System Sub-Screens + M42 Lenses
-- All screens share 05_theme.lua chrome, palette, scrollbar, and i18n strings.

local MENU_PAGE_SIZE = 7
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
      { name = 'Beep / Sound',        sid = 0x90, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Auto Power Off',      sid = 0x9d, vals = {'1 min', '3 min', '5 min', '10 min', '30 min', 'Off'}, idx = 2, offset = 0 },
      { name = 'Memory (Power-Off)',  action = 'memory_cfg',   vals = {'Checklist ->'}, idx = 1 },
      { name = 'Video Out',           sid = 0xaa, vals = {'NTSC', 'PAL'}, idx = 1, offset = 0 },
      { name = 'Dust Removal',        action = 'dust_removal', vals = {'Sensor Shake ->'}, idx = 1 },
      { name = 'Format SD Card',      action = 'format_sd',    vals = {'Format Card ->'}, idx = 1 },
      { name = 'Reset All Settings',  action = 'reset_cfg',    vals = {'Factory Reset ->'}, idx = 1 },
      { name = 'SD Lua Scripts',      action = 'sd',           vals = {'Browse C:\\ ->'}, idx = 1 },
      { name = 'Hardware Diagnostics',action = 'diag',         vals = {'MMIO / Bus ->'}, idx = 1 },
      { name = 'Memory Stats',        action = 'mem_stats',    vals = {'RAM / Pools ->'}, idx = 1 },
      { name = 'Firmware & About',    action = 'about',        vals = {'System Info ->'}, idx = 1 },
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

local world_cities = {
  { code = 'NYC', name = 'New York',    utc = -5 },
  { code = 'LAX', name = 'Los Angeles', utc = -8 },
  { code = 'LON', name = 'London',      utc =  0 },
  { code = 'PAR', name = 'Paris',       utc =  1 },
  { code = 'BER', name = 'Berlin',      utc =  1 },
  { code = 'TYO', name = 'Tokyo',       utc =  9 },
  { code = 'SYD', name = 'Sydney',      utc = 10 },
  { code = 'UTC', name = 'UTC / GMT',   utc =  0 },
}
local world_state = { active = 1, home_i = 1, dest_i = 6, dst = false, row = 1 }

local function get_item_idx(it)
  if it.usb then
    local m = cam.usb_mode()
    if m == 'cdc' then return 1 elseif m == 'msc' then return 2 else return 3 end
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
  if it.sid then
    local val = (nxt - 1) + (it.offset or 0)
    cam.setting_set(it.sid, val)
    if it.sid == 0x98 then cam.set_lcd_brightness(val) end
    if it.sid == 0xa9 then built_screen = nil end -- force full redraw for live i18n switch!
  end
end

-- ---- Date & Time (Hardware RTC) ----
local function draw_datetime()
  chrome.begin()
  chrome.header('DATE & TIME', cam.rtc_now(), T.setup, T.info)
  chrome.body(T.setup)
  local fields = {
    { lbl = 'YEAR',  val = string.format('%04d', dt_edit.year),   x = 34,  w = 112 },
    { lbl = 'MONTH', val = string.format('%02d', dt_edit.month),  x = 160, w = 96 },
    { lbl = 'DAY',   val = string.format('%02d', dt_edit.day),    x = 270, w = 96 },
    { lbl = 'HOUR',  val = string.format('%02d', dt_edit.hour),   x = 396, w = 96 },
    { lbl = 'MIN',   val = string.format('%02d', dt_edit.minute), x = 506, w = 96 },
  }
  for i, f in ipairs(fields) do
    local sel = (i == dt_edit.field)
    ui.label(f.lbl, f.x + 10, 118, sel and T.value or T.muted, 14)
    ui.box(f.x, 144, f.w, 66, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 6, sel and 3 or 1)
    ui.label(f.val, f.x + 22, 166, sel and T.white or T.text, 20)
  end
  local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
  local lp = cam.calendar_is_leap(dt_edit.year) and 'Leap Year' or 'Standard Year'
  ui.box(34, 236, 572, 46, T.card, T.border, 6, 1)
  ui.label(string.format('%04d-%02d has %d days (%s)', dt_edit.year, dt_edit.month, md, lp), 48, 250, T.info, 16)
  if dt_edit.msg ~= '' then
    ui.box(34, 298, 572, 44, T.card, T.ok, 6, 1)
    ui.label(dt_edit.msg, 48, 312, T.ok, 14)
  end
  chrome.footer('L/R: Field  |  U/D/Dial: Adjust  |  OK: Save  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- World Time (Home / Destination + DST) ----
local function draw_world_time()
  chrome.begin()
  local hc = world_cities[world_state.home_i]
  local dc = world_cities[world_state.dest_i]
  local active_c = (world_state.active == 1) and hc or dc
  local badge = active_c.code .. ' UTC' .. fmt_signed(active_c.utc + (world_state.dst and 1 or 0))
  chrome.header('WORLD TIME', badge, T.setup, T.info)
  chrome.body(T.setup)
  local rows = {
    { lbl = 'Active Location', val = (world_state.active == 1) and 'Hometown' or 'Destination' },
    { lbl = 'Hometown City',   val = string.format('%s (%s, UTC%s)', hc.name, hc.code, fmt_signed(hc.utc)) },
    { lbl = 'Destination City',val = string.format('%s (%s, UTC%s)', dc.name, dc.code, fmt_signed(dc.utc)) },
    { lbl = 'Daylight Saving', val = world_state.dst and 'On (+1h DST)' or 'Off' },
  }
  for i, r in ipairs(rows) do
    local y = 84 + (i - 1) * 56
    local sel = (i == world_state.row)
    ui.box(24, y, 592, 46, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(r.lbl, 38, y + 13, sel and T.sel_fg or T.text, 16)
    local vtxt = sel and ('< ' .. r.val .. ' >') or r.val
    ui.label(vtxt, 300, y + 13, sel and T.white or T.value, 16)
  end
  local rt = cam.rtc_table()
  local diff = dc.utc - hc.utc + (world_state.dst and 1 or 0)
  local dh = ((rt.hour or 0) + diff) % 24
  ui.box(24, 326, 592, 76, T.card, T.border_hi, 6, 1)
  ui.label(string.format('Hometown Time:   %04d-%02d-%02d  %02d:%02d  (%s)', rt.year or 2026, rt.month or 1, rt.day or 1, rt.hour or 0, rt.minute or 0, hc.code), 38, 340, T.text, 14)
  ui.label(string.format('Destination:     %04d-%02d-%02d  %02d:%02d  (%s, %sh)', rt.year or 2026, rt.month or 1, rt.day or 1, dh, rt.minute or 0, dc.code, fmt_signed(diff)), 38, 368, T.info, 14)
  chrome.footer('U/D: Select   |   L/R/OK: Change   |   MENU: ' .. tr('back'))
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

-- ---- Firmware & System About ----
local function draw_about()
  chrome.begin()
  chrome.header('FIRMWARE & SYSTEM INFO', 'PENTAX K10D', T.setup, T.value)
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
  chrome.footer('OK / MENU: ' .. tr('back'))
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
        ui.set_color(rw.vlbl, sel and T.white or (it.action and T.info or T.value))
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
  -- Top K10D 4-tab bar (unified 50px height at y=10!)
  for i, tb in ipairs(tabs) do
    local x = 12 + (i - 1) * 155
    local w = (i == 4) and 151 or 149
    local active = (i == tab_idx)
    local bg = active and tb.accent or T.chrome_bg
    local bd = active and T.white or T.border
    ui.box(x, 10, w, 50, bg, bd, 6, active and 2 or 1)
    if not active then
      ui.box(x + 2, 16, 4, 38, tb.accent, tb.accent, 2, 0)
    end
    local tlbl = tr(tb.key)
    local tsz = (#tlbl > 9) and 14 or 16
    local ty = (tsz == 14) and 28 or 26
    ui.label(tlbl, x + (active and 10 or 12), ty, active and T.white or T.muted, tsz)
    if active and total_pages > 1 then
      ui.label(string.format('%d/%d', page, total_pages), x + w - 34, 28, T.white, 14)
    end
  end
  -- Main menu body panel + scrollbar
  chrome.body(t.accent)
  chrome.scrollbar(page, total_pages, t.accent)
  menu_rows_ui = {}
  local row_w = (total_pages > 1) and 580 or 592
  for slot = 1, (last_i - first_i + 1) do
    local i = first_i + slot - 1
    local it = t.items[i]
    local y = 78 + (slot - 1) * 48
    local sel = (i == row_idx)
    local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
    local bd = sel and T.sel_bd or T.border
    local bx = ui.box(24, y, row_w, 42, bg, bd, 5, sel and 2 or 1)
    local nl = ui.label(it.name, 38, y + 11, sel and T.sel_fg or T.text, 16)
    local val = it.vals[get_item_idx(it)] or '?'
    local vtxt = (sel and not it.action) and ('< ' .. val .. ' >') or val
    local vl = ui.label(vtxt, 356, y + 11, sel and T.white or (it.action and T.info or T.value), 16)
    menu_rows_ui[slot] = { box = bx, nlbl = nl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  local mr = keymap_short('menu_raw')
  local me = keymap_short('menu_erase')
  local mft = 'L/R:Tab U/D:Row OK:Set'
    .. (mr and (' | RAW:' .. mr) or '')
    .. (me and (' | DEL:' .. me) or '')
    .. ' | AEL:Diag | G:Def'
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

local function save_m42_state()
  local l = m42_lenses[m42_idx]
  local a = m42_cfg.adapter()
  lab.desq_i = a.desq_i
  local b = m42_cfg.ev_bias(l)
  -- Sync K10D Shake Reduction focal length (sid 0x60) to closest stock table entry
  local fl_n = tonumber(string.match(l.fl or '50mm', '(%d+)')) or 50
  local best_i, best_d = 12, 9999
  for i, mm in ipairs(m42_cfg.sr_fl) do
    local d = math.abs(mm - fl_n)
    if d < best_d then best_d = d; best_i = i end
  end
  cam.setting_set(0x60, best_i - 1)
  cam.sync_companion()
  cam.write_sd_file('C:\\M42.TXT', string.format('lens=%d stop=%d adapter=%d desq=%s bias=%s name=%s F=%s\n',
    m42_idx, l.stop_i, m42_cfg.adapter_i, lab_desq[lab.desq_i] or '1.00x', m42_cfg.fmt_ev(b), l.name, l.stops[l.stop_i]))
  if m42_cfg.dirty then m42_cfg.save_catalog() end
end

local function draw_m42_menu()
  chrome.begin()
  chrome.header('MANUAL LENSES & ANAMORPHIC', m42_cfg.src, T.pro, T.value)
  chrome.body(T.pro)

  local total = #m42_lenses
  local ps = m42_cfg.page_size
  local total_pages = math.max(1, (total + ps - 1) // ps)
  local active_lens_i = (m42_cfg.row >= 1) and m42_cfg.row or m42_idx
  local page = ((active_lens_i - 1) // ps) + 1
  local first_i = (page - 1) * ps + 1
  local last_i = math.min(total, first_i + ps - 1)
  if total_pages > 1 then chrome.scrollbar(page, total_pages, T.pro) end
  local rw_w = (total_pages > 1) and 580 or 592

  -- Row 0: Decoupled Anamorphic Adapter selector
  local adpt = m42_cfg.adapter()
  local adpt_sel = (m42_cfg.row == 0)
  ui.box(24, 76, rw_w, 42, adpt_sel and T.sel_bg or T.card, adpt_sel and T.sel_bd or T.pro, 5, adpt_sel and 2 or 1)
  ui.label('Anamorphic Adapter', 38, 88, adpt_sel and T.sel_fg or T.pro, 16)
  local atxt = adpt_sel and ('< ' .. adpt.name .. ' >') or adpt.name
  ui.label(atxt, 286, 88, adpt_sel and T.white or ((m42_cfg.adapter_i > 1) and T.value or T.muted), 16)

  -- Rows 1..5: Scrollable Taking Lens catalog with F-Stop + per-stop fast-glass EV Bias
  for slot = 1, (last_i - first_i + 1) do
    local i = first_i + slot - 1
    local l = m42_lenses[i]
    local y = 126 + (slot - 1) * 48
    local sel = (m42_cfg.row == i)
    local is_act = (i == m42_idx)
    local bg = sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt)
    local bd = sel and T.sel_bd or (is_act and T.info or T.border)
    ui.box(24, y, rw_w, 42, bg, bd, 5, sel and 2 or 1)
    local nm = string.sub(l.name, 1, 26)
    ui.label((is_act and '* ' or '  ') .. nm, 34, y + 11, sel and T.sel_fg or T.text, 16)
    local ftxt = sel and ('< F' .. l.stops[l.stop_i] .. ' >') or ('F' .. l.stops[l.stop_i])
    ui.label(ftxt, 348, y + 11, sel and T.white or T.value, 16)
    local b = m42_cfg.ev_bias(l)
    local btxt = 'EV ' .. m42_cfg.fmt_ev(b)
    ui.label(btxt, 474, y + 12, sel and T.white or ((b ~= 0) and T.warn or T.muted), 14)
  end

  -- Bottom summary strip showing effective lens + bias + desqueezed output resolution
  local cur_l = m42_lenses[m42_idx]
  local cur_b = m42_cfg.ev_bias(cur_l)
  local di = math.max(0, (adpt.desq_i or 1) - 1)
  local out_h = m42_cfg.desq_h(2592, di)
  local sum = string.format('%s F%s | Bias %sEV | %s -> 3872x%d',
    cur_l.fl, cur_l.stops[cur_l.stop_i], m42_cfg.fmt_ev(cur_b),
    (adpt.short ~= '') and adpt.short or '1.00x', out_h)
  ui.box(24, 372, rw_w, 38, T.card, T.border_hi, 5, 1)
  ui.label(string.sub(sum, 1, 68), 38, 383, T.info, 14)

  chrome.footer('U/D:Row | L/R:Set | Rear:EV Bias | G:Bias0 | OK:Save | MENU:' .. tr('back'))
  ui.render()
end
