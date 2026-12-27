-- Authentic Sony ICX493AQA Camera-RGB -> sRGB 3x3 Color Matrices (Q8.8, 12-bit signed)
-- derived from real Pentax K10D DNG ColorMatrix1 composed with each classic film look!
local recipes = {
  { name = 'Stock Neutral',    tag = 'STD',  con = '0',  sat = '+1', desq = '1.00x', c1 = 0xD9534F, c2 = 0x5CB85C, c3 = 0x428BCA, desc = 'True K10D CCD -> sRGB',   desc2 = 'Filmic curve + MCAS color',
    ccm = {0x15f,0xfb0,0xff0, 0xfdb,0x151,0xfd3, 0x006,0xf85,0x175}, chr = {0x110,0x000,0x000, 0x000,0x110,0x000, 0x000,0x000,0x110} },
  { name = 'Kodachrome 64',    tag = 'K64',  con = '+2', sat = '+2', desq = '1.00x', c1 = 0xE05A2B, c2 = 0xD4A23A, c3 = 0x2C6B8A, desc = 'Warm amber/red slide',    desc2 = 'Deep Kodachrome contrast',
    ccm = {0x19c,0xfbf,0xfc6, 0xfe0,0x16b,0xfba, 0xff6,0xf79,0x194}, chr = {0x128,0x008,0x000, 0x000,0x118,0x000, 0x000,0x000,0x120} },
  { name = 'Tri-X 400 B&W',    tag = 'BW',   con = '+3', sat = '-4', desq = '1.00x', c1 = 0xE5E5E5, c2 = 0x8C8C8C, c3 = 0x333333, desc = 'High-contrast mono',      desc2 = 'Orange/Red filter B&W',
    ccm = {0x0a1,0x05c,0x003, 0x0a1,0x05c,0x003, 0x0a1,0x05c,0x003}, chr = {0x140,0x000,0x000, 0x000,0x000,0x000, 0x000,0x000,0x000} },
  { name = 'Portra 400',       tag = 'P400', con = '+1', sat = '+1', desq = '1.00x', c1 = 0xE89B74, c2 = 0xC8B48A, c3 = 0x6F9BB8, desc = 'Golden warm skin tones',  desc2 = 'Soft highlight rolloff',
    ccm = {0x181,0xfbb,0xfde, 0xfe1,0x162,0xfc2, 0xffa,0xf98,0x16c}, chr = {0x108,0x008,0x000, 0x000,0x108,0x000, 0x000,0x000,0x100} },
  { name = 'CineStill 800T',   tag = '800T', con = '+2', sat = '+2', desq = '1.33x', c1 = 0xE24A3B, c2 = 0x3BA3A8, c3 = 0x1E4B7A, desc = 'Tungsten cool shadows',   desc2 = 'Anamorphic 1.33x mode',
    ccm = {0x167,0xfa3,0x000, 0xfcb,0x163,0xfd9, 0xff8,0xf80,0x1b6}, chr = {0x118,0x000,0x000, 0x000,0x120,0x010, 0x000,0x000,0x138} },
  { name = 'Velvia 50',        tag = 'V50',  con = '+3', sat = '+3', desq = '1.00x', c1 = 0xD92B6B, c2 = 0x28A745, c3 = 0x1D5FD6, desc = 'Vivid landscape slide',   desc2 = 'Deep blues & lush greens',
    ccm = {0x1d4,0xf76,0xfc5, 0xfad,0x1c7,0xf9c, 0xfe9,0xf40,0x1eb}, chr = {0x140,0x000,0x000, 0x000,0x158,0x000, 0x000,0x000,0x150} },
  { name = 'Custom SD LUT',    tag = 'CUST', con = 'SD', sat = 'SD', desq = '1.00x', c1 = 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B, desc = 'Loaded from C:\\CUSTOM.LUT', desc2 = 'Edit live in Custom Color Lab',
    ccm = {0x15f,0xfb0,0xff0, 0xfdb,0x151,0xfd3, 0x006,0xf85,0x175}, chr = {0x110,0x000,0x000, 0x000,0x110,0x000, 0x000,0x000,0x110} },
}
local recipe_idx = 1
local redev_idx = 3
local lab_row = 1
local lab_msg = ''

local function lab_build_ccm()
  local rr = 0x100 + lab.r * 0x0c + lab.warm * 0x08
  local gg = 0x100 + lab.g * 0x0c
  local bb = 0x100 + lab.b * 0x0c - lab.warm * 0x08
  if rr < 0x040 then rr = 0x040 elseif rr > 0x1c0 then rr = 0x1c0 end
  if gg < 0x040 then gg = 0x040 elseif gg > 0x1c0 then gg = 0x1c0 end
  if bb < 0x040 then bb = 0x040 elseif bb > 0x1c0 then bb = 0x1c0 end
  return { rr, 0, 0, 0, gg, 0, 0, 0, bb }
end

local function sync_custom_recipe()
  local m = lab_build_ccm()
  recipes[7].ccm = m
  recipes[7].desq = lab_desq[lab.desq_i]
  recipes[7].desc = 'SD LUT R:' .. fmt_signed(lab.r) .. ' G:' .. fmt_signed(lab.g) .. ' B:' .. fmt_signed(lab.b) .. ' W:' .. fmt_signed(lab.warm)
  recipes[7].desc2 = string.format('R%s G%s B%s  %s', fmt_signed(lab.r), fmt_signed(lab.g), fmt_signed(lab.b), lab_desq[lab.desq_i])
end

local function load_lab_lut()
  local txt = cam.read_sd_file('C:\\CUSTOM.LUT')
  if not txt then sync_custom_recipe(); return end
  local rr, gg, bb, ww, dq = string.match(txt, 'r=([%-]?%d+)%s+g=([%-]?%d+)%s+b=([%-]?%d+)%s+warm=([%-]?%d+)%s+desq=([%d%.x]+)')
  if rr then
    lab.r    = math.max(-50, math.min(50, tonumber(rr) or 0))
    lab.g    = math.max(-50, math.min(50, tonumber(gg) or 0))
    lab.b    = math.max(-50, math.min(50, tonumber(bb) or 0))
    lab.warm = math.max(-50, math.min(50, tonumber(ww) or 0))
    for i, s in ipairs(lab_desq) do
      if s == dq then lab.desq_i = i; break end
    end
  end
  sync_custom_recipe()
end

local function apply_lab_hw()
  sync_custom_recipe()
  cam.prime_set_ccm(1, lab_build_ccm())
  cam.prime_set_chroma(true, {0x100,0,0, 0,0x100,0, 0,0,0x100})
end

local function save_lab_lut()
  sync_custom_recipe()
  local m = lab_build_ccm()
  local s = string.format('LAB r=%d g=%d b=%d warm=%d desq=%s CCM=%03X,%03X,%03X\n', lab.r, lab.g, lab.b, lab.warm, lab_desq[lab.desq_i], m[1], m[5], m[9])
  cam.write_sd_file('C:\\CUSTOM.LUT', s)
  lab_msg = string.format('Saved C:\\CUSTOM.LUT (R%s G%s B%s)', fmt_signed(lab.r), fmt_signed(lab.g), fmt_signed(lab.b))
end

local function draw_lab()
  local rows = {
    { name = 'Red Gain',   val = fmt_signed(lab.r),              bar = 50 + lab.r * 12,    col = 0xEF4444 },
    { name = 'Green Gain', val = fmt_signed(lab.g),              bar = 50 + lab.g * 12,    col = 0x22C55E },
    { name = 'Blue Gain',  val = fmt_signed(lab.b),              bar = 50 + lab.b * 12,    col = 0x3B82F6 },
    { name = 'Warmth R/B', val = fmt_signed(lab.warm),           bar = 50 + lab.warm * 12, col = 0xF59E0B },
    { name = 'De-Squeeze', val = lab_desq[lab.desq_i],           bar = lab.desq_i * 20,    col = 0xA855F7 },
  }
  local cc = {{0xc2,0x96,0x82},{0x62,0x7a,0x9d},{0x57,0x6c,0x43},{0xaf,0x36,0x3c},{0xe7,0xc7,0x1f},{0x38,0x3d,0x96}}
  local c0 = cam.mmio_read16(0x40100402) or 0
  local c4 = cam.mmio_read16(0x4010040a) or 0
  local c8 = cam.mmio_read16(0x40100412) or 0
  if built_screen == 'lab' and lab_ui then
    for i, r in ipairs(rows) do
      local rw = lab_ui.rows[i]
      local sel = (i == lab_row)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.vlbl, sel and T.white or T.info)
        rw.sel = sel
      end
      if rw.val ~= r.val then ui.set_text(rw.vlbl, r.val); rw.val = r.val end
      if rw.bar_v ~= r.bar then ui.set_bar(rw.bar, r.bar); rw.bar_v = r.bar end
    end
    if lab_ui.msg ~= lab_msg then ui.set_text(lab_ui.msg_lbl, lab_msg); lab_ui.msg = lab_msg end
    if lab_ui.c0 ~= c0 or lab_ui.c4 ~= c4 or lab_ui.c8 ~= c8 then
      for pi, p in ipairs(cc) do
        local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
        ui.set_box(lab_ui.out_sw[pi], out_c, T.white, 1)
      end
      ui.set_text(lab_ui.r_lbl, string.format('Red:   %d%%', (c0 * 100 + 128) // 256))
      ui.set_text(lab_ui.g_lbl, string.format('Green: %d%%', (c4 * 100 + 128) // 256))
      ui.set_text(lab_ui.b_lbl, string.format('Blue:  %d%%', (c8 * 100 + 128) // 256))
      lab_ui.c0 = c0; lab_ui.c4 = c4; lab_ui.c8 = c8
    end
    local dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]
    if lab_ui.dtxt ~= dtxt then ui.set_text(lab_ui.d_lbl, dtxt); lab_ui.dtxt = dtxt end
    ui.render()
    return
  end
  chrome.begin()
  chrome.header('CUSTOM COLOR LAB', 'CUSTOM LUT', T.pro, T.value)
  ui.box(12, 68, 358, 356, T.surface, T.border, 6, 2)
  lab_ui = { rows = {}, out_sw = {}, c0 = c0, c4 = c4, c8 = c8, msg = lab_msg }
  for i, r in ipairs(rows) do
    local y = 80 + (i - 1) * 58
    local sel = (i == lab_row)
    local bx = ui.box(24, y, 334, 50, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    local nl = ui.label(r.name, 34, y + 6, sel and T.sel_fg or T.text, 14)
    local vl = ui.label(r.val, 288, y + 6, sel and T.white or T.info, 14)
    local br = ui.bar(34, y + 28, 312, 12, r.bar, r.col)
    lab_ui.rows[i] = { box = bx, nlbl = nl, vlbl = vl, bar = br, sel = sel, val = r.val, bar_v = r.bar }
  end
  lab_ui.msg_lbl = ui.label(lab_msg, 24, 386, T.ok, 14)
  ui.box(380, 68, 248, 356, T.surface, T.pro, 6, 2)
  ui.label('Live Color Output', 394, 84, T.white, 16)
  for pi, p in ipairs(cc) do
    local px = 394 + (pi - 1) * 36
    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]
    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
    ui.box(px, 118, 32, 30, src_c, T.border_hi, 3, 1)
    lab_ui.out_sw[pi] = ui.box(px, 154, 32, 36, out_c, T.white, 3, 1)
  end
  lab_ui.r_lbl = ui.label(string.format('Red:   %d%%', (c0 * 100 + 128) // 256), 394, 212, 0xEF4444, 16)
  lab_ui.g_lbl = ui.label(string.format('Green: %d%%', (c4 * 100 + 128) // 256), 394, 242, 0x22C55E, 16)
  lab_ui.b_lbl = ui.label(string.format('Blue:  %d%%', (c8 * 100 + 128) // 256), 394, 272, 0x3B82F6, 16)
  lab_ui.dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]
  lab_ui.d_lbl = ui.label(lab_ui.dtxt, 394, 310, T.value, 14)
  ui.label('OK -> C:\\CUSTOM.LUT', 394, 376, T.ok, 14)
  chrome.footer('U/D: Param  |  L/R or Dial: Adjust Color  |  OK: Save LUT  |  MENU: ' .. tr('back'))
  built_screen = 'lab'
  ui.render()
end
