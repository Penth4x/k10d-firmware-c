-- Pentax K10D PentH4X Unified Design System, Chrome Helpers & i18n Strings
-- Single source of truth for palette, layout geometry, widgets, and localization.

local T = {
  -- Surfaces
  bg        = 0x0C0F14,
  surface   = 0x151A22,
  card      = 0x1B212C,
  card_alt  = 0x171C26,
  chrome_bg = 0x141923,
  frost     = 0x080810, -- RGB565 0x0842 -> hardware 4-bit alpha 0xA (even, non-blink) over Layer A
  key_trans = 0xFF00FF, -- RGB565 0xF81F -> hardware 4-bit alpha 0x0 (transparent)

  -- Borders
  border    = 0x2F3848,
  border_hi = 0x475569,

  -- Pentax Tab & Feature Accents
  rec       = 0xD93829, -- Rec Mode Crimson
  play      = 0x2E8B57, -- Playback Emerald
  setup     = 0xD49B2A, -- Set-up Amber/Gold
  custom    = 0x3A7BD5, -- Custom Setting Cobalt
  pro       = 0xA855F7, -- PentH4X Pro Tools Violet
  diag      = 0x38BDF8, -- Hardware Telemetry Cyan

  -- Selection & Semantic States
  sel_bg    = 0xE29A1A,
  sel_bd    = 0xFFE299,
  sel_fg    = 0x0C0F14,
  text      = 0xF1F5F9,
  muted     = 0x8E9AAF,
  value     = 0xF5C76B,
  info      = 0x7DD3FC,
  ok        = 0x4ADE80,
  warn      = 0xFB923C,
  danger    = 0xEF4444,
  white     = 0xFFFFFF,
}

-- i18n-ready string table (keyed by CameraSettingsStore 0xA9: 0=EN, 1=FR, 2=DE, 3=ES)
local I18N = {
  [0] = {
    rec = 'Rec Mode', play = 'Playback', setup = 'Set-up', custom = 'Custom',
    info = 'STATUS', fn = 'Fn QUICK MENU', cancel = 'Cancel', ok = 'OK',
    back = 'Back', save = 'Save', format = 'Format', delete = 'Delete', reset = 'Reset',
    menu_hint = 'L/R: Tab   U/D: Select   OK/Dial: Change   MENU: Status',
  },
  [1] = {
    rec = 'Prise vue', play = 'Lecture', setup = 'Reglages', custom = 'Perso.',
    info = 'STATUT', fn = 'MENU RAPIDE Fn', cancel = 'Annuler', ok = 'OK',
    back = 'Retour', save = 'Enreg.', format = 'Formater', delete = 'Effacer', reset = 'Reinit.',
    menu_hint = 'G/D: Onglet   H/B: Choisir   OK/Mol: Changer   MENU: Statut',
  },
  [2] = {
    rec = 'Aufnahme', play = 'Wiederg.', setup = 'Einstell.', custom = 'Benutzer',
    info = 'STATUS', fn = 'Fn SCHNELLMENU', cancel = 'Abbrechen', ok = 'OK',
    back = 'Zuruck', save = 'Sichern', format = 'Format.', delete = 'Loschen', reset = 'Reset',
    menu_hint = 'L/R: Reiter   O/U: Wahl   OK/Rad: Andern   MENU: Status',
  },
  [3] = {
    rec = 'Grabacion', play = 'Reprod.', setup = 'Ajustes', custom = 'Personal.',
    info = 'ESTADO', fn = 'MENU RAPIDO Fn', cancel = 'Cancelar', ok = 'OK',
    back = 'Atras', save = 'Guardar', format = 'Formatear', delete = 'Borrar', reset = 'Restab.',
    menu_hint = 'I/D: Pest.   A/B: Selec.   OK/Dial: Cambiar   MENU: Estado',
  },
}

local function tr(key)
  local lang = cam.setting_get(0xa9) or 0
  local tbl = I18N[lang] or I18N[0]
  return tbl[key] or I18N[0][key] or key
end

local function fmt_signed(n)
  local v = n or 0
  return (v > 0 and ('+' .. tostring(v))) or tostring(v)
end

-- Human-readable storage & file size formatter (pure 32-bit int math, zero float)
local function fmt_kb(kb)
  local k = kb or 0
  if k < 0 then k = 0 end
  if k <= 1000 then
    return string.format('%d KB', k)
  end
  if k < 1024000 then
    local mb10 = (k * 10 + 512) // 1024
    if mb10 < 10000 then
      return string.format('%d.%d MB', mb10 // 10, mb10 % 10)
    end
  end
  local gb10 = ((k // 1024) * 10 + 512) // 1024
  return string.format('%d.%d GB', gb10 // 10, gb10 % 10)
end

local function fmt_bytes(b)
  local n = b or 0
  if n < 0 then n = 0 end
  if n < 1024 then return string.format('%d B', n) end
  return fmt_kb((n + 512) // 1024)
end

local function fmt_sd_pair(fkb, tkb)
  local f, t = fkb or 0, tkb or 0
  if f < 0 then f = 0 end
  if t < 0 then t = 0 end
  if t <= 1000 then
    return string.format('%d / %d KB', f, t)
  elseif t < 1024000 and f > 1000 then
    local fm10 = (f * 10 + 512) // 1024
    local tm10 = (t * 10 + 512) // 1024
    if tm10 < 10000 then
      return string.format('%d.%d / %d.%d MB', fm10 // 10, fm10 % 10, tm10 // 10, tm10 % 10)
    end
  end
  if t >= 1023949 and f >= 1023949 then
    local fg10 = ((f // 1024) * 10 + 512) // 1024
    local tg10 = ((t // 1024) * 10 + 512) // 1024
    return string.format('%d.%d / %d.%d GB', fg10 // 10, fg10 % 10, tg10 // 10, tg10 % 10)
  end
  return fmt_kb(f) .. ' / ' .. fmt_kb(t)
end

local chrome = {}

function chrome.begin(bg, key)
  built_screen = nil
  local reused = false
  local k = key or screen
  if k and ui.frame then
    reused = ui.frame(k) and true or false
  else
    ui.clear()
  end
  ui.set_bg(bg or T.bg)
  return reused
end

-- Unified 54px top header bar with crisp left accent rail + optional right badge
-- Returns badge label handle (if badge is non-empty) so in-place screens can update it.
function chrome.header(title, badge, accent, badge_col, fixed_bw)
  local ac = accent or T.setup
  ui.box(12, 8, 616, 54, T.chrome_bg, ac, 6, 2)
  ui.box(14, 14, 6, 42, ac, ac, 2, 0)
  local tsz = (#(title or '') > 20) and 20 or 24
  local ty = (tsz == 24) and 21 or 24
  ui.label(title, 28, ty, T.white, tsz)
  if badge and badge ~= '' then
    local bw = fixed_bw or math.min(256, math.max(108, #badge * 11 + 24))
    local bx = 620 - bw
    ui.box(bx, 17, bw, 36, T.card, T.border_hi, 5, 1)
    return ui.label(badge, bx + 10, 25, badge_col or T.value, 18)
  end
  return nil
end

-- Unified 356px main content frame
function chrome.body(accent)
  ui.box(12, 68, 616, 356, T.surface, accent or T.border, 6, 2)
end

-- Unified 42px bottom key-legend bar (18px/16px high-contrast text, auto-compacted to prevent clipping)
function chrome.footer(hint)
  ui.box(12, 430, 616, 42, T.chrome_bg, T.border, 6, 1)
  local h = hint or ''
  if #h > 64 then h = h:gsub('%s%s+', ' ') end
  if #h > 68 then h = h:gsub(' | ', '|') end
  local fsz = (#h > 52) and 16 or 18
  local fy = (fsz == 16) and 442 or 441
  ui.label(h, 22, fy, T.text, fsz)
end

-- Vertical page scrollbar on right edge of body frame
function chrome.scrollbar(page, total_pages, accent)
  if (total_pages or 1) <= 1 then return end
  local tx, ty, th = 614, 80, 330
  ui.box(tx, ty, 6, th, T.card, T.border, 3, 0)
  local kh = math.max(32, th // total_pages)
  local ky = ty + ((page - 1) * (th - kh)) // math.max(1, total_pages - 1)
  ui.box(tx, ky, 6, kh, accent or T.setup, accent or T.setup, 3, 0)
end

-- Unified 2-button confirmation dialog (Format SD, Reset Settings, Delete Photo, Dust Removal)
function chrome.confirm_dialog(title, badge, line1, line2, detail, sel_yes, yes_lbl, accent, msg)
  local ac = accent or T.danger
  chrome.begin(nil, 'confirm:' .. tostring(title or ''))
  chrome.header(title, badge, ac, T.value)
  chrome.body(ac)
  local has_det = (detail and detail ~= '') and true or false
  ui.box(28, 86, has_det and 584 or 0, has_det and 44 or 0, T.card, T.border, 6, 1)
  ui.label(has_det and detail or '', 42, 100, T.info, 14)
  ui.label(line1 or '', 32, 148, T.text, 16)
  ui.label(line2 or '', 32, 178, T.value, 14)
  -- Cancel button (left)
  local c_sel = not sel_yes
  ui.box(116, 226, 186, 56, c_sel and T.play or T.card, c_sel and T.white or T.border_hi, 6, c_sel and 3 or 1)
  ui.label(tr('cancel'), 176, 244, T.white, 20)
  -- Action button (right)
  ui.box(338, 226, 186, 56, sel_yes and ac or T.card, sel_yes and T.sel_bd or T.border_hi, 6, sel_yes and 3 or 1)
  ui.label(yes_lbl or tr('ok'), 392, 244, T.white, 20)
  local has_msg = (msg and msg ~= '') and true or false
  ui.box(28, 308, has_msg and 584 or 0, has_msg and 44 or 0, T.card, T.ok, 6, 1)
  ui.label(has_msg and msg or '', 42, 322, T.ok, 14)
  chrome.footer('L/R: ' .. tr('cancel') .. ' / ' .. (yes_lbl or tr('ok')) .. '   |   OK: Confirm   |   MENU: ' .. tr('back'))
  ui.render()
end

-- Authentic K10D battery telemetry evaluator (matches cpu/src/hardware/battery_monitor.c):
--   kind: 2 = Body D-LI50, 3 = Grip D-BG2, 4 = AC Adapter (blvl == 0 on AC!)
--   blvl: 4 = Full (3 bars), 3 = Half (2 bars), 2 = Low (~15-20% warning, 1 bar),
--         1 = Empty/Depleted (auto-shutdown), 0 = unpolled or AC
--   ok_write: AC or blvl >= 3 (refuses Low=2 and Empty=1; allows unpolled 0/0 in QEMU)
--   ok_flash: AC or blvl >= 3 STRICT (also fails closed if telemetry is unpolled/0!)
function chrome.eval_battery(blvl, bnoload, bkind)
  local lv = blvl or 0
  local ad = bnoload or 0
  local kd = bkind or 0
  if kd == 4 then
    return { lvl = lv, noload = ad, kind = kd, is_ac = true, is_low = false,
             ok_write = true, ok_flash = true, bars = 3, label = 'AC' }
  end
  if kd == 2 or kd == 3 then
    if lv >= 4 then
      return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = false,
               ok_write = true, ok_flash = true, bars = 3, label = 'FULL' }
    elseif lv == 3 then
      return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = false,
               ok_write = true, ok_flash = true, bars = 2, label = 'HALF' }
    elseif lv == 2 then
      return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = true,
               ok_write = false, ok_flash = false, bars = 1, label = 'LOW' }
    elseif lv == 1 then
      return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = true,
               ok_write = false, ok_flash = false, bars = 0, label = 'EMPTY' }
    else
      local known_dead = (ad > 0)
      return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = known_dead,
               ok_write = not known_dead, ok_flash = false, bars = 0, label = known_dead and 'LOW' or 'UNK' }
    end
  end
  -- kind == 0 (no companion battery packet yet, e.g. QEMU): allow non-flash writes,
  -- but fail-closed on NOR reflashing until companion confirms AC or >= Half.
  return { lvl = lv, noload = ad, kind = kd, is_ac = false, is_low = false,
           ok_write = true, ok_flash = false, bars = 3, label = 'UNK' }
end

function chrome.battery_status(poll_now)
  local blvl, bnoload, bload, bkind = cam.battery(poll_now and true or false)
  local st = chrome.eval_battery(blvl, bnoload, bkind)
  st.load = bload or 0
  return st
end
cam.eval_battery = chrome.eval_battery
cam.battery_status = chrome.battery_status

-- Unified battery meter widget (matches K10D stock 1..4 bars + AC indicator, bold for 2.5" TFT)
function chrome.battery_widget(x, y, lvl, kind)
  local lv = lvl or 0
  local kd = kind or 0
  if kd == 4 then
    ui.box(x, y, 48, 24, T.bg, T.ok, 4, 2)
    ui.label('AC', x + 10, y + 3, T.ok, 18)
    return
  end
  local col, bars
  if lv >= 4 then
    col, bars = T.ok, 3
  elseif lv == 3 then
    col, bars = T.ok, 2
  elseif lv == 2 then
    col, bars = T.warn, 1
  elseif lv == 1 then
    col, bars = T.danger, 0
  else
    col, bars = T.value, 3
  end
  ui.box(x, y, 46, 24, T.bg, col, 4, 2)
  ui.box(x + 46, y + 6, 5, 12, col, col, 1, 0)
  for i = 0, bars - 1 do
    ui.box(x + 4 + i * 13, y + 4, 10, 16, col, col, 1, 0)
  end
end
