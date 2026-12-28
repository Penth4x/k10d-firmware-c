-- Slice #64: Populate all 51 t3mujinpack Dual-RESCON Width-16 KAN film stocks directly from NOR ROM!
if cam.k10f_rom_list then
  local rom_list = cam.k10f_rom_list()
  local neutral = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100}
  local cat_desc = { [0] = 'Color Slide (8P KAN)', [1] = 'Color Negative (8P KAN)', [2] = 'B&W Monochrome (ROM LUT)' }
  for _, s in ipairs(rom_list) do
    recipes[#recipes + 1] = {
      name = s.name, tag = s.tag, k10_path = 'ROM:' .. tostring(s.idx), is_rom = true,
      con = 'ROM', sat = s.is_bw and 'B&W' or 'KAN', desq = '1.00x',
      c1 = s.c1 or 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B,
      desc = cat_desc[s.cat or 1] or 'ROM Film Stock',
      desc2 = s.is_bw and 'Milbeaut B2Y Mono LUT' or 'Dual-RESCON Width-16 KAN',
      ccm = neutral, chr = neutral,
    }
  end
end
recipes.base_count = #recipes
recipes.loaded_k10_path = nil
recipes.del_confirm_idx = nil
recipes.status_msg = nil

function recipes.rtc_ymd()
  local rt = cam.rtc_table and cam.rtc_table() or nil
  if rt and rt.year and rt.year >= 2006 then
    return (rt.year % 100) * 10000 + (rt.month or 12) * 100 + (rt.day or 27)
  end
  return 261227
end

function recipes.ensure_k10(path)
  if not path or not cam.k10f_load then return false, nil end
  if recipes.loaded_k10_path == path and cam.k10f_info then
    local ki = cam.k10f_info()
    if ki then return true, ki end
  end
  local ok, ki = cam.k10f_load(path)
  if ok then
    recipes.loaded_k10_path = path
    return true, ki
  end
  recipes.loaded_k10_path = nil
  return false, nil
end

function recipes.scan_k10()
  local keep_name = recipes[recipe_idx] and recipes[recipe_idx].name or nil
  local keep_path = recipes[recipe_idx] and recipes[recipe_idx].k10_path or nil
  for i = #recipes, recipes.base_count + 1, -1 do recipes[i] = nil end
  local seen = {}
  local roots = {
    { 'C:\\RECIPES',          'C:\\RECIPES\\' },
    { 'C:\\PENTH4X\\RECIPES', 'C:\\PENTH4X\\RECIPES\\' },
    { 'C:\\',                 'C:\\' },
  }
  local neutral = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100}
  local added = 0
  for _, rt in ipairs(roots) do
    local list = cam.list_dir(rt[1], '*.K10', false) or {}
    for _, f in ipairs(list) do
      if added >= 32 then break end
      local fn = tostring(f.name or '')
      local key = string.upper(fn)
      if fn ~= '' and not seen[key] and (f.size or 0) >= 64 and (f.size or 0) <= 65536 then
        seen[key] = true
        added = added + 1
        local stem = string.gsub(fn, '%.[Kk]10$', '')
        local full = rt[2] .. fn
        recipes[#recipes + 1] = {
          name = stem, tag = 'K10', k10_path = full,
          con = 'K10F', sat = 'v3', desq = '1.00x',
          c1 = 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B,
          desc = 'SD K10F v3 Film Recipe',
          desc2 = string.format('%s (%.1f KB)', fn, (f.size or 0) / 1024.0),
          ccm = neutral, chr = neutral,
        }
      end
    end
  end
  if keep_path then
    for i = recipes.base_count + 1, #recipes do
      if recipes[i].k10_path == keep_path then recipe_idx = i; return added end
    end
  elseif keep_name then
    for i = 1, #recipes do
      if recipes[i].name == keep_name then recipe_idx = i; return added end
    end
  end
  if recipe_idx > #recipes then recipe_idx = 1 end
  return added
end

function apply_recipe_hw()
  local r = recipes[recipe_idx] or recipes[1]
  if r.k10_path and cam.k10f_load then
    local ok, ki = recipes.ensure_k10(r.k10_path)
    if ok and ki then
      cam.k10f_apply_b2y()
      if ki.name and ki.name ~= '' then r.name = string.sub(ki.name, 1, 22) end
      r.desc = string.sub(ki.summary or 'B2Y', 1, 30)
      r.desc2 = string.format('%.1f KB | %d ops (K10F v3)', (ki.bytes or 0) / 1024.0, ki.ops or 0)
      return
    end
  end
  if cam.k10f_clear then cam.k10f_clear() end
  recipes.loaded_k10_path = nil
  cam.prime_set_ccm(1, r.ccm)
  cam.prime_set_chroma(true, r.chr)
end

local function load_recipe_state()
  recipes.scan_k10()
  local txt = cam.read_sd_file('C:\\RECIPE.TXT')
  if txt then
    for i, r in ipairs(recipes) do
      if string.find(txt, r.name, 1, true) or (r.k10_path and string.find(txt, r.k10_path, 1, true)) then
        recipe_idx = i; break
      end
    end
    local asp = tonumber(string.match(txt, 'aspect=(%d+)'))
    if asp and asp >= 1 and asp <= 6 and tabs[1].items[15] then
      tabs[1].items[15].idx = asp
    end
    local bwf = tonumber(string.match(txt, 'bw=(%d+)'))
    if bwf and bwf >= 1 and bwf <= 6 and tabs[1].items[16] then
      tabs[1].items[16].idx = bwf
    end
    local nri = tonumber(string.match(txt, 'nr=(%d+)'))
    if nri and nri >= 1 and nri <= 4 and tabs[1].items[17] then
      tabs[1].items[17].idx = nri
    end
    local isoi = tonumber(string.match(txt, 'iso_i=(%d+)'))
    if isoi and isoi >= 1 and isoi <= #fn_items.right.vals then
      fn_items.right.idx = isoi
      apply_iso_to_hw()
    end
  end
  if cam.artist then
    local art = cam.read_sd_file('C:\\ARTIST.TXT')
    if art and art ~= '' then cam.artist(art) end
  end
  apply_recipe_hw()
end

function recipes.save_state(skip_hw)
  local r = recipes[recipe_idx] or recipes[1]
  if not skip_hw then apply_recipe_hw() end
  local asp = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  local bwf = (tabs[1].items[16] and tabs[1].items[16].idx) or 1
  local nri = (tabs[1].items[17] and tabs[1].items[17].idx) or 1
  local isoi = fn_items.right.idx or 1
  local extra = r.k10_path and (' path=' .. r.k10_path) or ''
  cam.write_sd_file('C:\\RECIPE.TXT', r.name .. ' [' .. r.tag .. '] aspect=' .. tostring(asp) .. ' bw=' .. tostring(bwf) .. ' nr=' .. tostring(nri) .. ' iso_i=' .. tostring(isoi) .. extra .. '\n')
end

function on_aspect_changed()
  recipes.save_state()
end

function rescan_recipes()
  return recipes.scan_k10()
end

local function draw_lut_menu()
  local cc = {{0xc2,0x96,0x82},{0x62,0x7a,0x9d},{0x57,0x6c,0x43},{0xaf,0x36,0x3c},{0xe7,0xc7,0x1f},{0x38,0x3d,0x96}}
  local cur = recipes[recipe_idx] or recipes[1]
  local n_tot = #recipes
  local vis = 7
  local top = math.max(1, math.min(math.max(1, n_tot - vis + 1), recipe_idx - 3))
  local hdr_r = string.format('%d/%d  %s', recipe_idx, n_tot, cur.is_rom and 'ROM KAN' or (cur.k10_path and 'SD .K10' or 'BUILTIN'))

  local hint_txt = cur.is_rom and 'Built-in t3mujinpack ROM' or 'Drop *.K10 in C:\\RECIPES\\'
  local hint_col = T.ok
  if recipes.del_confirm_idx == recipe_idx and cur.k10_path and not cur.is_rom then
    hint_txt = 'DEL again: Erase .K10!'
    hint_col = T.warn
  elseif recipes.status_msg and recipes.status_msg ~= '' then
    hint_txt = string.sub(recipes.status_msg, 1, 26)
    hint_col = T.info
  end

  if built_screen == 'lut' and lut_ui and lut_ui.n_tot == n_tot then
    ui.set_text(lut_ui.hdr_r, hdr_r)
    for slot = 1, vis do
      local i = top + slot - 1
      local r = recipes[i]
      local rw = lut_ui.rows[slot]
      if r and rw then
        local sel = (i == recipe_idx)
        ui.set_box(rw.box, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        ui.set_text(rw.nlbl, string.sub(r.name, 1, 20))
        ui.set_color(rw.nlbl, sel and T.sel_fg or T.text)
        ui.set_text(rw.tlbl, r.tag)
        ui.set_color(rw.tlbl, sel and T.white or (r.k10_path and T.pro or T.info))
      end
    end
    ui.set_box(lut_ui.card, T.surface, cur.c1, 2)
    ui.set_text(lut_ui.name_lbl, string.sub(cur.name, 1, 20))
    for pi, p in ipairs(cc) do
      local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
      ui.set_box(lut_ui.out_sw[pi], out_c, 0xFFFFFF, 1)
    end
    ui.set_text(lut_ui.con_lbl, 'Mode:  ' .. (cur.is_rom and 'ROM K10F v3' or (cur.k10_path and 'SD K10F v3' or ('Con ' .. cur.con .. ' Sat ' .. cur.sat))))
    ui.set_text(lut_ui.sat_lbl, cur.is_rom and 'Engine: HW B2Y+KAN' or (cur.k10_path and 'Engine: B2Y+MCAS+Ops' or ('Saturation:  ' .. cur.sat)))
    ui.set_text(lut_ui.desq_lbl, 'Scope: Color / Tone Only')
    ui.set_text(lut_ui.desc_lbl, string.sub(cur.desc or '', 1, 25))
    ui.set_text(lut_ui.desc2_lbl, string.sub(cur.desc2 or '', 1, 25))
    ui.set_text(lut_ui.hint_lbl, hint_txt)
    ui.set_color(lut_ui.hint_lbl, hint_col)
    ui.render()
    return
  end
  chrome.begin()
  chrome.header('FILM RECIPES & .K10 LUTS', '', T.pro, T.value)
  ui.box(12, 68, 342, 356, T.surface, T.border, 6, 2)
  lut_ui = { rows = {}, out_sw = {}, n_tot = n_tot }
  lut_ui.hdr_r = ui.label(hdr_r, 466, 22, T.value, 16)
  for slot = 1, vis do
    local i = top + slot - 1
    local r = recipes[i]
    if r then
      local y = 78 + (slot - 1) * 48
      local sel = (i == recipe_idx)
      local bx = ui.box(24, y, 318, 42, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
      local nl = ui.label(string.sub(r.name, 1, 20), 36, y + 11, sel and T.sel_fg or T.text, 16)
      local tl = ui.label(r.tag, 282, y + 12, sel and T.white or (r.k10_path and T.pro or T.info), 14)
      lut_ui.rows[slot] = { box = bx, nlbl = nl, tlbl = tl }
    end
  end
  lut_ui.card = ui.box(364, 68, 264, 356, T.surface, cur.c1, 6, 2)
  lut_ui.name_lbl = ui.label(string.sub(cur.name, 1, 20), 380, 84, T.white, 20)
  ui.label('Live Color Swatch Preview', 380, 114, T.muted, 14)
  for pi, p in ipairs(cc) do
    local px = 380 + (pi - 1) * 38
    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]
    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])
    ui.box(px, 138, 34, 26, src_c, T.border_hi, 3, 1)
    lut_ui.out_sw[pi] = ui.box(px, 168, 34, 30, out_c, T.white, 3, 1)
  end
  lut_ui.con_lbl = ui.label('Mode:  ' .. (cur.is_rom and 'ROM K10F v3' or (cur.k10_path and 'SD K10F v3' or ('Con ' .. cur.con .. ' Sat ' .. cur.sat))), 380, 212, T.text, 16)
  lut_ui.sat_lbl = ui.label(cur.is_rom and 'Engine: HW B2Y+KAN' or (cur.k10_path and 'Engine: B2Y+MCAS+Ops' or ('Saturation:  ' .. cur.sat)), 380, 240, T.text, 16)
  lut_ui.desq_lbl = ui.label('Scope: Color / Tone Only', 380, 268, T.muted, 14)
  lut_ui.desc_lbl = ui.label(string.sub(cur.desc or '', 1, 25), 380, 304, T.info, 14)
  lut_ui.desc2_lbl = ui.label(string.sub(cur.desc2 or '', 1, 25), 380, 326, T.info, 14)
  lut_ui.hint_lbl = ui.label(hint_txt, 380, 382, hint_col, 14)
  chrome.footer('U/D | R:Lab | G:Scan | DEL:Erase .K10 | OK:Save')
  built_screen = 'lut'
  ui.render()
end

