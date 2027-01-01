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
recipes._sd_scanned = false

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
  recipes._sd_scanned = true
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
  local txt = cam.read_sd_file('C:\\RECIPE.TXT')
  if txt then
    local saved_path = string.match(txt, 'path=([^%s\r\n]+)')
    local matched = false
    for i, r in ipairs(recipes) do
      if (saved_path and r.k10_path == saved_path)
         or string.find(txt, r.name, 1, true)
         or (r.k10_path and string.find(txt, r.k10_path, 1, true)) then
        recipe_idx = i; matched = true; break
      end
    end
    -- Lazy boot: if the active recipe is an SD .K10 file, register ONLY that one file at boot
    -- and defer scanning C:\RECIPES\ / C:\PENTH4X\RECIPES\ / C:\ until Film Picker or Film Lab opens.
    if (not matched) and saved_path and not string.match(saved_path, '^ROM:') then
      local fn = string.match(saved_path, '([^\\/]+)$') or saved_path
      local stem = string.gsub(fn, '%.[Kk]10$', '')
      local neutral = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100}
      recipes[#recipes + 1] = {
        name = stem, tag = 'K10', k10_path = saved_path,
        con = 'K10F', sat = 'v3', desq = '1.00x',
        c1 = 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B,
        desc = 'SD K10F v3 Film Recipe',
        desc2 = fn,
        ccm = neutral, chr = neutral,
      }
      recipe_idx = #recipes
    end
    local asp = tonumber(string.match(txt, 'aspect=(%d+)'))
    if asp and asp >= 1 and asp <= 6 and tabs[1].items[15] then
      tabs[1].items[15].idx = (lab and (lab.desq_i or 1) > 1) and 1 or asp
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

-- ---- Slice #77f: 3-Column Hierarchical Film Stock Picker (Type -> Family -> Stock/ISO) ----
-- Zero hardware/SD lag while browsing! Max 5 types -> max 5 families -> max 8 stocks per family.
recipes.picker = { col = 1, type_i = 1, fam_i = 1, stk_i = 1, ret_scr = 'info', for_rdev = false, tree = nil }

function recipes._classify(r)
  local nm = tostring(r.name or '')
  if r.k10_path and not r.is_rom then
    return 'sd', 'Custom .K10', nm
  elseif not r.is_rom then
    return 'core', 'Quick Picks', nm
  elseif r.tag == 'SLIDE' then
    if string.find(nm, 'Velvia', 1, true) then
      return 'slide', 'Velvia', string.gsub(nm, '^Fuji%s+Velvia%s*', '')
    elseif string.find(nm, 'Provia', 1, true) then
      return 'slide', 'Provia', string.gsub(nm, '^Fuji%s+Provia%s*', '')
    elseif string.find(nm, 'Kodachrome', 1, true) then
      return 'slide', 'Kodachrome', string.gsub(nm, '^Kodak%s+Kodachrome%s*', '')
    elseif string.find(nm, 'Ektachrome', 1, true) or string.find(nm, 'Elite', 1, true) then
      local v = string.gsub(nm, '^Kodak%s+Ektachrome%s*', '')
      v = string.gsub(v, '^Kodak%s+', '')
      return 'slide', 'Ektachrome', v
    else
      return 'slide', 'Fuji Slide', string.gsub(nm, '^Fuji%s+', '')
    end
  elseif r.tag == 'C-NEG' then
    if string.find(nm, 'Portra', 1, true) then
      return 'cneg', 'Portra', string.gsub(nm, '^Kodak%s+Portra%s*', '')
    elseif string.find(nm, 'Superia', 1, true) then
      return 'cneg', 'Superia', string.gsub(nm, '^Fuji%s+Superia%s*', '')
    elseif string.find(nm, 'Fuji Pro', 1, true) then
      return 'cneg', 'Fuji Pro', string.gsub(nm, '^Fuji%s+Pro%s*', '')
    elseif string.find(nm, 'Agfa', 1, true) then
      return 'cneg', 'Agfa Vista', string.gsub(nm, '^Agfa%s+Vista%s*', '')
    else
      return 'cneg', 'Kodak Color', string.gsub(nm, '^Kodak%s+', '')
    end
  else -- B&W
    if string.find(nm, 'Delta', 1, true) then
      return 'bw', 'Ilford Delta', string.gsub(nm, '^Ilford%s+Delta%s*', '')
    elseif string.find(nm, 'Ilford', 1, true) then
      return 'bw', 'Ilford', string.gsub(nm, '^Ilford%s+', '')
    elseif string.find(nm, 'Kodak', 1, true) then
      return 'bw', 'Kodak B&W', string.gsub(nm, '^Kodak%s+', '')
    elseif string.find(nm, 'Neopan', 1, true) then
      return 'bw', 'Fuji Neopan', string.gsub(nm, '^Fuji%s+Neopan%s*', '')
    else
      return 'bw', 'Agfa APX', string.gsub(nm, '^AGFA%s+APX%s*', '')
    end
  end
end

function recipes.build_tree()
  local types = {
    { key = 'cneg',  lbl = 'Color Neg', col = 0xE89B74, fams = {}, fam_order = { 'Portra', 'Superia', 'Fuji Pro', 'Kodak Color', 'Agfa Vista' } },
    { key = 'slide', lbl = 'Slide',     col = 0xD92B6B, fams = {}, fam_order = { 'Velvia', 'Provia', 'Ektachrome', 'Kodachrome', 'Fuji Slide' } },
    { key = 'bw',    lbl = 'B&W',       col = 0xD8DCE4, fams = {}, fam_order = { 'Kodak B&W', 'Ilford', 'Ilford Delta', 'Fuji Neopan', 'Agfa APX' } },
    { key = 'core',  lbl = 'Core',      col = T.value,  fams = {}, fam_order = { 'Quick Picks' } },
    { key = 'sd',    lbl = 'SD .K10',   col = T.pro,    fams = {}, fam_order = { 'Custom .K10' } },
  }
  local by_key = {}
  for _, t in ipairs(types) do
    by_key[t.key] = t
    for _, fn in ipairs(t.fam_order) do
      t.fams[#t.fams + 1] = { lbl = fn, items = {} }
    end
  end
  for idx, r in ipairs(recipes) do
    local tk, fk, slbl = recipes._classify(r)
    local t = by_key[tk] or by_key.core
    local fam = nil
    for _, f in ipairs(t.fams) do
      if f.lbl == fk then fam = f; break end
    end
    if not fam then
      fam = { lbl = fk, items = {} }
      t.fams[#t.fams + 1] = fam
    end
    fam.items[#fam.items + 1] = { idx = idx, lbl = (slbl ~= '' and slbl or r.name), r = r }
  end
  -- Drop empty families (except keep 1 placeholder for empty SD .K10)
  for _, t in ipairs(types) do
    local non_empty = {}
    for _, f in ipairs(t.fams) do
      if #f.items > 0 then non_empty[#non_empty + 1] = f end
    end
    if #non_empty == 0 then
      non_empty[1] = { lbl = 'Empty', items = {} }
    end
    t.fams = non_empty
    t.count = 0
    for _, f in ipairs(t.fams) do t.count = t.count + #f.items end
  end
  recipes.picker.tree = types
  return types
end

function recipes.picker_cur()
  local pk = recipes.picker
  local tree = pk.tree or recipes.build_tree()
  pk.type_i = math.max(1, math.min(#tree, pk.type_i or 1))
  local t = tree[pk.type_i]
  pk.fam_i = math.max(1, math.min(#t.fams, pk.fam_i or 1))
  local f = t.fams[pk.fam_i]
  pk.stk_i = (#f.items > 0) and math.max(1, math.min(#f.items, pk.stk_i or 1)) or 1
  local it = f.items[pk.stk_i]
  return tree, t, f, it
end

function recipes.open_picker(ret_scr, start_idx)
  if not recipes._sd_scanned then recipes.scan_k10() end
  local pk = recipes.picker
  pk.ret_scr = ret_scr or 'info'
  pk.for_rdev = (ret_scr == 'raw_dev')
  recipes.del_confirm_idx = nil
  recipes.status_msg = nil
  local tree = recipes.build_tree()
  local target = start_idx or recipe_idx or 1
  pk.col = 1
  pk.type_i, pk.fam_i, pk.stk_i = 1, 1, 1
  for ti, t in ipairs(tree) do
    for fi, f in ipairs(t.fams) do
      for si, it in ipairs(f.items) do
        if it.idx == target then
          pk.type_i, pk.fam_i, pk.stk_i = ti, fi, si
          break
        end
      end
    end
  end
  built_screen = nil
  screen = 'lut'
end

local function draw_lut_menu()
  local pk = recipes.picker
  local tree, t, f, it = recipes.picker_cur()
  local cur = it and it.r or recipes[recipe_idx] or recipes[1]
  local crumb = t.lbl .. ((#t.fams > 1) and (' > ' .. f.lbl) or '') .. (it and (' > ' .. it.lbl) or '')

  chrome.begin(nil, 'lut')
  chrome.header(pk.for_rdev and 'DEVELOP: FILM STOCK' or 'FILM STOCK PICKER', string.sub(crumb, 1, 28), T.pro, t.col or T.value)

  -- 3 Miller Columns: [1. TYPE] (x=12, w=150) | [2. FAMILY] (x=170, w=186) | [3. STOCK/ISO] (x=364, w=264)
  local cols = {
    { x = 12,  w = 150, hdr = '1. TYPE',   active = (pk.col == 1) },
    { x = 170, w = 186, hdr = '2. FAMILY', active = (pk.col == 2) },
    { x = 364, w = 264, hdr = '3. STOCK',  active = (pk.col == 3) },
  }
  for ci, c in ipairs(cols) do
    ui.box(c.x, 66, c.w, 316, T.surface, c.active and T.sel_bd or T.border, 6, c.active and 2 or 1)
    ui.box(c.x + 2, 68, c.w - 4, 28, c.active and T.sel_bg or T.card, c.active and T.sel_bg or T.border, 4, 0)
    ui.label(c.hdr, c.x + 10, 74, c.active and T.sel_fg or T.muted, 14)
  end

  -- Column 1: Types (5 fixed slots)
  for i = 1, 5 do
    local tp = tree[i]
    local y = 102 + (i - 1) * 44
    local sel = (i == pk.type_i)
    local act = sel and (pk.col == 1)
    if tp then
      ui.box(18, y, 138, 38, act and T.sel_bg or (sel and T.card_alt or T.card), act and T.sel_bd or (sel and tp.col or T.border), 5, act and 2 or 1)
      ui.box(22, y + 7, 5, 24, tp.col, tp.col, 2, 0)
      ui.label(tp.lbl, 32, y + 10, act and T.sel_fg or (sel and T.white or T.text), 16)
      ui.label(tostring(tp.count), 130, y + 11, act and T.sel_fg or T.muted, 14)
    else
      ui.box(18, y, 0, 0, T.card, T.border, 5, 1)
      ui.box(22, y + 7, 0, 0, T.border, T.border, 2, 0)
      ui.label('', 32, y + 10, T.text, 16)
      ui.label('', 130, y + 11, T.muted, 14)
    end
  end

  -- Column 2: Families (5 fixed slots for zero-rebuild diffing across Types)
  for i = 1, 5 do
    local fm = t.fams[i]
    local y = 102 + (i - 1) * 44
    local sel = (i == pk.fam_i)
    local act = sel and (pk.col == 2)
    if fm then
      ui.box(176, y, 174, 38, act and T.sel_bg or (sel and T.card_alt or T.card), act and T.sel_bd or (sel and t.col or T.border), 5, act and 2 or 1)
      ui.label(string.sub(fm.lbl, 1, 13), 184, y + 10, act and T.sel_fg or (sel and T.white or T.text), 16)
      ui.label(tostring(#fm.items), 324, y + 11, act and T.sel_fg or T.muted, 14)
    else
      ui.box(176, y, 0, 0, T.card, T.border, 5, 1)
      ui.label('', 184, y + 10, T.text, 16)
      ui.label('', 324, y + 11, T.muted, 14)
    end
  end

  -- Column 3: Stocks / ISO Variants (8 fixed slots + 4 empty-state hint labels)
  local n_stk = #f.items
  local vis = 8
  local top = (n_stk > 0) and math.max(1, math.min(math.max(1, n_stk - vis + 1), pk.stk_i - 3)) or 1
  for slot = 1, vis do
    local i = top + slot - 1
    local ent = (n_stk > 0) and f.items[i] or nil
    local y = 100 + (slot - 1) * 34
    if ent then
      local sel = (i == pk.stk_i)
      local act = sel and (pk.col == 3)
      ui.box(370, y, 252, 30, act and T.sel_bg or (sel and T.card_alt or ((slot % 2 == 0) and T.card or T.surface)), act and T.sel_bd or (sel and t.col or T.border), 4, act and 2 or 1)
      ui.box(374, y + 5, 5, 20, ent.r.c1 or t.col, ent.r.c1 or t.col, 2, 0)
      ui.label(string.sub(ent.lbl, 1, 21), 385, y + 6, act and T.sel_fg or (sel and T.white or T.text), 16)
    else
      ui.box(370, y, 0, 0, T.card, T.border, 4, 1)
      ui.box(374, y + 5, 0, 0, T.border, T.border, 2, 0)
      ui.label('', 385, y + 6, T.text, 16)
    end
  end
  ui.label((n_stk == 0) and 'No .K10 files' or '', 382, 130, T.muted, 16)
  ui.label((n_stk == 0) and 'Put *.K10 in' or '', 382, 160, T.muted, 14)
  ui.label((n_stk == 0) and 'C:\\RECIPES\\' or '', 382, 182, T.info, 14)
  ui.label((n_stk == 0) and 'GREEN: Rescan' or '', 382, 214, T.ok, 14)

  -- Compact selected stock info bar (y=388..432)
  local info_txt = string.sub(cur.name .. '  |  ' .. (cur.desc or '') .. '  (' .. (cur.desc2 or '') .. ')', 1, 66)
  local info_col = T.info
  if it and recipes.del_confirm_idx == it.idx and cur.k10_path and not cur.is_rom then
    info_txt = 'Press ERASE again to delete ' .. cur.name .. '!'
    info_col = T.warn
  elseif recipes.status_msg and recipes.status_msg ~= '' then
    info_txt = string.sub(recipes.status_msg, 1, 66)
    info_col = T.ok
  end
  ui.box(12, 388, 616, 42, T.surface, cur.c1 or T.border, 6, 1)
  ui.label(info_txt, 22, 400, info_col, 16)

  local ok_hint = (pk.col < 3 and (#t.fams > 1 or pk.col == 1)) and 'OK:Next' or 'OK:Apply'
  chrome.footer('U/D,Rear:Pick | L/R:Col | Front:Type | ' .. ok_hint .. ' | RAW:Lab | MENU:Back')
  ui.render()
end

