-- Example SD Card Override Script (SD:/MENU.LUA or SD:/LUA/MENU.LUA)
-- Drop this file onto a Pentax K10D SD card to override the built-in stock menus
-- with a custom M42 Manual Glass Profile & Aperture Priority HUD!

local lenses = {
  { name = 'Helios 44-2 58mm f/2.0',    fl = '58mm',  max_ap = 'f/2.0' },
  { name = 'Yashica ML 50mm f/1.4',     fl = '50mm',  max_ap = 'f/1.4' },
  { name = 'Super-Takumar 135mm f/3.5', fl = '135mm', max_ap = 'f/3.5' },
  { name = 'Jupiter-9 85mm f/2.0',      fl = '85mm',  max_ap = 'f/2.0' },
  { name = 'Flektogon 35mm f/2.4',      fl = '35mm',  max_ap = 'f/2.4' },
}
local fstops = { 'f/1.4', 'f/2.0', 'f/2.8', 'f/4.0', 'f/5.6', 'f/8.0', 'f/11', 'f/16' }

local sel = 1
local ap_idx = 3

local function draw()
  ui.clear()
  ui.set_bg(0x10151E)
  ui.box(14, 12, 612, 54, 0x1A2332, 0x4EC9B0, 6, 2)
  ui.label(cam.model() .. '  [SD:/MENU.LUA OVERRIDE]', 28, 24, 0xFFFFFF, 20)
  ui.label('Loaded live from SD card  |  FW ' .. cam.fw_version(), 28, 46, 0x4EC9B0, 14)

  ui.box(14, 78, 356, 336, 0x161D29, 0x3A4559, 6, 2)
  ui.label('M42 MANUAL LENS PROFILES', 28, 92, 0xF5C76B, 16)
  for i, lens in ipairs(lenses) do
    local y = 122 + (i - 1) * 56
    local active = (i == sel)
    ui.box(26, y, 332, 48, active and 0x264F78 or 0x1E2634, active and 0x4EC9B0 or 0x333D4F, 6, active and 2 or 1)
    ui.label((active and '> ' or '  ') .. lens.name, 38, y + 14, active and 0xFFFFFF or 0xD4D9E2, 16)
  end

  local cur = lenses[sel]
  ui.box(382, 78, 244, 336, 0x161D29, 0x3A4559, 6, 2)
  ui.label('ACTIVE M42 PROFILE', 396, 92, 0x7ED321, 16)
  ui.label('Lens:    ' .. cur.fl, 396, 128, 0xFFFFFF, 16)
  ui.label('Max Ap:  ' .. cur.max_ap, 396, 156, 0x88C0D0, 16)
  ui.label('Dial F:  ' .. fstops[ap_idx], 396, 184, 0xF5C76B, 20)
  ui.label('Mode:    Av (Manual Glass)', 396, 224, 0xECEFF4, 14)
  ui.label('Focus:   SAFOX Confirm ON', 396, 250, 0x7ED321, 14)
  ui.label('SR Lock: ' .. cur.fl, 396, 276, 0x88C0D0, 14)
  ui.label('LCD Br:  ' .. tostring(cam.setting_get(0x98)), 396, 302, 0xD4D9E2, 14)
  ui.label('EV Meter', 396, 336, 0x9AA5B4, 14)
  ui.bar(396, 360, 214, 18, 56, 0x4EC9B0)

  ui.box(14, 424, 612, 44, 0x1A2332, 0x3A4559, 6, 1)
  ui.label('U/D: Lens  |  E-Dial/L/R: F-Stop  |  MENU: Stock K10D Menus', 28, 437, 0xD4D9E2, 14)
  ui.render()
end

function on_input(ev)
  if ev.menu then
    cam.reload_default_ui()
    return
  end
  if ev.down or (ev.rear_dial and ev.rear_dial > 0) then
    sel = (sel % #lenses) + 1
    draw()
  elseif ev.up or (ev.rear_dial and ev.rear_dial < 0) then
    sel = ((sel - 2) % #lenses) + 1
    draw()
  elseif ev.right or ev.ok or (ev.front_dial and ev.front_dial > 0) then
    ap_idx = (ap_idx % #fstops) + 1
    draw()
  elseif ev.left or (ev.front_dial and ev.front_dial < 0) then
    ap_idx = ((ap_idx - 2) % #fstops) + 1
    draw()
  end
end

draw()
