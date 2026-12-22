-- Pentax K10D PentH4X Unified Design System, Chrome Helpers & i18n Strings
-- Single source of truth for palette, layout geometry, widgets, and localization.

local T = {
  -- Surfaces
  bg        = 0x0C0F14,
  surface   = 0x151A22,
  card      = 0x1B212C,
  card_alt  = 0x171C26,
  chrome_bg = 0x141923,
  frost     = 0x080810, -- RGB565 0x0842 -> hardware 4-bit alpha 0xB over Layer A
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
  sel_bg    = 0xC97A10,
  sel_bd    = 0xFFD27D,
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
    rec = 'Rec Mode', play = 'Playback', setup = 'Set-up', custom = 'Custom Setting',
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

local chrome = {}

function chrome.begin(bg)
  ui.clear()
  ui.set_bg(bg or T.bg)
end

-- Unified 50px top header bar with crisp left accent rail + optional right badge
function chrome.header(title, badge, accent, badge_col)
  local ac = accent or T.setup
  ui.box(12, 10, 616, 50, T.chrome_bg, ac, 6, 2)
  ui.box(14, 16, 5, 38, ac, ac, 2, 0)
  ui.label(title, 28, 24, T.white, 20)
  if badge and badge ~= '' then
    local bw = math.min(240, math.max(96, #badge * 9 + 18))
    local bx = 620 - bw
    ui.box(bx, 19, bw, 32, T.card, T.border_hi, 5, 1)
    ui.label(badge, bx + 10, 27, badge_col or T.value, 14)
  end
end

-- Unified 356px main content frame
function chrome.body(accent)
  ui.box(12, 68, 616, 356, T.surface, accent or T.border, 6, 2)
end

-- Unified 38px bottom key-legend bar
function chrome.footer(hint)
  ui.box(12, 432, 616, 38, T.chrome_bg, T.border, 6, 1)
  ui.label(hint, 24, 443, T.muted, 14)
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
  chrome.begin()
  chrome.header(title, badge, ac, T.value)
  chrome.body(ac)
  if detail and detail ~= '' then
    ui.box(28, 86, 584, 44, T.card, T.border, 6, 1)
    ui.label(detail, 42, 100, T.info, 14)
  end
  ui.label(line1 or '', 32, 148, T.text, 16)
  if line2 and line2 ~= '' then
    ui.label(line2, 32, 178, T.value, 14)
  end
  -- Cancel button (left)
  local c_sel = not sel_yes
  ui.box(116, 226, 186, 56, c_sel and T.play or T.card, c_sel and T.white or T.border_hi, 6, c_sel and 3 or 1)
  ui.label(tr('cancel'), 176, 244, T.white, 20)
  -- Action button (right)
  ui.box(338, 226, 186, 56, sel_yes and ac or T.card, sel_yes and T.sel_bd or T.border_hi, 6, sel_yes and 3 or 1)
  ui.label(yes_lbl or tr('ok'), 392, 244, T.white, 20)
  if msg and msg ~= '' then
    ui.box(28, 308, 584, 44, T.card, T.ok, 6, 1)
    ui.label(msg, 42, 322, T.ok, 14)
  end
  chrome.footer('L/R: ' .. tr('cancel') .. ' / ' .. (yes_lbl or tr('ok')) .. '   |   OK: Confirm   |   MENU: ' .. tr('back'))
  ui.render()
end

-- Unified battery meter widget (graphical battery icon + bars)
function chrome.battery_widget(x, y, lvl)
  local lv = lvl or 0
  local col = (lv >= 2) and T.ok or ((lv == 1) and T.warn or T.value)
  ui.box(x, y, 36, 18, T.bg, col, 3, 1)
  ui.box(x + 36, y + 5, 4, 8, col, col, 1, 0)
  local bars = (lv >= 3) and 3 or ((lv == 2) and 2 or ((lv == 1) and 1 or 3))
  for i = 0, bars - 1 do
    ui.box(x + 3 + i * 10, y + 3, 8, 12, col, col, 1, 0)
  end
end
