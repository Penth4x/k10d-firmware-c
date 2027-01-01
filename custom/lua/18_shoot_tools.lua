-- Pentax K10D Authentic Shooting & System Sub-Screens (Batch 2, Unified 05_theme.lua):
--   1. SAFOX VIII 11-Point AF Selector Diagram (af_points)
--   2. Custom Image Tone / Saturation / Sharpness / Contrast (image_tone)
--   3. Auto Exposure Bracketing (AEB) Config (aeb_cfg) -> orchestrated by 60_capture.lua
--   4. Interval Shooting / Timelapse Config (interval_cfg) -> orchestrated by 60_capture.lua
--   5. Power-Off Memory Persistence Checklist (memory_cfg)
--   6. Per-Lens AF Micro-Adjust & Lens Telemetry (af_adjust)

-- ---- 1. SAFOX VIII 11-Point AF Selector ----
-- Authentic Pentax K10D 11-point layout (top row 3, middle row 5, bottom row 3)
local af_modes = { 'Auto (11-Pt)', 'Select (Manual)', 'Center Fixed' }
local af_mode_idx = 2
local af_sel_pt = 6 -- 1..11 (6 = Center cross-type)
local af_pts = {
  { id = 1,  lbl = 'TL', x = 186, y = 148, cross = true  },
  { id = 2,  lbl = 'TC', x = 304, y = 136, cross = true  },
  { id = 3,  lbl = 'TR', x = 422, y = 148, cross = true  },
  { id = 4,  lbl = 'ML', x = 96,  y = 220, cross = false },
  { id = 5,  lbl = 'CL', x = 200, y = 220, cross = true  },
  { id = 6,  lbl = 'CT', x = 304, y = 220, cross = true  },
  { id = 7,  lbl = 'CR', x = 408, y = 220, cross = true  },
  { id = 8,  lbl = 'MR', x = 512, y = 220, cross = false },
  { id = 9,  lbl = 'BL', x = 186, y = 292, cross = true  },
  { id = 10, lbl = 'BC', x = 304, y = 304, cross = true  },
  { id = 11, lbl = 'BR', x = 422, y = 292, cross = true  },
}

local function draw_af_points()
  chrome.begin()
  local af = cam.af_info()
  local locked = mf_locked or ((af.af_mask0 or 0) ~= 0)
  chrome.header('SAFOX VIII AF POINT', af_modes[af_mode_idx], T.rec, T.value)
  chrome.body(T.rec)
  -- Mode selector pills at top of viewfinder card
  for i, m in ipairs(af_modes) do
    local x = 26 + (i - 1) * 198
    local sel = (i == af_mode_idx)
    ui.box(x, 78, 190, 34, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(m, x + 16, 86, sel and T.sel_fg or T.muted, 14)
  end
  -- Viewfinder matte frame
  ui.box(46, 120, 548, 232, T.bg, locked and T.ok or T.border_hi, 8, 2)
  -- Spot metering center circle reference
  ui.box(274, 198, 92, 76, T.bg, T.border, 36, 1)
  -- Draw all 11 SAFOX VIII points
  for _, p in ipairs(af_pts) do
    local active = (af_mode_idx == 1)
      or (af_mode_idx == 3 and p.id == 6)
      or (af_mode_idx == 2 and p.id == af_sel_pt)
    local fill = active and (locked and T.ok or T.rec) or T.card
    local bd   = active and T.white or (p.cross and T.border_hi or T.border)
    ui.box(p.x, p.y, 32, 32, fill, bd, 4, active and 2 or 1)
    ui.label(p.lbl, p.x + 6, p.y + 8, active and T.white or T.muted, 14)
  end
  local pt = af_pts[af_sel_pt]
  local pdesc = (af_mode_idx == 1) and 'All 11 SAFOX VIII sensors active (9 cross-type)'
    or ((af_mode_idx == 3) and 'Center cross-type sensor fixed (Pt #6)'
    or string.format('Selected Point #%d (%s) - %s sensor', pt.id, pt.lbl, pt.cross and 'Cross-Type' or 'Linear'))
  ui.box(26, 366, 588, 44, T.card, T.border, 5, 1)
  ui.label(pdesc, 40, 380, T.info, 14)
  chrome.footer('4-Way: Move Point  |  E-Dial: AF Mode  |  GREEN: Center  |  OK/MENU: Apply')
  ui.render()
end

-- ---- 2. Custom Image Tone (Bright / Natural + Saturation / Sharpness / Contrast) ----
local tone_cfg = { sat = 0, sharp = 0, con = 0, row = 1 }
local function apply_tone_hw()
  local scale = 0x100 + tone_cfg.sat * 0x20
  if scale < 0x40 then scale = 0x40 elseif scale > 0x1c0 then scale = 0x1c0 end
  cam.prime_set_chroma(true, { scale, 0, 0, 0, scale, 0, 0, 0, scale })
end

local function draw_image_tone()
  chrome.begin()
  local tmode = (cam.setting_get(0x55) == 0) and 'Bright' or 'Natural'
  chrome.header('IMAGE TONE & FINISHING', tmode, T.rec, T.value)
  chrome.body(T.rec)
  local rows = {
    { lbl = 'Image Tone',  val = tmode,                     bar = nil,                       col = T.rec },
    { lbl = 'Saturation',  val = fmt_signed(tone_cfg.sat),  bar = 50 + tone_cfg.sat * 22,    col = T.pro },
    { lbl = 'Sharpness',   val = fmt_signed(tone_cfg.sharp),bar = 50 + tone_cfg.sharp * 22,  col = T.diag },
    { lbl = 'Contrast',    val = fmt_signed(tone_cfg.con),  bar = 50 + tone_cfg.con * 22,    col = T.ok },
  }
  for i, r in ipairs(rows) do
    local y = 84 + (i - 1) * 66
    local sel = (i == tone_cfg.row)
    ui.box(24, y, 592, 56, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 6, sel and 2 or 1)
    ui.label(r.lbl, 38, y + 18, sel and T.sel_fg or T.text, 16)
    if r.bar then
      ui.bar(210, y + 20, 290, 16, r.bar, r.col)
      ui.label(r.val, 520, y + 18, sel and T.white or T.value, 16)
    else
      local vtxt = sel and ('< ' .. r.val .. ' >') or r.val
      ui.label(vtxt, 210, y + 18, sel and T.white or T.value, 16)
    end
  end
  ui.box(24, 356, 592, 52, T.card, T.border_hi, 6, 1)
  ui.label(string.format('Active: %s  |  Saturation %s  |  Sharpness %s  |  Contrast %s',
    tmode, fmt_signed(tone_cfg.sat), fmt_signed(tone_cfg.sharp), fmt_signed(tone_cfg.con)), 38, 374, T.info, 14)
  chrome.footer('U/D: Param  |  L/R/Dial: Adjust (-2..+2)  |  GREEN: Reset 0  |  OK: Apply')
  ui.render()
end

-- ---- 3. Auto Exposure Bracketing (AEB) Config ----
local aeb_cfg = { frames = 3, step_i = 3, row = 1 } -- frames: 3 or 5
local aeb_step_labels = { '0.3 EV', '0.5 EV', '1.0 EV', '1.5 EV', '2.0 EV' }
local aeb_step_ticks  = { 1, 2, 3, 4, 6 } -- in 1/3 EV ev_steps units
local aeb_orders      = { '0 / - / +', '- / 0 / +', '+ / 0 / -' }

local function aeb_build_seq()
  local st = aeb_step_ticks[aeb_cfg.step_i] or 3
  local ord_i = (cam.setting_get(0xb4) or 0) + 1
  if ord_i < 1 or ord_i > 3 then ord_i = 1 end
  if aeb_cfg.frames == 5 then
    if ord_i == 1 then return { 0, -2*st, -st, st, 2*st }
    elseif ord_i == 2 then return { -2*st, -st, 0, st, 2*st }
    else return { 2*st, st, 0, -st, -2*st } end
  else
    if ord_i == 1 then return { 0, -st, st }
    elseif ord_i == 2 then return { -st, 0, st }
    else return { st, 0, -st } end
  end
end

local function draw_aeb_cfg()
  chrome.begin()
  local ord_i = (cam.setting_get(0xb4) or 0) + 1
  if ord_i < 1 or ord_i > 3 then ord_i = 1 end
  chrome.header('EXPOSURE BRACKETING (AEB)', string.format('%d x %s', aeb_cfg.frames, aeb_step_labels[aeb_cfg.step_i]), T.rec, T.value)
  chrome.body(T.rec)
  local rows = {
    { lbl = 'Bracket Frames', val = tostring(aeb_cfg.frames) .. ' Frames' },
    { lbl = 'EV Step Width',  val = '+/- ' .. aeb_step_labels[aeb_cfg.step_i] },
    { lbl = 'Bracket Order',  val = aeb_orders[ord_i] },
    { lbl = 'Activate Drive', val = 'Set Drive = AEB & Shoot ->' },
  }
  for i, r in ipairs(rows) do
    local y = 84 + (i - 1) * 56
    local sel = (i == aeb_cfg.row)
    ui.box(24, y, 592, 46, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(r.lbl, 38, y + 13, sel and T.sel_fg or T.text, 16)
    local vtxt = (sel and i < 4) and ('< ' .. r.val .. ' >') or r.val
    ui.label(vtxt, 290, y + 13, sel and T.white or (i == 4 and T.info or T.value), 16)
  end
  -- Visual bracket EV meter showing the exact ordered offsets 60_capture.lua will fire!
  ui.box(24, 320, 592, 86, T.card, T.border_hi, 6, 1)
  ui.label('Planned Bracket Sequence (EV):', 38, 332, T.muted, 14)
  local seq = aeb_build_seq()
  local parts = {}
  for _, v in ipairs(seq) do
    local idx = math.max(1, math.min(#ev_labels, ev_steps + v + 7))
    parts[#parts + 1] = '[' .. (ev_labels[idx] or '0.0') .. ']'
  end
  ui.label(table.concat(parts, '  '), 38, 364, T.ok, 16)
  chrome.footer('U/D: Select  |  L/R/Dial: Adjust  |  OK: Activate AEB  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- 4. Interval Shooting / Timelapse Config ----
local ivl_cfg = { shots = 3, sec_i = 2, delay_i = 1, row = 1 }
local ivl_secs   = { 1, 2, 5, 10, 30, 60 }
local ivl_delays = { 'Immediate', '2 sec', '10 sec', '1 min' }

local function draw_interval_cfg()
  local reused = chrome.begin(nil, 'interval_cfg')
  chrome.header('INTERVAL SHOOTING', string.format('%d shots @ %ds', ivl_cfg.shots, ivl_secs[ivl_cfg.sec_i]), T.rec, T.info)
  chrome.body(T.rec)
  local rows = {
    { lbl = 'Number of Shots', val = tostring(ivl_cfg.shots) .. ' frames' },
    { lbl = 'Interval Time',   val = tostring(ivl_secs[ivl_cfg.sec_i]) .. ' sec' },
    { lbl = 'Start Delay',     val = ivl_delays[ivl_cfg.delay_i] },
    { lbl = 'Activate Drive',  val = 'Set Drive = Interval ->' },
  }
  for i, r in ipairs(rows) do
    local y = 84 + (i - 1) * 56
    local sel = (i == ivl_cfg.row)
    ui.box(24, y, 592, 46, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(r.lbl, 38, y + 13, sel and T.sel_fg or T.text, 16)
    local vtxt = (sel and i < 4) and ('< ' .. r.val .. ' >') or r.val
    ui.label(vtxt, 290, y + 13, sel and T.white or (i == 4 and T.info or T.value), 16)
  end
  local total_s = (ivl_cfg.shots - 1) * ivl_secs[ivl_cfg.sec_i]
  if not reused or ivl_cfg._sd_free_kb == nil then
    local sdi = cam.sd_info()
    ivl_cfg._sd_free_kb = sdi and sdi.free_kb or 0
  end
  ui.box(24, 320, 592, 86, T.card, T.border_hi, 6, 1)
  ui.label(string.format('Total sequence duration: %d sec  |  SD Free: %s', total_s, fmt_kb(ivl_cfg._sd_free_kb)), 38, 336, T.text, 14)
  ui.label('Saves sequence automatically to C:\\DCIM\\100PENTX', 38, 366, T.info, 14)
  chrome.footer('U/D: Select  |  L/R/Dial: Adjust  |  OK: Activate  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- 5. Power-Off Memory Persistence Checklist (SD-Persisted, Zero Flash Writes) ----
local mem_flags = {
  { lbl = 'Flash Mode',        on = true  },
  { lbl = 'Drive Mode',        on = true  },
  { lbl = 'White Balance',     on = true  },
  { lbl = 'ISO Sensitivity',   on = true  },
  { lbl = 'EV Compensation',   on = false },
  { lbl = 'Playback Info Mode',on = true  },
  { lbl = 'File Numbering',    on = true  },
}
local mem_state = { row = 1, msg = '' }

local function load_memory_cfg()
  local txt = cam.read_sd_file('C:\\MEMORY.TXT')
  if not txt then return end
  local bits = string.match(txt, 'flags=([01]+)')
  if bits then
    for i = 1, math.min(#mem_flags, #bits) do
      mem_flags[i].on = (string.sub(bits, i, i) == '1')
    end
  end
end

local function save_memory_cfg()
  local t = {}
  for i, m in ipairs(mem_flags) do t[i] = m.on and '1' or '0' end
  local bits = table.concat(t)
  local ok = cam.write_sd_file('C:\\MEMORY.TXT', 'flags=' .. bits .. '\n')
  mem_state.msg = ok and ('Saved C:\\MEMORY.TXT (flags=' .. bits .. ')') or 'SD write failed (missing/locked/full)'
end

local function draw_memory_cfg()
  chrome.begin()
  chrome.header('MEMORY (POWER-OFF)', 'SETTINGS', T.setup, T.value)
  chrome.body(T.setup)
  for i, m in ipairs(mem_flags) do
    local y = 78 + (i - 1) * 44
    local sel = (i == mem_state.row)
    ui.box(24, y, 592, 38, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(m.lbl, 38, y + 9, sel and T.sel_fg or T.text, 16)
    local tag = m.on and '[ON]  Remember' or '[OFF] Reset on Boot'
    ui.label(tag, 376, y + 9, sel and T.white or (m.on and T.ok or T.muted), 16)
  end
  ui.label(mem_state.msg or '', 30, 392, T.ok, 14)
  chrome.footer('U/D: Item  |  L/R: Toggle  |  OK: Save SD  |  GREEN: Reset  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- 6. Per-Lens AF Micro-Adjust & Lens Telemetry ----
local af_adj = { offset = 0, enabled = true, msg = '' }

local function load_af_adj()
  local txt = cam.read_sd_file('C:\\AFADJ.TXT')
  if not txt then return end
  local v = string.match(txt, 'offset=([%-]?%d+)')
  if v then af_adj.offset = math.max(-10, math.min(10, tonumber(v) or 0)) end
end

local function save_af_adj()
  local hs = cam.hw_sensors()
  local ok = cam.write_sd_file('C:\\AFADJ.TXT', string.format('lens_id=0x%02X offset=%d\n', hs.lens_id or 0, af_adj.offset))
  af_adj.msg = ok and string.format('Saved C:\\AFADJ.TXT (AF Adjust %s)', fmt_signed(af_adj.offset)) or 'SD write failed (missing/locked/full)'
end

local function draw_af_adjust()
  chrome.begin()
  local af = cam.af_info()
  local hs = cam.hw_sensors()
  local lstr = ((hs.lens_id or 0) == 0) and m42_lenses[m42_idx].name or string.format('K-Mount Lens #%02X', hs.lens_id or 0)
  chrome.header('AF MICRO-ADJUST', 'AF TRIM', T.pro, T.value)
  chrome.body(T.pro)
  ui.box(24, 82, 592, 74, T.card, T.border, 6, 1)
  ui.label('Active Lens: ' .. lstr, 38, 94, T.value, 16)
  ui.label(string.format('Focus Shift: %d um  |  Trim Offset: %d um',
    af.pint_um or 0, af.pint_shift_um or 0), 38, 124, T.info, 14)

  -- Micro-adjust scale (-10 Front Focus .. 0 .. +10 Back Focus)
  ui.box(24, 174, 592, 136, T.card, T.pro, 6, 2)
  ui.label('Micro-Adjustment Offset:  ' .. fmt_signed(af_adj.offset) .. '  (' ..
    ((af_adj.offset < 0) and 'Front-Focus Trim' or ((af_adj.offset > 0) and 'Back-Focus Trim' or 'Neutral 0')) .. ')',
    38, 192, T.white, 16)
  ui.bar(38, 232, 564, 22, 50 + af_adj.offset * 5, T.pro)
  ui.label('-10 (Front)', 38, 266, T.muted, 14)
  ui.label('-5', 174, 266, T.muted, 14)
  ui.label('0', 316, 266, T.text, 14)
  ui.label('+5', 446, 266, T.muted, 14)
  ui.label('+10 (Back)', 512, 266, T.muted, 14)

  local has_msg = (af_adj.msg ~= '')
  ui.box(24, 330, has_msg and 592 or 0, has_msg and 46 or 0, T.card, T.ok, 6, 1)
  ui.label(has_msg and af_adj.msg or '', 38, 344, T.ok, 14)
  chrome.footer('L/R / Dial: Trim (-10..+10)  |  GREEN: Zero  |  OK: Save to SD  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- 7. Authentic Pentax K10D Input Focal Length (Non-CPU / M42 Shake Reduction) ----
-- Matches the exact 34 stock Pentax K10D focal lengths (8mm..800mm) persisted to CameraSettingsStore 0x63 (99).
local sr_fl = {
  list = { 8, 10, 12, 15, 18, 20, 24, 28, 30, 35, 40, 43, 50, 55, 65, 70, 77, 85, 100, 120, 135, 150, 180, 200, 250, 300, 350, 400, 450, 500, 550, 600, 700, 800 },
  idx  = 13, -- default 50mm
  msg  = '',
}

local function draw_sr_focal()
  chrome.begin()
  local tel = cam.telemetry()
  local sr_on = tel.sr_switch and true or false
  chrome.header('INPUT FOCAL LENGTH (SR)', sr_on and 'SR ON' or 'SR OFF', T.custom, sr_on and T.ok or T.muted)
  chrome.body(T.custom)

  local mm = sr_fl.list[sr_fl.idx] or 58
  local hs = cam.hw_sensors()
  local lens_tag = ((hs.lens_id or 0) == 0) and (m42_lenses[m42_idx].name .. ' (Non-CPU)') or string.format('K-Mount Lens #%02X', hs.lens_id or 0)

  ui.box(24, 82, 592, 56, T.card, T.border, 6, 1)
  ui.label('Lens: ' .. lens_tag, 38, 100, T.info, 16)

  -- Bold Pentax K10D focal-length readout card + horizontal tick ruler
  ui.box(24, 152, 592, 174, T.card, T.custom, 8, 2)
  ui.label('Shake Reduction Stabilization Focal Length', 38, 166, T.muted, 14)
  ui.box(210, 194, 220, 56, T.sel_bg, T.sel_bd, 8, 3)
  ui.label(string.format('<  %d mm  >', mm), 248, 211, T.white, 20)

  -- 5-slot neighboring focal-length tape ruler (fixed slots so edges never shift footer)
  for off = -2, 2 do
    local ni = sr_fl.idx + off
    local x = 76 + (off + 2) * 106
    local valid = (ni >= 1 and ni <= #sr_fl.list)
    local is_cur = (off == 0)
    ui.box(x + 28, 264, valid and (is_cur and 4 or 2) or 0, valid and (is_cur and 18 or 10) or 0, is_cur and T.value or T.border_hi, is_cur and T.value or T.border_hi, 0, 0)
    ui.label(valid and tostring(sr_fl.list[ni]) or '', x + 16, 288, is_cur and T.value or T.muted, 14)
  end

  ui.box(24, 342, 592, 66, T.card, (sr_fl.msg ~= '') and T.ok or T.border, 6, 1)
  if sr_fl.msg ~= '' then
    ui.label(sr_fl.msg, 38, 366, T.ok, 14)
  else
    ui.label('34 Pentax K10D Shake Reduction focal lengths (8mm - 800mm) for manual lenses', 38, 366, T.text, 14)
  end
  chrome.footer('L/R or Dial: Focal Length  |  GREEN: 50mm  |  OK: Apply  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- 8. C-Fn Custom Buttons (Repurpose Genuinely Unused Buttons per Mode, SD C:\KEYMAP.TXT) ----
local keymap_cfg = {
  row = 1,
  msg = '',
  slots = {
    { key = 'bkt_btn',     lbl = 'Top-Left: BKT',    idx = 1, def = 1,
      opts = { 'Live View', 'Exposure Bracket', 'Film Recipes', 'M42 Lenses', 'Off' },
      acts = { 'liveview', 'aeb_cfg', 'lut', 'm42', 'off' } },
    { key = 'shoot_erase', lbl = 'Shooting: ERASE',  idx = 1, def = 1,
      opts = { 'Film Recipes', 'M42 Lenses', 'SR Focal Length', 'SD Lua Scripts', 'HW Diagnostics', 'Off' },
      acts = { 'lut', 'm42', 'sr_focal', 'sd', 'diag', 'off' } },
    { key = 'play_raw',    lbl = 'Playback: RAW',    idx = 1, def = 1,
      opts = { 'RAW Develop', 'Digital Filter', 'Compare 2-Up', 'Protect Photo', 'Off' },
      acts = { 'raw_dev', 'play_filter', 'compare_2up', 'protect', 'off' } },
    { key = 'play_ael',    lbl = 'Playback: AE-L',   idx = 1, def = 1,
      opts = { 'Protect Photo', 'Compare 2-Up', 'Slideshow', 'RAW Develop', 'Off' },
      acts = { 'protect', 'compare_2up', 'slideshow', 'raw_dev', 'off' } },
    { key = 'play_prv',    lbl = 'Playback: PRV',    idx = 1, def = 1,
      opts = { 'Compare 2-Up', 'Digital Filter', 'Slideshow', '4-Up Gallery', 'Off' },
      acts = { 'compare_2up', 'play_filter', 'slideshow', 'thumb_grid', 'off' } },
    { key = 'menu_raw',    lbl = 'Menu: RAW',        idx = 1, def = 1,
      opts = { 'M42 Lenses', 'Film Recipes', 'SR Focal Length', 'Off' },
      acts = { 'm42', 'lut', 'sr_focal', 'off' } },
    { key = 'menu_erase',  lbl = 'Menu: ERASE',      idx = 1, def = 1,
      opts = { 'SD Lua Scripts', 'HW Diagnostics', 'Film Recipes', 'Off' },
      acts = { 'sd', 'diag', 'lut', 'off' } },
  }
}

local function keymap_action(slot_key)
  for _, s in ipairs(keymap_cfg.slots) do
    if s.key == slot_key then return s.acts[s.idx] or 'off' end
  end
  return 'off'
end

local KEYMAP_SHORT_NAMES = {
  liveview = 'LV', aeb_cfg = 'AEB',
  lut = 'LUT', m42 = 'M42', sr_focal = 'SRmm', sd = 'Lua', diag = 'Diag',
  raw_dev = 'Dev', play_filter = 'Filt', compare_2up = '2-Up',
  protect = 'Lock', slideshow = 'Slide', thumb_grid = 'Grid', off = nil,
}

function keymap_short(slot_key)
  return KEYMAP_SHORT_NAMES[keymap_action(slot_key)]
end

local function load_keymap_cfg()
  local txt = cam.read_sd_file('C:\\KEYMAP.TXT')
  if not txt then return end
  for _, s in ipairs(keymap_cfg.slots) do
    local v = tonumber(string.match(txt, s.key .. '=(%d+)'))
    if v and v >= 1 and v <= #s.opts then s.idx = v end
  end
end

local function save_keymap_cfg()
  local lines = {}
  for _, s in ipairs(keymap_cfg.slots) do
    lines[#lines + 1] = string.format('%s=%d', s.key, s.idx)
  end
  local ok = cam.write_sd_file('C:\\KEYMAP.TXT', table.concat(lines, '\n') .. '\n')
  keymap_cfg.msg = ok and 'Saved C:\\KEYMAP.TXT (unused-mode bindings active!)' or 'SD write failed (missing/locked/full)'
end

local function draw_btn_cfg()
  chrome.begin()
  chrome.header('CUSTOM BUTTONS (UNUSED KEYS)', 'C:\\KEYMAP.TXT', T.custom, T.value)
  chrome.body(T.custom)
  for i, s in ipairs(keymap_cfg.slots) do
    local y = 74 + (i - 1) * 41
    local sel = (i == keymap_cfg.row)
    ui.box(24, y, 592, 36, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(s.lbl, 38, y + 8, sel and T.sel_fg or T.text, 16)
    local val = s.opts[s.idx] or 'Off'
    ui.label(sel and ('< ' .. val .. ' >') or val, 316, y + 8, sel and T.white or T.value, 16)
  end
  ui.box(24, 370, 592, 42, T.card, (keymap_cfg.msg ~= '') and T.ok or T.border, 5, 1)
  ui.label((keymap_cfg.msg ~= '') and keymap_cfg.msg or 'Stock K10D bindings preserved; only mode-unused buttons are remapped.', 38, 383, (keymap_cfg.msg ~= '') and T.ok or T.info, 14)
  chrome.footer('U/D: Slot  |  L/R/Dial: Action  |  GREEN: Defaults  |  OK: Save SD  |  MENU: ' .. tr('back'))
  ui.render()
end
