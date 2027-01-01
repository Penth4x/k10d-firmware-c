-- Pentax K10D Unified Status/Shooting Info Screen, SD Script Browser & HW Telemetry Diagnostics

local mode_names = {
  [0] = 'GREEN', [1] = 'P', [2] = 'Sv', [3] = 'Tv', [4] = 'Av',
  [5] = 'TAv',   [6] = 'M', [7] = 'B',  [8] = 'X',  [9] = 'USER',
}

-- Exact Stock 1.31 ROM-table shutter & aperture formatters (zero float math!)
function m42_cfg.format_tv_pair(num, den, mode_str)
  if mode_str == 'B' then return 'BULB' end
  if not num or not den or num == 0 or den == 0 then return nil end
  if den == 1 then
    return tostring(num) .. '"'
  elseif num == 1 then
    return '1/' .. tostring(den)
  elseif den == 10 then
    return string.format('%d.%d"', num // 10, num % 10)
  else
    return string.format('%d/%d', num, den)
  end
end

function m42_cfg.format_fnum(fnum_x10)
  if not fnum_x10 or fnum_x10 <= 0 then return nil end
  if fnum_x10 >= 100 and (fnum_x10 % 10) == 0 then
    return tostring(fnum_x10 // 10)
  end
  return string.format('%d.%d', fnum_x10 // 10, fnum_x10 % 10)
end

-- Legacy fallback for scripts calling format_apex_tv directly
function m42_cfg.format_apex_tv(tvd)
  if not tvd or tvd < 0x1b or tvd > 0xa4 then return nil end
  local ae = cam.ae_info and cam.ae_info() or nil
  if ae and (ae.eff_tvd == tvd or ae.tvd == tvd) and (ae.tv_num or 0) > 0 and (ae.tv_den or 0) > 0 then
    return m42_cfg.format_tv_pair(ae.tv_num, ae.tv_den)
  end
  return nil
end

local ae_locked = false

-- ---- Authentic Pentax K10D Big-Typography 2.5" DSLR Shooting Status Screen ----
local function draw_info()
  local tel = cam.telemetry()
  local ae  = cam.ae_info()
  local af  = cam.af_info()
  local hs  = cam.hw_sensors()
  local blvl, bnoload, bload, bkind = cam.battery()
  local bs = chrome.eval_battery(blvl, bnoload, bkind)
  local lens = m42_lenses[m42_idx]
  local mode_str = (tel.mode_name and tel.mode_name ~= '?') and tel.mode_name or (mode_names[tel.mode_code or 4] or 'Av')
  local is_smart = (ae.smart_lens == true) or (hs.smart_lens == true) or ((hs.lens_id or 0) ~= 0)
  local cur_lid = hs.lens_id or ae.lens_id or 0
  if is_smart then
    if cur_lid ~= (m42_cfg._smart_lid or 0) then
      m42_cfg._smart_lid = cur_lid
      m42_cfg._smart_fnum = 0
    end
    if (ae.fnum_x10 or 0) > 0 then
      m42_cfg._smart_fnum = ae.fnum_x10
    end
  else
    m42_cfg._smart_lid = 0
    m42_cfg._smart_fnum = 0
  end
  local smart_fl_mm = (ae.lens_focal_mm and ae.lens_focal_mm > 0) and ae.lens_focal_mm or ((hs.lens_focal_mm and hs.lens_focal_mm > 0) and hs.lens_focal_mm or 0)
  local iso_i = get_item_idx(fn_items.right)
  local iso_step = (iso_i == 1) and 2 or (iso_i - 2)
  local wb_i  = get_item_idx(fn_items.left)
  local drv_i = get_item_idx(fn_items.up)
  local fl_i  = get_item_idx(fn_items.down)
  local live_tv = m42_cfg.format_tv_pair(ae.tv_num, ae.tv_den, mode_str)
  local tv_txt, f_txt, ev_txt, bar_v
  local wb_tag = fn_items.left.vals[wb_i] or 'AWB'
  if wb_fine.ba ~= 0 or wb_fine.gm ~= 0 then
    wb_tag = wb_tag .. ' ' .. fmt_signed(wb_fine.ba) .. '/' .. fmt_signed(wb_fine.gm)
  end
  if is_smart then
    local smart_f = m42_cfg.format_fnum((ae.fnum_x10 or 0) > 0 and ae.fnum_x10 or m42_cfg._smart_fnum)
    f_txt = smart_f and ('F' .. smart_f) or 'F--'
    tv_txt = live_tv or '--'
    local ev_x10 = ((ae.eff_xvd or 0) > 0) and (ae.ev_x10 or 0) or 0
    local ev_sgn = (ev_x10 > 0) and '+' or ((ev_x10 < 0) and '-' or '')
    local ev_abs = math.abs(ev_x10)
    local ev_s = string.format('%s%d.%d', ev_sgn, ev_abs // 10, ev_abs % 10)
    ev_txt = string.sub('EV ' .. ev_s .. (ae_locked and ' AE-L' or '') .. '  WB: ' .. wb_tag, 1, 30)
    bar_v = 50 + (ev_x10 * 5) // 2
    if bar_v < 0 then bar_v = 0 elseif bar_v > 100 then bar_v = 100 end
  else
    local f_str = lens.stops[lens.stop_i]
    local bias_ev = m42_cfg.ev_bias(lens)
    local matte_e8 = m42_cfg.matte_ev8 and m42_cfg.matte_ev8(f_str) or 0
    local eff_ev = math.max(-9, math.min(9, ev_steps + bias_ev + math.floor(matte_e8 * 3 / 8 + 0.5)))
    local tv_i = 2 + lens.stop_i + (iso_step - 2) + (eff_ev // 3)
    if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
    tv_txt = live_tv or tv_table[tv_i]
    f_txt = 'F' .. f_str
    local comp_e8 = math.floor(bias_ev * 8 / 3 + 0.5) + matte_e8
    local bias_tag = (comp_e8 ~= 0) and string.format(' M%+.1f', comp_e8 / 8.0) or ''
    ev_txt = string.sub('EV ' .. (ev_labels[ev_steps + 7] or '0.0') .. bias_tag .. (ae_locked and ' AE-L' or '') .. '  WB: ' .. wb_tag, 1, 30)
    -- Keep EV bar reflecting ONLY user EV comp (ev_steps), not automatic matte-screen offset
    bar_v = 50 + ev_steps * 8
    if bar_v < 0 then bar_v = 0 elseif bar_v > 100 then bar_v = 100 end
  end
  local iso_raw = (iso_i == 1) and 'AUTO' or (fn_items.right.vals[iso_i] or '200')
  local iso_txt = string.gsub(iso_raw, '^ISO%s+', '')
  local af_locked = is_smart and ((af.af_mask0 or 0) ~= 0)
  local mf_txt = af_locked and 'AF LOCK [OK]' or (is_smart and ('AF: ' .. (tel.af_point or 'Center')) or 'MF (M42)')
  local drv_txt = fn_items.up.vals[drv_i] or 'Single'

  local is_msc = (cam.usb_mode and cam.usb_mode() == 'msc') and true or false
  local sdi
  if built_screen == 'info' and info_ui and info_ui.sdi
     and info_ui.sdi_n == #shot_lines and info_ui.sdi_msc == is_msc then
    sdi = info_ui.sdi
  else
    sdi = cam.sd_info()
    if info_ui then
      info_ui.sdi = sdi; info_ui.sdi_n = #shot_lines; info_ui.sdi_msc = is_msc
    end
  end
  local adpt = m42_cfg.adapter()
  local adpt_s = (adpt.short ~= '') and ('+' .. adpt.short) or ''
  local lens_short
  if is_smart then
    lens_short = (smart_fl_mm > 0 and string.format('KAF %dmm', smart_fl_mm) or string.format('K#%02X', cur_lid)) .. adpt_s
  else
    lens_short = (string.match(lens.name, '^([^%s]+%s+[^%s]+)') or lens.fl) .. adpt_s
  end
  local sr_on = tel.sr_switch and true or false
  local sr_fl_txt = is_smart and (smart_fl_mm > 0 and (tostring(smart_fl_mm) .. 'mm') or string.format('K#%02X', cur_lid)) or lens.fl
  local sr_val = string.sub((sr_on and 'ON ' or 'OFF ') .. sr_fl_txt, 1, 11)
  local sr_col = sr_on and T.ok or T.muted
  local sd_brief = is_msc and 'USB OTG' or ((sdi.total_kb > 0) and (fmt_kb(sdi.free_kb) .. (sdi.write_protected and ' LOCK' or '')) or 'No SD')
  local shot_noun = (#shot_lines == 1) and ' shot' or ' shots'
  local ri = cam.raw_ring_info and cam.raw_ring_info() or nil
  local ram_tag = (ri and (ri.count or 0) > 0) and string.format(' | RAM %d/%d', ri.count, ri.capacity or 6) or ''
  local hw_summary = is_msc
    and 'USB OTG [MSC] active - SD on host (PLAY -> GREEN)'
    or string.sub(lens_short .. ' | SD ' .. sd_brief .. ' | ' .. tostring(#shot_lines) .. shot_noun .. ram_tag, 1, 52)
  local has_toast = (last_shot_msg ~= '')
  local shot_txt = has_toast and string.sub(last_shot_msg, 1, 48) or hw_summary
  local shot_col = has_toast and T.ok or (is_msc and T.warn or T.info)

  local us = cam.usb_stats()
  local usb_tag = (us.mode == 'off') and 'OFF' or ((us.mode == 'msc') and (us.configured and 'OTG OK' or 'OTG MSC') or (string.upper(us.mode) .. (us.configured and ' OK' or '')))
  local usb_col = (us.mode == 'msc') and T.warn or (us.configured and T.ok or T.muted)
  local ff = tabs[1].items[1].vals[get_item_idx(tabs[1].items[1])]
  local px = string.match(tabs[1].items[3].vals[get_item_idx(tabs[1].items[3])], '^(%S+)') or '10M'
  local ff_short = (ff == 'RAW+JPEG') and 'RAW+J' or ff
  local asp_i = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  local asp_short = ({ '', '4:3', '4:5', '1:1', '16:9', '65:24' })[asp_i] or ''
  local desq_on = ((lab.desq_i or 1) > 1)
  local frame_short = (asp_i > 1 and asp_short ~= '') and asp_short or (desq_on and (lab_desq[lab.desq_i] or '') or '')
  local fmt_val = string.sub((frame_short ~= '') and (ff_short .. ' ' .. frame_short) or (ff_short .. ' ' .. px), 1, 11)
  local fmt_col = (frame_short ~= '') and T.value or T.text
  local cur_rec = recipes[recipe_idx] or recipes[1]
  local bw_i = (tabs[1].items[16] and tabs[1].items[16].idx) or 1
  local bw_short = ({ '', '+Y8', '+O21', '+R25', '+G11', '+B47' })[bw_i] or ''
  local rec_val
  if bw_i > 1 and bw_short ~= '' then
    rec_val = string.sub(cur_rec.tag, 1, 6) .. ' ' .. bw_short
  elseif cur_rec.is_rom then
    local short_nm = string.gsub(cur_rec.name, '^Kodak%s+', '')
    short_nm = string.gsub(short_nm, '^Fuji%s+', '')
    short_nm = string.gsub(short_nm, '^Ilford%s+', '')
    short_nm = string.gsub(short_nm, '^Agfa%s+', '')
    short_nm = string.gsub(short_nm, '^AGFA%s+', '')
    rec_val = string.sub(short_nm, 1, 11)
  elseif cur_rec.k10_path then
    local stem = string.match(cur_rec.k10_path, '([^\\]+)%.%w+$') or cur_rec.name
    rec_val = string.upper(string.sub(stem, 1, 10))
  else
    rec_val = (#cur_rec.name <= 10) and cur_rec.name or cur_rec.tag
  end
  rec_val = string.sub(rec_val, 1, 11)
  if built_screen == 'info' and info_ui then
    if info_ui.mode ~= mode_str then
      ui.set_text(info_ui.mode_lbl, mode_str)
      info_ui.mode = mode_str
    end
    if info_ui.mf ~= af_locked then
      ui.set_box(info_ui.exp_box, T.surface, af_locked and T.ok or T.border_hi, 2)
      ui.set_box(info_ui.mf_box, af_locked and 0x103018 or T.card, af_locked and T.ok or T.border, af_locked and 2 or 1)
      ui.set_color(info_ui.mf_lbl, af_locked and T.ok or T.info)
      info_ui.mf = af_locked
    end
    if info_ui.tv ~= tv_txt then ui.set_text(info_ui.tv_lbl, tv_txt); info_ui.tv = tv_txt end
    if info_ui.f ~= f_txt then ui.set_text(info_ui.f_lbl, f_txt); info_ui.f = f_txt end
    if info_ui.iso ~= iso_txt then ui.set_text(info_ui.iso_lbl, iso_txt); info_ui.iso = iso_txt end
    if info_ui.ev ~= ev_txt then ui.set_text(info_ui.ev_lbl, ev_txt); info_ui.ev = ev_txt end
    if info_ui.bar_v ~= bar_v then ui.set_bar(info_ui.ev_bar, bar_v); info_ui.bar_v = bar_v end
    if info_ui.mf_txt ~= mf_txt then ui.set_text(info_ui.mf_lbl, mf_txt); info_ui.mf_txt = mf_txt end
    if info_ui.fmt ~= fmt_val or info_ui.fmt_col ~= fmt_col then
      ui.set_text(info_ui.fmt_lbl, fmt_val)
      ui.set_color(info_ui.fmt_lbl, fmt_col)
      info_ui.fmt = fmt_val; info_ui.fmt_col = fmt_col
    end
    if info_ui.drv ~= drv_txt then ui.set_text(info_ui.drv_lbl, string.sub(drv_txt, 1, 11)); info_ui.drv = drv_txt end
    if info_ui.sr ~= sr_val or info_ui.sr_col ~= sr_col then
      ui.set_text(info_ui.sr_lbl, sr_val)
      ui.set_color(info_ui.sr_lbl, sr_col)
      info_ui.sr = sr_val; info_ui.sr_col = sr_col
    end
    if info_ui.rec ~= rec_val then ui.set_text(info_ui.rec_lbl, rec_val); info_ui.rec = rec_val end
    if info_ui.usb ~= usb_tag then
      ui.set_text(info_ui.usb_lbl, usb_tag)
      ui.set_color(info_ui.usb_lbl, usb_col)
      info_ui.usb = usb_tag
    end
    if info_ui.shot ~= shot_txt then
      local sb_bd = has_toast and T.ok or (is_msc and T.warn or T.border)
      ui.set_box(info_ui.shot_box, T.surface, sb_bd, (has_toast or is_msc) and 2 or 1)
      ui.set_text(info_ui.shot_lbl, shot_txt)
      ui.set_color(info_ui.shot_lbl, shot_col)
      info_ui.shot = shot_txt
    end
    ui.render()
    return
  end

  chrome.begin()
  local est_rem = math.min(999, math.max(0, (sdi.free_kb or 0) // 250))

  -- Top status bar (56px tall, bold 28px camera/mode badges, high-contrast dark-on-gold mode pill!)
  ui.box(12, 8, 616, 56, T.chrome_bg, T.setup, 6, 2)
  ui.box(14, 14, 6, 44, T.setup, T.setup, 2, 0)
  local ih = cam.input_health and cam.input_health() or {}
  local low_batt = bs.is_low
  local hdr_lbl = ih.safe_mode and 'SAFE' or (low_batt and 'LOW!' or 'K10D')
  ui.label(hdr_lbl, 28, 20, ih.safe_mode and T.warn or (low_batt and T.danger or T.white), 28)
  -- High-contrast Mode dial pill (dark text on bright Pentax gold)
  ui.box(142, 15, 108, 42, 0xF5B731, T.white, 6, 2)
  local mfsz = (#mode_str >= 4) and 24 or 28
  local mx = 142 + math.max(8, (108 - #mode_str * ((mfsz == 28) and 18 or 14)) // 2)
  local my = (mfsz == 28) and 21 or 23
  local mode_l = ui.label(mode_str, mx, my, T.sel_fg, mfsz)
  -- Remaining shots + bold graphical battery + FW
  ui.label(string.format('[%03d]', est_rem), 268, 23, T.info, 24)
  chrome.battery_widget(386, 24, blvl, bkind)
  ui.label('FW ' .. cam.fw_version(), 492, 25, T.value, 20)

  -- Full-Width Hero Exposure Card (616x144, giant 36px Shutter / Aperture / ISO)
  local exp_bx = ui.box(12, 70, 616, 144, T.surface, af_locked and T.ok or T.border_hi, 6, 2)
  ui.label('SHUTTER',  30, 80, T.muted, 18)
  ui.label('APERTURE', 244, 80, T.muted, 18)
  ui.label('ISO',      446, 80, T.muted, 18)
  local tv_l  = ui.label(tv_txt,  30, 104, T.white, 36)
  local f_l   = ui.label(f_txt,   244, 104, T.value, 36)
  local iso_l = ui.label(iso_txt, 446, 104, T.info,  36)
  -- EV / WB + Exposure Meter Bar + AF Status Pill
  local ev_l = ui.label(ev_txt, 30, 154, T.text, 20)
  ui.label('-2', 30, 184, T.muted, 18)
  local ev_b = ui.bar(64, 186, 294, 18, bar_v, T.setup)
  ui.box(210, 182, 2, 26, T.white, T.white, 0, 0)
  ui.label('+2', 366, 184, T.muted, 18)
  local mf_bx = ui.box(418, 154, 196, 48, af_locked and 0x103018 or T.card, af_locked and T.ok or T.border, 6, af_locked and 2 or 1)
  local mf_l  = ui.label(mf_txt, 430, 167, af_locked and T.ok or T.info, 20)

  -- Big 3x2 Pentax Quick-Status Grid (6 wide 198x72 tiles, 18px label + 24px value!)
  local fl_txt = fn_items.down.vals[fl_i] or 'Off'
  local tiles = {
    { lbl = 'FORMAT', val = fmt_val,               col = fmt_col, is_fmt = true },
    { lbl = 'DRIVE',  val = drv_txt,               col = T.value, is_drv = true },
    { lbl = 'FLASH',  val = fl_txt,                col = T.text },
    { lbl = 'SR',     val = sr_val,                col = sr_col,  is_sr = true },
    { lbl = 'RECIPE', val = rec_val,               col = T.pro,   is_rec = true },
    { lbl = 'USB',    val = usb_tag,               col = usb_col, is_usb = true },
  }
  local fmt_l, drv_l, sr_l, rec_l, usb_l = nil, nil, nil, nil, nil
  for idx, tl in ipairs(tiles) do
    local col_i = (idx - 1) % 3
    local row_i = (idx - 1) // 3
    local tx = 12 + col_i * 209
    local ty = 222 + row_i * 80
    ui.box(tx, ty, 198, 72, T.surface, T.border, 6, 1)
    ui.label(tl.lbl, tx + 12, ty + 8, T.muted, 18)
    local vstr = string.sub(tl.val, 1, 11)
    local vsz = (#vstr > 9) and 20 or 24
    local vy = (vsz == 24) and (ty + 36) or (ty + 38)
    local vl = ui.label(vstr, tx + 12, vy, tl.col, vsz)
    if tl.is_fmt then fmt_l = vl end
    if tl.is_drv then drv_l = vl end
    if tl.is_sr  then sr_l  = vl end
    if tl.is_rec then rec_l = vl end
    if tl.is_usb then usb_l = vl end
  end

  -- Clean Single-Line Hardware Telemetry / Capture Toast Strip (20px)
  local shot_bx = ui.box(12, 382, 616, 42, T.surface, has_toast and T.ok or (is_msc and T.warn or T.border), 6, (has_toast or is_msc) and 2 or 1)
  local shot_l = ui.label(shot_txt, 24, 392, shot_col, 20)

  local sb = keymap_short('bkt_btn')
  local se = keymap_short('shoot_erase')
  local ft = 'Fn(U+L:Lens U+R:Film D+L:Crop) | OK:Film' .. (sb and (' | BKT:' .. sb) or '') .. (se and (' | DEL:' .. se) or '')
  chrome.footer(ft)

  info_ui = {
    sdi = sdi, sdi_n = #shot_lines, sdi_msc = is_msc,
    exp_box = exp_bx, mf_box = mf_bx, shot_box = shot_bx,
    mode_lbl = mode_l, tv_lbl = tv_l, f_lbl = f_l, iso_lbl = iso_l, ev_lbl = ev_l,
    ev_bar = ev_b, mf_lbl = mf_l, fmt_lbl = fmt_l, drv_lbl = drv_l, sr_lbl = sr_l, rec_lbl = rec_l, usb_lbl = usb_l, shot_lbl = shot_l,
    mode = mode_str, mf = af_locked, tv = tv_txt, f = f_txt, iso = iso_txt, ev = ev_txt,
    bar_v = bar_v, mf_txt = mf_txt, fmt = fmt_val, fmt_col = fmt_col, drv = drv_txt, sr = sr_val, sr_col = sr_col, rec = rec_val, usb = usb_tag, shot = shot_txt,
  }
  built_screen = 'info'
  ui.render()
end

-- ---- Unified SD Card Lua Script Browser ----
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
  local reused = chrome.begin(nil, 'sd:' .. tostring(#sd_files))
  if not reused or not hw_tools._sd_hdr then
    local fkb, tkb = cam.sd_free_kb()
    hw_tools._sd_hdr = (tkb > 0) and (fmt_kb(fkb) .. ' free') or 'No SD'
  end
  chrome.header('SD LUA SCRIPTS', hw_tools._sd_hdr, T.pro, T.ok)
  chrome.body(T.pro)
  if #sd_files == 0 then
    ui.label('No *.LUA scripts found on C:\\ or C:\\LUA', 34, 112, T.value, 16)
    ui.label('Drop C:\\LUA\\MENU.LUA onto the SD card to customize or script the camera.', 34, 148, T.muted, 14)
  else
    for i = 1, math.min(#sd_files, 6) do
      local f = sd_files[i]
      local y = 80 + (i - 1) * 52
      local sel = (i == sd_idx)
      ui.box(24, y, 592, 44, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
      ui.label(f.path, 38, y + 12, sel and T.sel_fg or T.text, 16)
      ui.label(tostring(f.size) .. ' B', 486, y + 13, sel and T.white or T.info, 14)
    end
  end
  ui.label(sd_msg or '', 28, 396, T.warn, 14)
  chrome.footer('U/D: Select   |   OK: Run Lua Script   |   MENU: ' .. tr('back'))
  ui.render()
end

-- ---- Safe Read-Only Factory SWITCH TEST & NOR Backup State (1 table local) ----
local hw_tools = { backup_msg = '', fdl_acc = 0, rdl_acc = 0, ret_scr = 'diag' }

-- ---- Unified Hardware Telemetry Diagnostics ----
local function draw_diag()
  chrome.begin()
  chrome.header('K10D HW TELEMETRY', 'MMIO + BUS', T.diag, T.info)
  chrome.body(T.diag)
  local ae = cam.ae_info()
  local af = cam.af_info()
  local hs = cam.hw_sensors()
  local di = cam.display_info()
  local us = cam.usb_stats()
  local mi = cam.mem_info()
  local ih = cam.input_health and cam.input_health() or {}
  local c0 = cam.mmio_read16(0x40100402) or 0
  local c4 = cam.mmio_read16(0x4010040a) or 0
  local c8 = cam.mmio_read16(0x40100412) or 0
  local ch0 = cam.mmio_read16(0x40100b02) or 0

  ui.box(24, 80, 592, 102, T.card, T.border, 6, 1)
  ui.label('COMPANION CPU PACKETS (A/B/C/D/R/V/Y)', 36, 90, T.value, 14)
  ui.label(string.format('AE (Pkt C): TvD=%d  AvD=%d  SvD=%d  XvD=%d', ae.tvd or 0, ae.avd or 0, ae.svd or 0, ae.xvd or 0), 36, 118, T.text, 16)
  ui.label(string.format('AF (Pkt D/V/W): pint=%dum  shift=%dum  SR=%d', af.pint_um or 0, af.pint_shift_um or 0, hs.sr_status or 0), 36, 148, T.info, 16)

  ui.box(24, 192, 592, 122, T.card, T.border, 6, 1)
  ui.label('MILBEAUT M-4 / PRIME LIVE MMIO REGISTERS (Q8.8)', 36, 202, T.ok, 14)
  ui.label(string.format('PRIME CCM [R,G,B]: 0x%03X / 0x%03X / 0x%03X  |  Chr: 0x%03X', c0, c4, c8, ch0), 36, 230, T.text, 16)
  ui.label(string.format('LayerB FB: 0x%08X  |  LayerA: 0x%08X', di.layer_b or 0, di.layer_a or 0), 36, 260, T.info, 16)
  local tc = hs.temp_c or -128
  local temp_str = (tc > -40 and tc < 120) and (tostring(tc) .. 'C') or 'N/A'
  ui.label(string.format('LensID: 0x%02X (%s)  |  Act: %d  |  Temp: %s  |  D2=%d',
    hs.lens_id or 0, ((hs.lens_id or 0) == 0) and 'M42' or 'K', hs.shutter_count or 0, temp_str, cam.setting_get(0xd2) or 0), 36, 288, T.value, 14)

  ui.box(24, 320, 592, 98, T.card, T.border, 6, 1)
  local usb_st = string.format('USB 2.0 HDC: %s (%s)  |  RX:%d TX:%d  |  REPL:%d',
    string.upper(us.mode or 'off'), us.configured and 'HOST' or 'WAIT', us.rx or 0, us.tx or 0, us.cdc_cmds or 0)
  ui.label(usb_st, 36, 326, us.configured and T.ok or T.text, 14)
  local mem_st = string.format('MEM: Lua %dKB | Heap %d/%dKB (pool %dKB) | Stk:%s',
    mi.lua_kb or 0, (mi.heap_cur or 0) // 1024, (mi.heap_peak or 0) // 1024, (mi.sys_heap_bytes or 0) // 1024,
    (ih.stack_ok == false) and 'WARN' or 'OK')
  ui.label(mem_st, 36, 348, T.info, 14)
  local rt = cam.rtc_table() or {}
  local sh = ih.stub_hits or 0
  local sc = ih.stub_callers or {}
  local stub_str = (sh > 3 and #sc > 0) and string.format('Stub:%d(0x%08X)', sh, sc[#sc] or 0) or ('Stub:' .. tostring(sh))
  local hlth_st = string.format('HEALTH: %s | RTC:%s(W%d) | %s | WD:%d DirCap:%d',
    ih.safe_mode and 'SAFE' or 'NORM', tostring(rt.hw_status or '?'), rt.hw_writes or 0,
    stub_str, ih.wd_timeouts or 0, ih.sd_dir_truncs or 0)
  ui.label(hlth_st, 36, 370, ((ih.stuck_mask or 0) ~= 0 or (ih.wd_timeouts or 0) > 0 or (ih.sd_dir_truncs or 0) > 0 or rt.rtc_cleared or sh > 3) and T.warn or T.ok, 14)

  if hw_tools.backup_msg ~= '' then
    ui.label(hw_tools.backup_msg, 36, 394, T.value, 14)
  else
    ui.label('UP: Dump C:\\DIAG.TXT to SD  |  DOWN: Backup NOR/PER_UNIT (144 KB).', 36, 394, T.muted, 14)
  end

  chrome.footer('LEFT: Switch | RIGHT: Mem | UP: Dump DIAG | DOWN: Backup NOR | MENU: Back')
  ui.render()
end

function hw_tools.draw_switch_test()
  local sw = cam.switch_state and cam.switch_state() or {}
  local mp = sw.mpin or 0
  local mpb = ''
  for b = 7, 0, -1 do mpb = mpb .. (((mp & (1 << b)) ~= 0) and '1' or '0') end
  local l1 = 'PKT A: ' .. tostring(sw.raw or '00 00 00 00 00 00 00 00 00')
  local l2 = string.format('MODE:0x%02X(%s)  TILT:%s(%X)  AFMD:%X  AFAR:%X  AEMD:%X',
    sw.mode or 0, tostring(sw.mode_name or '?'), tostring(sw.tilt_dir or '?'), sw.tilt or 0,
    sw.afmd or 0, sw.afarea or 0, sw.aemd or 0)
  local l3 = string.format('MPIN:0x%02X (%s)  |  FDL:%+d  RDL:%+d  |  GPIO107:0x%02X',
    mp, mpb, hw_tools.fdl_acc, hw_tools.rdl_acc, sw.gpio107 or 0)

  local btns = {
    { 'SWS',  sw.sws },    { 'SWR',   sw.swr },     { 'AF',    sw.afstart }, { 'GREEN', sw.green },   { 'AEL',   sw.ael },
    { 'MENU', sw.menu },   { 'INFO',  sw.info },    { 'PLAY',  sw.disp },    { 'FN',    sw.fn },      { 'RAW',   sw.raw_btn },
    { '4W-U', sw.u },      { '4W-D',  sw.d },       { '4W-L',  sw.l },       { '4W-R',  sw.r },       { '4W-OK', sw.ok },
    { '+/-',  sw.xvav },   { 'ERASE', sw.erase },   { 'FLPOP', sw.flpop },   { 'AEB',   sw.aeb },     { 'PRV',   sw.prv },
    { 'SR',   sw.sr },     { 'DOOR',  sw.door },    { 'CARD',  sw.carddet }, { 'AC-IN', sw.ac },      { 'VIDEO', sw.video_cable },
  }

  -- In-place LVGL widget reuse (avoids 8 Hz widget alloc/free churn on real silicon)
  if built_screen == 'switch_test' and hw_tools.ui then
    local u = hw_tools.ui
    if u.l1_t ~= l1 then ui.set_text(u.l1, l1); u.l1_t = l1 end
    if u.l2_t ~= l2 then ui.set_text(u.l2, l2); u.l2_t = l2 end
    if u.l3_t ~= l3 then ui.set_text(u.l3, l3); u.l3_t = l3 end
    for idx, b in ipairs(btns) do
      local on = b[2] and true or false
      local c = u.cells[idx]
      if c.on ~= on then
        c.on = on
        ui.set_box(c.box, on and T.sel_bg or T.card, on and T.sel_bd or T.border, on and 2 or 1)
        ui.set_color(c.nm, on and T.sel_fg or T.muted)
        ui.set_text(c.st, on and 'ON' or '--')
        ui.set_color(c.st, on and T.white or T.dim)
      end
    end
    ui.render()
    return
  end

  chrome.begin()
  chrome.header('SWITCH TEST (READ-ONLY)', 'MODE: ' .. tostring(sw.mode_name or '?'), T.diag, T.value)
  chrome.body(T.diag)

  ui.box(24, 74, 592, 74, T.card, T.border_hi, 6, 1)
  local u = { cells = {}, l1_t = l1, l2_t = l2, l3_t = l3 }
  u.l1 = ui.label(l1, 36, 82, T.info, 14)
  u.l2 = ui.label(l2, 36, 104, T.text, 14)
  u.l3 = ui.label(l3, 36, 126, T.value, 14)

  for idx, b in ipairs(btns) do
    local col = (idx - 1) % 5
    local row = (idx - 1) // 5
    local x = 24 + col * 120
    local y = 158 + row * 50
    local on = b[2] and true or false
    local bx = ui.box(x, y, 112, 42, on and T.sel_bg or T.card, on and T.sel_bd or T.border, 5, on and 2 or 1)
    local nm = ui.label(b[1], x + 12, y + 12, on and T.sel_fg or T.muted, 16)
    local st = ui.label(on and 'ON' or '--', x + 76, y + 13, on and T.white or T.dim, 14)
    u.cells[idx] = { box = bx, nm = nm, st = st, on = on }
  end

  chrome.footer('Press any button/lever/dial  |  GREEN: Zero Dials  |  MENU: Exit')
  hw_tools.ui = u
  built_screen = 'switch_test'
  ui.render()
end

-- ---- Live Memory & RTOS SDRAM Pool Telemetry ----
local mem_gc_msg = ''

local function pct_clamped(num, den)
  if not num or not den or den <= 0 or num <= 0 then return 0 end
  if num >= den then return 100 end
  local p
  if num > 20000000 then
    p = ((num // 1024) * 100) // math.max(1, den // 1024)
  else
    p = (num * 100) // den
  end
  if p < 0 then return 0 elseif p > 100 then return 100 end
  return p
end

local POOL_LABELS = {
  [1] = 'P1 Imaging', [2] = 'P2 Aux 6M', [3] = 'P3 App/GUI', [4] = 'P4 SysHeap',
  [5] = 'P5 Stacks',  [6] = 'P6 FastRAM', [7] = 'P7 KernRAM',
}

local function draw_mem_stats()
  chrome.begin()
  local m = cam.mem_info()
  local rtot = m.rtos_usable_bytes or m.rtos_total_bytes or 0
  local rused = m.rtos_used_bytes or 0
  chrome.header('MEMORY STATS', fmt_bytes(rused) .. ' / ' .. fmt_bytes(rtot), T.diag, T.info)
  chrome.body(T.diag)

  local h_cur  = m.heap_cur or 0
  local h_peak = m.heap_peak or 0
  local h_sys  = m.sys_heap_bytes or 0
  local l_b    = m.lua_bytes or 0
  local bss_b  = m.custom_bss or 0
  local s_used = m.stack_used or 0
  local s_tot  = m.stack_total or 32768
  local live_blk = (m.heap_allocs or 0) - (m.heap_frees or 0)

  local h_pct = pct_clamped(h_cur, h_sys)
  local l_pct = pct_clamped(l_b, (h_cur > 0) and h_cur or 524288)
  local s_pct = pct_clamped(s_used, s_tot)

  -- Top Card: Heap, Lua VM GC, and UI Task Stack live bars
  ui.box(24, 74, 592, 128, T.card, T.border, 6, 1)

  ui.label('C / LVGL HEAP', 36, 82, T.value, 14)
  ui.label(string.format('%s / %s  (Peak %s | BSS %s)',
    fmt_bytes(h_cur), fmt_bytes(h_sys), fmt_bytes(h_peak), fmt_bytes(bss_b)), 160, 82, T.text, 14)
  ui.bar(36, 100, 568, 10, h_pct, (h_pct >= 80) and T.danger or ((h_pct >= 60) and T.warn or T.ok))

  ui.label('LUA 5.4 VM GC', 36, 119, T.info, 14)
  ui.label(string.format('%s  (%d%% of C Heap | Live Blocks: %d)',
    fmt_bytes(l_b), l_pct, live_blk), 160, 119, T.text, 14)
  ui.bar(36, 137, 568, 10, l_pct, T.diag)

  local stk_col = (m.stack_ok == false or s_pct >= 85) and T.danger or ((s_pct >= 65) and T.warn or T.ok)
  ui.label('UI TASK STACK', 36, 156, stk_col, 14)
  ui.label(string.format('%s / %s peak  (%d%% | Canary: %s)',
    fmt_bytes(s_used), fmt_bytes(s_tot), s_pct, (m.stack_ok == false) and 'WARN' or 'OK'), 160, 156, T.text, 14)
  ui.bar(36, 174, 568, 10, s_pct, stk_col)

  -- Bottom Card: REALOS Pools (live MPLCB USED / USABLE + contiguous max free + frags!)
  ui.box(24, 208, 592, 212, T.card, T.border, 6, 1)
  ui.label(string.format('REALOS MEMORY POOLS (%d active  |  Used %s / Free %s)',
    m.rtos_pools or 0, fmt_bytes(rused), fmt_bytes(m.rtos_free_bytes or 0)), 36, 215, T.value, 14)

  local pools = m.pools or {}
  for i = 1, 7 do
    local p = pools[i]
    local col_i = (i - 1) % 2
    local row_i = (i - 1) // 2
    local px = 36 + col_i * 290
    local py = 237 + row_i * 45
    local is_p4 = (p and p.id == 4)
    ui.box(px, py, 278, 40, T.card_alt, is_p4 and T.diag or T.border, 4, 1)
    if p and p.valid then
      local pid = p.id or i
      local lbl = POOL_LABELS[pid] or ('P' .. tostring(pid))
      local ppct = pct_clamped(p.used_bytes or 0, p.usable_bytes or 1)
      ui.label(lbl, px + 8, py + 4, is_p4 and T.info or T.text, 14)
      local pfx = p.unlocked and '~' or ''
      ui.label(pfx .. fmt_bytes(p.used_bytes or 0) .. ' / ' .. fmt_bytes(p.usable_bytes or 0),
        px + 108, py + 4, T.value, 14)
      local sub
      if (p.free_blocks or 0) > 1 then
        sub = string.format('Free %s  Max %s (%df)', fmt_bytes(p.free_bytes or 0), fmt_bytes(p.max_free or 0), p.free_blocks or 0)
      else
        sub = string.format('Free %s  (100%% contig)', fmt_bytes(p.free_bytes or 0))
      end
      ui.label(sub, px + 8, py + 20, T.muted, 14)
      ui.bar(px + 8, py + 35, 262, 3, ppct, (ppct >= 80) and T.danger or ((ppct >= 60) and T.warn or (is_p4 and T.diag or T.ok)))
    elseif p then
      ui.label(string.format('P%d %08X..%08X', p.id or i, p.start or 0, p.end_addr or 0),
        px + 8, py + 11, T.text, 14)
      ui.label(fmt_bytes(p.size or 0), px + 206, py + 11, T.value, 14)
    else
      ui.label(string.format('P%d (inactive)', i), px + 8, py + 11, T.muted, 14)
    end
  end

  -- Slot 8: Warm-RAW 256 MiB SDRAM Ring Buffer + Alloc/Free / Lua GC banner
  local sx, sy = 36 + 290, 237 + 3 * 45
  local ri = cam.raw_ring_info and cam.raw_ring_info() or { count = 0, capacity = 6 }
  ui.box(sx, sy, 278, 40, T.card_alt, (mem_gc_msg ~= '') and T.ok or ((ri.count or 0) > 0 and T.pro or T.border), 4, 1)
  if mem_gc_msg ~= '' then
    ui.label(mem_gc_msg, sx + 8, sy + 4, T.ok, 14)
    ui.label(string.format('RAW Ring:%d/%d  A:%d F:%d', ri.count or 0, ri.capacity or 6, m.heap_allocs or 0, m.heap_frees or 0), sx + 8, sy + 21, T.muted, 14)
  else
    ui.label(string.format('Warm-RAW Ring: %d/%d (%d MB)', ri.count or 0, ri.capacity or 6, (ri.count or 0) * 15), sx + 8, sy + 4, (ri.count or 0) > 0 and T.pro or T.text, 14)
    ui.label(string.format('Heap A:%d  F:%d', m.heap_allocs or 0, m.heap_frees or 0), sx + 8, sy + 21, T.muted, 14)
  end

  chrome.footer('OK: Refresh  |  GREEN: Run Lua GC  |  LEFT: HW Diag  |  MENU: ' .. tr('back'))
  ui.render()
end
