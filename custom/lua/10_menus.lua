local tabs = {
  {
    name = 'Rec Mode', short = 'REC', accent = 0xD93829,
    items = {
      { name = 'File Format',         sid = 0x51, vals = {'JPEG', 'RAW', 'RAW+JPEG'}, idx = 3, offset = 0 },
      { name = 'RAW File Format',     sid = 0x5b, vals = {'PEF', 'DNG'}, idx = 2, offset = 0 },
      { name = 'Recorded Pixels',     sid = 0x53, vals = {'10M (3872x2592)', '6M', '2M'}, idx = 1, offset = 0 },
      { name = 'Quality Level',       sid = 0x52, vals = {'*** Best', '** Better', '* Good'}, idx = 1, offset = 0 },
      { name = 'Color Space',         sid = 0x54, vals = {'sRGB', 'AdobeRGB'}, idx = 1, offset = 0 },
      { name = 'Image Tone',          sid = 0x55, vals = {'Bright', 'Natural'}, idx = 2, offset = 0 },
      { name = 'Digital Preview',     action = 'preview', vals = {'Open Layer A ->'}, idx = 1 },
    }
  },
  {
    name = 'Playback', short = 'PLAY', accent = 0x2E8B57,
    items = {
      { name = 'Shot Log / Photos',   action = 'shots', vals = {'Open ->'}, idx = 1 },
      { name = 'Instant Review',      sid = 0x70, vals = {'Off', '1 sec', '3 sec', '5 sec'}, idx = 3, offset = 0 },
      { name = 'Histogram Display',   sid = 0x71, vals = {'Off', 'Brightness', 'RGB'}, idx = 2, offset = 0 },
      { name = 'Bright/Dark Area',    sid = 0x72, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Auto Image Rotation', sid = 0xc9, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Slideshow Interval',  sid = 0x7f, vals = {'3 sec', '5 sec', '10 sec', '30 sec'}, idx = 1, offset = 0 },
      { name = 'Quick Zoom',          sid = 0x7e, vals = {'Off', '4x', '8x', '12x'}, idx = 2, offset = 0 },
    }
  },
  {
    name = 'Set-up', short = 'SETUP', accent = 0xD49B2A,
    items = {
      { name = 'LCD Brightness',      sid = 0x98, vals = {'-7','-6','-5','-4','-3','-2','-1','0','+1','+2','+3','+4','+5','+6','+7'}, idx = 8, offset = 0 },
      { name = 'USB Connection',      usb = true, vals = {'CDC Serial (REPL)', 'Mass Storage (SD)', 'Off'}, idx = 1 },
      { name = 'Date & Time (RTC)',   action = 'datetime', vals = {'Set Clock ->'}, idx = 1 },
      { name = 'Language',            sid = 0xa9, vals = {'English','Francais','Deutsch','Espanol','Portugues','Italiano','Japanese'}, idx = 1, offset = 0 },
      { name = 'Video Out',           sid = 0xaa, vals = {'NTSC', 'PAL'}, idx = 1, offset = 0 },
      { name = 'Beep / Sound',        sid = 0x90, vals = {'Off', 'On'}, idx = 2, offset = 0 },
      { name = 'Format SD Card',      action = 'format_sd', vals = {'Format FAT ->'}, idx = 1 },
    }
  },
  {
    name = 'Custom Setting', short = 'CUSTOM', accent = 0x3A7BD5,
    items = {
      { name = 'EV Steps',            sid = 0xb2, vals = {'1/2 EV', '1/3 EV'}, idx = 2, offset = 0 },
      { name = 'Sensitivity Steps',   sid = 0xb3, vals = {'1 EV', 'As EV Steps'}, idx = 2, offset = 0 },
      { name = 'Using Aperture Ring', sid = 0xd2, vals = {'Prohibited', 'Permitted'}, idx = 2, offset = 0 },
      { name = 'Focus Confirm (MF)',  sid = 0xc4, vals = {'Off', 'On (SAFOX)'}, idx = 2, offset = 0 },
      { name = 'Catch-in Focus',      sid = 0xc5, vals = {'Off', 'On'}, idx = 1, offset = 0 },
      { name = 'SR Focal Length',     sid = 0x60, vals = {'35mm','50mm','58mm','85mm','135mm'}, idx = 3, offset = 0 },
      { name = 'Save NV Flash',       action = 'save_nv', vals = {'Commit ->'}, idx = 1 },
    }
  }
}

local menu_status_msg = ''
local dt_edit = { year = 2026, month = 1, day = 1, hour = 12, minute = 0, field = 1, msg = '' }
local fmt_confirm = false
local fmt_msg = ''

local function draw_datetime()
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 52, 0x1A202C, 0xD49B2A, 6, 2)
  ui.label('DATE & TIME (HARDWARE RTC)', 28, 28, 0xFFFFFF, 20)
  ui.label(cam.rtc_now(), 420, 32, 0x88C0D0, 14)
  ui.box(14, 78, 612, 336, 0x161B24, 0x3A404D, 6, 2)
  local fields = {
    { lbl = 'YEAR',  val = string.format('%04d', dt_edit.year),   x = 34,  w = 112 },
    { lbl = 'MONTH', val = string.format('%02d', dt_edit.month),  x = 160, w = 96 },
    { lbl = 'DAY',   val = string.format('%02d', dt_edit.day),    x = 270, w = 96 },
    { lbl = 'HOUR',  val = string.format('%02d', dt_edit.hour),   x = 396, w = 96 },
    { lbl = 'MIN',   val = string.format('%02d', dt_edit.minute), x = 506, w = 96 },
  }
  for i, f in ipairs(fields) do
    local sel = (i == dt_edit.field)
    ui.label(f.lbl, f.x + 10, 130, sel and 0xF5C76B or 0x9AA5B4, 14)
    ui.box(f.x, 156, f.w, 64, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x3A4354, 6, sel and 3 or 1)
    ui.label(f.val, f.x + 22, 178, sel and 0xFFFFFF or 0xECEFF4, 20)
  end
  local md = cam.calendar_days_in_month(dt_edit.year, dt_edit.month)
  local lp = cam.calendar_is_leap(dt_edit.year) and 'Leap Year' or 'Standard Year'
  ui.label(string.format('CalendarDate: %04d-%02d has %d days (%s)', dt_edit.year, dt_edit.month, md, lp), 34, 260, 0x88C0D0, 16)
  if dt_edit.msg ~= '' then
    ui.label(dt_edit.msg, 34, 310, 0x7ED321, 16)
  end
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('L/R: Field  |  U/D/Dial: Adjust  |  OK: Write RTC  |  MENU: Back', 26, 438, 0xD0D7E2, 14)
  ui.render()
end

local function draw_format_sd()
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 52, 0x1A202C, 0xD93829, 6, 2)
  ui.label('FORMAT SD CARD (SDFS FAT)', 28, 28, 0xFFFFFF, 20)
  local sdi = cam.sd_info()
  ui.box(14, 78, 612, 336, 0x161B24, 0xD93829, 6, 2)
  ui.label(string.format('Volume: %s   |   Free: %d / %d KB', (sdi.label ~= '' and sdi.label or '(none)'), sdi.free_kb or 0, sdi.total_kb or 0), 34, 108, 0x88C0D0, 16)
  ui.label('All files on C:\\ will be permanently erased by FormatService.', 34, 152, 0xF5C76B, 16)
  ui.box(120, 210, 180, 56, (not fmt_confirm) and 0x2E8B57 or 0x1E2430, (not fmt_confirm) and 0xFFFFFF or 0x3A4354, 6, (not fmt_confirm) and 3 or 1)
  ui.label('Cancel', 176, 228, 0xFFFFFF, 20)
  ui.box(340, 210, 180, 56, fmt_confirm and 0xD93829 or 0x1E2430, fmt_confirm and 0xFFD27D or 0x3A4354, 6, fmt_confirm and 3 or 1)
  ui.label('Format', 392, 228, 0xFFFFFF, 20)
  if fmt_msg ~= '' then
    ui.label(fmt_msg, 34, 316, 0x7ED321, 16)
  end
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('L/R: Cancel / Format  |  OK: Execute  |  MENU: Back', 26, 438, 0xD0D7E2, 14)
  ui.render()
end

local function get_item_idx(it)
  if it.usb then
    local m = cam.usb_mode()
    if m == 'cdc' then return 1 elseif m == 'msc' then return 2 else return 3 end
  end
  if it.sid then
    local raw = cam.setting_get(it.sid)
    local v = (raw - (it.offset or 0)) + 1
    if v >= 1 and v <= #it.vals then return v end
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
  end
end

local function draw_menu()
  local t = tabs[tab_idx]
  if built_screen == 'menu' and menu_built_tab == tab_idx then
    -- Fast dirty-rect update: touch ONLY changed row widgets (no full-screen repaint!)
    for i, it in ipairs(t.items) do
      local rw = menu_rows_ui[i]
      local sel = (i == row_idx)
      local val = it.vals[get_item_idx(it)] or '?'
      local vtxt = sel and ('< ' .. val .. ' >') or val
      if rw.sel ~= sel then
        local bg = sel and 0xC97A10 or ((i % 2 == 0) and 0x1D212A or 0x181B22)
        local bd = sel and 0xFFD27D or 0x2A303C
        ui.set_box(rw.box, bg, bd, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)
        ui.set_color(rw.vlbl, sel and 0xFFFFFF or 0xF5C76B)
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
  ui.clear()
  ui.set_bg(0x101216)
  -- Top K10D 4-tab bar
  for i, tb in ipairs(tabs) do
    local x = 14 + (i - 1) * 154
    local active = (i == tab_idx)
    local bg = active and tb.accent or 0x22262E
    local bd = active and 0xFFFFFF or 0x3A404D
    ui.box(x, 12, 148, 44, bg, bd, 6, active and 2 or 1)
    ui.label(tb.name, x + 12, 24, active and 0xFFFFFF or 0xB8C0CC, 16)
  end
  -- Main menu body panel
  ui.box(14, 62, 612, 356, 0x181B22, t.accent, 6, 2)
  menu_rows_ui = {}
  for i, it in ipairs(t.items) do
    local y = 74 + (i - 1) * 48
    local sel = (i == row_idx)
    local bg = sel and 0xC97A10 or ((i % 2 == 0) and 0x1D212A or 0x181B22)
    local bd = sel and 0xFFD27D or 0x2A303C
    local bx = ui.box(24, y, 592, 42, bg, bd, 5, sel and 2 or 1)
    local nl = ui.label(it.name, 38, y + 11, sel and 0x101216 or 0xECEFF4, 16)
    local val = it.vals[get_item_idx(it)] or '?'
    local vtxt = sel and ('< ' .. val .. ' >') or val
    local vl = ui.label(vtxt, 382, y + 11, sel and 0xFFFFFF or 0xF5C76B, 16)
    menu_rows_ui[i] = { box = bx, nlbl = nl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  -- Bottom Pentax K10D key legend bar
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label(cam.model() .. ' FW ' .. cam.fw_version() .. '  |  L/R: Tab   U/D: Select   OK: Change   MENU: Info', 26, 438, 0xD0D7E2, 14)
  built_screen = 'menu'
  menu_built_tab = tab_idx
  ui.render()
end

local fn_items = {
  up    = { title = 'Drive Mode',    sid = 0x00, vals = {'Single', 'Continuous', 'Self-Timer 12s', 'Self-Timer 2s', 'Auto Bracket'}, idx = 1, offset = 0 },
  down  = { title = 'White Balance', sid = 0x68, vals = {'AWB', 'Daylight', 'Shade', 'Cloudy', 'Tungsten', 'Fluorescent', 'Flash', 'Manual K'}, idx = 1, offset = 0 },
  left  = { title = 'Flash Mode',    sid = 0x10, vals = {'Auto', 'Flash On', 'Slow Sync', 'Wireless', 'Off'}, idx = 5, offset = 0 },
  right = { title = 'ISO Speed',     sid = 0x0f, vals = {'ISO 100', 'ISO 200', 'ISO 400', 'ISO 800', 'ISO 1600'}, idx = 2, offset = 0 },
}
local fn_sel = 'right'

local function draw_fn()
  local layout = {
    { key = 'up',    x = 180, y = 84,  w = 280, h = 92, tag = '[UP]' },
    { key = 'left',  x = 20,  y = 194, w = 280, h = 92, tag = '[LEFT]' },
    { key = 'right', x = 340, y = 194, w = 280, h = 92, tag = '[RIGHT]' },
    { key = 'down',  x = 180, y = 304, w = 280, h = 92, tag = '[DOWN]' },
  }
  if built_screen == 'fn' then
    for _, b in ipairs(layout) do
      local it = fn_items[b.key]
      local uiw = fn_cards_ui[b.key]
      local sel = (fn_sel == b.key)
      local v = it.vals[get_item_idx(it)] or it.vals[1]
      local vtxt = sel and ('< ' .. v .. ' >') or v
      if uiw.sel ~= sel then
        ui.set_box(uiw.box, sel and 0xC97A10 or 0x1B212C, sel and 0xFFD27D or 0x3A4354, sel and 3 or 1)
        ui.set_color(uiw.tlbl, sel and 0x101216 or 0x9AA5B4)
        ui.set_color(uiw.vlbl, sel and 0xFFFFFF or 0xF5C76B)
        uiw.sel = sel
      end
      if uiw.vtxt ~= vtxt then
        ui.set_text(uiw.vlbl, vtxt)
        uiw.vtxt = vtxt
      end
    end
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0E1218)
  ui.box(14, 14, 612, 50, 0x1A202C, 0xD49B2A, 6, 2)
  ui.label(cam.model() .. '  Fn MENU', 28, 26, 0xFFFFFF, 20)
  ui.label('4-Way: Pick  |  E-Dial/OK: Change', 378, 30, 0xF5C76B, 14)
  fn_cards_ui = {}
  for _, b in ipairs(layout) do
    local it = fn_items[b.key]
    local sel = (fn_sel == b.key)
    local bx = ui.box(b.x, b.y, b.w, b.h, sel and 0xC97A10 or 0x1B212C, sel and 0xFFD27D or 0x3A4354, 8, sel and 3 or 1)
    local tl = ui.label(b.tag .. ' ' .. it.title, b.x + 14, b.y + 14, sel and 0x101216 or 0x9AA5B4, 14)
    local v = it.vals[get_item_idx(it)] or it.vals[1]
    local vtxt = sel and ('< ' .. v .. ' >') or v
    local vl = ui.label(vtxt, b.x + 14, b.y + 44, sel and 0xFFFFFF or 0xF5C76B, 20)
    fn_cards_ui[b.key] = { box = bx, tlbl = tl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  ui.box(14, 424, 612, 44, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('OK / E-Dial: Step Value   |   Fn / INFO: Shooting Info   |   MENU: Main Menu', 26, 437, 0xD0D7E2, 14)
  built_screen = 'fn'
  ui.render()
end

local m42_lenses = {
  { name = 'Helios 44-2 58mm f/2.0',    fl = '58mm', stops = {'1.4','2.0','2.8','4.0','5.6','8.0','11','16'}, min_i = 2, stop_i = 3 },
  { name = 'Yashica ML 50mm f/1.4',     fl = '50mm', stops = {'1.4','2.0','2.8','4.0','5.6','8.0','11','16'}, min_i = 1, stop_i = 1 },
  { name = 'Super-Takumar 55mm f/1.8',  fl = '55mm', stops = {'1.8','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },
  { name = 'SMC Takumar 35mm f/2.0',    fl = '35mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },
  { name = 'Jupiter-9 85mm f/2.0',      fl = '85mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },
  { name = 'Super-Takumar 135mm f/2.5', fl = '135mm',stops = {'2.5','4.0','5.6','8.0','11','16','22'},        min_i = 1, stop_i = 2 },
}
local m42_idx = 1
local ev_steps = 0 -- in 1/3 EV (-6..+6 => -2.0..+2.0)
local ev_labels = {'-2.0','-1.7','-1.3','-1.0','-0.7','-0.3','0.0','+0.3','+0.7','+1.0','+1.3','+1.7','+2.0'}
local mf_locked = false
local tv_table = {'1/4000','1/2000','1/1000','1/500','1/250','1/125','1/60','1/30','1/15','1/8','1/4','1/2','1s'}

local function load_m42_state()
  local txt = cam.read_sd_file('C:\\M42LENS.TXT')
  if not txt then return end
  cam.setting_set(0xd2, 1)
  for i, l in ipairs(m42_lenses) do
    if string.find(txt, l.name, 1, true) then
      m42_idx = i
      for si, st in ipairs(l.stops) do
        if string.find(txt, '@ F' .. st .. ' ', 1, true) then l.stop_i = si; break end
      end
      break
    end
  end
end

local function save_m42_state()
  local l = m42_lenses[m42_idx]
  cam.setting_set(0xd2, 1)
  cam.write_sd_file('C:\\M42LENS.TXT', l.name .. ' @ F' .. l.stops[l.stop_i] .. ' (' .. l.fl .. ')\n')
end

local function draw_m42_menu()
  if built_screen == 'm42' then
    for i, l in ipairs(m42_lenses) do
      local rw = m42_rows_ui[i]
      local sel = (i == m42_idx)
      local ftxt = 'F ' .. l.stops[l.stop_i] .. '  (' .. l.fl .. ')'
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)
        ui.set_color(rw.flbl, sel and 0xFFFFFF or 0x88C0D0)
        rw.sel = sel
      end
      if rw.ftxt ~= ftxt then
        ui.set_text(rw.flbl, ftxt)
        rw.ftxt = ftxt
      end
    end
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 52, 0x1A202C, 0xD49B2A, 6, 2)
  ui.label('M42 / MANUAL LENS PROFILES', 28, 28, 0xFFFFFF, 20)
  ui.label('SR + Av Metering', 462, 32, 0xF5C76B, 14)
  ui.box(14, 76, 612, 340, 0x161B24, 0x3A404D, 6, 2)
  m42_rows_ui = {}
  for i, l in ipairs(m42_lenses) do
    local y = 88 + (i - 1) * 52
    local sel = (i == m42_idx)
    local ftxt = 'F ' .. l.stops[l.stop_i] .. '  (' .. l.fl .. ')'
    local bx = ui.box(26, y, 588, 44, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, 5, sel and 2 or 1)
    local nl = ui.label(l.name, 40, y + 12, sel and 0x101216 or 0xECEFF4, 16)
    local fl = ui.label(ftxt, 440, y + 12, sel and 0xFFFFFF or 0x88C0D0, 16)
    m42_rows_ui[i] = { box = bx, nlbl = nl, flbl = fl, sel = sel, ftxt = ftxt }
  end
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('U/D: Pick Lens  |  Front Dial: F-Stop  |  OK: Activate & Save to SD', 26, 438, 0xD0D7E2, 14)
  built_screen = 'm42'
  ui.render()
end

