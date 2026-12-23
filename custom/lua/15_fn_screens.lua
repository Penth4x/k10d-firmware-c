-- Pentax K10D Authentic Fn Quick Menu & Dedicated 4-Way Sub-Screens
-- (White Balance + 2D G-M/B-A Fine-Tune Grid, Drive Mode, ISO Speed, Flash Mode)

-- Authentic Pentax K10D 4-Way Fn Compass:
--   UP = Drive Mode, LEFT = White Balance, RIGHT = ISO Speed, DOWN = Flash Mode
local fn_items = {
  up    = { title = 'Drive Mode',    sub = 'drive_pick', sid = 0x00, vals = {'Single', 'Continuous', 'Self-Timer 12s', 'Self-Timer 2s', 'Remote', 'AEB 3-Shot', 'Interval 3x'}, idx = 1, offset = 0 },
  left  = { title = 'White Balance', sub = 'wb_tune',    sid = 0x68, vals = {'AWB', 'Daylight', 'Shade', 'Cloudy', 'Tungsten', 'Fluorescent', 'Flash', 'Manual K'}, idx = 1, offset = 0 },
  down  = { title = 'Flash Mode',    sub = 'flash_pick', sid = 0x10, vals = {'Auto', 'Flash On', 'Slow Sync', 'Wireless', 'Off'}, idx = 5, offset = 0 },
  right = { title = 'ISO Speed',     sub = 'iso_pick',   sid = 0x0f, vals = {'AUTO', 'ISO 100', 'ISO 200', 'ISO 400', 'ISO 800', 'ISO 1600'}, idx = 1, offset = 0 },
}
local fn_sel = 'right'
local auto_iso = {
  ranges = {
    { lo = 100, hi = 400,  tag = '100-400'  },
    { lo = 100, hi = 800,  tag = '100-800'  },
    { lo = 100, hi = 1600, tag = '100-1600' },
    { lo = 200, hi = 800,  tag = '200-800'  },
    { lo = 200, hi = 1600, tag = '200-1600' },
  },
  idx = 2, -- Pentax K10D default Auto ISO range: 100-800
}
local function fn_item_display(key)
  local it = fn_items[key]
  local idx = get_item_idx(it)
  local v = it.vals[idx] or it.vals[1]
  if key == 'right' and idx == 1 then
    local ar = auto_iso.ranges[auto_iso.idx] or auto_iso.ranges[2]
    return 'AUTO ' .. ar.tag
  end
  return v
end
local function apply_iso_to_hw()
  local idx = get_item_idx(fn_items.right)
  local iso_val = (idx == 1) and 0 or (tonumber(string.match(fn_items.right.vals[idx] or '', '(%d+)')) or 200)
  local ar = auto_iso.ranges[auto_iso.idx] or auto_iso.ranges[2]
  if cam.set_iso then cam.set_iso(iso_val, ar.lo, ar.hi) end
end
local wb_fine = { ba = 0, gm = 0 } -- Blue(-7)..Amber(+7), Magenta(-7)..Green(+7)
local wb_kelvin = { 'Auto', '5200K', '7500K', '6000K', '3200K', '4000K', '5500K', '5600K' }
local flash_ev = 0 -- -2.0 .. +1.0 in 0.5 EV steps

-- ---- Authentic 4-Way Fn Compass ----
local function draw_fn()
  local layout = {
    { key = 'up',    x = 176, y = 82,  w = 288, h = 94, tag = 'UP' },
    { key = 'left',  x = 24,  y = 196, w = 282, h = 94, tag = 'LEFT' },
    { key = 'right', x = 334, y = 196, w = 282, h = 94, tag = 'RIGHT' },
    { key = 'down',  x = 176, y = 310, w = 288, h = 94, tag = 'DOWN' },
  }
  if built_screen == 'fn' then
    for _, b in ipairs(layout) do
      local it = fn_items[b.key]
      local uiw = fn_cards_ui[b.key]
      local sel = (fn_sel == b.key)
      local v = fn_item_display(b.key)
      local vtxt = sel and ('< ' .. v .. ' >') or v
      if uiw.sel ~= sel then
        ui.set_box(uiw.box, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, sel and 3 or 1)
        ui.set_color(uiw.tlbl, sel and T.sel_fg or T.muted)
        ui.set_color(uiw.vlbl, sel and T.white or T.value)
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
  chrome.begin()
  chrome.header(cam.model() .. '  ' .. tr('fn'), 'OK: Sub-Screen', T.setup, T.value)
  chrome.body(T.setup)
  fn_cards_ui = {}
  for _, b in ipairs(layout) do
    local it = fn_items[b.key]
    local sel = (fn_sel == b.key)
    local bx = ui.box(b.x, b.y, b.w, b.h, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 8, sel and 3 or 1)
    local tl = ui.label('[' .. b.tag .. ']  ' .. it.title, b.x + 14, b.y + 14, sel and T.sel_fg or T.muted, 14)
    local v = fn_item_display(b.key)
    local vtxt = sel and ('< ' .. v .. ' >') or v
    local vl = ui.label(vtxt, b.x + 14, b.y + 46, sel and T.white or T.value, 20)
    fn_cards_ui[b.key] = { box = bx, tlbl = tl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  chrome.footer('4-Way: Select  |  E-Dial: Quick Step  |  OK: Detailed Picker  |  Fn/MENU: Status')
  built_screen = 'fn'
  ui.render()
end

-- ---- White Balance + Authentic Pentax 2D G-M / B-A Fine-Tune Grid ----
local function draw_wb_tune()
  chrome.begin()
  local it = fn_items.left
  local wi = get_item_idx(it)
  local wname = it.vals[wi] or 'AWB'
  local kstr = wb_kelvin[wi] or 'Auto'
  chrome.header('WHITE BALANCE & FINE-TUNE', wname .. ' (' .. kstr .. ')', T.setup, T.info)
  chrome.body(T.setup)

  -- Left column: WB preset list (8 presets)
  for i, nm in ipairs(it.vals) do
    local y = 80 + (i - 1) * 41
    local sel = (i == wi)
    ui.box(24, y, 250, 36, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(nm, 36, y + 9, sel and T.sel_fg or T.text, 14)
    ui.label(wb_kelvin[i] or '', 194, y + 9, sel and T.white or T.muted, 14)
  end

  -- Right column: Authentic Pentax 2D Color Shift Grid (B <-> A, M <-> G)
  local gx, gy, gs = 324, 96, 252
  ui.box(gx, gy, gs, gs, T.card, T.border_hi, 6, 2)
  -- Center crosshairs
  ui.box(gx + gs // 2, gy + 8, 2, gs - 16, T.border_hi, T.border_hi, 0, 0)
  ui.box(gx + 8, gy + gs // 2, gs - 16, 2, T.border_hi, T.border_hi, 0, 0)
  -- Axis labels: G (top), M (bottom), B (left), A (right)
  ui.label('G', gx + gs // 2 - 5, gy - 20, T.ok, 14)
  ui.label('M', gx + gs // 2 - 6, gy + gs + 6, 0xEC4899, 14)
  ui.label('B', gx - 20, gy + gs // 2 - 8, 0x38BDF8, 14)
  ui.label('A', gx + gs + 8, gy + gs // 2 - 8, T.value, 14)
  -- Active fine-tune reticle dot
  local px = gx + (gs // 2) + wb_fine.ba * 15
  local py = gy + (gs // 2) - wb_fine.gm * 15
  ui.box(px - 8, py - 8, 16, 16, T.sel_bg, T.white, 8, 2)
  -- Numeric coordinate pill below grid
  local coord = 'B/A: ' .. fmt_signed(wb_fine.ba) .. '   G/M: ' .. fmt_signed(wb_fine.gm)
  ui.label(coord, 344, 384, T.info, 16)
  chrome.footer('E-Dial: WB Preset  |  4-Way: Fine-Tune B-A/G-M  |  GREEN: Reset 0,0  |  OK: Apply')
  ui.render()
end

-- ---- Drive Mode Visual Picker ----
local function draw_drive_pick()
  chrome.begin()
  local it = fn_items.up
  local cur = get_item_idx(it)
  chrome.header('DRIVE MODE', it.vals[cur] or 'Single', T.rec, T.value)
  chrome.body(T.rec)
  local descs = {
    'Single-frame shutter release',
    'Continuous 3.0 fps burst shooting',
    '12-second self-timer with mirror lockup',
    '2-second mirror-up anti-shake timer',
    'Infrared remote control trigger',
    'Auto Exposure Bracketing (-1 / 0 / +1 EV)',
    '3-frame intervalometer timelapse sequence',
  }
  for i, nm in ipairs(it.vals) do
    local y = 80 + (i - 1) * 47
    local sel = (i == cur)
    ui.box(24, y, 592, 41, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(nm, 38, y + 11, sel and T.sel_fg or T.text, 16)
    ui.label(descs[i] or '', 238, y + 12, sel and T.white or T.muted, 14)
  end
  chrome.footer('U/D / Dial: Select Drive Mode   |   OK: Confirm   |   MENU: ' .. tr('back'))
  ui.render()
end

-- ---- ISO Sensitivity Visual Picker ----
local function draw_iso_pick()
  chrome.begin()
  local it = fn_items.right
  local cur = get_item_idx(it)
  local ar = auto_iso.ranges[auto_iso.idx] or auto_iso.ranges[2]
  local step_lbl = (cam.setting_get(0xb3) == 1) and 'Step: As EV' or 'Step: 1 EV'
  chrome.header('ISO SENSITIVITY', step_lbl, T.custom, T.info)
  chrome.body(T.custom)
  -- 6 horizontal ISO cards: AUTO + ISO 100..1600 (6 * 92 + 5 * 7 = 587px inside 24..616)
  for i, nm in ipairs(it.vals) do
    local x = 24 + (i - 1) * 99
    local sel = (i == cur)
    local is_auto = (i == 1)
    ui.box(x, 96, 92, 114, sel and T.sel_bg or T.card, sel and T.sel_bd or (is_auto and T.info or T.border_hi), 8, sel and 3 or 1)
    if is_auto then
      ui.label('ISO', x + 30, 114, sel and T.sel_fg or T.info, 14)
      ui.label('AUTO', x + 16, 146, sel and T.white or T.info, 20)
    else
      local num = string.match(nm, '(%d+)') or nm
      ui.label('ISO', x + 30, 114, sel and T.sel_fg or T.muted, 14)
      ui.label(num, x + ((#num >= 4) and 14 or 24), 146, sel and T.white or T.value, 20)
    end
  end
  -- Authentic Pentax K10D Auto ISO Range selector strip
  local auto_on = (cur == 1)
  ui.box(24, 224, 592, 68, T.card, auto_on and T.info or T.border, 6, auto_on and 2 or 1)
  ui.label('AUTO ISO RANGE (UP / DOWN):', 38, 232, auto_on and T.info or T.muted, 14)
  for ri, r in ipairs(auto_iso.ranges) do
    local rx = 38 + (ri - 1) * 114
    local rsel = (ri == auto_iso.idx)
    ui.box(rx, 254, 106, 30, rsel and (auto_on and T.sel_bg or T.border_hi) or T.surface, rsel and (auto_on and T.sel_bd or T.info) or T.border, 5, rsel and 2 or 1)
    ui.label(r.tag, rx + ((#r.tag >= 8) and 10 or 16), 261, rsel and T.white or T.muted, 14)
  end
  -- Noise / DR hint card
  local notes = {
    'Auto ISO (' .. ar.tag .. ') - Camera adjusts ISO automatically within range',
    'Base ISO 100 - Maximum dynamic range & lowest noise',
    'ISO 200 - Ideal everyday daylight sensitivity',
    'ISO 400 - Fast shutter / overcast / indoor balance',
    'ISO 800 - Low-light handheld shooting',
    'ISO 1600 - Maximum K10D hardware analog gain',
  }
  ui.box(24, 304, 592, 66, T.card, T.border, 6, 1)
  ui.label('Selected: ' .. fn_item_display('right'), 38, 316, T.value, 16)
  ui.label(notes[cur] or '', 38, 342, T.text, 14)
  chrome.footer('L/R / Dial: ISO (AUTO..1600)  |  U/D: Auto Range  |  OK: Apply  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- Flash Mode & Flash EV Picker ----
local function draw_flash_pick()
  chrome.begin()
  local it = fn_items.down
  local cur = get_item_idx(it)
  local ft = flash_ev * 5
  local fsign = (ft > 0) and '+' or ((ft < 0) and '-' or '')
  local fa = math.abs(ft)
  local fev_str = string.format('Flash EV %s%d.%d', fsign, fa // 10, fa % 10)
  chrome.header('FLASH MODE', fev_str, T.setup, T.value)
  chrome.body(T.setup)
  local descs = {
    'Automatic P-TTL flash firing in low light',
    'Forced fill-flash on every exposure',
    'Slow-speed sync for balanced ambient background',
    'P-TTL wireless optical controller mode',
    'Flash disabled (ambient light only)',
  }
  for i, nm in ipairs(it.vals) do
    local y = 84 + (i - 1) * 52
    local sel = (i == cur)
    ui.box(24, y, 592, 44, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(nm, 38, y + 12, sel and T.sel_fg or T.text, 16)
    ui.label(descs[i] or '', 214, y + 13, sel and T.white or T.muted, 14)
  end
  ui.box(24, 356, 592, 48, T.card, T.border_hi, 6, 1)
  ui.label('Flash Compensation:  ' .. fev_str .. ' EV  (L/R to adjust -2.0..+1.0)', 38, 372, T.info, 14)
  chrome.footer('U/D: Flash Mode   |   L/R: Flash EV   |   OK: Apply   |   MENU: ' .. tr('back'))
  ui.render()
end
