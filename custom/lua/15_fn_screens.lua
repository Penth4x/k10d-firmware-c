-- Pentax K10D Authentic Fn Quick Menu & Dedicated 4-Way Sub-Screens
-- (White Balance + 2D G-M/B-A Fine-Tune Grid, Drive Mode, ISO Speed, Flash Mode)

-- Authentic Pentax K10D 4-Way Fn Compass + Top Corner Shortcuts:
--   U+L = M42 Lens Picker, UP = Drive Mode, U+R = Film Stocks
--   LEFT = White Balance, RIGHT = ISO Speed, DOWN = Flash Mode
local fn_items = {
  up    = { title = 'Drive Mode',    sub = 'drive_pick', sid = 0x00, vals = {'Single', 'Continuous', 'Self-Timer 12s', 'Self-Timer 2s', 'Remote', 'AEB 3-Shot', 'Interval 3x'}, idx = 1, offset = 0 },
  left  = { title = 'White Balance', sub = 'wb_tune',    sid = nil,  vals = {'AWB', 'Daylight', 'Shade', 'Cloudy', 'Tungsten', 'Fluorescent', 'Flash', 'Manual K'}, idx = 1, offset = 0 },
  down  = { title = 'Flash Mode',    sub = 'flash_pick', sid = 0x10, vals = {'Auto', 'Flash On', 'Slow Sync', 'Wireless', 'Off'}, idx = 5, offset = 0 },
  right = { title = 'ISO Speed',     sub = 'iso_pick',   sid = 0x0f, iso_ext = true, vals = {'AUTO', 'ISO 50', 'ISO 100', 'ISO 200', 'ISO 400', 'ISO 800', 'ISO 1600', 'ISO 3200', 'ISO 6400', 'ISO 12800'}, idx = 1, offset = 0 },
  ul    = { title = 'Lens Picker',   sub = 'm42' },
  ur    = { title = 'Film Stocks',   sub = 'lut' },
  dl    = { title = 'Crop / Desq',   sub = 'crop_pick' },
  dr    = { title = 'Programs',      sub = 'programs' },
  ext   = {},
}
local fn_sel = 'right'
local auto_iso = {
  ranges = {
    { lo = 100, hi = 400,  tag = '100-400'  },
    { lo = 100, hi = 800,  tag = '100-800'  },
    { lo = 100, hi = 1600, tag = '100-1600' },
    { lo = 100, hi = 3200, tag = '100-3200' },
    { lo = 100, hi = 6400, tag = '100-6400' },
  },
  idx = 2, -- Pentax K10D default Auto ISO range: 100-800
}
local function fn_item_display(key)
  if key == 'ul' then
    return (fn_items.ext.lens_label and fn_items.ext.lens_label()) or 'M42 Lens'
  elseif key == 'ur' then
    return (fn_items.ext.film_label and fn_items.ext.film_label()) or 'Natural'
  elseif key == 'dl' then
    return (fn_items.ext.crop_label and fn_items.ext.crop_label()) or '3:2 Full'
  elseif key == 'dr' then
    return (fn_items.ext.prog_label and fn_items.ext.prog_label()) or 'Recipes'
  end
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

-- ---- Authentic 4-Way Fn Compass + U+L Lens / U+R Film / D+L Crop-Desq Corners ----
local function draw_fn()
  local layout = {
    { key = 'ul',    x = 12,  y = 74,  w = 198, h = 104, tag = 'U+L', short = true, col = T.info,  lbl = 'Lens' },
    { key = 'up',    x = 221, y = 74,  w = 198, h = 104, tag = 'UP',  short = true,                lbl = 'Drive' },
    { key = 'ur',    x = 430, y = 74,  w = 198, h = 104, tag = 'U+R', short = true, col = T.pro,   lbl = 'Film' },
    { key = 'left',  x = 12,  y = 190, w = 302, h = 104, tag = 'LEFT' },
    { key = 'right', x = 326, y = 190, w = 302, h = 104, tag = 'RIGHT' },
    { key = 'dl',    x = 12,  y = 306, w = 198, h = 104, tag = 'D+L', short = true, col = T.value, lbl = 'Crop/Desq' },
    { key = 'down',  x = 221, y = 306, w = 198, h = 104, tag = 'DOWN', short = true,               lbl = 'Flash' },
    { key = 'dr',    x = 430, y = 306, w = 198, h = 104, tag = 'D+R', short = true, col = T.ok,    lbl = 'Programs' },
  }
  if built_screen == 'fn' and fn_cards_ui and fn_cards_ui.dr then
    for _, b in ipairs(layout) do
      local uiw = fn_cards_ui[b.key]
      local sel = (fn_sel == b.key)
      local v = fn_item_display(b.key)
      local vtxt = b.short and string.sub(v, 1, 13) or (sel and ('< ' .. v .. ' >') or v)
      if uiw.sel ~= sel then
        ui.set_box(uiw.box, sel and T.sel_bg or T.card, sel and T.sel_bd or (b.col or T.border_hi), sel and 3 or 1)
        ui.set_color(uiw.tlbl, sel and T.sel_fg or (b.col or T.muted))
        ui.set_color(uiw.vlbl, sel and T.sel_fg or T.value)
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
  chrome.header(cam.model() .. '  ' .. tr('fn'), 'OK: Open', T.setup, T.value)
  chrome.body(T.setup)
  fn_cards_ui = {}
  for _, b in ipairs(layout) do
    local it = fn_items[b.key]
    local sel = (fn_sel == b.key)
    local bx = ui.box(b.x, b.y, b.w, b.h, sel and T.sel_bg or T.card, sel and T.sel_bd or (b.col or T.border_hi), 8, sel and 3 or 1)
    local tsz = b.short and 16 or 18
    local ttxt = '[' .. b.tag .. '] ' .. (b.lbl or it.title)
    local tl = ui.label(ttxt, b.x + 12, b.y + 12, sel and T.sel_fg or (b.col or T.muted), tsz)
    local v = fn_item_display(b.key)
    local vtxt = b.short and string.sub(v, 1, 13) or (sel and ('< ' .. v .. ' >') or v)
    local vsz = b.short and ((#vtxt > 10) and 18 or 20) or ((#vtxt > 12) and 24 or 28)
    local vy = (vsz >= 28) and (b.y + 48) or (b.y + 52)
    local vl = ui.label(vtxt, b.x + 12, vy, sel and T.sel_fg or T.value, vsz)
    fn_cards_ui[b.key] = { box = bx, tlbl = tl, vlbl = vl, sel = sel, vtxt = vtxt }
  end
  chrome.footer('4-Way | U+L:Lens | U+R:Film | D+L:Crop | D+R:Programs | OK:Open')
  built_screen = 'fn'
  ui.render()
end

-- ---- Dedicated 1-Screen Crop & Anamorphic Desqueeze Picker (Fn -> D+L) ----
fn_items._crop_ui = nil
fn_items._crop_modes = {
  { lbl = '3:2 Full',     dim = '3872x2592', w = 126, h = 84, desq = false },
  { lbl = '4:3 Classic',  dim = '3456x2592', w = 112, h = 84, desq = false },
  { lbl = '4:5 Portrait', dim = '2072x2592', w = 67,  h = 84, desq = false },
  { lbl = '1:1 Square',   dim = '2592x2592', w = 84,  h = 84, desq = false },
  { lbl = '16:9 Cinema',  dim = '3872x2176', w = 126, h = 71, desq = false },
  { lbl = '65:24 XPan',   dim = '3872x1428', w = 126, h = 46, desq = false },
  { lbl = '1.33x Anam',   dim = '5152x2592', w = 168, h = 84, desq = true  },
  { lbl = '1.50x Anam',   dim = '5824x2592', w = 189, h = 84, desq = true  },
  { lbl = '1.80x Anam',   dim = '6976x2592', w = 227, h = 84, desq = true  },
  { lbl = '2.00x Cinema', dim = '7744x2592', w = 252, h = 84, desq = true  },
}

function fn_items._crop_upd(u, cur)
  local BW, BH = 126, 84
  local cm = fn_items._crop_modes[cur] or fn_items._crop_modes[1]
  local bx = 326 + (294 - BW) // 2
  local by = 306 + (102 - BH) // 2
  local fx = 326 + (294 - cm.w) // 2
  local fy = 306 + (102 - cm.h) // 2
  ui.set_rect(u.frame_box, fx, fy, cm.w, cm.h)
  ui.set_box(u.frame_box, T.card_alt, cm.desq and T.pro or T.value, 2)
  if cm.desq then
    local wing = (cm.w - BW) // 2
    if wing >= 14 then
      ui.set_rect(u.arr_l, fx + (wing - 8) // 2, by + (BH - 16) // 2, 16, 20)
      ui.set_rect(u.arr_r, bx + BW + (wing - 8) // 2, by + (BH - 16) // 2, 16, 20)
      ui.set_text(u.arr_l, '<')
      ui.set_text(u.arr_r, '>')
    else
      ui.set_text(u.arr_l, '')
      ui.set_text(u.arr_r, '')
    end
    ui.set_rect(u.tag1, bx + (BW - 24) // 2, by + 22, 40, 18)
    ui.set_color(u.tag1, T.muted)
    ui.set_text(u.tag1, '3:2')
    ui.set_rect(u.tag2, bx + (BW - 84) // 2, by + 44, 88, 18)
    ui.set_color(u.tag2, T.pro)
    ui.set_text(u.tag2, 'STRETCH')
  else
    ui.set_text(u.arr_l, '')
    ui.set_text(u.arr_r, '')
    local tag = (cur == 1) and '3:2 FULL' or 'CROP'
    local tw = (cur == 1) and 66 or 40
    ui.set_rect(u.tag1, fx + (cm.w - tw) // 2, fy + (cm.h - 14) // 2, 76, 18)
    ui.set_color(u.tag1, T.value)
    ui.set_text(u.tag1, tag)
    ui.set_text(u.tag2, '')
  end
end

function fn_items.draw_crop_pick()
  local cur = (fn_items.ext.crop_get and fn_items.ext.crop_get()) or 1
  local modes = fn_items._crop_modes
  local cm = modes[cur] or modes[1]
  local BW, BH = 126, 84

  -- Fast incremental dirty-rect update: ZERO ui.clear(), ZERO widget realloc, ONLY touch 2 rows + preview box!
  if built_screen == 'crop_pick' and fn_items._crop_ui then
    local u = fn_items._crop_ui
    if u.cur ~= cur then
      local old_i = u.cur
      if old_i and u.rows[old_i] then
        local r = u.rows[old_i]
        ui.set_box(r.box, (old_i % 2 == 0) and T.card or T.card_alt, T.border, 1)
        ui.set_color(r.nlbl, T.text)
        ui.set_color(r.dlbl, T.muted)
      end
      if u.rows[cur] then
        local r = u.rows[cur]
        ui.set_box(r.box, T.sel_bg, T.sel_bd, 2)
        ui.set_color(r.nlbl, T.sel_fg)
        ui.set_color(r.dlbl, T.white)
      end
      if u.hdr_lbl then ui.set_text(u.hdr_lbl, cm.lbl) end
      fn_items._crop_upd(u, cur)
      u.cur = cur
    end
    ui.render()
    return
  end

  chrome.begin()
  local hdr_lbl = chrome.header('CROP & ANAMORPHIC DESQUEEZE', cm.lbl, T.setup, T.value, 186)
  chrome.body(T.setup)

  local rows = {}
  -- Left column: 6 Aspect Crops (indices 1..6)
  ui.label('ASPECT CROP (3:2 SENSOR)', 24, 72, T.muted, 14)
  for i = 1, 6 do
    local m = modes[i]
    local y = 94 + (i - 1) * 52
    local sel = (i == cur)
    local b = ui.box(20, y, 294, 44, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 0, sel and 2 or 1)
    local nl = ui.label(m.lbl, 32, y + 12, sel and T.sel_fg or T.text, 16)
    local dl = ui.label(m.dim, 206, y + 13, sel and T.white or T.muted, 14)
    rows[i] = { box = b, nlbl = nl, dlbl = dl }
  end

  -- Right column: 4 Anamorphic Desqueeze modes (indices 7..10) + Frame Preview Box
  ui.label('ANAMORPHIC DESQUEEZE', 330, 72, T.pro, 14)
  for i = 7, 10 do
    local m = modes[i]
    local y = 94 + (i - 7) * 52
    local sel = (i == cur)
    local b = ui.box(326, y, 294, 44, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 0, sel and 2 or 1)
    local nl = ui.label(m.lbl, 338, y + 12, sel and T.sel_fg or T.text, 16)
    local dl = ui.label(m.dim, 512, y + 13, sel and T.white or T.muted, 14)
    rows[i] = { box = b, nlbl = nl, dlbl = dl }
  end

  -- Visual frame ratio preview card (bottom-right): 1 movable frame_box + 4 static 3:2 reference edges
  ui.box(326, 306, 294, 102, T.surface, T.border_hi, 0, 1)
  local bx = 326 + (294 - BW) // 2
  local by = 306 + (102 - BH) // 2
  local frame_box = ui.box(bx, by, BW, BH, T.card_alt, T.value, 0, 2)
  -- Static 3:2 sensor outline (4 flat 2px edge bars built once, stays visible over stretched anamorphic box)
  ui.box(bx, by, BW, 2, T.muted, T.muted, 0, 0)
  ui.box(bx, by + BH - 2, BW, 2, T.muted, T.muted, 0, 0)
  ui.box(bx, by, 2, BH, T.muted, T.muted, 0, 0)
  ui.box(bx + BW - 2, by, 2, BH, T.muted, T.muted, 0, 0)
  local arr_l = ui.label('', bx - 16, by + 34, T.pro, 16)
  local arr_r = ui.label('', bx + BW + 8, by + 34, T.pro, 16)
  local tag1  = ui.label('', bx + 30, by + 22, T.value, 14)
  local tag2  = ui.label('', bx + 30, by + 44, T.pro, 14)

  fn_items._crop_ui = {
    cur = cur, hdr_lbl = hdr_lbl, rows = rows,
    frame_box = frame_box, arr_l = arr_l, arr_r = arr_r, tag1 = tag1, tag2 = tag2,
  }
  fn_items._crop_upd(fn_items._crop_ui, cur)

  chrome.footer('U/D,Dial:Pick | L/R:Crop<->Desq | GREEN:3:2 | OK:Apply | MENU:Back')
  built_screen = 'crop_pick'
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

-- ---- Drive Mode Visual Picker (in-place LVGL widget reuse) ----
local function draw_drive_pick()
  local it = fn_items.up
  local cur = get_item_idx(it)
  local badge = it.vals[cur] or 'Single'

  if built_screen == 'drive_pick' and fn_items.drv_ui then
    local u = fn_items.drv_ui
    if u.badge_lbl and u.badge_txt ~= badge then
      ui.set_text(u.badge_lbl, badge); u.badge_txt = badge
    end
    for i = 1, #it.vals do
      local rw = u.rows[i]
      local sel = (i == cur)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.dlbl, sel and T.white or T.muted)
        rw.sel = sel
      end
    end
    ui.render()
    return
  end

  chrome.begin()
  local blbl = chrome.header('DRIVE MODE', badge, T.rec, T.value, 176)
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
  local urows = {}
  for i, nm in ipairs(it.vals) do
    local y = 80 + (i - 1) * 47
    local sel = (i == cur)
    local bx = ui.box(24, y, 592, 41, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    local nl = ui.label(nm, 38, y + 11, sel and T.sel_fg or T.text, 16)
    local dl = ui.label(descs[i] or '', 238, y + 12, sel and T.white or T.muted, 14)
    urows[i] = { box = bx, nlbl = nl, dlbl = dl, sel = sel }
  end
  chrome.footer('U/D / Dial: Select Drive Mode   |   OK: Confirm   |   MENU: ' .. tr('back'))
  fn_items.drv_ui = { badge_lbl = blbl, badge_txt = badge, rows = urows }
  built_screen = 'drive_pick'
  ui.render()
end

-- ---- ISO Sensitivity Visual Picker (in-place LVGL widget reuse) ----
local function draw_iso_pick()
  local it = fn_items.right
  local cur = get_item_idx(it)
  local ar = auto_iso.ranges[auto_iso.idx] or auto_iso.ranges[2]
  local auto_on = (cur == 1)
  local notes = {
    'Auto ISO (' .. ar.tag .. ') - Camera adjusts ISO automatically within range',
    'Unlocked ISO 50 (Pull -1 EV) - Lowest gain for bright daylight & wide f-stops',
    'Base ISO 100 - Maximum dynamic range & lowest noise',
    'ISO 200 - Ideal everyday daylight sensitivity',
    'ISO 400 - Fast shutter / overcast / indoor balance',
    'ISO 800 - Low-light handheld shooting',
    'ISO 1600 - Stock K10D ceiling + Proto #2 Auto 4-Pass NR',
    'Unlocked ISO 3200 (SvD 0x48 AFE) + Proto #2 16-Pass NR',
    'Unlocked ISO 6400 (SvD 0x50 AFE) + Proto #2 16-Pass NR',
    'Unlocked ISO 12800 (Max AFE+PreGain) + Proto #2 16-Pass NR',
  }
  local sel_txt = 'Selected: ' .. fn_item_display('right')
  local note_txt = notes[cur] or ''

  if built_screen == 'iso_pick' and auto_iso.ui then
    local u = auto_iso.ui
    for i = 1, #it.vals do
      local c = u.cards[i]
      local sel = (i == cur)
      local is_auto = (i == 1)
      local is_ext = (i == 2 or i >= 8)
      if c.sel ~= sel then
        ui.set_box(c.box, sel and T.sel_bg or T.card, sel and T.sel_bd or (is_auto and T.info or (is_ext and T.pro or T.border_hi)), sel and 3 or 1)
        ui.set_color(c.tlbl, sel and T.sel_fg or (is_auto and T.info or (is_ext and T.pro or T.muted)))
        ui.set_color(c.vlbl, sel and T.white or (is_auto and T.info or (is_ext and T.value or T.text)))
        c.sel = sel
      end
    end
    if u.auto_on ~= auto_on then
      ui.set_box(u.range_box, T.card, auto_on and T.info or T.border, auto_on and 2 or 1)
      ui.set_color(u.range_hdr, auto_on and T.info or T.muted)
      u.auto_on = auto_on
    end
    for ri = 1, #auto_iso.ranges do
      local rb = u.rboxes[ri]
      local rsel = (ri == auto_iso.idx)
      local rbg = rsel and (auto_on and T.sel_bg or T.border_hi) or T.surface
      local rbd = rsel and (auto_on and T.sel_bd or T.info) or T.border
      local rcol = rsel and T.white or T.muted
      if rb.bg ~= rbg or rb.bd ~= rbd or rb.sel ~= rsel then
        ui.set_box(rb.box, rbg, rbd, rsel and 2 or 1)
        ui.set_color(rb.lbl, rcol)
        rb.bg = rbg; rb.bd = rbd; rb.sel = rsel
      end
    end
    if u.sel_txt ~= sel_txt then ui.set_text(u.sel_lbl, sel_txt); u.sel_txt = sel_txt end
    if u.note_txt ~= note_txt then ui.set_text(u.note_lbl, note_txt); u.note_txt = note_txt end
    ui.render()
    return
  end

  chrome.begin()
  local step_lbl = (cam.setting_get(0xb3) == 1) and 'Step: As EV | UNLOCKED' or '50..12800 UNLOCKED'
  chrome.header('ISO SENSITIVITY', step_lbl, T.custom, T.info)
  chrome.body(T.custom)
  -- 5x2 Extended ISO Card Grid: AUTO, 50, 100, 200, 400 / 800, 1600, 3200, 6400, 12800
  local ucards = {}
  for i, nm in ipairs(it.vals) do
    local col = (i - 1) % 5
    local row = (i - 1) // 5
    local x = 24 + col * 120
    local y = 84 + row * 68
    local sel = (i == cur)
    local is_auto = (i == 1)
    local is_ext = (i == 2 or i >= 8)
    local bx = ui.box(x, y, 112, 60, sel and T.sel_bg or T.card, sel and T.sel_bd or (is_auto and T.info or (is_ext and T.pro or T.border_hi)), 6, sel and 3 or 1)
    local tl, vl
    if is_auto then
      tl = ui.label('ISO', x + 40, y + 7, sel and T.sel_fg or T.info, 14)
      vl = ui.label('AUTO', x + 26, y + 28, sel and T.white or T.info, 20)
    else
      local num = string.match(nm, '(%d+)') or nm
      tl = ui.label(is_ext and 'EXT ISO' or 'ISO', x + (is_ext and 24 or 40), y + 7, sel and T.sel_fg or (is_ext and T.pro or T.muted), 14)
      vl = ui.label(num, x + ((#num >= 5) and 16 or ((#num >= 4) and 24 or 34)), y + 28, sel and T.white or (is_ext and T.value or T.text), 20)
    end
    ucards[i] = { box = bx, tlbl = tl, vlbl = vl, sel = sel }
  end
  -- Authentic Pentax K10D Auto ISO Range selector strip (100-400 .. 100-6400)
  local rbox = ui.box(24, 224, 592, 68, T.card, auto_on and T.info or T.border, 6, auto_on and 2 or 1)
  local rhdr = ui.label('AUTO ISO RANGE (UP / DOWN):', 38, 232, auto_on and T.info or T.muted, 14)
  local urboxes = {}
  for ri, r in ipairs(auto_iso.ranges) do
    local rx = 38 + (ri - 1) * 114
    local rsel = (ri == auto_iso.idx)
    local rbg = rsel and (auto_on and T.sel_bg or T.border_hi) or T.surface
    local rbd = rsel and (auto_on and T.sel_bd or T.info) or T.border
    local bx = ui.box(rx, 254, 106, 30, rbg, rbd, 5, rsel and 2 or 1)
    local lb = ui.label(r.tag, rx + ((#r.tag >= 8) and 10 or 16), 261, rsel and T.white or T.muted, 14)
    urboxes[ri] = { box = bx, lbl = lb, bg = rbg, bd = rbd, sel = rsel }
  end
  -- Noise / DR hint card
  ui.box(24, 304, 592, 66, T.card, T.border, 6, 1)
  local slbl = ui.label(sel_txt, 38, 316, T.value, 16)
  local nlbl = ui.label(note_txt, 38, 342, T.text, 14)
  chrome.footer('L/R: ISO (AUTO..12800) | U/D: Auto Range | OK: Apply | MENU: ' .. tr('back'))
  auto_iso.ui = {
    cards = ucards,
    range_box = rbox, range_hdr = rhdr, rboxes = urboxes,
    sel_lbl = slbl, sel_txt = sel_txt,
    note_lbl = nlbl, note_txt = note_txt,
    auto_on = auto_on,
  }
  built_screen = 'iso_pick'
  ui.render()
end

-- ---- Flash Mode & Flash EV Picker (in-place LVGL widget reuse) ----
local function draw_flash_pick()
  local it = fn_items.down
  local cur = get_item_idx(it)
  local ft = flash_ev * 5
  local fsign = (ft > 0) and '+' or ((ft < 0) and '-' or '')
  local fa = math.abs(ft)
  local fev_str = string.format('Flash EV %s%d.%d', fsign, fa // 10, fa % 10)
  local fev_line = string.format('Flash Compensation:  %s%d.%d EV  (L/R to adjust -2.0..+1.0)', fsign, fa // 10, fa % 10)

  if built_screen == 'flash_pick' and fn_items.fl_ui then
    local u = fn_items.fl_ui
    if u.badge_lbl and u.badge_txt ~= fev_str then
      ui.set_text(u.badge_lbl, fev_str); u.badge_txt = fev_str
    end
    for i = 1, #it.vals do
      local rw = u.rows[i]
      local sel = (i == cur)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.dlbl, sel and T.white or T.muted)
        rw.sel = sel
      end
    end
    if u.fev_txt ~= fev_line then
      ui.set_text(u.fev_lbl, fev_line); u.fev_txt = fev_line
    end
    ui.render()
    return
  end

  chrome.begin()
  local blbl = chrome.header('FLASH MODE', fev_str, T.setup, T.value, 168)
  chrome.body(T.setup)
  local descs = {
    'Automatic P-TTL flash firing in low light',
    'Forced fill-flash on every exposure',
    'Slow-speed sync for balanced ambient background',
    'P-TTL wireless optical controller mode',
    'Flash disabled (ambient light only)',
  }
  local urows = {}
  for i, nm in ipairs(it.vals) do
    local y = 84 + (i - 1) * 52
    local sel = (i == cur)
    local bx = ui.box(24, y, 592, 44, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    local nl = ui.label(nm, 38, y + 12, sel and T.sel_fg or T.text, 16)
    local dl = ui.label(descs[i] or '', 214, y + 13, sel and T.white or T.muted, 14)
    urows[i] = { box = bx, nlbl = nl, dlbl = dl, sel = sel }
  end
  ui.box(24, 356, 592, 48, T.card, T.border_hi, 6, 1)
  local flbl = ui.label(fev_line, 38, 372, T.info, 14)
  chrome.footer('U/D: Flash Mode   |   L/R: Flash EV   |   OK: Apply   |   MENU: ' .. tr('back'))
  fn_items.fl_ui = { badge_lbl = blbl, badge_txt = fev_str, rows = urows, fev_lbl = flbl, fev_txt = fev_line }
  built_screen = 'flash_pick'
  ui.render()
end

-- ---- Live SAFOX VIII Optical Phase-Detection Scope (Fn -> D+R) ----
-- Reads live A/B line-sensor waveforms directly from Companion RAM (0x3d000) via cam.safox_read()
-- and plots dual cyan/amber optical curves + split-prism phase alignment gauge in-place (zero flicker).
fn_items.ps_pair = 1
fn_items.ps_ui = nil

local function ps_fmt_lag(lag_x100)
  local sgn = (lag_x100 > 0) and '+' or ((lag_x100 < 0) and '-' or ' ')
  local a = math.abs(lag_x100)
  return string.format('%s%d.%02d px', sgn, a // 100, a % 100)
end

function fn_items.draw_phase_scope()
  local d = (cam.safox_read and cam.safox_read(fn_items.ps_pair or 1)) or nil
  -- Circuit breaker: if the companion deferred cmd 0x60 mid-AF-burst (0xd1.b0=0), back off 300ms;
  -- after 2 consecutive failures, pause auto-polling until release or OK so CPUCOM is never flooded.
  if d and not d.ok then
    fn_items.ps_errs = (fn_items.ps_errs or 0) + 1
    fn_items.ps_holdoff = 6
    if fn_items.ps_errs >= 2 then
      fn_items.ps_paused = true
      fn_items.ps_tail = 0
    end
    if built_screen == 'phase_scope' and fn_items.ps_ui then return end
  elseif d and d.ok then
    fn_items.ps_errs = 0
  end
  local af = (cam.af_info and cam.af_info()) or {}
  local pair_txt = (d and d.name) and string.format('%s (%dpx)', d.name, d.n or 0) or 'P0 Center-H'

  -- Fast unchanged-frame short-circuit: skip all LVGL widget updates & flush when data did not move.
  local pint = af.pint_um or 0
  if built_screen == 'phase_scope' and fn_items.ps_ui and d and d.ok
     and d.sig and d.sig == fn_items.ps_ui.last_sig
     and d.idx == fn_items.ps_ui.last_pair
     and pint == fn_items.ps_ui.last_pint then
    return
  end

  -- Plot geometry: 48 columns x 12 px = 576 px wide (x=32..608), y=92..252 (160 px tall)
  local PX0, PY_TOP, PY_H, COL_W = 32, 92, 156, 12
  local PY_BOT = PY_TOP + PY_H

  local verdict_txt, verdict_col, bar_col
  local lag_x100 = (d and d.lag_x100) or 0
  local r_pct    = (d and d.r_pct) or 0
  local contrast = (d and d.contrast) or 0
  local edge_pk  = (d and d.edge_pk) or 0
  local has_sig  = d and d.ok and (not d.low_light) and edge_pk >= 45 and r_pct >= 55
  local locked   = has_sig and r_pct >= 75 and math.abs(lag_x100) <= 30
  if not (d and d.ok) then
    verdict_txt = 'COMPANION READ UNAVAILABLE'
    verdict_col = T.err; bar_col = T.muted
  elseif d.low_light then
    verdict_txt = 'LOW LIGHT / LENS CAP ON  (hold half-press)'
    verdict_col = T.warn; bar_col = T.warn
  elseif edge_pk < 45 then
    verdict_txt = string.format('BLURRY / LOW EDGE (E=%d) - AIM AT EDGE', edge_pk)
    verdict_col = T.muted; bar_col = T.muted
  elseif r_pct < 55 then
    verdict_txt = string.format('OUT OF RANGE / LOW CORR   r=%d%%', r_pct)
    verdict_col = T.muted; bar_col = T.muted
  elseif locked then
    verdict_txt = 'IN FOCUS   ' .. ps_fmt_lag(lag_x100) .. string.format('   r=%d%%', r_pct)
    verdict_col = T.ok; bar_col = T.ok
  elseif lag_x100 < 0 then
    verdict_txt = '<< FRONT FOCUS   ' .. ps_fmt_lag(lag_x100) .. string.format('   r=%d%%', r_pct)
    verdict_col = 0x38D9F5; bar_col = 0x38D9F5
  else
    verdict_txt = 'BACK FOCUS >>   ' .. ps_fmt_lag(lag_x100) .. string.format('   r=%d%%', r_pct)
    verdict_col = 0xFFB020; bar_col = 0xFFB020
  end

  local stat_hex = string.format('%08X', (d and d.status) or 0)
  local meta_txt = string.format('PINT: %+d um  |  EDGE: %d  |  SPAN: %d (%d..%d)  |  ST: %s',
    pint, edge_pk, contrast, (d and d.min_v) or 0, (d and d.max_v) or 0, stat_hex)

  -- Compute split-prism indicator X positions (center = 320, +/- 210 px max at +/- 10.0 px lag)
  local shift_px = 0
  if has_sig then
    shift_px = (lag_x100 * 21) // 100
    if shift_px > 210 then shift_px = 210 elseif shift_px < -210 then shift_px = -210 end
  end
  local ax_cur = 320 + shift_px - 10
  local bx_cur = 320 - shift_px - 10

  if built_screen ~= 'phase_scope' or not fn_items.ps_ui then
    chrome.begin()
    local blbl = chrome.header('SAFOX VIII PHASE SCOPE', pair_txt, T.setup, T.ok, 210)
    chrome.body(T.setup)

    -- Dual-trace optical oscilloscope panel
    ui.box(24, 68, 592, 196, 0x0B0F14, T.border_hi, 6, 1)
    -- Subtle reference grid lines (25%, 50%, 75% horizontal + center vertical)
    ui.box(32, PY_TOP + 39,  576, 1, 0x1B2430, 0x1B2430, 0, 0)
    ui.box(32, PY_TOP + 78,  576, 1, 0x243040, 0x243040, 0, 0)
    ui.box(32, PY_TOP + 117, 576, 1, 0x1B2430, 0x1B2430, 0, 0)
    ui.box(320, PY_TOP,      1, PY_H, 0x243040, 0x243040, 0, 0)
    -- Legend inside plot header
    ui.box(36, 76, 12, 8, 0x38D9F5, 0x38D9F5, 0, 0)
    ui.label('A-SENSOR', 54, 73, 0x38D9F5, 14)
    ui.box(156, 76, 12, 8, 0xFFB020, 0xFFB020, 0, 0)
    ui.label('B-SENSOR', 174, 73, 0xFFB020, 14)
    ui.label('0..676 ADU (auto-scaled)', 400, 73, T.muted, 14)

    -- 48 reusable A-trace (cyan) + 48 reusable B-trace (amber) flat (radius=0) curve segments
    local bars_a, bars_b, prev_a, prev_b = {}, {}, {}, {}
    for i = 1, 48 do
      local x = PX0 + (i - 1) * COL_W
      bars_a[i] = ui.box(x,     PY_BOT - 4, COL_W - 1, 4, 0x38D9F5, 0x38D9F5, 0, 0)
      bars_b[i] = ui.box(x + 2, PY_BOT - 4, COL_W - 5, 4, 0xFFB020, 0xFFB020, 0, 0)
      prev_a[i] = -1
      prev_b[i] = -1
    end

    -- Split-prism alignment gauge
    ui.box(24, 272, 592, 74, T.card, T.border_hi, 6, 1)
    ui.label('<< FRONT', 36, 280, 0x38D9F5, 14)
    ui.label('ALIGN TO CENTER', 256, 280, T.muted, 14)
    ui.label('BACK >>', 542, 280, 0xFFB020, 14)
    -- Track + center green lock zone
    ui.box(40, 312, 560, 14, 0x161B22, T.border, 4, 1)
    ui.box(306, 304, 28, 30, 0x143320, T.ok, 4, 2)
    local cur_a = ui.box(310, 306, 20, 12, 0x38D9F5, 0x38D9F5, 2, 0)
    local cur_b = ui.box(310, 320, 20, 12, 0xFFB020, 0xFFB020, 2, 0)

    -- Live focus verdict + telemetry card
    local vcard = ui.box(24, 354, 592, 62, T.card, bar_col, 6, 2)
    local vlbl  = ui.label(verdict_txt, 38, 362, verdict_col, 18)
    local mlbl  = ui.label(meta_txt, 38, 390, T.muted, 14)

    chrome.footer('Hold Half-Press/AF: Live | U/D,Dial: Pair | OK: Poll | MENU: Back')
    fn_items.ps_ui = {
      blbl = blbl, btxt = pair_txt,
      bars_a = bars_a, bars_b = bars_b,
      prev_a = prev_a, prev_b = prev_b,
      cur_a = cur_a, cur_b = cur_b,
      last_ax = -1, last_bx = -1,
      vcard = vcard, vcol = bar_col,
      vlbl = vlbl, vtxt = verdict_txt, vfg = verdict_col,
      mlbl = mlbl, mtxt = meta_txt,
      last_locked = false,
      last_sig = nil, last_pair = nil, last_pint = nil,
    }
    built_screen = 'phase_scope'
  end

  local u = fn_items.ps_ui
  if u.btxt ~= pair_txt then ui.set_text(u.blbl, pair_txt); u.btxt = pair_txt end
  if u.vtxt ~= verdict_txt then ui.set_text(u.vlbl, verdict_txt); u.vtxt = verdict_txt end
  if u.vfg  ~= verdict_col then ui.set_color(u.vlbl, verdict_col); u.vfg = verdict_col end
  if u.vcol ~= bar_col then ui.set_box(u.vcard, T.card, bar_col, 2); u.vcol = bar_col end
  if u.mtxt ~= meta_txt then ui.set_text(u.mlbl, meta_txt); u.mtxt = meta_txt end

  -- Update split-prism alignment markers only when moved
  if ui.set_rect then
    if u.last_ax ~= ax_cur then ui.set_rect(u.cur_a, ax_cur, 306, 20, 12); u.last_ax = ax_cur end
    if u.last_bx ~= bx_cur then ui.set_rect(u.cur_b, bx_cur, 320, 20, 12); u.last_bx = bx_cur end
  end
  if u.last_locked ~= locked then
    local ca = locked and T.ok or 0x38D9F5
    local cb = locked and T.ok or 0xFFB020
    ui.set_box(u.cur_a, ca, ca, 0)
    ui.set_box(u.cur_b, cb, cb, 0)
    u.last_locked = locked
  end

  -- Update only changed columns of the 48-segment cyan (A) & amber (B) waveforms
  local ta = (d and d.a) or nil
  local tb = (d and d.b) or nil
  if ui.set_rect and ta and tb then
    local prev_ya, prev_yb = nil, nil
    for i = 1, 48 do
      local x = PX0 + (i - 1) * COL_W
      local ya = PY_BOT - 5 - ((ta[i] or 0) * (PY_H - 6)) // 100
      local yb = PY_BOT - 5 - ((tb[i] or 0) * (PY_H - 6)) // 100
      local y0a = (prev_ya and math.min(prev_ya, ya) or ya) - 1
      local h_a = (prev_ya and math.abs(ya - prev_ya) or 0) + 4
      local y0b = prev_yb and math.min(prev_yb, yb) or yb
      local h_b = (prev_yb and math.abs(yb - prev_yb) or 0) + 2
      local ka = y0a * 1024 + h_a
      local kb = y0b * 1024 + h_b
      if u.prev_a[i] ~= ka then
        ui.set_rect(u.bars_a[i], x, y0a, COL_W - 1, h_a)
        u.prev_a[i] = ka
      end
      if u.prev_b[i] ~= kb then
        ui.set_rect(u.bars_b[i], x + 2, y0b, COL_W - 5, h_b)
        u.prev_b[i] = kb
      end
      prev_ya, prev_yb = ya, yb
    end
  end
  if d and d.ok then
    u.last_sig  = d.sig
    u.last_pair = d.idx
    u.last_pint = pint
  end
  ui.render()
end
