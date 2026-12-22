local mode_names = {
  [0] = 'GREEN', [1] = 'P', [2] = 'Sv', [3] = 'Tv', [4] = 'Av',
  [5] = 'TAv',   [6] = 'M', [7] = 'B',  [8] = 'X',  [9] = 'USER',
}

local function format_apex_tv(tvd)
  -- Pentax K10D Packet 'C' TvD: 0x00=unmetered, else 1/8 EV APEX units (Tv=7 => 1/125s around 0x58)
  if not tvd or tvd == 0 then return nil end
  local stops = (tvd - 0x20) / 8.0
  if stops >= 0 then
    local den = math.floor((2 ^ stops) + 0.5)
    if den >= 1 then return '1/' .. tostring(den) end
  else
    local sec = math.floor((2 ^ (-stops)) + 0.5)
    if sec >= 1 then return tostring(sec) .. 's' end
  end
  return nil
end

local function draw_info()
  local tel = cam.telemetry()
  local ae  = cam.ae_info()
  local af  = cam.af_info()
  local hs  = cam.hw_sensors()
  local blvl, bnoload = cam.battery()
  local lens = m42_lenses[m42_idx]
  local mode_str = mode_names[tel.mode_code or 4] or 'Av'
  local iso_i = get_item_idx(fn_items.right)
  local wb_i  = get_item_idx(fn_items.down)
  local drv_i = get_item_idx(fn_items.up)
  local f_str = lens.stops[lens.stop_i]
  local live_tv = format_apex_tv(ae.tvd)
  local tv_i = 2 + lens.stop_i + (iso_i - 2) + (ev_steps // 3)
  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
  local tv_txt = live_tv or tv_table[tv_i]
  local f_txt = 'F ' .. f_str
  local iso_txt = fn_items.right.vals[iso_i] or 'ISO 200'
  local ev_txt = 'EV Comp ' .. (ev_labels[ev_steps + 7] or '0.0') .. '  WB: ' .. (fn_items.down.vals[wb_i] or 'AWB')
  local bar_v = 50 + ev_steps * 8
  if bar_v < 0 then bar_v = 0 elseif bar_v > 100 then bar_v = 100 end
  local af_locked = mf_locked or ((af.af_mask0 or 0) ~= 0)
  local mf_txt = af_locked and 'SAFOX FOCUS LOCK [OK]' or ('AF-Pt: ' .. (tel.af_point or 'Center') .. ' | MF Confirm')
  local drv_txt = 'Drive:  ' .. (fn_items.up.vals[drv_i] or 'Single')
  local shot_txt = (last_shot_msg ~= '') and last_shot_msg or 'Live Hardware: Front=F-Stop | Rear=EV | S=HalfPress | SPC=Shutter'
  local shot_col = (last_shot_msg ~= '') and 0x00FF88 or 0x9AA5B4
  if built_screen == 'info' and info_ui then
    if info_ui.mf ~= af_locked then
      ui.set_box(info_ui.exp_box, 0x161B24, af_locked and 0x7ED321 or 0x3A404D, 2)
      ui.set_color(info_ui.mf_lbl, af_locked and 0x00FF88 or 0x7ED321)
      info_ui.mf = af_locked
    end
    if info_ui.tv ~= tv_txt then ui.set_text(info_ui.tv_lbl, tv_txt); info_ui.tv = tv_txt end
    if info_ui.f ~= f_txt then ui.set_text(info_ui.f_lbl, f_txt); info_ui.f = f_txt end
    if info_ui.iso ~= iso_txt then ui.set_text(info_ui.iso_lbl, iso_txt); info_ui.iso = iso_txt end
    if info_ui.ev ~= ev_txt then ui.set_text(info_ui.ev_lbl, ev_txt); info_ui.ev = ev_txt end
    if info_ui.bar_v ~= bar_v then ui.set_bar(info_ui.ev_bar, bar_v); info_ui.bar_v = bar_v end
    if info_ui.mf_txt ~= mf_txt then ui.set_text(info_ui.mf_lbl, mf_txt); info_ui.mf_txt = mf_txt end
    if info_ui.drv ~= drv_txt then ui.set_text(info_ui.drv_lbl, drv_txt); info_ui.drv = drv_txt end
    if info_ui.shot ~= shot_txt then
      ui.set_text(info_ui.shot_lbl, shot_txt)
      ui.set_color(info_ui.shot_lbl, shot_col)
      info_ui.shot = shot_txt
    end
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 54, 0x1A202C, 0xD49B2A, 6, 2)
  ui.label(cam.model() .. '  INFO  [' .. mode_str .. ']', 28, 28, 0xFFFFFF, 20)
  local batt_str = string.format('BATT:%d (%d)', blvl or 0, bnoload or 0)
  ui.label('FW ' .. cam.fw_version() .. ' | ' .. batt_str, 434, 32, 0xF5C76B, 14)
  -- Exposure readout block (live Companion Packet 'C' + Manual M42 F-stop + EV Comp)
  local exp_bx = ui.box(14, 78, 360, 178, 0x161B24, af_locked and 0x7ED321 or 0x3A404D, 6, 2)
  local tv_l = ui.label(tv_txt, 34, 96, 0xFFFFFF, 20)
  local f_l = ui.label(f_txt, 150, 96, 0xF5C76B, 20)
  local iso_l = ui.label(iso_txt, 250, 96, 0x88C0D0, 20)
  local ev_l = ui.label(ev_txt, 34, 140, 0xB8C0CC, 14)
  local ev_b = ui.bar(34, 168, 316, 18, bar_v, 0xF5A623)
  ui.label('-2      -1       0      +1      +2', 34, 194, 0x9AA5B4, 14)
  local mf_l = ui.label(mf_txt, 34, 222, af_locked and 0x00FF88 or 0x7ED321, 14)
  -- Status badges right column (live Companion CPU + M42 Lens + real CameraSettingsStore!)
  ui.box(386, 78, 240, 178, 0x161B24, 0x3A404D, 6, 2)
  local ff = tabs[1].items[1].vals[get_item_idx(tabs[1].items[1])]
  local cs = tabs[1].items[5].vals[get_item_idx(tabs[1].items[5])]
  ui.label('Format: ' .. ff, 400, 94, 0xECEFF4, 16)
  local drv_l = ui.label(drv_txt, 400, 122, 0xECEFF4, 14)
  ui.label('Meter:  ' .. (tel.metering or 'Multi'), 400, 148, 0xF5C76B, 14)
  ui.label('SR:     ' .. (tel.sr_switch and 'ON' or 'OFF') .. ' (' .. lens.fl .. ')', 400, 174, 0x88C0D0, 14)
  ui.label('Color:  ' .. recipes[recipe_idx].tag .. ' (' .. cs .. ')', 400, 200, 0xD0D7E2, 14)
  local us = cam.usb_stats()
  local usb_tag = (us.mode == 'off') and 'OFF' or (string.upper(us.mode) .. (us.configured and ' [HOST]' or ' [WAIT]'))
  ui.label('USB:    ' .. usb_tag, 400, 226, us.configured and 0x7ED321 or 0x9AA5B4, 14)
  -- Bottom quick status strip
  ui.box(14, 268, 612, 148, 0x161B24, 0x3A404D, 6, 1)
  local lens_tag = ((hs.lens_id or 0) == 0) and lens.name or string.format('K-Mount LensID 0x%02X', hs.lens_id or 0)
  ui.label('Lens: ' .. lens_tag .. '  [Front Dial = F-Stop | RAW = Lens Menu]', 28, 282, 0xF5C76B, 14)
  local sdi = cam.sd_info()
  local sd_str = (sdi.total_kb > 0) and (tostring(sdi.free_kb) .. '/' .. tostring(sdi.total_kb) .. ' KB' .. (sdi.label ~= '' and (' [' .. sdi.label .. ']') or '')) or 'No SD Card'
  ui.label('SD: ' .. sd_str .. '  |  RTC: ' .. cam.rtc_now(), 28, 310, 0x88C0D0, 14)
  ui.label('LCD (0x98): ' .. tostring(cam.setting_get(0x98)) .. ' | ApRing (0xD2): ' .. tostring(cam.setting_get(0xd2)) .. ' | Tone (0x55): ' .. tostring(cam.setting_get(0x55)), 28, 338, 0xECEFF4, 14)
  local shot_l = ui.label(shot_txt, 28, 376, shot_col, 14)
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('MENU: Main | Fn: Quick | RAW: M42 | PRV: Film LUT | GREEN: SD', 26, 438, 0xD0D7E2, 14)
  -- Live Top LCD sync (shot count remaining estimate)
  local est_rem = math.min(999, math.max(0, (sdi.free_kb or 0) // 250))
  cam.top_lcd((cam.setting_get(0x51) > 0) and 1 or 0, est_rem)
  info_ui = { exp_box = exp_bx, tv_lbl = tv_l, f_lbl = f_l, iso_lbl = iso_l, ev_lbl = ev_l, ev_bar = ev_b, mf_lbl = mf_l, drv_lbl = drv_l, shot_lbl = shot_l, mf = af_locked, tv = tv_txt, f = f_txt, iso = iso_txt, ev = ev_txt, bar_v = bar_v, mf_txt = mf_txt, drv = drv_txt, shot = shot_txt }
  built_screen = 'info'
  ui.render()
end

local sd_files = {}
local sd_idx = 1
local sd_msg = ''
local function scan_sd_scripts()
  sd_files = {}
  local roots = { {'C:\\', 'C:\\', '*.LUA'}, {'C:\\LUA', 'C:\\LUA\\', '*.LUA'} }
  for _, r in ipairs(roots) do
    local list = cam.list_dir(r[1], r[3], false)
    for _, f in ipairs(list) do
      sd_files[#sd_files + 1] = { path = r[2] .. f.name, name = f.name, size = f.size }
    end
  end
  if sd_idx > #sd_files then sd_idx = 1 end
end

local function draw_sd_browser()
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 52, 0x1A202C, 0x2E8B57, 6, 2)
  ui.label('SD CARD LUA SCRIPTS', 28, 28, 0xFFFFFF, 20)
  local fkb, tkb = cam.sd_free_kb()
  ui.label((tkb > 0) and (tostring(fkb) .. ' KB free') or 'No SD', 470, 32, 0x7ED321, 14)
  ui.box(14, 78, 612, 336, 0x161B24, 0x3A404D, 6, 2)
  if #sd_files == 0 then
    ui.label('No *.LUA scripts found on C:\\ or C:\\LUA', 36, 110, 0xF5C76B, 16)
    ui.label('Drop any MENU.LUA onto SD card to override or extend menus.', 36, 146, 0x9AA5B4, 14)
  else
    for i = 1, math.min(#sd_files, 6) do
      local f = sd_files[i]
      local y = 92 + (i - 1) * 50
      local sel = (i == sd_idx)
      ui.box(26, y, 588, 42, sel and 0x2E8B57 or 0x1E2430, sel and 0xFFFFFF or 0x2D3442, 4, sel and 2 or 1)
      ui.label(f.path, 40, y + 11, sel and 0xFFFFFF or 0xE5E9F0, 16)
      ui.label(tostring(f.size) .. ' B', 480, y + 12, sel and 0xFFFFFF or 0x88C0D0, 14)
    end
  end
  if sd_msg ~= '' then
    ui.label(sd_msg, 28, 390, 0xF5A623, 14)
  end
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('U/D: Select   |   OK: Run Script   |   MENU: Back to Main Menu', 26, 438, 0xD0D7E2, 14)
  ui.render()
end

local function draw_diag()
  ui.clear()
  ui.set_bg(0x0B0F17)
  ui.box(14, 14, 612, 50, 0x1A202C, 0x38BDF8, 6, 2)
  ui.label('K10D HW TELEMETRY', 28, 27, 0xFFFFFF, 20)
  ui.label('Live MMIO + CPUCOM', 448, 31, 0x38BDF8, 14)
  local tel = cam.telemetry()
  local ae  = cam.ae_info()
  local af  = cam.af_info()
  ui.box(14, 74, 612, 112, 0x151B26, 0x3A404D, 6, 1)
  ui.label('COMPANION CPU PACKETS (A/B/C/D/R/Y)', 28, 86, 0xF5C76B, 14)
  ui.label('AE (Pkt C): TvD=' .. tostring(ae.tvd) .. '  AvD=' .. tostring(ae.avd) .. '  SvD=' .. tostring(ae.svd) .. '  XvD=' .. tostring(ae.xvd), 28, 112, 0xECEFF4, 16)
  ui.label('AF (Pkt D/V/W): pint=' .. tostring(af.pint_um) .. 'um  shift=' .. tostring(af.pint_shift_um) .. 'um  SR=' .. tostring(tel.sr_status), 28, 144, 0x88C0D0, 16)
  ui.box(14, 198, 612, 134, 0x151B26, 0x3A404D, 6, 1)
  ui.label('MILBEAUT M-4 / PRIME LIVE MMIO REGISTERS', 28, 210, 0x7ED321, 14)
  local r_ccm0 = cam.mmio_read16(0x40100402) or 0
  local r_ccm4 = cam.mmio_read16(0x4010040a) or 0
  local r_ccm8 = cam.mmio_read16(0x40100412) or 0
  local r_chr0 = cam.mmio_read16(0x40100b02) or 0
  local di     = cam.display_info()
  local hs     = cam.hw_sensors()
  local mi     = cam.mem_info()
  ui.label(string.format('PRIME CCM [R,G,B]: 0x%03X / 0x%03X / 0x%03X  |  Chr: 0x%03X', r_ccm0, r_ccm4, r_ccm8, r_chr0), 28, 238, 0xECEFF4, 16)
  ui.label(string.format('LayerB FB: 0x%08X  |  LayerA: 0x%08X', di.layer_b or 0, di.layer_a or 0), 28, 270, 0xECEFF4, 16)
  ui.label(string.format('LensID: 0x%02X (%s) | Act: %d | Temp: %dC | D2=%d', hs.lens_id or 0, (hs.lens_id or 0) == 0 and 'M42' or 'K', hs.shutter_cnt or 0, hs.temp_c or 0, cam.setting_get(0xd2)), 28, 300, 0xF5C76B, 14)
  ui.box(14, 344, 612, 70, 0x151B26, 0x3A404D, 6, 1)
  local us = cam.usb_stats()
  ui.label(string.format('USB 2.0 HDC: %s (%s) | RX:%d TX:%d | MSC R:%d W:%d | REPL:%d', string.upper(us.mode), us.configured and 'HOST' or 'WAIT', us.rx or 0, us.tx or 0, us.msc_reads or 0, us.msc_writes or 0, us.cdc_cmds or 0), 28, 356, us.configured and 0x7ED321 or 0x88C0D0, 14)
  ui.label(string.format('MEM: Lua %dKB | Heap %d/%dKB (pool %dKB) | RTOS %d pools', mi.lua_kb or 0, (mi.heap_cur or 0)//1024, (mi.heap_peak or 0)//1024, (mi.sys_heap_bytes or 0)//1024, mi.rtos_pools or 0), 28, 382, 0x9AA5B4, 14)
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('AEL / DISP: Close   |   MENU: Main Menu   |   INFO: Shooting Info', 26, 438, 0xD0D7E2, 14)
  ui.render()
end

