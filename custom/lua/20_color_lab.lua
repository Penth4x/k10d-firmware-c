local recipes = {
  { name = 'Stock Neutral',    tag = 'STD',  con = '0',  sat = '0',  desq = '1.00x', c1 = 0xD9534F, c2 = 0x5CB85C, c3 = 0x428BCA, desc = 'Balanced sRGB CCM',       desc2 = 'Linear tone curve',
    ccm = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100}, chr = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100} },
  { name = 'Kodachrome 64',    tag = 'K64',  con = '+2', sat = '+1', desq = '1.00x', c1 = 0xE05A2B, c2 = 0xD4A23A, c3 = 0x2C6B8A, desc = 'Warm amber/red slide',    desc2 = 'Deep shadow contrast',
    ccm = {0x120,0x010,0xff0, 0x008,0x0fc,0xff8, 0xff4,0x004,0x108}, chr = {0x120,0x010,0x000, 0x000,0x110,0x000, 0x000,0x000,0x118} },
  { name = 'Tri-X 400 B&W',    tag = 'BW',   con = '+3', sat = '-4', desq = '1.00x', c1 = 0xE5E5E5, c2 = 0x8C8C8C, c3 = 0x333333, desc = 'High-contrast mono',      desc2 = 'Red filter R55/G35/B10',
    ccm = {0x08d,0x059,0x01a, 0x08d,0x059,0x01a, 0x08d,0x059,0x01a}, chr = {0x140,0x000,0x000, 0x000,0x000,0x000, 0x000,0x000,0x000} },
  { name = 'Portra 400',       tag = 'P400', con = '-1', sat = '0',  desq = '1.00x', c1 = 0xE89B74, c2 = 0xC8B48A, c3 = 0x6F9BB8, desc = 'Soft highlight rolloff',  desc2 = 'Warm natural skin tones',
    ccm = {0x10c,0x008,0xffc, 0x004,0x100,0xffc, 0xffc,0x008,0x0f4}, chr = {0x0f0,0x008,0x000, 0x000,0x0f8,0x000, 0x000,0x000,0x0f0} },
  { name = 'CineStill 800T',   tag = '800T', con = '+1', sat = '+1', desq = '1.33x', c1 = 0xE24A3B, c2 = 0x3BA3A8, c3 = 0x1E4B7A, desc = 'Tungsten cool shadows',   desc2 = 'Anamorphic 1.33x mode',
    ccm = {0x0f0,0x008,0x008, 0xffc,0x104,0x008, 0xff8,0x00c,0x124}, chr = {0x110,0x000,0x000, 0x000,0x120,0x010, 0x000,0x000,0x130} },
  { name = 'Velvia 50',        tag = 'V50',  con = '+2', sat = '+3', desq = '1.00x', c1 = 0xD92B6B, c2 = 0x28A745, c3 = 0x1D5FD6, desc = 'Vivid landscape slide',   desc2 = 'Rich greens & deep blues',
    ccm = {0x130,0xfe8,0xfe8, 0xfec,0x128,0xfec, 0xfe8,0xfec,0x12c}, chr = {0x138,0x000,0x000, 0x000,0x150,0x000, 0x000,0x000,0x148} },
  { name = 'Custom SD LUT',    tag = 'CUST', con = 'SD', sat = 'SD', desq = '1.00x', c1 = 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B, desc = 'Loaded from C:\\CUSTOM.LUT', desc2 = 'Edit live in Custom CCM Lab',
    ccm = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100}, chr = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100} },
}
local recipe_idx = 1
local redev_idx = 3
local lab = { r = 0, g = 0, b = 0, warm = 0, desq_i = 1 }
local lab_desq = {'1.00x', '1.33x', '1.50x', '1.80x', '2.00x'}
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
  recipes[7].desc = string.format('SD LUT R:%+d G:%+d B:%+d W:%+d', lab.r, lab.g, lab.b, lab.warm)
  recipes[7].desc2 = string.format('CCM %03X/%03X/%03X %s', m[1], m[5], m[9], lab_desq[lab.desq_i])
end

local function load_lab_lut()
  local txt = cam.read_sd_file('C:\\CUSTOM.LUT')
  if not txt then sync_custom_recipe(); return end
  local rr, gg, bb, ww, dq = string.match(txt, 'r=([%-]?%d+)%s+g=([%-]?%d+)%s+b=([%-]?%d+)%s+warm=([%-]?%d+)%s+desq=([%d%.x]+)')
  if rr then
    lab.r = tonumber(rr) or 0
    lab.g = tonumber(gg) or 0
    lab.b = tonumber(bb) or 0
    lab.warm = tonumber(ww) or 0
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
  lab_msg = string.format('Saved C:\\CUSTOM.LUT (CCM %03X/%03X/%03X)', m[1], m[5], m[9])
end

local function draw_lab()
  local rows = {
    { name = 'Red Gain',   val = string.format('%+d', lab.r),    bar = 50 + lab.r * 12,    col = 0xEF4444 },
    { name = 'Green Gain', val = string.format('%+d', lab.g),    bar = 50 + lab.g * 12,    col = 0x22C55E },
    { name = 'Blue Gain',  val = string.format('%+d', lab.b),    bar = 50 + lab.b * 12,    col = 0x3B82F6 },
    { name = 'Warmth R/B', val = string.format('%+d', lab.warm), bar = 50 + lab.warm * 12, col = 0xF59E0B },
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
        ui.set_box(rw.box, sel and 0x2B2142 or 0x1C222E, sel and 0xC084FC or 0x2D3442, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and 0xFFFFFF or 0xD0D7E2)
        ui.set_color(rw.vlbl, sel and 0xF5C76B or 0x88C0D0)
        rw.sel = sel
      end
      if rw.val ~= r.val then ui.set_text(rw.vlbl, r.val); rw.val = r.val end
      if rw.bar_v ~= r.bar then ui.set_bar(rw.bar, r.bar); rw.bar_v = r.bar end
    end
    if lab_ui.msg ~= lab_msg then ui.set_text(lab_ui.msg_lbl, lab_msg); lab_ui.msg = lab_msg end
    if lab_ui.c0 ~= c0 or lab_ui.c4 ~= c4 or lab_ui.c8 ~= c8 then
      for pi, p in ipairs(cc) do
        local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
        ui.set_box(lab_ui.out_sw[pi], out_c, 0xFFFFFF, 1)
      end
      ui.set_text(lab_ui.r_lbl, string.format('R Gain: 0x%03X', c0))
      ui.set_text(lab_ui.g_lbl, string.format('G Gain: 0x%03X', c4))
      ui.set_text(lab_ui.b_lbl, string.format('B Gain: 0x%03X', c8))
      lab_ui.c0 = c0; lab_ui.c4 = c4; lab_ui.c8 = c8
    end
    local dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]
    if lab_ui.dtxt ~= dtxt then ui.set_text(lab_ui.d_lbl, dtxt); lab_ui.dtxt = dtxt end
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0B0F17)
  ui.box(14, 14, 612, 50, 0x1A202C, 0xA855F7, 6, 2)
  ui.label('CUSTOM CCM LAB (LIVE PRIME HW)', 28, 27, 0xFFFFFF, 20)
  ui.label('0x40100402', 524, 31, 0xC084FC, 14)
  ui.box(14, 74, 356, 342, 0x151B26, 0x3A404D, 6, 2)
  lab_ui = { rows = {}, out_sw = {}, c0 = c0, c4 = c4, c8 = c8, msg = lab_msg }
  for i, r in ipairs(rows) do
    local y = 86 + (i - 1) * 58
    local sel = (i == lab_row)
    local bx = ui.box(24, y, 336, 50, sel and 0x2B2142 or 0x1C222E, sel and 0xC084FC or 0x2D3442, 5, sel and 2 or 1)
    local nl = ui.label(r.name, 34, y + 6, sel and 0xFFFFFF or 0xD0D7E2, 14)
    local vl = ui.label(r.val, 290, y + 6, sel and 0xF5C76B or 0x88C0D0, 14)
    local br = ui.bar(34, y + 28, 314, 12, r.bar, r.col)
    lab_ui.rows[i] = { box = bx, nlbl = nl, vlbl = vl, bar = br, sel = sel, val = r.val, bar_v = r.bar }
  end
  lab_ui.msg_lbl = ui.label(lab_msg, 24, 386, 0x7ED321, 14)
  ui.box(382, 74, 244, 342, 0x151B26, 0xA855F7, 6, 2)
  ui.label('Live MMIO Output', 396, 90, 0xFFFFFF, 16)
  for pi, p in ipairs(cc) do
    local px = 396 + (pi - 1) * 36
    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]
    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
    ui.box(px, 124, 32, 30, src_c, 0x4C566A, 3, 1)
    lab_ui.out_sw[pi] = ui.box(px, 160, 32, 36, out_c, 0xFFFFFF, 3, 1)
  end
  lab_ui.r_lbl = ui.label(string.format('R Gain: 0x%03X', c0), 396, 218, 0xEF4444, 16)
  lab_ui.g_lbl = ui.label(string.format('G Gain: 0x%03X', c4), 396, 248, 0x22C55E, 16)
  lab_ui.b_lbl = ui.label(string.format('B Gain: 0x%03X', c8), 396, 278, 0x3B82F6, 16)
  lab_ui.dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]
  lab_ui.d_lbl = ui.label(lab_ui.dtxt, 396, 314, 0xF5C76B, 14)
  ui.label('OK -> C:\\CUSTOM.LUT', 396, 376, 0x7ED321, 14)
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('U/D: Param | L/R or Dial: Tune Live CCM | OK: Export LUT | MENU: Back', 26, 438, 0xD0D7E2, 14)
  built_screen = 'lab'
  ui.render()
end
