function apply_recipe_hw()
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
        ui.set_box(rw.box, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_color(rw.tlbl, sel and T.white or T.info)
        rw.sel = sel
      end
    end
    ui.set_box(lut_ui.card, T.surface, cur.c1, 2)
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
  chrome.begin()
  chrome.header('FILM RECIPES & COLOR LUTS', 'PRIME Q8.8', T.pro, T.value)
  ui.box(12, 68, 342, 356, T.surface, T.border, 6, 2)
  lut_ui = { rows = {}, out_sw = {} }
  for i, r in ipairs(recipes) do
    local y = 78 + (i - 1) * 48
    local sel = (i == recipe_idx)
    local bx = ui.box(24, y, 318, 42, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    local nl = ui.label(r.name, 36, y + 11, sel and T.sel_fg or T.text, 16)
    local tl = ui.label(r.tag, 282, y + 12, sel and T.white or T.info, 14)
    lut_ui.rows[i] = { box = bx, nlbl = nl, tlbl = tl, sel = sel }
  end
  lut_ui.card = ui.box(364, 68, 264, 356, T.surface, cur.c1, 6, 2)
  lut_ui.name_lbl = ui.label(cur.name, 380, 84, T.white, 20)
  ui.label('Live PRIME CCM Preview (MMIO)', 380, 114, T.muted, 14)
  for pi, p in ipairs(cc) do
    local px = 380 + (pi - 1) * 38
    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]
    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
    ui.box(px, 138, 34, 26, src_c, T.border_hi, 3, 1)
    lut_ui.out_sw[pi] = ui.box(px, 168, 34, 30, out_c, T.white, 3, 1)
  end
  lut_ui.con_lbl = ui.label('Contrast:    ' .. cur.con, 380, 212, T.text, 16)
  lut_ui.sat_lbl = ui.label('Saturation:  ' .. cur.sat, 380, 240, T.text, 16)
  lut_ui.desq_lbl = ui.label('De-Squeeze:  ' .. cur.desq, 380, 268, T.value, 16)
  lut_ui.desc_lbl = ui.label(cur.desc, 380, 304, T.info, 14)
  lut_ui.desc2_lbl = ui.label(cur.desc2, 380, 326, T.info, 14)
  ui.label('HW 0x40100402 Live + SD Save', 380, 382, T.ok, 14)
  chrome.footer('U/D: Pick  |  RIGHT: Custom CCM Lab  |  OK: Save SD  |  MENU: ' .. tr('back'))
  built_screen = 'lut'
  ui.render()
end

