local function apply_recipe_hw()
  local r = recipes[recipe_idx]
  cam.prime_set_ccm(1, r.ccm)
  cam.prime_set_chroma(true, r.chr)
end

local function load_recipe_state()
  local txt = cam.read_sd_file('C:\\RECIPE.TXT')
  if txt then
    for i, r in ipairs(recipes) do
      if string.find(txt, r.name, 1, true) then recipe_idx = i; break end
    end
  end
  apply_recipe_hw()
end

local function save_recipe_state()
  local r = recipes[recipe_idx]
  apply_recipe_hw()
  cam.write_sd_file('C:\\RECIPE.TXT', r.name .. ' [' .. r.tag .. '] desq=' .. r.desq .. '\n')
end

local function draw_lut_menu()
  local cc = {{0xc2,0x96,0x82},{0x62,0x7a,0x9d},{0x57,0x6c,0x43},{0xaf,0x36,0x3c},{0xe7,0xc7,0x1f},{0x38,0x3d,0x96}}
  local cur = recipes[recipe_idx]
  if built_screen == 'lut' and lut_ui then
    for i, r in ipairs(recipes) do
      local rw = lut_ui.rows[i]
      local sel = (i == recipe_idx)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)
        ui.set_color(rw.tlbl, sel and 0xFFFFFF or 0x88C0D0)
        rw.sel = sel
      end
    end
    ui.set_box(lut_ui.card, 0x161B24, cur.c1, 2)
    ui.set_text(lut_ui.name_lbl, cur.name)
    for pi, p in ipairs(cc) do
      local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
      ui.set_box(lut_ui.out_sw[pi], out_c, 0xFFFFFF, 1)
    end
    ui.set_text(lut_ui.con_lbl, 'Contrast:    ' .. cur.con)
    ui.set_text(lut_ui.sat_lbl, 'Saturation:  ' .. cur.sat)
    ui.set_text(lut_ui.desq_lbl, 'De-Squeeze:  ' .. cur.desq)
    ui.set_text(lut_ui.desc_lbl, cur.desc)
    ui.set_text(lut_ui.desc2_lbl, cur.desc2)
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0D1117)
  ui.box(14, 14, 612, 50, 0x1A202C, 0xE05A2B, 6, 2)
  ui.label('FILM RECIPES & COLOR LUTS', 28, 27, 0xFFFFFF, 20)
  ui.label('PRIME 0x40104000', 462, 31, 0xF5C76B, 14)
  ui.box(14, 74, 340, 342, 0x161B24, 0x3A404D, 6, 2)
  lut_ui = { rows = {}, out_sw = {} }
  for i, r in ipairs(recipes) do
    local y = 82 + (i - 1) * 46
    local sel = (i == recipe_idx)
    local bx = ui.box(24, y, 320, 40, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, 5, sel and 2 or 1)
    local nl = ui.label(r.name, 36, y + 10, sel and 0x101216 or 0xECEFF4, 16)
    local tl = ui.label(r.tag, 286, y + 12, sel and 0xFFFFFF or 0x88C0D0, 14)
    lut_ui.rows[i] = { box = bx, nlbl = nl, tlbl = tl, sel = sel }
  end
  lut_ui.card = ui.box(366, 74, 260, 342, 0x161B24, cur.c1, 6, 2)
  lut_ui.name_lbl = ui.label(cur.name, 382, 88, 0xFFFFFF, 20)
  ui.label('Live PRIME CCM Preview (MMIO)', 382, 118, 0x9AA5B4, 14)
  for pi, p in ipairs(cc) do
    local px = 382 + (pi - 1) * 38
    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]
    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
    ui.box(px, 140, 34, 26, src_c, 0x4C566A, 3, 1)
    lut_ui.out_sw[pi] = ui.box(px, 170, 34, 30, out_c, 0xFFFFFF, 3, 1)
  end
  lut_ui.con_lbl = ui.label('Contrast:    ' .. cur.con, 382, 212, 0xECEFF4, 16)
  lut_ui.sat_lbl = ui.label('Saturation:  ' .. cur.sat, 382, 240, 0xECEFF4, 16)
  lut_ui.desq_lbl = ui.label('De-Squeeze:  ' .. cur.desq, 382, 268, 0xF5C76B, 16)
  lut_ui.desc_lbl = ui.label(cur.desc, 382, 304, 0x88C0D0, 14)
  lut_ui.desc2_lbl = ui.label(cur.desc2, 382, 326, 0x88C0D0, 14)
  ui.label('HW 0x40100402 Live + SD Save', 382, 378, 0x7ED321, 14)
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('U/D: Pick | RIGHT: Custom CCM Lab | OK: Save SD | MENU: Back', 26, 438, 0xD0D7E2, 14)
  built_screen = 'lut'
  ui.render()
end

