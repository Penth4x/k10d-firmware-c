-- Pentax K10D Unified Playback Suite:
--   - DCIM Photo Gallery (shots) with scrollbar & real FAT [LOCK] protect badge
--   - 4-Up Thumbnail Index Grid (thumb_grid)
--   - 4-Mode Hardware JPEG Playback (photo): EXIF+Luma / RGB Parade / Full EXIF / Fullscreen
--   - Real Delete Confirmation Dialog (delete_photo) respecting FAT Read-Only protection

local shot_count = 0
local last_shot_msg = ''
local last_shot_ttl = 0
local shot_lines = {}     -- { path, name, size, kind, protected }
local shot_sel = 1
local photo_path = ''
local photo_info = ''
local photo_exif = nil
local photo_bytes = 0
local photo_kind = 'jpg'
local photo_has_img = false
local photo_protected = false
local photo_hist = nil
local photo_rgb = nil
local photo_view_mode = 1 -- 1=EXIF+Luma, 2=RGB Parade, 3=Full EXIF Sheet, 4=Clean Fullscreen
local photo_dev_msg = ''
local del_confirm = false
local del_msg = ''
local SHOTS_PAGE_SIZE = 6
local shots_built_page = 0
-- Authentic K10D Playback Rear E-Dial Zoom Hierarchy:
--   20x <-> 16x <-> 12x <-> 8x <-> 4x <-> 2x <-> 1x (photo) <-> Gallery (thumb_grid) <-> Folder View (dcim_dirs)
local pz = {
  levels = {1, 2, 4, 8, 12, 16, 20}, zi = 1, px = 0, py = 0, ir_ttl = 0,
  dir_path = nil, dir_name = 'ALL', dirs = {}, dir_sel = 1,
  thumb_page = -1, thumb_n = -1, thumb_dir = '', thumb_ok = {},
  pal_sel = 1,
  cmp_a = 1, cmp_b = 2, cmp_side = 1, cmp_key = '', cmp_ok_a = false, cmp_ok_b = false,
  ss_paused = false, ss_tick = 0, ss_idx = 1, ss_ok = false,
  del_marks = {}, last_erase_path = nil, last_erase_ms = 0, last_erase_prev = nil,
  del_dlg = { ret = 'thumb_grid', sel = 1, confirm = false, confirm_yes = false, msg = '', prog = '' },
  all_shots = nil, sd_dirty = true, loaded_dir = '',
}

function pz.del_count()
  local n = 0
  for _, e in ipairs(shot_lines) do
    if pz.del_marks[e.path] then n = n + 1 end
  end
  return n
end

function pz.tap_erase()
  local e = shot_lines[shot_sel]
  if not e then return end
  if e.protected then
    photo_dev_msg = e.name .. ' is PROTECTED (unlock via Fn Palette)'
    return
  end
  if pz.del_marks[e.path] then
    pz.del_marks[e.path] = nil
    photo_dev_msg = string.format('Unmarked %s (%d tagged)', e.name, pz.del_count())
  else
    pz.del_marks[e.path] = true
    photo_dev_msg = string.format('Marked %s (%d tagged - hold DEL for options)', e.name, pz.del_count())
  end
end

function pz.hold_erase(ret_scr)
  local d = pz.del_dlg
  d.ret = ret_scr or 'thumb_grid'
  d.sel = (pz.del_count() > 0) and 2 or 1
  d.confirm = false
  d.confirm_yes = false
  d.msg = ''
  d.prog = ''
  photo_dev_msg = ''
  screen = 'delete_photo'
end

function pz.bulk_targets(mode)
  local targets, locked = {}, 0
  local total = #shot_lines
  if mode == 1 then
    local e = shot_lines[shot_sel]
    if e then
      if e.protected then locked = 1 else targets[1] = e end
    end
  elseif mode == 2 then
    for _, e in ipairs(shot_lines) do
      if pz.del_marks[e.path] then
        if e.protected then locked = locked + 1 else targets[#targets + 1] = e end
      end
    end
  elseif mode == 3 then
    for i = 1, shot_sel - 1 do
      local e = shot_lines[i]
      if e then
        if e.protected then locked = locked + 1 else targets[#targets + 1] = e end
      end
    end
  elseif mode == 4 then
    for i = shot_sel + 1, total do
      local e = shot_lines[i]
      if e then
        if e.protected then locked = locked + 1 else targets[#targets + 1] = e end
      end
    end
  end
  return targets, locked
end

function pz.exif_desq_idx(ex)
  if not ex then return 0 end
  local tag = tostring(ex.description or '') .. ' ' .. tostring(ex.lens_model or '')
  if string.find(tag, '2.00x', 1, true) or string.find(tag, '2x', 1, true) then return 4
  elseif string.find(tag, '1.80x', 1, true) then return 3
  elseif string.find(tag, '1.50x', 1, true) then return 2
  elseif string.find(tag, '1.33x', 1, true) then return 1 end
  return 0
end

local function format_exif_summary(ex, fsz)
  if not ex then return fmt_bytes(fsz) end
  local parts = {}
  if (ex.width or 0) > 0 and (ex.height or 0) > 0 then
    parts[#parts + 1] = tostring(ex.width) .. 'x' .. tostring(ex.height)
  end
  if (ex.exp_num or 0) > 0 and (ex.exp_den or 0) > 0 then
    if ex.exp_num >= ex.exp_den then
      parts[#parts + 1] = tostring(ex.exp_num // ex.exp_den) .. 's'
    else
      parts[#parts + 1] = tostring(ex.exp_num) .. '/' .. tostring(ex.exp_den) .. 's'
    end
  end
  if (ex.fnum_num or 0) > 0 and (ex.fnum_den or 0) > 0 then
    local f10 = (ex.fnum_num * 10 + (ex.fnum_den // 2)) // ex.fnum_den
    parts[#parts + 1] = string.format('F%d.%d', f10 // 10, f10 % 10)
  end
  if (ex.iso or 0) > 0 then
    parts[#parts + 1] = 'ISO' .. tostring(ex.iso)
  end
  if (ex.focal_num or 0) > 0 and (ex.focal_den or 0) > 0 then
    local fl = (ex.focal_num + (ex.focal_den // 2)) // ex.focal_den
    parts[#parts + 1] = tostring(fl) .. 'mm'
  end
  if ex.datetime and ex.datetime ~= '' then
    parts[#parts + 1] = ex.datetime
  end
  return table.concat(parts, '  ')
end

local function load_dcim_dirs(force)
  -- Derive folder counts straight from cached pz.all_shots in <2 ms (0 ms SD I/O!)
  if (not force) and pz.all_shots and (not pz.sd_dirty) then
    local by_dir = {}
    local list = {}
    for _, e in ipairs(pz.all_shots) do
      local dir = string.match(e.path, '^(.*)\\[^\\]+$') or 'C:\\'
      local is_root = (dir == 'C:' or dir == 'C:\\')
      local key = is_root and 'C:\\' or string.upper(dir)
      local rec = by_dir[key]
      if not rec then
        local nm = is_root and 'ROOT (C:\\)' or (string.match(dir, '([^\\]+)$') or dir)
        local num = is_root and 'C:' or (string.match(nm, '^(%d%d%d)') or nm)
        rec = { name = nm, num = num, path = is_root and 'C:\\' or dir, count = 0 }
        by_dir[key] = rec
        list[#list + 1] = rec
      end
      rec.count = rec.count + 1
    end
    table.sort(list, function(a, b)
      if a.path == 'C:\\' then return false end
      if b.path == 'C:\\' then return true end
      return a.name < b.name
    end)
    pz.dirs = list
  else
    pz.dirs = cam.list_dcim_dirs() or {}
  end
  if #pz.dirs == 0 then
    pz.dir_sel = 1
  elseif pz.dir_sel > #pz.dirs then
    pz.dir_sel = #pz.dirs
  elseif pz.dir_sel < 1 then
    pz.dir_sel = 1
  end
end

local function load_shot_log(force)
  -- Reuse cached directory listing across playback/gallery/folder switches (0 ms SD I/O!)
  -- Only re-scan SD on boot, capture/save, format, USB MSC->CDC return, or explicit force.
  if force or pz.sd_dirty or (not pz.all_shots) then
    local dcim = cam.list_dcim()
    local all = {}
    if dcim and #dcim > 0 then
      for i = 1, #dcim do
        local f = dcim[i]
        all[i] = {
          path = f.path, name = f.name, uname = string.upper(f.name or ''),
          size = f.size or 0, kind = f.kind or 'jpg',
          protected = f.protected and true or false,
        }
      end
    end
    if #all > 1 then
      table.sort(all, function(a, b) return a.uname < b.uname end)
    end
    pz.all_shots = all
    pz.sd_dirty = false
    pz.loaded_dir = '__dirty__'
  end

  local want_dir = pz.dir_path or ''
  if want_dir ~= pz.loaded_dir then
    if want_dir == '' then
      shot_lines = pz.all_shots
    else
      local pfx = (string.sub(want_dir, -1) == '\\') and string.upper(want_dir) or (string.upper(want_dir) .. '\\')
      local plen = #pfx
      local filt = {}
      for _, e in ipairs(pz.all_shots) do
        local pu = string.upper(e.path)
        if string.sub(pu, 1, plen) == pfx and not string.find(pu, '\\', plen + 1, true) then
          filt[#filt + 1] = e
        end
      end
      shot_lines = filt
    end
    pz.loaded_dir = want_dir
    pz.thumb_page = -1
  end

  if #shot_lines > shot_count then shot_count = #shot_lines end
  if #shot_lines == 0 then shot_sel = 1
  elseif shot_sel > #shot_lines then shot_sel = #shot_lines
  elseif shot_sel < 1 then shot_sel = #shot_lines end
  built_screen = nil
end

local function open_shot_photo(idx)
  if #shot_lines == 0 then return false end
  if idx < 1 then idx = 1 elseif idx > #shot_lines then idx = #shot_lines end
  shot_sel = idx
  local entry = shot_lines[idx]
  local attr = cam.get_file_attr(entry.path) or 0
  entry.protected = ((attr & 1) ~= 0)
  if entry.kind == 'jpg' then
    local ok, fsz, h, ex, err = cam.load_jpeg_layer_a(entry.path)
    if ok then
      if (not photo_has_img) and photo_view_mode == 3 then
        photo_view_mode = 1
      end
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'jpg'
      photo_has_img = true
      photo_protected = entry.protected
      photo_exif = ex
      local sum = format_exif_summary(ex, photo_bytes)
      local desc = (ex and ex.description and ex.description ~= '') and (' | ' .. ex.description) or ''
      photo_info = sum .. desc
      photo_hist = h
      photo_rgb = (photo_view_mode == 2) and cam.layer_a_rgb_stats() or nil
      if cam.lab_desqueeze_layer_a and not (ex and ex.wide_preview) then
        local dq = pz.exif_desq_idx(ex)
        if dq > 0 then cam.lab_desqueeze_layer_a(dq) end
      end
      photo_dev_msg = ''
      pz.peak_info = nil
      pz.zi = 1; pz.px = 0; pz.py = 0
      screen = 'photo'
      return true
    end
    photo_dev_msg = err or 'JPEG decode error'
    return false
  elseif entry.kind == 'dng' or entry.kind == 'pef' then
    local ok, fsz, h, ex = cam.load_jpeg_layer_a(entry.path)
    if not ok and pz.thm_path_for then
      local tp = pz.thm_path_for(entry.path)
      if tp and cam.get_file_attr(tp) ~= nil then
        local tok, _, th = cam.load_jpeg_layer_a(tp)
        if tok then ok = true; h = th end
      end
    end
    photo_path = entry.path
    photo_bytes = (fsz and fsz > 0) and fsz or (entry.size or 0)
    photo_kind = entry.kind
    photo_protected = entry.protected
    if ok then
      if (not photo_has_img) and photo_view_mode == 3 then
        photo_view_mode = 1
      end
      photo_has_img = true
      photo_exif = ex or cam.raw_exif(entry.path)
      local sum = format_exif_summary(photo_exif, photo_bytes)
      local desc = (photo_exif and photo_exif.description and photo_exif.description ~= '') and (' | ' .. photo_exif.description) or ''
      photo_info = sum .. desc
      -- True 12-bit RAW histogram for DNG/PEF (never substitute embedded JPEG histogram!)
      local rh = cam.raw_hist and cam.raw_hist(entry.path) or nil
      photo_hist = rh and rh.luma or nil
      photo_rgb = rh
      if cam.lab_desqueeze_layer_a and not (ex and ex.wide_preview) then
        local dq = pz.exif_desq_idx(photo_exif)
        if dq > 0 then cam.lab_desqueeze_layer_a(dq) end
      end
    else
      -- On-demand 640x480 Filmic preview for fast-burst RAWs saved without an embedded JPEG!
      local prev_ok, prev_h = false, nil
      if cam.lab_preview_raw then
        local loaded = (cam.raw_ring_has and cam.raw_ring_has(entry.path) and cam.raw_ring_load(entry.path))
          or cam.prime_load_raw(entry.path)
        if loaded then
          if cam.lab_analyze_raw then cam.lab_analyze_raw() end
          prev_ok, prev_h = cam.lab_preview_raw({
            ev = 0, black_pt = 0, contrast = 0, shadows = 0,
            highlights = 0, vibrance = 0, clarity = 0,
          })
          if prev_ok and cam.lab_embed_raw_thumb and (entry.kind == 'dng' or entry.kind == 'pef') then
            local eok, elen = cam.lab_embed_raw_thumb(entry.path)
            if eok and (elen or 0) > 0 then
              entry.size = (entry.size or 0) + elen
              photo_bytes = entry.size
            end
          end
          if prev_ok and cam.lab_desqueeze_layer_a then
            local dq = pz.exif_desq_idx(ex or cam.raw_exif(entry.path))
            if dq > 0 then cam.lab_desqueeze_layer_a(dq) end
          end
        end
      end
      photo_exif = ex or cam.raw_exif(entry.path)
      local sum = format_exif_summary(photo_exif, photo_bytes)
      if prev_ok then
        if (not photo_has_img) and photo_view_mode == 3 then photo_view_mode = 1 end
        photo_has_img = true
        photo_info = string.upper(entry.kind) .. ' [On-Demand] | ' .. sum
        local rh = cam.raw_hist and cam.raw_hist() or nil
        photo_hist = rh and rh.luma or nil
        photo_rgb = rh
      else
        cam.layer_a_clear()
        photo_has_img = false
        photo_info = string.upper(entry.kind) .. ' 12-bit RAW  |  ' .. sum
        photo_hist = nil
        photo_rgb = nil
        photo_view_mode = 3 -- Fallback to EXIF sheet only if RAW unreadable
      end
    end
    photo_dev_msg = ''
    pz.peak_info = nil
    pz.raw_loupe = false
    pz.raw_ready = (prev_ok == true)
    pz.zi = 1; pz.px = 0; pz.py = 0
    if photo_view_mode == 2 and photo_has_img and cam.lab_zebra_overlay then
      cam.lab_zebra_overlay(248, 6)
    end
    screen = 'photo'
    return true
  else
    local ok, fsz, h = cam.load_bmp_layer_a(entry.path)
    if ok then
      if (not photo_has_img) and photo_view_mode == 3 then
        photo_view_mode = 1
      end
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'bmp'
      photo_has_img = true
      photo_protected = entry.protected
      photo_exif = nil
      photo_info = entry.name .. '  320x240 BMP'
      photo_hist = h
      photo_rgb = (photo_view_mode == 2) and cam.layer_a_rgb_stats() or nil
      photo_dev_msg = ''
      pz.peak_info = nil
      pz.zi = 1; pz.px = 0; pz.py = 0
      screen = 'photo'
      return true
    end
    return false
  end
end

local function open_shot_by_path(pth)
  if pth and pth ~= '' then
    local pu = string.upper(tostring(pth))
    for i, e in ipairs(shot_lines) do
      if string.upper(tostring(e.path)) == pu then return open_shot_photo(i) end
    end
  end
  if #shot_lines > 0 then return open_shot_photo(#shot_lines) end
  return false
end

local function enter_playback_mode()
  load_shot_log()
  if #shot_lines > 0 then
    if not open_shot_photo(#shot_lines) then screen = 'thumb_grid' end
  else
    screen = 'thumb_grid'
  end
end

-- ---- Hardware Layer A Photo Playback (4 Modes) ----
local function draw_photo_view()
  local z = pz.levels[pz.zi] or 1
  local is_raw_file = (photo_kind == 'dng' or photo_kind == 'pef')
  if photo_view_mode == 2 and photo_has_img and not photo_rgb then
    if is_raw_file then
      photo_rgb = cam.raw_hist and cam.raw_hist(photo_path) or nil
      if photo_rgb and photo_rgb.luma then photo_hist = photo_rgb.luma end
    else
      photo_rgb = cam.layer_a_rgb_stats()
    end
  end
  local fk = (z > 1) and 'photo:zoom' or ('photo:m' .. tostring(photo_view_mode) .. ((photo_view_mode == 2 and photo_rgb) and 'r' or ''))
  built_screen = nil
  ui.frame(fk)
  ui.set_bg(T.key_trans) -- Transparent alpha 0x0 revealing decoded Hardware Layer A!
  if photo_view_mode == 4 and z == 1 then
    -- Clean borderless fullscreen playback
    ui.render()
    return
  end
  local short_name = string.match(photo_path, '([^\\]+)$') or photo_path
  local lock_tag = photo_protected and ' [LOCK]' or ''
  local del_tag  = pz.del_marks[photo_path] and ' [DEL]' or ''
  local has_ram_raw = (photo_kind == 'jpg' and cam.raw_ring_has and cam.raw_ring_has(photo_path)) and true or false
  local ram_tag = has_ram_raw and ' [RAM RAW]' or ''
  -- Frosted top HUD strip
  ui.box(0, 0, 640, 44, T.frost, (z > 1) and T.setup or (pz.peak_info and T.warn or T.play), 0, 1)
  local mode_titles = {
    (photo_kind == 'jpg') and 'PLAYBACK' or ((photo_kind == 'dng' or photo_kind == 'pef') and ('RAW ' .. string.upper(photo_kind)) or 'PLAYBACK [BMP]'),
    'RGB HISTOGRAM',
    (photo_kind == 'dng' or photo_kind == 'pef') and ('RAW ' .. string.upper(photo_kind) .. ' INFO') or 'PHOTO INFO',
  }
  local hdr_title = (z > 1) and string.format('%s %dx (PAN %s,%s)', pz.raw_loupe and ((z >= 12) and '2:1 RAW' or '1:1 RAW') or 'ZOOM', z, fmt_signed(pz.px), fmt_signed(pz.py))
    or (pz.peak_info and string.format('PEAK %d/100 (%d%s)', pz.peak_info.score or 0, pz.peak_info.blocks or 0, pz.peak_info.hw_dct and ' HW' or ''))
    or ((pz.ir_ttl and pz.ir_ttl > 0) and 'INSTANT REVIEW' or (mode_titles[photo_view_mode] or 'PLAYBACK'))
  ui.label(hdr_title, 14, 12, (pz.raw_loupe and T.pro) or ((z > 1 or pz.peak_info or (pz.ir_ttl and pz.ir_ttl > 0)) and T.value or T.ok), 16)
  ui.label(string.format('%d/%d %s%s%s%s', shot_sel, #shot_lines, short_name, ram_tag, lock_tag, del_tag),
    264, 12, (del_tag ~= '' and T.danger) or (has_ram_raw and T.info) or (photo_protected and T.warn) or T.value, 16)

  if z > 1 then
    -- Authentic Pentax K10D zoom crop navigation minimap (bottom-right)
    local mw, mh = 128, 96
    local mx, my = 496, 316
    ui.box(mx, my, mw, mh, T.frost, T.border_hi, 0, 1)
    local rw = math.max(10, mw // z)
    local rh = math.max(8, mh // z)
    local rx = mx + ((mw - rw) * (pz.px + 100)) // 200
    local ry = my + ((mh - rh) * (pz.py + 100)) // 200
    ui.box(rx, ry, rw, rh, T.sel_bg, T.white, 2, 2)
    ui.box(0, 424, 640, 56, T.frost, T.setup, 0, 1)
    ui.label(string.format('Zoom: %dx / 20x  |  Rear Dial: Zoom In/Out (Out @ 1x -> Gallery -> Folders)', z), 14, 434, T.value, 14)
    ui.label('4-Way: Pan  |  Front: Prev/Next Photo  |  OK/G: 1x  |  PLAY: Exit', 14, 456, T.muted, 14)
    ui.render()
    return
  end

  if photo_view_mode == 2 and photo_rgb then
    local is_rh = (photo_rgb.is_raw == true)
    ui.box(446, 56, 182, 238, T.frost, is_rh and T.ok or T.diag, 0, 1)
    ui.label(is_rh and 'RAW 12b RGB' or 'JPEG RGB', 456, 62, is_rh and T.ok or T.diag, 14)
    local chs = {
      { lbl = 'R', arr = photo_rgb.r, col = 0xEF4444, y0 = 114 },
      { lbl = 'G', arr = photo_rgb.g, col = 0x22C55E, y0 = 158 },
      { lbl = 'B', arr = photo_rgb.b, col = 0x3B82F6, y0 = 202 },
    }
    for _, ch in ipairs(chs) do
      ui.label(ch.lbl, 454, ch.y0 - 20, ch.col, 14)
      for i = 1, 16 do
        local h = ch.arr[i] or 0
        ui.box(472 + (i - 1) * 9, ch.y0 - h, (h > 0) and 7 or 0, h, ch.col, ch.col, 0, 0)
      end
    end
    if is_rh then
      ui.label(string.format('Mean: %d / 4095', photo_rgb.mean_y or 0), 456, 214, T.text, 14)
      ui.label(string.format('Clip R%d G%d B%d%%', photo_rgb.clip_r or 0, photo_rgb.clip_g or 0, photo_rgb.clip_b or 0),
        456, 238, ((photo_rgb.clip_pct or 0) > 0) and T.danger or T.value, 14)
      ui.label('Scale: 0.5 EV / bar', 456, 264, T.ok, 14)
    else
      ui.label(string.format('Mean Y: %d / 255', photo_rgb.mean_y or 0), 456, 214, T.text, 14)
      ui.label(string.format('Hi-Clip: %d%%  Shad: %d%%', photo_rgb.clip_pct or 0, photo_rgb.shad_pct or 0), 456, 238, T.value, 14)
      ui.label('Zebras: Red / Cyan', 456, 264, T.ok, 14)
    end
  elseif photo_view_mode == 3 then
    -- Detailed EXIF 2.21/2.3 metadata overlay sheet (with Artist 0x013B & LensModel 0xA434)
    ui.box(24, 56, 592, 356, T.frost, T.setup, 6, 1)
    ui.label('EXIF 2.3 METADATA & FILE DETAILS', 40, 66, T.value, 16)
    local ex = photo_exif or {}
    local rows = {
      { 'File Path',   photo_path .. lock_tag },
      { 'Camera',      ((ex.make and ex.make ~= '') and ex.make or 'PENTAX') .. ' / ' .. ((ex.model and ex.model ~= '') and ex.model or 'K10D') },
      { 'Lens',        (ex.lens_model and ex.lens_model ~= '') and ex.lens_model or '(unspecified)' },
      { 'Artist',      (ex.artist and ex.artist ~= '') and ex.artist or '(unset - C:\\ARTIST.TXT)' },
      { 'Captured',    (ex.datetime and ex.datetime ~= '') and ex.datetime or '(no timestamp)' },
      { 'Dimensions',  string.format('%d x %d px  (%d bytes)', ex.width or 0, ex.height or 0, photo_bytes or 0) },
      { 'Exposure',    string.format('%s  %s  ISO%d  %dmm',
                         ((ex.exp_num or 0) > 0 and (ex.exp_den or 0) > 0) and ((ex.exp_den == 1) and (tostring(ex.exp_num) .. '"') or (tostring(ex.exp_num) .. '/' .. tostring(ex.exp_den) .. 's')) or '-',
                         ((ex.fnum_num or 0) > 0 and (ex.fnum_den or 0) > 0) and (function() local f10=(ex.fnum_num*10+(ex.fnum_den//2))//ex.fnum_den; return string.format('F%d.%d', f10//10, f10%10) end)() or '-',
                         ex.iso or 0,
                         ((ex.focal_num or 0) > 0 and (ex.focal_den or 0) > 0) and ((ex.focal_num + (ex.focal_den // 2)) // ex.focal_den) or 0) },
      { 'Recipe/Note', (ex.description and ex.description ~= '') and ex.description or '(none)' },
      { 'Protect',     photo_protected and 'LOCKED (Protected - Fn Palette to unlock)' or 'Unlocked (Fn Palette to protect)' },
    }
    for i, r in ipairs(rows) do
      local y = 94 + (i - 1) * 34
      ui.label(r[1] .. ':', 40, y, T.muted, 14)
      ui.label(string.sub(r[2], 1, 52), 160, y, (i == 9 and photo_protected) and T.warn or ((i == 3 or i == 4) and T.info or T.text), 14)
    end
  else
    -- Mode 1: Compact Histogram overlay (true 12-bit RAW on DNG/PEF, 8-bit JPEG only on JPG)
    local rclip = is_raw_file and photo_rgb and ((photo_rgb.clip_pct or 0) > 0)
    local h_lbl = is_raw_file and (photo_hist and (rclip and 'RAW 12b CLIP' or 'RAW 12b') or 'RAW (LOAD)') or 'JPEG HIST'
    ui.box(464, 356, 164, 60, T.frost, rclip and T.danger or T.play, 0, 1)
    ui.label(h_lbl, 470, 360, rclip and T.danger or T.ok, 14)
    for i = 1, 16 do
      local h = (photo_hist and photo_hist[i]) or 0
      local bcol = (i == 16 and rclip) and T.danger or ((i >= 14) and T.value or ((i <= 3) and T.info or T.text))
      ui.box(470 + (i - 1) * 9, 412 - h, (h > 0) and 7 or 0, h, bcol, bcol, 0, 0)
    end
  end

  ui.box(0, 424, 640, 56, T.frost, T.border, 0, 1)
  if photo_dev_msg ~= '' then
    ui.label(string.sub(photo_dev_msg, 1, 74), 14, 434, T.ok, 14)
  else
    ui.label(string.sub(photo_info, 1, 74), 14, 434, T.white, 14)
  end
  local pft
  if pz.ir_ttl and pz.ir_ttl > 0 then
    pft = 'Half-S:Shoot | Dial:Zoom | G:Peak | Fn:Lab | DEL:Del'
  else
    local is_raw = (photo_kind == 'dng' or photo_kind == 'pef') or has_ram_raw
    local pr_act = keymap_action('play_raw')
    local pr = keymap_short('play_raw')
    if pr_act == 'raw_dev' and not is_raw then pr = nil end
    pft = 'INFO:View | Fn:Lab | G:' .. (pz.peak_info and 'PeakOff' or 'Peak')
      .. (pr and (' | RAW:' .. pr) or '')
      .. ' | DEL:Del'
  end
  ui.label(pft, 14, 456, T.muted, 14)
  ui.render()
end

function pz.apply_zoom()
  local z = pz.levels[pz.zi] or 1
  if z <= 1 then
    pz.raw_loupe = false
    cam.layer_a_zoom(1, 0, 0)
    if photo_view_mode == 2 and photo_has_img and cam.lab_zebra_overlay then
      cam.lab_zebra_overlay(248, 6)
    end
    return
  end
  -- True 1:1 / 2:1 native 10.2 MP Bayer RAW Loupe at >= 6x zoom when RAW is available!
  if z >= 6 and cam.lab_raw_loupe then
    if not pz.raw_ready then
      if cam.raw_ring_has and cam.raw_ring_has(photo_path) and cam.raw_ring_load(photo_path) then
        pz.raw_ready = true
      elseif (photo_kind == 'dng' or photo_kind == 'pef') and cam.prime_load_raw(photo_path) then
        pz.raw_ready = true
      end
    end
    local dq = pz.exif_desq_idx(photo_exif)
    if pz.raw_ready and cam.lab_raw_loupe(pz.px, pz.py, z >= 12, dq) then
      pz.raw_loupe = true
      return
    end
  end
  pz.raw_loupe = false
  cam.layer_a_zoom(z, pz.px, pz.py)
end

function pz.sync_view_overlay()
  if not photo_has_img then return end
  pz.peak_info = nil
  if photo_view_mode == 2 and cam.lab_zebra_overlay then
    cam.lab_zebra_overlay(248, 6)
  else
    cam.layer_a_zoom(1, 0, 0)
  end
end

function pz.toggle_peak()
  if not photo_has_img then return end
  if pz.peak_info then
    pz.peak_info = nil
    cam.layer_a_zoom(1, 0, 0)
    photo_dev_msg = ''
  else
    if cam.dct_focus_peak then
      local ok, info = cam.dct_focus_peak(22)
      if ok and info then
        pz.peak_info = info
        photo_dev_msg = string.format('DCT Focus Peak: %d/100 (%d sharp blocks, %s)',
          info.score or 0, info.blocks or 0, info.hw_dct and '0x400A HW' or 'SW')
      end
    end
  end
end

-- ---- Authentic Pentax K10D Playback Mode Palette (Fn button during Playback: 3x2 = 6 Tools) ----
local function draw_play_palette()
  chrome.begin()
  local entry = shot_lines[shot_sel]
  local nm = entry and entry.name or '(no photo)'
  local is_raw_file = entry and (entry.kind == 'dng' or entry.kind == 'pef')
  local has_ram = (entry and cam.raw_ring_has and cam.raw_ring_has(entry.path)) and true or false
  local can_dev = is_raw_file or has_ram
  chrome.header('PLAYBACK MODE PALETTE', nm, T.play, T.value)
  chrome.body(T.play)
  local cards = {
    { title = 'Film Lab',        sub = has_ram and 'RAM RAW / .DNG' or (is_raw_file and '.DNG/.PEF -> JPEG' or 'RAW / RAM shots'), accent = can_dev and T.pro or T.border, disabled = not can_dev },
    { title = 'Digital Filter',  sub = 'B&W / Sepia / Warm',     accent = T.play },
    { title = (entry and entry.protected) and 'Unlock Photo' or 'Protect Photo',
      sub = (entry and entry.protected) and 'Allow deleting' or 'Prevent deleting', accent = T.warn },
    { title = 'Slideshow',       sub = 'Auto Slideshow',         accent = T.info },
    { title = 'Compare 2-Up',    sub = '2-Up Compare',           accent = T.custom },
    { title = '4-Up Gallery',    sub = '2x2 Photo Grid',         accent = T.setup },
  }
  for i, c in ipairs(cards) do
    local col = (i - 1) % 3
    local row = (i - 1) // 3
    local x = 24 + col * 200
    local y = 90 + row * 158
    local sel = (i == pz.pal_sel)
    local dis = c.disabled and true or false
    ui.box(x, y, 190, 142, (sel and not dis) and T.sel_bg or T.card, sel and (dis and T.border_hi or T.sel_bd) or T.border_hi, 8, sel and (dis and 2 or 3) or 1)
    ui.box(x + 12, y + 14, 5, 34, c.accent, c.accent, 2, 0)
    ui.label(c.title, x + 26, y + 20, dis and T.muted or (sel and T.white or T.text), 16)
    ui.label(c.sub, x + 12, y + 68, dis and T.muted or (sel and T.sel_fg or T.muted), 14)
    ui.label(sel and (dis and 'Select a RAW file' or 'OK: Open') or '', x + 12, y + 106, dis and T.muted or T.sel_fg, 14)
  end
  local um = cam.usb_mode and cam.usb_mode() or 'cdc'
  local otg_lbl = (um == 'msc') and 'G:OTG[MSC]' or 'G:OTG'
  chrome.footer('4-Way | OK | ' .. otg_lbl .. ' | RAW:Batch | INFO:Contact 2x2')
  ui.render()
end

-- ---- Side-by-Side 2-Up Hardware-Decoded Photo Comparison (Layer A Dual Thumbnails!) ----
function pz.thm_path_for(raw_path)
  if not raw_path then return nil end
  local stem = string.match(raw_path, '([^\\/]+)%.[^%.\\/]+$')
  if not stem or stem == '' then return nil end
  return 'C:\\PENTH4X\\THM\\' .. string.upper(stem) .. '.JPG'
end

function pz.draw_thumb_any(e, x, y, w, h)
  if not e then return false end
  if e.kind ~= 'jpg' and e.kind ~= 'dng' and e.kind ~= 'pef' then return false end
  if cam.layer_a_draw_thumb(e.path, x, y, w, h, e.size or 0) then return true end
  if (e.kind == 'dng' or e.kind == 'pef') then
    local tp = pz.thm_path_for(e.path)
    if tp and cam.get_file_attr(tp) ~= nil and cam.layer_a_draw_thumb(tp, x, y, w, h, 0) then
      return true
    end
  end
  if (e.kind == 'dng' or e.kind == 'pef') and cam.layer_a_thumb_save and cam.layer_a_thumb_commit
      and cam.prime_load_raw and cam.lab_analyze_raw and cam.lab_preview_raw then
    local rok = (cam.raw_ring_has and cam.raw_ring_has(e.path) and cam.raw_ring_load(e.path)) or cam.prime_load_raw(e.path)
    if rok and cam.layer_a_thumb_save() then
      local sc = cam.lab_analyze_raw() or {}
      local pok = cam.lab_preview_raw({
        ev = sc.auto_ev or 0, black_pt = sc.auto_black or 0,
        contrast = sc.auto_contrast or 5, shadows = sc.auto_shadows or 3,
        highlights = sc.auto_highlights or 4, vibrance = sc.auto_vibrance or 6,
        clarity = 2, wb = 0, ba = 0, gm = 0, split_mode = 0,
      })
      if pok then
        local cok = cam.layer_a_thumb_commit(x, y, w, h, e.path, e.size or 0) and true or false
        if cok and cam.lab_embed_raw_thumb then
          local eok, elen = cam.lab_embed_raw_thumb(e.path)
          if eok and (elen or 0) > 0 then e.size = (e.size or 0) + elen end
        elseif cok and cam.lab_save_raw_thumb then
          local tp = pz.thm_path_for(e.path)
          if tp and cam.get_file_attr(tp) == nil then cam.lab_save_raw_thumb(tp) end
        end
        return cok
      end
      cam.layer_a_thumb_commit(0, 0, 0, 0) -- restore saved Layer A on fail
    end
  end
  return false
end

local function draw_compare_2up()
  local total = #shot_lines
  if total == 0 then
    chrome.begin()
    chrome.header('COMPARE 2-UP', '0 files', T.custom, T.value)
    chrome.body(T.custom)
    ui.label('No photos on SD card yet (press Shutter to capture).', 34, 120, T.value, 16)
    chrome.footer('MENU: Back  |  PLAY: Exit')
    ui.render()
    return
  end
  if pz.cmp_a < 1 then pz.cmp_a = 1 elseif pz.cmp_a > total then pz.cmp_a = total end
  if pz.cmp_b < 1 then pz.cmp_b = 1 elseif pz.cmp_b > total then pz.cmp_b = total end
  local ea = shot_lines[pz.cmp_a]
  local eb = shot_lines[pz.cmp_b]
  local key = string.format('%s|%s|%d', ea.path, eb.path, total)
  if pz.cmp_key ~= key then
    cam.layer_a_clear()
    pz.cmp_ok_a = pz.draw_thumb_any(ea, 24, 86, 286, 214)
    pz.cmp_ok_b = pz.draw_thumb_any(eb, 330, 86, 286, 214)
    pz.cmp_key = key
  end

  ui.clear()
  ui.set_bg(T.bg)
  chrome.header('COMPARE 2-UP', string.format('A:#%d  B:#%d', pz.cmp_a, pz.cmp_b), T.custom, T.value)
  chrome.body(T.custom)
  local panes = {
    { tag = 'A', idx = pz.cmp_a, e = ea, x = 20,  active = (pz.cmp_side == 1), has_img = pz.cmp_ok_a },
    { tag = 'B', idx = pz.cmp_b, e = eb, x = 326, active = (pz.cmp_side == 2), has_img = pz.cmp_ok_b },
  }
  for _, pn in ipairs(panes) do
    local e = pn.e
    ui.box(pn.x, 82, 294, 326, pn.active and T.sel_bg or T.card, pn.active and T.sel_bd or T.border_hi, 6, pn.active and 3 or 1)
    if pn.has_img then
      ui.box(pn.x + 4, 86, 286, 214, T.key_trans, pn.active and T.white or T.border, 0, 1)
      if e.kind == 'dng' or e.kind == 'pef' then
        ui.box(pn.x + 10, 92, 54, 22, T.frost, T.pro, 3, 1)
        ui.label(string.upper(e.kind), pn.x + 18, 95, T.pro, 14)
      end
    else
      ui.box(pn.x + 4, 86, 286, 214, T.bg, pn.active and T.white or T.border, 0, 1)
      ui.label(e.name, pn.x + 20, 146, T.value, 20)
      ui.label('12-BIT RAW [' .. string.upper(e.kind) .. ']', pn.x + 20, 182, T.pro, 14)
    end
    ui.label(string.format('[%s] #%02d %s', pn.tag, pn.idx, e.name), pn.x + 10, 310, pn.active and T.white or T.text, 16)
    local ex = (e.kind == 'jpg') and cam.jpeg_exif(e.path) or ((e.kind == 'dng' or e.kind == 'pef') and cam.raw_exif(e.path) or nil)
    local desc = (ex and ex.description and ex.description ~= '') and ex.description or string.format('%s (%s)', fmt_bytes(e.size), string.upper(e.kind))
    ui.label(string.sub(desc, 1, 32), pn.x + 10, 338, pn.active and T.sel_fg or T.info, 14)
    local exp_s = string.gsub(string.gsub(format_exif_summary(ex, e.size), '  ', ' '), ' %d%d%d%d:.*$', '')
    ui.label(string.sub(exp_s, 1, 34), pn.x + 10, 366, pn.active and T.white or T.muted, 14)
  end
  if pz.cmp_msg and pz.cmp_msg ~= '' then
    chrome.footer(string.sub(pz.cmp_msg, 1, 66))
  else
    chrome.footer('U/D: Select Side  |  L/R: Pick Frame  |  OK: Swap  |  MENU: Back')
  end
  ui.render()
end

-- ---- Authentic Pentax K10D Playback Slideshow (CameraSettingsStore 0x7f Interval) ----
local function slideshow_interval_ticks()
  local iv = cam.setting_get(0x7f) or 0
  local tbl = { [0] = 24, [1] = 40, [2] = 80, [3] = 240 } -- ~3s / 5s / 10s / 30s at 8Hz tick
  return tbl[iv] or 24
end

local function slideshow_load_current()
  if #shot_lines == 0 then return end
  if pz.ss_idx < 1 then pz.ss_idx = #shot_lines elseif pz.ss_idx > #shot_lines then pz.ss_idx = 1 end
  local e = shot_lines[pz.ss_idx]
  if e.kind == 'jpg' or e.kind == 'dng' or e.kind == 'pef' then
    pz.ss_ok = cam.load_jpeg_layer_a(e.path) and true or false
    if not pz.ss_ok then cam.layer_a_clear() end
  elseif e.kind == 'bmp' then
    pz.ss_ok = cam.load_bmp_layer_a(e.path) and true or false
  else
    pz.ss_ok = false
    cam.layer_a_clear()
  end
end

local function draw_slideshow()
  ui.clear()
  ui.set_bg(T.key_trans)
  local total = #shot_lines
  local e = shot_lines[pz.ss_idx]
  local max_t = slideshow_interval_ticks()
  local pct = math.min(100, (pz.ss_tick * 100) // math.max(1, max_t))
  ui.box(0, 0, 640, 40, T.frost, T.play, 0, 1)
  ui.label(pz.ss_paused and 'SLIDESHOW [PAUSED]' or 'SLIDESHOW [PLAYING]', 14, 10, pz.ss_paused and T.warn or T.ok, 16)
  if e then
    ui.label(string.format('%d/%d  %s', pz.ss_idx, total, e.name), 310, 10, T.value, 16)
    if not pz.ss_ok then
      ui.box(140, 176, 360, 104, T.frost, T.pro, 8, 2)
      ui.label(e.name, 174, 198, T.value, 20)
      ui.label('12-BIT RAW [' .. string.upper(e.kind) .. '] - ' .. fmt_bytes(e.size), 174, 238, T.info, 14)
    end
  else
    ui.box(120, 190, 400, 72, T.frost, T.warn, 6, 1)
    ui.label('No photos on SD card for Slideshow.', 152, 218, T.value, 16)
  end
  ui.box(0, 428, 640, 52, T.frost, T.border, 0, 1)
  ui.bar(14, 434, 612, 8, pct, T.play)
  ui.label('OK: Pause/Resume  |  L/R: Prev/Next  |  MENU: Menu  |  PLAY: Exit', 14, 452, T.muted, 14)
  ui.render()
end

-- ---- Bulk Delete Dialog (Tap DEL to mark, Hold DEL for Selected / Tagged / Older / Newer) ----
local function draw_delete_photo()
  local d = pz.del_dlg
  local total = #shot_lines
  local entry = shot_lines[shot_sel]
  local t1, l1 = pz.bulk_targets(1)
  local t2, l2 = pz.bulk_targets(2)
  local t3, l3 = pz.bulk_targets(3)
  local t4, l4 = pz.bulk_targets(4)

  local function fmt_cnt(n, lk, extra)
    local s = string.format('%d file%s', n, (n == 1) and '' or 's')
    if extra and extra ~= '' then s = s .. ' ' .. extra end
    if lk > 0 then s = s .. string.format(' (%d locked)', lk) end
    return s
  end

  local opts = {
    { title = 'Delete Selected',
      desc  = entry and ((#t1 == 1) and (entry.name .. '  (1 file)') or (entry.name .. '  [PROTECTED]')) or 'No photo selected',
      cnt   = #t1 },
    { title = 'Delete Tagged',
      desc  = (#t2 > 0) and fmt_cnt(#t2, l2, 'marked') or '0 tagged (tap DEL in gallery to mark)',
      cnt   = #t2 },
    { title = 'Delete Older',
      desc  = (shot_sel > 1) and fmt_cnt(#t3, l3, string.format('(#1..#%d)', shot_sel - 1)) or 'No older frames',
      cnt   = #t3 },
    { title = 'Delete Newer',
      desc  = (shot_sel < total) and fmt_cnt(#t4, l4, string.format('(#%d..#%d)', shot_sel + 1, total)) or 'No newer frames',
      cnt   = #t4 },
  }

  built_screen = nil
  chrome.begin(nil, 'delete_bulk')
  local tag_n = #t2
  local hdr_r = (tag_n > 0) and string.format('#%d/%d | %d TAGGED', shot_sel, total, tag_n)
    or string.format('#%d / %d files', shot_sel, total)
  chrome.header('BULK DELETE', hdr_r, T.danger, (tag_n > 0) and T.danger or T.warn)
  chrome.body(T.danger)

  for i = 1, 4 do
    local o = opts[i]
    local y = 82 + (i - 1) * 60
    local sel = (i == d.sel)
    local en = (o.cnt > 0)
    local bg = sel and (en and T.sel_bg or T.surface) or ((i % 2 == 0) and T.card or T.card_alt)
    local bd = sel and (en and T.danger or T.border_hi) or T.border
    ui.box(24, y, 592, 52, bg, bd, 6, sel and 2 or 1)
    ui.label(o.title, 40, y + 14, sel and (en and T.sel_fg or T.muted) or (en and T.text or T.muted), 18)
    ui.label(o.desc, 232, y + 16, sel and (en and T.white or T.muted) or (en and T.info or T.muted), 14)
  end

  local cur = opts[d.sel] or opts[1]
  local is_prog = (d.prog and d.prog ~= '')
  local is_conf = (not is_prog) and d.confirm and (cur.cnt > 0)
  ui.box(24, 328, 592, 82, is_conf and T.surface or T.card,
         (is_conf or is_prog) and T.danger or T.border_hi, 6, is_conf and 2 or 1)
  local st_l1 = is_prog and d.prog
    or (is_conf and string.format('PERMANENTLY DELETE %d FILE%s (%s)?', cur.cnt, (cur.cnt == 1) and '' or 'S', cur.title)
    or ((d.msg and d.msg ~= '') and d.msg or ('Selected: ' .. cur.title .. '  -  ' .. cur.desc)))
  ui.label(string.sub(st_l1, 1, 66), 40, 340, (is_conf or is_prog) and T.danger or ((d.msg ~= '') and T.warn or T.text), 14)

  -- Confirm YES/NO buttons (visible only in Stage 2 confirm; hidden via w=0 otherwise!)
  local c_no_bg  = (not d.confirm_yes) and T.sel_bg or T.card
  local c_yes_bg = d.confirm_yes and T.danger or T.card
  ui.box(40,  366, is_conf and 260 or 0, is_conf and 34 or 0, c_no_bg,  (not d.confirm_yes) and T.sel_bd or T.border, 5, (not d.confirm_yes) and 2 or 1)
  ui.label(is_conf and 'CANCEL' or '', 136, 374, (not d.confirm_yes) and T.sel_fg or T.muted, 16)
  ui.box(340, 366, is_conf and 260 or 0, is_conf and 34 or 0, c_yes_bg, d.confirm_yes and T.white or T.danger, 5, d.confirm_yes and 2 or 1)
  local y_lbl = is_conf and string.format('DELETE (%d)', cur.cnt) or ''
  ui.label(y_lbl, 412, 374, d.confirm_yes and T.white or T.danger, 16)

  local hint = (not is_conf and not is_prog)
    and ((tag_n > 0) and 'OK: Choose  |  GREEN: Clear All Tags  |  MENU: Back'
         or 'U/D/Dial: Option  |  OK: Choose  |  MENU: Cancel') or ''
  ui.label(hint, 40, 374, T.muted, 14)

  chrome.footer(is_conf and 'L/R/Dial: Cancel/Delete  |  OK: Execute  |  MENU: Back'
    or 'U/D: Option  |  OK: Select  |  G: Clear Tags  |  MENU: Cancel')
  ui.render()
end

function pz.exec_bulk_delete(mode)
  local d = pz.del_dlg
  local targets, locked = pz.bulk_targets(mode)
  if #targets == 0 then
    d.confirm = false; d.confirm_yes = false
    d.msg = (locked > 0) and 'All matching files are PROTECTED (unlock first)' or 'Nothing to delete'
    return false
  end
  local deleted = {}
  local ok_n, fail_n = 0, 0
  local n_tot = #targets
  for i, e in ipairs(targets) do
    if i == 1 or (i % 4) == 0 or i == n_tot then
      d.prog = string.format('Deleting %d / %d  (%s)...', i, n_tot, e.name)
      draw_delete_photo()
    end
    local ok = cam.delete_file(e.path)
    if ok then
      deleted[e.path] = true
      pz.del_marks[e.path] = nil
      ok_n = ok_n + 1
    else
      fail_n = fail_n + 1
    end
  end
  -- Compact both shot_lines and pz.all_shots in-memory (no SD directory rescan!)
  local kept = {}
  for _, e in ipairs(shot_lines) do
    if not deleted[e.path] then kept[#kept + 1] = e end
  end
  shot_lines = kept
  if pz.all_shots then
    local kept_all = {}
    for _, e in ipairs(pz.all_shots) do
      if not deleted[e.path] then kept_all[#kept_all + 1] = e end
    end
    pz.all_shots = kept_all
    if (pz.dir_path or '') == '' then shot_lines = pz.all_shots end
  end
  if #shot_lines == 0 then shot_sel = 1
  elseif shot_sel > #shot_lines then shot_sel = #shot_lines end
  pz.thumb_page = -1
  d.confirm = false; d.confirm_yes = false; d.prog = ''; d.msg = ''

  local msg = string.format('Deleted %d file%s', ok_n, (ok_n == 1) and '' or 's')
  if locked > 0 then msg = msg .. string.format(' (%d locked)', locked) end
  if fail_n > 0 then msg = msg .. string.format(' (%d err)', fail_n) end
  photo_dev_msg = msg

  if #shot_lines == 0 then
    screen = 'thumb_grid'
  elseif d.ret == 'photo' then
    if not open_shot_photo(shot_sel) then screen = 'thumb_grid' end
  else
    screen = d.ret or 'thumb_grid'
  end
  return true
end

-- ---- DCIM Directory / Folder View (Rear E-Dial Zoom Out from Gallery: fixed-slot cached!) ----
local function draw_dcim_dirs()
  local total = #pz.dirs
  built_screen = nil
  chrome.begin(nil, 'dcim_dirs')
  chrome.header('DCIM FOLDERS (ZOOM OUT)', string.format('%d folder%s', total, (total == 1) and '' or 's'), T.play, T.value)
  chrome.body(T.play)
  ui.label((total == 0) and 'No DCIM folders on SD card yet (press Shutter to shoot).' or '', 34, 120, T.value, 16)
  local cols = 3
  for i = 1, 6 do
    local d = pz.dirs[i]
    local has = (d ~= nil)
    local col = (i - 1) % cols
    local row = (i - 1) // cols
    local x = 26 + col * 198
    local y = 86 + row * 162
    local sel = has and (i == pz.dir_sel) or false
    ui.box(x, y, has and 186 or 0, has and 146 or 0, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 8, sel and 3 or 1)
    ui.box(x + 14, y + 12, has and 72 or 0, has and 16 or 0, sel and T.white or T.play, sel and T.white or T.play, 3, 0)
    ui.box(x + 14, y + 24, has and 158 or 0, has and 60 or 0, T.bg, sel and T.white or T.border, 5, 1)
    ui.label(has and (d.num or d.name) or '', x + 28, y + 42, sel and T.value or T.white, 20)
    ui.label(has and d.name or '', x + 16, y + 94, sel and T.sel_fg or T.text, 14)
    ui.label(has and string.format('%d file%s', d.count or 0, ((d.count or 0) == 1) and '' or 's') or '',
             x + 16, y + 116, sel and T.white or T.info, 14)
  end
  chrome.footer('4-Way: Select Folder  |  Rear Dial CW / OK: Open Gallery  |  MENU: Status')
  ui.render()
end

-- ---- 4-Up Thumbnail Index Grid (2x2 Real Hardware-Decoded Layer A Photo Thumbnails!) ----
local function draw_thumb_grid()
  local total = #shot_lines
  local per_page = 4
  local total_pages = math.max(1, (total + per_page - 1) // per_page)
  local page = (total > 0) and (((shot_sel - 1) // per_page) + 1) or 1
  local first_i = (page - 1) * per_page + 1
  local coords = {
    { x = 24,  y = 80 },  { x = 318, y = 80 },
    { x = 24,  y = 250 }, { x = 318, y = 250 },
  }
  local cur_dir = pz.dir_path or ''
  -- Decode real JPEG thumbnails (and embedded JPEG previews inside RAWs!) onto Layer A
  if pz.thumb_page ~= page or pz.thumb_n ~= total or pz.thumb_dir ~= cur_dir then
    cam.layer_a_clear()
    pz.thumb_ok = {}
    for slot = 1, 4 do
      local idx = first_i + slot - 1
      if idx <= total then
        local e = shot_lines[idx]
        if e.kind == 'jpg' or e.kind == 'dng' or e.kind == 'pef' then
          local c = coords[slot]
          pz.thumb_ok[slot] = pz.draw_thumb_any(e, c.x + 4, c.y + 4, 274, 118)
        end
      end
    end
    pz.thumb_page = page
    pz.thumb_n = total
    pz.thumb_dir = cur_dir
  end

  local is_msc = (cam.usb_mode and cam.usb_mode() == 'msc') and true or false
  built_screen = nil
  if total == 0 then
    ui.frame('thumb_empty:' .. (is_msc and 'm' or 's'))
    ui.set_bg(T.bg)
    chrome.header('GALLERY [' .. (pz.dir_name or 'ALL') .. ']', '0 files (1/1)', T.play, T.ok)
    chrome.body(T.play)
    if is_msc then
      ui.box(28, 108, 584, 212, T.card, T.warn, 8, 2)
      ui.box(44, 126, 6, 40, T.warn, T.warn, 2, 0)
      ui.label('USB OTG (MASS STORAGE) ACTIVE', 62, 134, T.warn, 20)
      ui.label('Your SD card is currently handed to the connected phone / PC.', 44, 186, T.text, 16)
      ui.label('Eject or unplug when finished copying photos, then press:', 44, 216, T.muted, 16)
      ui.box(44, 254, 552, 46, T.surface, T.ok, 6, 2)
      ui.label('GREEN: Return SD Card to Camera  (Exit USB OTG)', 68, 268, T.ok, 16)
      chrome.footer('GREEN: Return SD to Camera (Exit OTG)  |  MENU: Back  |  INFO: HUD')
    else
      ui.label('No photos on SD card yet (press Shutter to capture).', 34, 114, T.value, 16)
      chrome.footer('Dial:View/Dirs | 4-Way:Tile | OK:Open | G:2x2 Sheet | DEL:Del')
    end
    ui.render()
    return
  end

  -- Single fixed-slot retained screen ('thumb_grid'): zero LVGL rebuilds across page flips,
  -- and static outer card + static transparent cutout so in-page cursor moves dirty only
  -- 4 thin 4px border strips + the 30px bottom caption bar (~23k px vs 89k px!).
  ui.frame('thumb_grid')
  ui.set_bg(T.bg)
  local del_n = pz.del_count()
  local hdr_r = (del_n > 0) and string.format('%d TAGGED (%d/%d)', del_n, page, total_pages)
    or string.format('%d files (%d/%d)', total, page, total_pages)
  chrome.header('GALLERY [' .. (pz.dir_name or 'ALL') .. ']', hdr_r, T.play, (del_n > 0) and T.danger or T.ok)
  chrome.body(T.play)
  chrome.scrollbar(page, total_pages, T.play)

  for slot = 1, 4 do
    local idx = first_i + slot - 1
    local c = coords[slot]
    local has_tile = (idx <= total)
    local e = has_tile and shot_lines[idx] or nil
    local sel = has_tile and (idx == shot_sel) or false
    local has_thumb = has_tile and (pz.thumb_ok[slot] and true or false) or false
    local is_raw = has_tile and (e.kind == 'dng' or e.kind == 'pef') or false
    local is_lk = has_tile and (e.protected and true or false) or false
    local is_del = has_tile and (pz.del_marks[e.path] and true or false) or false

    -- 1. Static outer card + static inner cutout (never repainted on in-page cursor moves!)
    ui.box(c.x, c.y, has_tile and 282 or 0, has_tile and 158 or 0, T.card, T.border_hi, 6, 1)
    ui.box(c.x + 4, c.y + 4, has_tile and 274 or 0, has_tile and 118 or 0,
           has_thumb and T.key_trans or T.bg, T.border, 0, 1)
    -- 2. Thin 4px selection accent frame (only ~3.4k px dirty per tile instead of 44.5k px!)
    ui.box(c.x + 2,   c.y + 1,   sel and 278 or 0, sel and 4   or 0, T.sel_bd, T.sel_bd, 0, 0)
    ui.box(c.x + 2,   c.y + 153, sel and 278 or 0, sel and 4   or 0, T.sel_bd, T.sel_bd, 0, 0)
    ui.box(c.x + 1,   c.y + 5,   sel and 4   or 0, sel and 148 or 0, T.sel_bd, T.sel_bd, 0, 0)
    ui.box(c.x + 277, c.y + 5,   sel and 4   or 0, sel and 148 or 0, T.sel_bd, T.sel_bd, 0, 0)
    -- 3. Bottom 30px caption strip (highlights cleanly with selection)
    ui.box(c.x + 5, c.y + 123, has_tile and 272 or 0, has_tile and 30 or 0,
           sel and T.sel_bg or T.card, sel and T.sel_bd or T.card, 3, sel and 1 or 0)
    -- 4. Overlay badges on Layer A thumbnail (hidden via w=0 when unused; top-right shows DEL or LOCK)
    local show_raw = has_thumb and is_raw
    local show_tr  = has_tile and (is_del or (has_thumb and is_lk))
    ui.box(c.x + 10, c.y + 8, show_raw and 54 or 0, show_raw and 22 or 0, T.frost, T.pro, 3, 1)
    ui.label(show_raw and string.upper(e.kind) or '', c.x + 18, c.y + 11, T.pro, 14)
    ui.box(c.x + 212, c.y + 8, show_tr and 62 or 0, show_tr and 22 or 0,
           is_del and T.danger or T.frost, is_del and T.white or T.warn, 3, 1)
    ui.label(show_tr and (is_del and ' DEL' or 'LOCK') or '', c.x + 220, c.y + 11,
             is_del and T.white or T.warn, 14)
    -- 5. Fallback text for BMP or preview-less RAW (empty when thumbnail present)
    local fb = has_tile and (not has_thumb)
    ui.label(fb and e.name or '', c.x + 18, c.y + 24, sel and T.value or T.text, 20)
    local ktag = fb and (is_raw and ('12-BIT RAW [' .. string.upper(e.kind) .. ']') or string.upper(e.kind)) or ''
    ui.label(ktag, c.x + 18, c.y + 56, T.pro, 14)
    local fb_sz = fb and string.format('#%02d  %s  %s', idx, fmt_bytes(e.size), is_lk and '[LOCK]' or '') or ''
    ui.label(fb_sz, c.x + 18, c.y + 84, is_lk and T.warn or T.info, 14)
    -- 6. Caption labels
    local cap_l = has_tile and (has_thumb and e.name or (is_raw and 'OK: View EXIF | Fn: Lab' or e.name)) or ''
    local cap_r = (has_tile and has_thumb) and string.format('#%02d %s', idx, fmt_bytes(e.size)) or ''
    ui.label(cap_l, c.x + 10, c.y + 130, sel and T.sel_fg or (is_del and T.danger or T.text), 14)
    ui.label(cap_r, c.x + 162, c.y + 130, sel and T.white or T.info, 14)
  end

  if photo_dev_msg and photo_dev_msg ~= '' then
    chrome.footer(string.sub(photo_dev_msg, 1, 66))
  else
    chrome.footer('Dial:View/Dirs | 4-Way:Tile | DEL:Tag | Hold DEL:Bulk Del')
  end
  ui.render()
end

-- ---- Unified Scrollable DCIM Photo Gallery (List View — fixed-slot retained screen!) ----
local function draw_shots()
  local total = #shot_lines
  local total_pages = math.max(1, (total + SHOTS_PAGE_SIZE - 1) // SHOTS_PAGE_SIZE)
  local page = (total > 0) and (((shot_sel - 1) // SHOTS_PAGE_SIZE) + 1) or 1
  local first_i = (page - 1) * SHOTS_PAGE_SIZE + 1

  built_screen = nil
  if total == 0 then
    chrome.begin(nil, 'shots_empty')
    chrome.header('DCIM PHOTO GALLERY', '0 files (1/1)', T.play, T.ok)
    chrome.body(T.play)
    ui.label('No photos on SD card yet (press Shutter to capture).', 32, 112, T.value, 16)
    chrome.footer('U/D: Select  |  OK: View Photo  |  LEFT: 4-Up Grid  |  DEL: Tag/Hold')
    ui.render()
    return
  end

  chrome.begin(nil, 'shots')
  local del_n = pz.del_count()
  local hdr_r = (del_n > 0) and string.format('%d TAGGED (%d/%d)', del_n, page, total_pages)
    or string.format('%d files (%d/%d)', total, page, total_pages)
  chrome.header('DCIM PHOTO GALLERY', hdr_r, T.play, (del_n > 0) and T.danger or T.ok)
  chrome.body(T.play)
  chrome.scrollbar(page, total_pages, T.play)
  local rw_w = (total_pages > 1) and 580 or 592
  for slot = 1, SHOTS_PAGE_SIZE do
    local i = first_i + slot - 1
    local y = 80 + (slot - 1) * 54
    local has = (i <= total)
    local e = has and shot_lines[i] or nil
    local sel = has and (i == shot_sel) or false
    local is_del = has and (pz.del_marks[e.path] and true or false) or false
    ui.box(24, y, has and rw_w or 0, has and 46 or 0,
           sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt),
           sel and T.sel_bd or (is_del and T.danger or T.border), 5, sel and 2 or 1)
    local ltag = (has and e.protected) and ' [LOCK]' or ''
    local dtag = is_del and ' [DEL]' or ''
    ui.label(has and string.format('#%02d  %s  [%s]%s%s', i, e.path, string.upper(e.kind), ltag, dtag) or '',
             36, y + 6, sel and T.sel_fg or (is_del and T.danger or T.text), 14)
    ui.label(has and string.format('%s  (%d bytes)', fmt_bytes(e.size), e.size) or '',
             36, y + 24, sel and T.white or T.muted, 14)
  end
  ui.label(photo_dev_msg or '', 28, 398, T.warn, 14)
  chrome.footer('U/D:Sel | OK:View | L:Grid | DEL:Tag | Hold DEL:Bulk Del')
  ui.render()
end

-- ---- Authentic Pentax K10D Playback Digital Filters (PRIME HW Redevelop -> Save EXIF JPEG) ----
local pfilt = {
  idx = 1,
  gallery_style = 1,
  msg = '',
  list = {
    { name = 'B&W Monochrome',     tag = 'BW',    desc = 'Classic neutral luminance monochrome',      ccm = {0x04d,0x096,0x01d, 0x04d,0x096,0x01d, 0x04d,0x096,0x01d} },
    { name = 'Sepia Darkroom',     tag = 'SEPIA', desc = 'Warm archival silver-sepia tone',           ccm = {0x064,0x0c4,0x030, 0x058,0x0ae,0x02a, 0x044,0x086,0x020} },
    { name = 'Warm Vintage',       tag = 'WARM',  desc = 'Golden hour highlight warmth + soft blue',  ccm = {0x120,0x010,0x000, 0x008,0x104,0x000, 0x000,0x008,0x0d8} },
    { name = 'Cool Cyanotype',     tag = 'CYAN',  desc = 'Deep blueprint cobalt/cyan tonal shift',    ccm = {0x0c8,0x008,0x010, 0x000,0x104,0x014, 0x000,0x018,0x128} },
    { name = 'High-Contrast Vivid',tag = 'VIVID', desc = 'Punchy slide-film saturation boost',        ccm = {0x128,0x000,0x000, 0x000,0x11c,0x000, 0x000,0x000,0x124} },
    { name = 'Soft Pastel',        tag = 'SOFT',  desc = 'Gentle low-contrast muted film palette',    ccm = {0x0dc,0x016,0x00e, 0x014,0x0dc,0x010, 0x012,0x014,0x0da} },
  }
}

local function apply_play_filter()
  if #shot_lines == 0 then
    pfilt.msg = 'No photo on SD card yet - capture a shot first!'
    return false
  end
  local entry = shot_lines[shot_sel] or shot_lines[1]
  local loaded = false
  if entry.kind == 'jpg' then
    loaded = cam.load_jpeg_layer_a(entry.path) and true or false
  elseif entry.kind == 'dng' or entry.kind == 'pef' then
    loaded = cam.load_jpeg_layer_a(entry.path) and true or false
    if not loaded and cam.prime_load_raw and cam.lab_analyze_raw and cam.lab_preview_raw then
      local rok = (cam.raw_ring_has and cam.raw_ring_has(entry.path) and cam.raw_ring_load(entry.path)) or cam.prime_load_raw(entry.path)
      if rok then
        cam.lab_analyze_raw()
        loaded = cam.lab_preview_raw({
          ev = 0, black_pt = 0, contrast = 0, shadows = 0,
          highlights = 0, vibrance = 0, clarity = 0,
          wb = 0, ba = 0, gm = 0, split_mode = 0,
        }) and true or false
      end
    end
  elseif entry.kind == 'bmp' then
    loaded = cam.load_bmp_layer_a(entry.path) and true or false
  else
    pfilt.msg = 'Select a JPEG/RAW/BMP photo for Digital Filter'
    return false
  end
  if not loaded then pfilt.msg = 'Decode failed: ' .. entry.name; return false end
  local f = pfilt.list[pfilt.idx]
  if f.gallery and cam.gallery_frame then
    cam.sd_led(true)
    local ex = (entry.kind == 'jpg') and cam.jpeg_exif(entry.path) or ((entry.kind == 'dng' or entry.kind == 'pef') and cam.raw_exif(entry.path) or {})
    ex = ex or {}
    local fl = (ex.focal_num and ex.focal_den and ex.focal_den > 0) and ((ex.focal_num + (ex.focal_den // 2)) // ex.focal_den) or 50
    local f10 = (ex.fnum_num and ex.fnum_den and ex.fnum_den > 0) and ((ex.fnum_num * 10 + (ex.fnum_den // 2)) // ex.fnum_den) or 28
    local fn = string.format('F%d.%d', f10 // 10, f10 % 10)
    local tv = (ex.exp_num and ex.exp_den and ex.exp_den > 0) and (ex.exp_num < ex.exp_den and string.format('1/%dS', math.floor(ex.exp_den / ex.exp_num + 0.5)) or string.format('%dS', ex.exp_num // ex.exp_den)) or '1/125S'
    local iso = (ex.iso and ex.iso > 0) and ex.iso or 200
    local dt_s = (ex.datetime and ex.datetime ~= '') and string.gsub(string.sub(ex.datetime, 1, 10), ':', '-') or string.sub(cam.rtc_now(), 1, 10)
    local artist = (ex.artist and ex.artist ~= '') and ex.artist or ((cam.artist and cam.artist()) or '')
    local fname_u = string.upper(string.sub(entry.name or 'PHOTO', 1, 16))
    local lens_u = (ex.lens_model and ex.lens_model ~= '') and (string.upper(string.sub(string.gsub(ex.lens_model, ' %d+mm f/[%d%.]+', ''), 1, 18)) .. '  ') or ''
    local iso_part = (ex.iso and ex.iso > 0) and string.format('  ISO %d', ex.iso) or ''
    local title, meta_s
    if artist ~= '' then
      title  = 'PENTAX K10D  -  ' .. string.upper(string.sub(artist, 1, 24))
      meta_s = string.format('%s%dMM  %s  %s%s  %s', lens_u ~= '' and lens_u or (fname_u .. '  '), fl, fn, tv, iso_part, dt_s)
    else
      title  = 'PENTAX K10D  -  ' .. fname_u
      meta_s = string.format('%s%dMM  %s  %s%s  %s', lens_u, fl, fn, tv, iso_part, dt_s)
    end
    local gstyle = (pfilt.gallery_style == 2) and 1 or 0
    local okf, gw, gh = cam.gallery_frame(title, meta_s, gstyle)
    if not okf then cam.sd_led(false); pfilt.msg = 'Gallery frame alloc ERR'; return false end
    local eok, rlen, eerr = cam.prime_jpeg_encode({ w = gw, h = gh, quality = 0 })
    if not eok then cam.sd_led(false); pfilt.msg = 'Gallery JPEG ERR: ' .. tostring(eerr); return false end
    local style_lbl = (gstyle == 1) and 'Obsidian' or 'Museum White'
    local wok, jpath, jsz, werr = cam.prime_write_dcim_jpeg(rlen, {
      w = gw, h = gh, iso = iso, exp_num = ex.exp_num or 1, exp_den = ex.exp_den or 125,
      fnum_x10 = f10, focal_mm = fl, lens = ex.lens_model,
      desc = string.sub('Gallery ' .. style_lbl .. ' (' .. entry.name .. ')', 1, 63),
    })
    cam.sd_led(false)
    if wok then
      load_shot_log(true)
      local nm = string.match(tostring(jpath), '([^\\]+)$') or tostring(jpath)
      pfilt.msg = string.format('Saved %s Print: %s (%s)!', style_lbl, nm, fmt_bytes(jsz or 0))
      return true
    end
    pfilt.msg = 'Gallery save ERR: ' .. tostring(werr)
    return false
  end
  cam.prime_set_ccm(1, f.ccm)
  photo_hist = cam.layer_a_redevelop()
  photo_rgb  = cam.layer_a_rgb_stats()
  local desc = string.format('Digital Filter: %s (%s)', f.name, entry.name)
  local jok, jpath, jsz, jerr = cam.save_layer_a_jpeg({ desc = desc })
  apply_recipe_hw()
  if jok then
    load_shot_log(true)
    pfilt.msg = string.format('Saved %s (%s) [%s]', jpath, fmt_bytes(jsz), f.name)
    return true
  else
    pfilt.msg = 'Filter save ERR: ' .. tostring(jerr or 'JPEG encode failed')
    return false
  end
end

local function draw_play_filter()
  chrome.begin()
  local entry = shot_lines[shot_sel] or shot_lines[1]
  local src_lbl = entry and entry.name or '(no photo)'
  chrome.header('PLAYBACK DIGITAL FILTER', src_lbl, T.play, T.value)
  chrome.body(T.play)
  for i, f in ipairs(pfilt.list) do
    local y = 74 + (i - 1) * 44
    local sel = (i == pfilt.idx)
    ui.box(24, y, 592, 38, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(f.name, 38, y + 9, sel and T.sel_fg or T.text, 16)
    ui.label(f.desc, 268, y + 10, sel and T.white or T.muted, 14)
  end
  ui.box(24, 360, 592, 52, T.card, (pfilt.msg ~= '') and T.ok or T.border_hi, 6, 1)
  if pfilt.msg ~= '' then
    ui.label(string.sub(pfilt.msg, 1, 70), 38, 378, T.ok, 14)
  else
    local f = pfilt.list[pfilt.idx] or pfilt.list[1]
    ui.label(f.name .. ': ' .. f.desc .. ' | OK: Save', 38, 378, T.info, 14)
  end
  chrome.footer('U/D: Filter  |  OK: Apply & Save Copy  |  MENU: ' .. tr('back'))
  ui.render()
end

-- ---- On-Camera MINI DARKTABLE (Slice #21): RAW (.DNG/.PEF) OR Warm-RAM Buffered JPEG! ----
-- Live 640x480 WYSIWYG Filmic RGB + Color Balance RGB + MCAS preview over Layer A,
-- plus full 10.2 MP Milbeaut M-4 B2Y hardware JPEG export ready for USB OTG to phone!
local rdev = {
  row = 1, rec_i = 1, wb_i = 1, sz_i = 1, q_i = 1, desq_i = 1,
  ev = 0, contrast = 0, shadows = 0, highlights = 0, black_pt = 0,
  vibrance = 0, saturation = 0, brilliance = 0, dehaze_i = 1, clarity = 0, split_i = 1, grain_i = 1, vig_i = 1, date_on = false, dct_i = 1, aspect_i = 1, bw_i = 1,
  crop_scale = 100, crop_cx = 0, crop_cy = 0, crop_edit = false,
  zoom = 0, pan_x = 0, pan_y = 0, split_x = 320,
  preview_only = false, raw_loaded = false, src_is_ram = false,
  src_name = '', src_path = '', src_meta = nil, scene = nil, hist = nil, msg = '',
  split_presets = {
    { name = 'Neutral',     sh =  0, hi =  0 },
    { name = 'Teal / Gold', sh = -6, hi =  6 },
    { name = 'Warm Film',   sh =  4, hi =  5 },
    { name = 'Cool Cinema', sh = -5, hi = -2 },
    { name = 'Sepia Glow',  sh =  6, hi =  7 },
  },
  grain_presets  = { { 'Off', 0 }, { 'Fine', 14 }, { 'Medium', 28 }, { 'Heavy', 46 } },
  vig_presets    = { { 'Off', 0 }, { 'Subtle', 72 }, { 'Medium', 128 }, { 'Strong', 184 } },
  dehaze_presets = { { 'Off', 0 }, { 'Light 20%', 20 }, { 'Med 35%', 35 }, { 'Strong 55%', 55 }, { 'Heavy 75%', 75 } },
  aspect_presets = {
    { name = '3:2 Full',     w = 3872, h = 2592 },
    { name = '4:3 Medium',   w = 3456, h = 2592 },
    { name = '4:5 Portrait', w = 2080, h = 2592 },
    { name = '1:1 Square',   w = 2592, h = 2592 },
    { name = '16:9 Cinema',  w = 3872, h = 2176 },
    { name = '65:24 XPan',   w = 3872, h = 1424 },
  },
  dct_names = { 'Off', 'Crisp Micro+', 'Fast NR', 'Astro (2D Cal)' },
  bw_presets = {
    { name = 'Off (Recipe Native)', tag = nil,   ccm = nil },
    { name = 'Yellow #8 (Natural)', tag = 'Y8',  ccm = { 123,113,20, 123,113,20, 123,113,20 } },
    { name = 'Orange #21 (Street)', tag = 'O21', ccm = { 166,77,13,  166,77,13,  166,77,13 } },
    { name = 'Red #25 (Black Sky)', tag = 'R25', ccm = { 200,51,5,   200,51,5,   200,51,5 } },
    { name = 'Green #11 (Foliage)', tag = 'G11', ccm = { 46,174,36,  46,174,36,  46,174,36 } },
    { name = 'Blue #47 (Ortho)',    tag = 'B47', ccm = { 20,92,144,  20,92,144,  20,92,144 } },
  },
}

local function find_active_raw_entry()
  local e = shot_lines[shot_sel]
  if e and ((e.kind == 'dng' or e.kind == 'pef') or (cam.raw_ring_has and cam.raw_ring_has(e.path))) then
    return e
  end
  if e and e.name then
    local stem = string.upper(string.match(e.name, '^([^%.]+)') or '')
    if stem ~= '' then
      for _, x in ipairs(shot_lines) do
        if (x.kind == 'dng' or x.kind == 'pef') and x.name then
          local xs = string.upper(string.match(x.name, '^([^%.]+)') or '')
          if xs == stem then return x end
        end
      end
    end
  end
  for _, x in ipairs(shot_lines) do
    if x.kind == 'dng' or x.kind == 'pef' or (cam.raw_ring_has and cam.raw_ring_has(x.path)) then
      return x
    end
  end
  return nil
end

function rdev.opts()
  local sp = rdev.split_presets[rdev.split_i] or rdev.split_presets[1]
  return {
    ev         = rdev.ev,
    contrast   = rdev.contrast,
    shadows    = rdev.shadows,
    highlights = rdev.highlights,
    black_pt   = rdev.black_pt,
    vibrance   = rdev.vibrance,
    saturation = rdev.saturation or 0,
    brilliance = rdev.brilliance or 0,
    clarity    = rdev.clarity,
    split_sh   = sp.sh,
    split_hi   = sp.hi,
    dct_mode   = rdev.dct_i - 1,
    wb         = rdev.wb_i - 1,
    ba         = wb_fine.ba,
    gm         = wb_fine.gm,
    bw_filter  = (rdev.bw_i or 1) - 1,
  }
end

function rdev.crop_rect()
  local ap = rdev.aspect_presets[rdev.aspect_i or 1] or rdev.aspect_presets[1]
  local sc = math.max(30, math.min(100, rdev.crop_scale or 100))
  local cw = ((ap.w * sc) // 100) & ~15
  local ch = ((ap.h * sc) // 100) & ~15
  if cw < 640 then cw = 640 end
  if ch < 240 then ch = 240 end
  if cw > 3872 then cw = 3872 end
  if ch > 2592 then ch = 2592 end
  local max_x = 3872 - cw
  local max_y = 2592 - ch
  local cx = math.max(-100, math.min(100, rdev.crop_cx or 0))
  local cy = math.max(-100, math.min(100, rdev.crop_cy or 0))
  local x0 = (((cx + 100) * max_x) // 200) & ~1
  local y0 = ((cy + 100) * max_y) // 200
  local sx = (x0 * 640) // 3872
  local sy = (y0 * 480) // 2592
  local sw = math.max(32, (cw * 640) // 3872)
  local sh = math.max(24, (ch * 480) // 2592)
  if sx + sw > 640 then sw = 640 - sx end
  if sy + sh > 480 then sh = 480 - sy end
  return x0, y0, cw, ch, sx, sy, sw, sh
end

function rdev.has_crop()
  return ((rdev.aspect_i or 1) > 1) or ((rdev.crop_scale or 100) < 100)
end

function rdev.in_crop_ui()
  return (rdev.crop_edit == true) or (rdev.mod_open == 'geom')
end

function rdev.preview()
  if not rdev.raw_loaded then return end
  local z = rdev.zoom or (rdev.loupe and 3 or 0)
  local cur_desq = (not rdev.has_crop() and (rdev.desq_i or 1) > 1) and ((rdev.desq_i or 1) - 1) or 0
  if cam.lab_set_preview_loupe then
    cam.lab_set_preview_loupe(z, rdev.pan_x or 0, rdev.pan_y or 0, cur_desq)
  end
  local apply_crop = rdev.has_crop() and not rdev.in_crop_ui()
  if cam.lab_set_preview_crop then
    if apply_crop then
      local cx0, cy0, ccw, cch = rdev.crop_rect()
      cam.lab_set_preview_crop(cx0, cy0, ccw, cch)
    else
      cam.lab_set_preview_crop(0, 0, 0, 0)
    end
  end
  local offscreen = cam.lab_preview_begin_offscreen and cam.lab_preview_begin_offscreen() or false
  local rr = recipes[rdev.rec_i] or recipes[1]
  if rr.k10_path and recipes.ensure_k10(rr.k10_path) and cam.k10f_preview_raw then
    local ok, h = cam.k10f_preview_raw(rdev.opts(), recipes.rtc_ymd())
    if ok then rdev.hist = h end
  else
    if cam.k10f_clear then cam.k10f_clear() end
    recipes.loaded_k10_path = nil
    cam.prime_set_ccm(1, rr.ccm)
    cam.prime_set_chroma(true, rr.chr)
    if cam.lab_preview_raw then
      local ok, h = cam.lab_preview_raw(rdev.opts())
      if ok then rdev.hist = h end
    end
  end
  if (rdev.dct_i or 1) > 1 and cam.lab_run_nr_layer_a then
    local ex = rdev.src_meta or {}
    if cam.ui_preempt_mode then cam.ui_preempt_mode(true) end
    cam.lab_run_nr_layer_a(rdev.dct_i - 1, ex.iso or 1600)
    local preempted = cam.ui_preempt_mode and cam.ui_preempt_mode(false)
    if preempted then
      if offscreen and cam.lab_preview_end_offscreen then cam.lab_preview_end_offscreen(false) end
      return
    end
  end
  local dh_amt = (rdev.dehaze_presets[rdev.dehaze_i or 1] or rdev.dehaze_presets[1])[2]
  if dh_amt > 0 and cam.k10f_apply_dehaze_layer_a then
    cam.k10f_apply_dehaze_layer_a(dh_amt, 60)
  end
  local g_amt = (rdev.grain_presets[rdev.grain_i] or rdev.grain_presets[1])[2]
  local v_amt = (rdev.vig_presets[rdev.vig_i] or rdev.vig_presets[1])[2]
  local d_ymd = rdev.date_on and recipes.rtc_ymd() or 0
  if (g_amt > 0 or v_amt > 0 or d_ymd > 0) and cam.k10f_apply_fx_layer_a then
    cam.k10f_apply_fx_layer_a(g_amt, v_amt, d_ymd)
  end
  local desq_idx = (z == 0 and not rdev.has_crop() and (rdev.desq_i or 1) > 1) and ((rdev.desq_i or 1) - 1) or 0
  if rdev.split_cmp and cam.lab_split_before then
    cam.lab_split_before(rdev.split_x or 320, desq_idx, false)
    if offscreen and cam.lab_preview_end_offscreen then cam.lab_preview_end_offscreen(false) end
  else
    if desq_idx > 0 and cam.lab_desqueeze_layer_a then
      cam.lab_desqueeze_layer_a(desq_idx)
    elseif apply_crop and z == 0 and cam.lab_fit_crop_layer_a then
      cam.lab_fit_crop_layer_a()
    end
    if offscreen and cam.lab_preview_end_offscreen then
      cam.lab_preview_end_offscreen(true)
    end
  end
end

-- Slice #62: Offscreen full-res 10.2 MP HW develop on quiescence -> atomic swap onto Layer A
-- + caches K10D_CAP_Y/CB/CR tagged with rdev.full_ready_gen so Save/Export is INSTANT (~40 ms)!
function rdev.develop_to_cap_buffers()
  if not rdev.raw_loaded then return false, 0, 0, 'No RAW' end
  local sz_tbl = { {3872, 2592, '10M'}, {3008, 2000, '6M'}, {1824, 1216, '2M'} }
  local res = sz_tbl[rdev.sz_i] or sz_tbl[1]
  local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
  local out_w = res[1]
  local out_h = m42_cfg.desq_h(res[2], desq_idx)
  local rr  = recipes[rdev.rec_i] or recipes[1]
  local ex  = rdev.src_meta or {}
  local bw  = rdev.bw_presets[rdev.bw_i or 1] or rdev.bw_presets[1]
  local is_bw = (rr.tag == 'B&W') or (bw.ccm ~= nil)
  local use_k10 = (rr.k10_path ~= nil) and recipes.ensure_k10(rr.k10_path)

  if use_k10 then
    cam.k10f_apply_b2y(rdev.opts())
    if (rdev.wb_i or 1) == 1 and rdev.scene and (rdev.scene.awb_r or 0) >= 0x80 and (rdev.scene.awb_b or 0) >= 0x80 and cam.prime_set_awb then
      cam.prime_set_awb(rdev.scene.awb_r, rdev.scene.awb_b)
    end
    if bw.ccm then cam.prime_set_ccm(1, bw.ccm) end
  else
    if cam.k10f_clear then cam.k10f_clear() end
    cam.prime_set_ccm(1, bw.ccm or rr.ccm)
    if cam.lab_apply_dev then cam.lab_apply_dev(rdev.opts(), rdev.scene) end
  end

  -- Slice #68: Fast HW NR (mode 2) uses 0 ms HW Neutral Pedestal (0x40100100..106 + 0x4010C000) + HW 0x400A;
  -- Pre-Demosaic Raw NR + KDC2 (mode 3) is strictly OPT-IN!
  local b2y_raw_va = nil
  local nr_mode = (rdev.dct_i or 1) - 1
  if nr_mode == 3 and cam.lab_prepare_high_iso then
    if cam.lab_apply_hw_ob then cam.lab_apply_hw_ob(false) end
    local hok, rva = cam.lab_prepare_high_iso(nr_mode, ex.iso or 1600, rdev.wb_i - 1, wb_fine.ba, wb_fine.gm, is_bw)
    if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end
    if hok and rva and rva ~= 0 then b2y_raw_va = rva end
  elseif cam.lab_apply_hw_ob then
    cam.lab_apply_hw_ob(nr_mode == 2 and (ex.iso or 0) >= 1600, rdev.wb_i - 1, wb_fine.ba, wb_fine.gm)
  end

  local ok, _, _, err = cam.prime_b2y({ wb = rdev.wb_i - 1, ba = wb_fine.ba, gm = wb_fine.gm, raw_va = b2y_raw_va })
  if not ok then return false, 0, 0, 'B2Y ERR: ' .. tostring(err) end
  if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end

  if rdev.has_crop() and cam.prime_crop then
    local cx0, cy0, ccw, cch = rdev.crop_rect()
    local cok, cw, ch, cerr = cam.prime_crop(ccw, cch, cx0, cy0)
    if not cok then return false, 0, 0, 'Crop ERR: ' .. tostring(cerr) end
    out_w, out_h = cw, ch
  end
  if use_k10 and cam.k10f_run_post then
    cam.k10f_run_post(recipes.rtc_ymd())
    if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end
  end
  if nr_mode > 0 and cam.lab_run_dct then
    cam.lab_run_dct(nr_mode, ex.iso or 1600)
    if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end
  end
  local dh_amt = (rdev.dehaze_presets[rdev.dehaze_i or 1] or rdev.dehaze_presets[1])[2]
  if dh_amt > 0 and cam.k10f_apply_dehaze_capture then
    cam.k10f_apply_dehaze_capture(dh_amt, 60)
    if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end
  end
  local g_amt = (rdev.grain_presets[rdev.grain_i] or rdev.grain_presets[1])[2]
  local v_amt = (rdev.vig_presets[rdev.vig_i] or rdev.vig_presets[1])[2]
  local d_ymd = rdev.date_on and recipes.rtc_ymd() or 0
  if (g_amt > 0 or v_amt > 0 or d_ymd > 0) and cam.k10f_apply_fx_capture then
    cam.k10f_apply_fx_capture(g_amt, v_amt, d_ymd)
    if cam.ui_aborted and cam.ui_aborted() then return false, 0, 0, 'Aborted' end
  end
  if desq_idx > 0 and (not rdev.has_crop()) and (rdev.sz_i ~= 1 or not cam.prime_write_dcim_desqueeze_jpeg) then
    ok, _, err = cam.prime_desqueeze(desq_idx)
    if not ok then return false, 0, 0, 'Desq ERR: ' .. tostring(err) end
  end
  return true, out_w, out_h, nil
end

function rdev.settle_full()
  if not rdev.raw_loaded or rdev.loupe then return false end
  local my_gen = rdev.gen or 1
  if rdev.full_ready_gen == my_gen then return true end
  if cam.ui_preempt_mode then cam.ui_preempt_mode(true) end
  local ok, ow, oh = rdev.develop_to_cap_buffers()
  local preempted = cam.ui_preempt_mode and cam.ui_preempt_mode(false)
  if preempted or not ok or (rdev.gen or 1) ~= my_gen then return false end
  if cam.prime_blit_cap_layer_a and cam.prime_blit_cap_layer_a() then
    if rdev.split_cmp and cam.lab_split_before then cam.lab_split_before(320) end
    if (rdev.aspect_i or 1) > 1 and cam.lab_aspect_mask then cam.lab_aspect_mask(rdev.aspect_i - 1) end
  end
  rdev.full_ready_gen = my_gen
  rdev.full_out_w = ow
  rdev.full_out_h = oh
  return true
end

function rdev.reset()
  if not rdev.raw_loaded then return end
  rdev.wb_i       = 1
  rdev.ev         = 0
  rdev.black_pt   = 0
  rdev.contrast   = 0
  rdev.shadows    = 0
  rdev.highlights = 0
  rdev.vibrance   = 0
  rdev.saturation = 0
  rdev.brilliance = 0
  rdev.dehaze_i   = 1
  rdev.clarity    = 0
  rdev.split_i    = 1
  rdev.grain_i    = 1
  rdev.vig_i      = 1
  rdev.date_on    = false
  rdev.dct_i      = 1
  rdev.bw_i       = 1
  rdev.aspect_i   = 1
  rdev.desq_i     = 1
  rdev.crop_scale = 100
  rdev.crop_cx    = 0
  rdev.crop_cy    = 0
  rdev.crop_edit  = false
  rdev.zoom       = 0
  rdev.loupe      = false
  rdev.pan_x      = 0
  rdev.pan_y      = 0
  rdev.split_x    = 320
  rdev.mod_saved  = {}
  rdev.gen        = (rdev.gen or 0) + 1
  rdev.full_dirty = 0
  rdev.msg = 'Reset all modules to Stock Natural (0/0/0)'
  rdev.preview()
end

-- Slice #79: Darktable-style On-Camera Film Lab Module Rack (single source of truth for UI + Input)
rdev.mod_list = {
  { id = 'film',   lbl = 'Film Recipe' },
  { id = 'exp',    lbl = 'Exposure & WB' },
  { id = 'haze',   lbl = 'Haze Removal' },
  { id = 'sharp',  lbl = 'Sharpen & NR' },
  { id = 'filmic', lbl = 'Filmic Tone' },
  { id = 'cbrgb',  lbl = 'Color Balance RGB' },
  { id = 'tone',   lbl = 'Split Tone & B&W' },
  { id = 'fx',     lbl = 'Grain, Vig & Date' },
  { id = 'geom',   lbl = 'Crop & Desqueeze' },
  { id = 'export', lbl = 'Develop & Save' },
}

function rdev.mod_active(id)
  if id == 'film'   then return (rdev.rec_i or 1) > 1 end
  if id == 'exp'    then return (rdev.ev or 0) ~= 0 or (rdev.wb_i or 1) ~= 1 end
  if id == 'haze'   then return (rdev.dehaze_i or 1) > 1 end
  if id == 'sharp'  then return (rdev.clarity or 0) ~= 0 or (rdev.dct_i or 1) > 1 end
  if id == 'filmic' then return (rdev.contrast or 0) ~= 0 or (rdev.shadows or 0) ~= 0 or (rdev.highlights or 0) ~= 0 or (rdev.black_pt or 0) ~= 0 end
  if id == 'cbrgb'  then return (rdev.vibrance or 0) ~= 0 or (rdev.saturation or 0) ~= 0 or (rdev.brilliance or 0) ~= 0 end
  if id == 'tone'   then return (rdev.split_i or 1) > 1 or (rdev.bw_i or 1) > 1 end
  if id == 'fx'     then return (rdev.grain_i or 1) > 1 or (rdev.vig_i or 1) > 1 or (rdev.date_on == true) end
  if id == 'geom'   then return (rdev.desq_i or 1) > 1 or rdev.has_crop() end
  return false
end

function rdev.mod_toggle(id)
  rdev.mod_saved = rdev.mod_saved or {}
  local on = rdev.mod_active(id)
  if id == 'film' then
    if on then rdev.mod_saved.film = rdev.rec_i; rdev.rec_i = 1
    else rdev.rec_i = (rdev.mod_saved.film and rdev.mod_saved.film > 1) and rdev.mod_saved.film or ((#recipes > 1) and 2 or 1) end
  elseif id == 'exp' then
    if on then rdev.mod_saved.exp = { rdev.ev, rdev.wb_i }; rdev.ev = 0; rdev.wb_i = 1
    elseif rdev.mod_saved.exp then rdev.ev, rdev.wb_i = rdev.mod_saved.exp[1], rdev.mod_saved.exp[2]
    else rdev.ev = 3 end
  elseif id == 'haze' then
    if on then rdev.mod_saved.haze = rdev.dehaze_i; rdev.dehaze_i = 1
    else rdev.dehaze_i = (rdev.mod_saved.haze and rdev.mod_saved.haze > 1) and rdev.mod_saved.haze or 3 end
  elseif id == 'sharp' then
    if on then rdev.mod_saved.sharp = { rdev.clarity, rdev.dct_i }; rdev.clarity = 0; rdev.dct_i = 1
    elseif rdev.mod_saved.sharp then rdev.clarity, rdev.dct_i = rdev.mod_saved.sharp[1], rdev.mod_saved.sharp[2]
    else rdev.clarity = 3 end
  elseif id == 'filmic' then
    if on then
      rdev.mod_saved.filmic = { rdev.contrast, rdev.shadows, rdev.highlights, rdev.black_pt }
      rdev.contrast = 0; rdev.shadows = 0; rdev.highlights = 0; rdev.black_pt = 0
    elseif rdev.mod_saved.filmic then
      local s = rdev.mod_saved.filmic
      rdev.contrast, rdev.shadows, rdev.highlights, rdev.black_pt = s[1], s[2], s[3], s[4]
    else rdev.contrast = 2 end
  elseif id == 'cbrgb' then
    if on then
      rdev.mod_saved.cbrgb = { rdev.vibrance, rdev.saturation, rdev.brilliance }
      rdev.vibrance = 0; rdev.saturation = 0; rdev.brilliance = 0
    elseif rdev.mod_saved.cbrgb then
      local s = rdev.mod_saved.cbrgb
      rdev.vibrance, rdev.saturation, rdev.brilliance = s[1], s[2], s[3]
    else
      rdev.vibrance = 4; rdev.saturation = 15; rdev.brilliance = 8
    end
  elseif id == 'tone' then
    if on then rdev.mod_saved.tone = { rdev.split_i, rdev.bw_i }; rdev.split_i = 1; rdev.bw_i = 1
    elseif rdev.mod_saved.tone then rdev.split_i, rdev.bw_i = rdev.mod_saved.tone[1], rdev.mod_saved.tone[2]
    else rdev.split_i = 2 end
  elseif id == 'fx' then
    if on then rdev.mod_saved.fx = { rdev.grain_i, rdev.vig_i, rdev.date_on }; rdev.grain_i = 1; rdev.vig_i = 1; rdev.date_on = false
    elseif rdev.mod_saved.fx then local s = rdev.mod_saved.fx; rdev.grain_i, rdev.vig_i, rdev.date_on = s[1], s[2], s[3]
    else rdev.vig_i = 3 end
  elseif id == 'geom' then
    if on then
      rdev.mod_saved.geom = { rdev.desq_i, rdev.aspect_i, rdev.crop_scale, rdev.crop_cx, rdev.crop_cy }
      rdev.desq_i = 1; rdev.aspect_i = 1; rdev.crop_scale = 100; rdev.crop_cx = 0; rdev.crop_cy = 0
    elseif rdev.mod_saved.geom then
      local s = rdev.mod_saved.geom
      rdev.desq_i, rdev.aspect_i, rdev.crop_scale, rdev.crop_cx, rdev.crop_cy = s[1], s[2], s[3], s[4], s[5]
    else rdev.desq_i = 5 end
  end
  rdev.gen = (rdev.gen or 0) + 1
  rdev.full_ready_gen = 0
end

function rdev.mod_reset(id)
  if rdev.mod_saved then rdev.mod_saved[id] = nil end
  if id == 'film'   then rdev.rec_i = 1
  elseif id == 'exp'    then rdev.ev = 0; rdev.wb_i = 1
  elseif id == 'haze'   then rdev.dehaze_i = 1
  elseif id == 'sharp'  then rdev.clarity = 0; rdev.dct_i = 1
  elseif id == 'filmic' then rdev.contrast = 0; rdev.shadows = 0; rdev.highlights = 0; rdev.black_pt = 0
  elseif id == 'cbrgb'  then rdev.vibrance = 0; rdev.saturation = 0; rdev.brilliance = 0
  elseif id == 'tone'   then rdev.split_i = 1; rdev.bw_i = 1
  elseif id == 'fx'     then rdev.grain_i = 1; rdev.vig_i = 1; rdev.date_on = false
  elseif id == 'geom'   then rdev.desq_i = 1; rdev.aspect_i = 1; rdev.crop_scale = 100; rdev.crop_cx = 0; rdev.crop_cy = 0
  end
  rdev.gen = (rdev.gen or 0) + 1
  rdev.full_ready_gen = 0
end

function rdev.mod_summary(id)
  local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
  if id == 'film' then
    return string.sub((recipes[rdev.rec_i] or recipes[1]).name, 1, 18) .. ' [OK:Pick]'
  elseif id == 'exp' then
    return string.format('%+.1f EV | %s', (rdev.ev or 0) / 10.0, fn_items.left.vals[rdev.wb_i or 1] or 'AWB')
  elseif id == 'haze' then
    return (rdev.dehaze_presets[rdev.dehaze_i or 1] or rdev.dehaze_presets[1])[1]
  elseif id == 'sharp' then
    if not rdev.mod_active('sharp') then return 'Off' end
    return string.format('EE %+d | NR:%s', rdev.clarity or 0, rdev.dct_names[rdev.dct_i or 1] or 'Off')
  elseif id == 'filmic' then
    if not rdev.mod_active('filmic') then return 'Neutral (0/0/0)' end
    return string.format('C%+d Sh%+d Hi%+d B%+d', rdev.contrast or 0, rdev.shadows or 0, rdev.highlights or 0, rdev.black_pt or 0)
  elseif id == 'cbrgb' then
    if not rdev.mod_active('cbrgb') then return 'Off [OK:+15/+8]' end
    return string.format('V%+d S%+d%% B%+d%%', rdev.vibrance or 0, rdev.saturation or 0, rdev.brilliance or 0)
  elseif id == 'tone' then
    if not rdev.mod_active('tone') then return 'Off' end
    local sp = rdev.split_presets[rdev.split_i or 1] or rdev.split_presets[1]
    local bw = rdev.bw_presets[rdev.bw_i or 1] or rdev.bw_presets[1]
    return string.format('%s | %s', sp.name, bw.tag or 'Color')
  elseif id == 'fx' then
    if not rdev.mod_active('fx') then return 'Off' end
    local g = (rdev.grain_presets[rdev.grain_i or 1] or rdev.grain_presets[1])[1]
    local v = (rdev.vig_presets[rdev.vig_i or 1] or rdev.vig_presets[1])[1]
    return string.format('G:%s V:%s%s', g, v, rdev.date_on and ' Date' or '')
  elseif id == 'geom' then
    if desq_idx > 0 then return string.format('%s (%dx2592)', lab_desq[rdev.desq_i] or '', m42_cfg.desq_w(desq_idx)) end
    if rdev.has_crop() then
      local ap = rdev.aspect_presets[rdev.aspect_i or 1] or rdev.aspect_presets[1]
      return string.format('%s %d%%', ap.name, rdev.crop_scale or 100)
    end
    return '3:2 Full (3872x2592)'
  elseif id == 'export' then
    local q_names = { '***', '**', '*' }
    if rdev.has_crop() then
      local _, _, ccw, cch = rdev.crop_rect()
      return string.format('%dx%d %s [OK]', ccw, cch, q_names[rdev.q_i or 1] or '***')
    end
    local sz_t = { (desq_idx > 0) and string.format('FULL %dx2592', m42_cfg.desq_w(desq_idx)) or '10M', '6M', '2M' }
    return string.format('%s %s [OK:Export]', sz_t[rdev.sz_i or 1] or '10M', q_names[rdev.q_i or 1] or '***')
  end
  return ''
end

function rdev.mod_rows(id)
  local on = rdev.mod_active(id)
  local pwr = { key = 'pwr', lbl = 'Module Power', val = on and 'ON  [L/R:Bypass]' or 'OFF [L/R:Enable]' }
  if id == 'exp' then
    return {
      pwr,
      { key = 'ev', lbl = 'Exposure EV',   val = string.format('%+.1f EV', (rdev.ev or 0) / 10.0) },
      { key = 'wb', lbl = 'White Balance', val = fn_items.left.vals[rdev.wb_i or 1] or 'AWB' },
    }
  elseif id == 'haze' then
    return {
      pwr,
      { key = 'dehaze', lbl = 'Dehaze Strength', val = (rdev.dehaze_presets[rdev.dehaze_i or 1] or rdev.dehaze_presets[1])[1] },
    }
  elseif id == 'sharp' then
    return {
      pwr,
      { key = 'clarity', lbl = 'Sharpen (5x5 EE)', val = string.format('%+d', rdev.clarity or 0) },
      { key = 'dct',     lbl = 'Proto #2 NR',      val = rdev.dct_names[rdev.dct_i or 1] or 'Off' },
    }
  elseif id == 'filmic' then
    return {
      pwr,
      { key = 'contrast',   lbl = 'Filmic Contrast', val = string.format('%+d', rdev.contrast or 0) },
      { key = 'shadows',    lbl = 'Shadows',         val = string.format('%+d', rdev.shadows or 0) },
      { key = 'highlights', lbl = 'Highlights',      val = string.format('%+d', rdev.highlights or 0) },
      { key = 'black_pt',   lbl = 'Black Point',     val = string.format('%+d', rdev.black_pt or 0) },
    }
  elseif id == 'cbrgb' then
    return {
      pwr,
      { key = 'colorful',   lbl = 'Basic Colorful',  val = 'OK: Toggle +15% / +8%', is_act = true },
      { key = 'vibrance',   lbl = 'Vibrance (MCAS)', val = string.format('%+d', rdev.vibrance or 0) },
      { key = 'saturation', lbl = 'Saturation',      val = string.format('%+d%%', rdev.saturation or 0) },
      { key = 'brilliance', lbl = 'Brilliance (LUT)',val = string.format('%+d%%', rdev.brilliance or 0) },
    }
  elseif id == 'tone' then
    local sp = rdev.split_presets[rdev.split_i or 1] or rdev.split_presets[1]
    local bw = rdev.bw_presets[rdev.bw_i or 1] or rdev.bw_presets[1]
    return {
      pwr,
      { key = 'split', lbl = 'Split Tone',      val = sp.name },
      { key = 'bw',    lbl = 'B&W Lens Filter', val = bw.name },
    }
  elseif id == 'fx' then
    return {
      pwr,
      { key = 'grain', lbl = 'Film Grain',      val = (rdev.grain_presets[rdev.grain_i or 1] or rdev.grain_presets[1])[1] },
      { key = 'vig',   lbl = 'Radial Vignette', val = (rdev.vig_presets[rdev.vig_i or 1] or rdev.vig_presets[1])[1] },
      { key = 'date',  lbl = '90s Quartz Date', val = rdev.date_on and "ON ('YY MM DD)" or 'Off' },
    }
  elseif id == 'geom' then
    local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
    local ap_cur = rdev.aspect_presets[rdev.aspect_i or 1] or rdev.aspect_presets[1]
    local crop_lbl = rdev.has_crop()
      and string.format('%s %d%% [OK:Move/Size]', ap_cur.name, rdev.crop_scale or 100)
      or  '3:2 Full [OK:Move/Size]'
    return {
      pwr,
      { key = 'desq', lbl = 'Anamorphic Desq', val = (desq_idx == 0) and '1.00x (Off)' or string.format('%s (%dx2592)', lab_desq[rdev.desq_i] or '', m42_cfg.desq_w(desq_idx)) },
      { key = 'crop', lbl = 'Crop & Aspect',   val = crop_lbl },
    }
  elseif id == 'export' then
    local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
    local _, _, ccw, cch = rdev.crop_rect()
    local sz_names = {
      (desq_idx > 0) and string.format('FULL (%dx2592)', m42_cfg.desq_w(desq_idx)) or '10M (3872x2592)',
      string.format('6M (3008x%d)',  m42_cfg.desq_h(2000, desq_idx)),
      string.format('2M (1824x%d)',  m42_cfg.desq_h(1216, desq_idx)),
    }
    local q_names = { '*** Best (q98)', '** Better (q95)', '* Good (q89)' }
    local out = {
      { key = 'size',    lbl = 'Export Size',      val = rdev.has_crop() and string.format('%dx%d (Cropped)', ccw, cch) or (sz_names[rdev.sz_i or 1] or sz_names[1]) },
      { key = 'qual',    lbl = 'JPEG Quality',     val = q_names[rdev.q_i or 1] or q_names[1] },
      { key = 'develop', lbl = 'Develop & Save',   val = 'OK: Export Full-Res JPEG ->', is_act = true },
      { key = 'savek10', lbl = 'Save .K10 Recipe', val = 'OK: Save to C:\\RECIPES\\ ->', is_act = true },
    }
    if rdev.src_is_ram then
      out[#out + 1] = { key = 'saveraw', lbl = 'Archive RAM RAW', val = 'OK: Save 12-bit .DNG ->', is_act = true }
    end
    return out
  end
  return {}
end

function rdev.open_mod(id)
  if id == 'film' then
    recipes.open_picker('raw_dev', rdev.rec_i)
    return
  end
  rdev.mod_open = id
  rdev.sub_row = (id == 'export') and 3 or 2
  rdev.msg = ''
  if id == 'export' or id == 'geom' then
    rdev.split_was = rdev.split_cmp
    if id == 'geom' and rdev.has_crop() and rdev.raw_loaded then
      rdev.prev_dirty = 0; rdev.full_dirty = 0
      rdev.preview()
    end
    return
  end
  -- Darktable-style module focus: auto-enable with smart default (except Exposure) & open Split View!
  local changed = false
  if id ~= 'exp' and not rdev.mod_active(id) then
    rdev.mod_toggle(id)
    changed = true
  end
  rdev.split_was = rdev.split_cmp
  if not rdev.split_cmp then
    rdev.split_cmp = true
    rdev.split_x = rdev.split_x or 320
    changed = true
  end
  if changed and rdev.raw_loaded then
    rdev.prev_dirty = 0; rdev.full_dirty = 0
    rdev.preview()
  end
end

function rdev.close_mod()
  local was_mod = rdev.mod_open
  local was_split = rdev.split_cmp
  local target_split = (rdev.split_was == true)
  rdev.mod_open = nil
  rdev.sub_row = 1
  if not (rdev.msg and (string.find(rdev.msg, 'Saved ', 1, true) or string.find(rdev.msg, 'FAILED', 1, true) or string.find(rdev.msg, 'ERR', 1, true))) then
    rdev.msg = ''
  end
  if was_mod == 'geom' and rdev.has_crop() and rdev.raw_loaded then
    rdev.split_cmp = target_split
    rdev.prev_dirty = 0; rdev.full_dirty = 0
    rdev.preview()
  elseif was_split ~= target_split and rdev.raw_loaded then
    rdev.split_cmp = target_split
    if not target_split and cam.lab_split_restore_after and cam.lab_split_restore_after() then
      -- Instant zero-recompute restore of After frame!
    else
      rdev.preview()
    end
  end
end

function rdev.auto()
  if not rdev.raw_loaded or not cam.lab_analyze_raw then return end
  local sc = cam.lab_analyze_raw()
  if sc then
    rdev.scene      = sc
    rdev.ev         = sc.auto_ev or 0
    rdev.black_pt   = sc.auto_black or 0
    rdev.contrast   = sc.auto_contrast or 1
    rdev.shadows    = sc.auto_shadows or 0
    rdev.highlights = sc.auto_highlights or 0
    rdev.vibrance   = sc.auto_vibrance or 2
    rdev.clarity    = 0
    rdev.split_i    = 1
    rdev.gen        = (rdev.gen or 0) + 1
    rdev.full_dirty = 0
    rdev.msg = string.format('Auto Filmic: EV %+.1f, Con %+d, Sh %+d, Hi %+d, Vib %+d',
      rdev.ev / 10.0, rdev.contrast, rdev.shadows, rdev.highlights, rdev.vibrance)
    rdev.preview()
  end
end

function rdev.open(entry)
  local e = entry or find_active_raw_entry()
  rdev.row = 1
  rdev.mod_open = nil
  rdev.sub_row = 1
  rdev.mod_saved = {}
  rdev.split_was = false
  rdev.desq_i = 1
  if e and e.path and cam.raw_exif then
    rdev.desq_i = 1 + pz.exif_desq_idx(cam.raw_exif(e.path))
  end
  rdev.rec_i = recipe_idx or 1
  rdev.grain_i = 1
  rdev.vig_i = 1
  rdev.dehaze_i = 1
  rdev.saturation = 0
  rdev.brilliance = 0
  rdev.date_on = false
  rdev.dct_i = 1
  rdev.aspect_i = 1
  rdev.crop_scale = 100
  rdev.crop_cx = 0
  rdev.crop_cy = 0
  rdev.crop_edit = false
  rdev.zoom = 0
  rdev.pan_x = 0
  rdev.pan_y = 0
  rdev.bw_i = 1
  rdev.preview_only = false
  rdev.split_cmp = false
  rdev.split_x = 320
  rdev.loupe = false
  rdev.gen = (rdev.gen or 0) + 1
  rdev.full_ready_gen = 0
  rdev.full_dirty = 0
  rdev.raw_loaded = false
  rdev.src_is_ram = false
  rdev.last_saved_path = nil
  rdev.msg = ''
  if not e then
    rdev.src_name = '(no RAW)'
    rdev.src_path = ''
    rdev.msg = 'No RAW file or warm RAM shot available!'
    return false
  end
  rdev.src_name = e.name
  rdev.src_path = e.path
  if cam.raw_ring_has and cam.raw_ring_has(e.path) then
    local ok, sl = cam.raw_ring_load(e.path)
    if ok then
      rdev.raw_loaded = true
      rdev.src_is_ram = true
      rdev.src_meta = sl
    end
  end
  if not rdev.raw_loaded and (e.kind == 'dng' or e.kind == 'pef') then
    cam.sd_led(true)
    local ok, _, err = cam.prime_load_raw(e.path)
    cam.sd_led(false)
    if ok then
      rdev.raw_loaded = true
      rdev.src_meta = cam.raw_exif(e.path) or {}
    else
      rdev.msg = 'RAW load ERR: ' .. tostring(err)
      return false
    end
  end
  if rdev.raw_loaded then
    -- Slice #57: Open clean at faithful Stock Natural As-Shot (0 EV/con/blk/vib + DNG AsShotNeutral WB).
    -- User can press GREEN anytime for gentle Auto Filmic or tweak sliders live.
    rdev.scene      = cam.lab_analyze_raw and cam.lab_analyze_raw() or nil
    rdev.wb_i       = 1
    rdev.ev         = 0
    rdev.black_pt   = 0
    rdev.contrast   = 0
    rdev.shadows    = 0
    rdev.highlights = 0
    rdev.vibrance   = 0
    rdev.clarity    = 0
    rdev.split_i    = 1
    rdev.preview()
    rdev.msg = rdev.src_is_ram
      and ('Loaded warm 12-bit RAW (As-Shot Natural) | G:Auto')
      or  ('Loaded 12-bit RAW (As-Shot Natural) | G:Auto')
  end
  return rdev.raw_loaded
end

local function run_raw_develop()
  if not rdev.raw_loaded then
    if not rdev.open() then return false end
  end
  local sz_tbl = { {3872, 2592, '10M'}, {3008, 2000, '6M'}, {1824, 1216, '2M'} }
  local res = sz_tbl[rdev.sz_i] or sz_tbl[1]
  local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
  local out_w = res[1]
  local out_h = m42_cfg.desq_h(res[2], desq_idx)
  local rr  = recipes[rdev.rec_i] or recipes[1]
  local ex  = rdev.src_meta or {}

  -- Instant visual feedback so Film Lab export never appears frozen while SD LED is lit!
  ui.box(120, 196, 400, 88, T.frost, T.sel_bd, 8, 2)
  ui.label('Developing ' .. res[3] .. ' JPEG (' .. string.sub(rr.name, 1, 18) .. ')...', 142, 214, T.white, 16)
  ui.label('PRIME HW B2Y -> Hardware JPEG -> SD Card', 142, 246, T.info, 14)
  ui.render()

  cam.sd_led(true)
  local bw = rdev.bw_presets[rdev.bw_i or 1] or rdev.bw_presets[1]
  local ok, err
  local cached_hit = (rdev.full_ready_gen ~= nil and rdev.full_ready_gen == (rdev.gen or 0)
                      and cam.prime_has_cap_ycbcr and cam.prime_has_cap_ycbcr()
                      and rdev.full_out_w == out_w and rdev.full_out_h == out_h)
  if cached_hit then
    -- Slice #62: Background quiescent full-res HW develop already completed -> INSTANT JPEG export!
    ok = true
  else
    local dw, dh
    ok, dw, dh, err = rdev.develop_to_cap_buffers()
    if not ok then apply_recipe_hw(); cam.sd_led(false); rdev.msg = 'FAILED: ' .. tostring(err); return false end
    out_w, out_h = dw, dh
    rdev.full_ready_gen = rdev.gen or 0
    rdev.full_out_w = out_w
    rdev.full_out_h = out_h
  end
  local dq_tag = ((desq_idx > 0) and (' ' .. (lab_desq[rdev.desq_i] or '')) or '')
    .. (bw.tag and (' BW:' .. bw.tag) or '')
  local meta_tbl = {
    w = out_w, h = out_h,
    iso = ex.iso or 200, exp_num = ex.exp_num or 1, exp_den = ex.exp_den or 250,
    fnum_x10 = ex.fnum_x10 or ((ex.fnum_num and ex.fnum_den and ex.fnum_den > 0) and ((ex.fnum_num * 10 + (ex.fnum_den // 2)) // ex.fnum_den) or 28),
    focal_mm = ex.focal_mm or ((ex.focal_num and ex.focal_den and ex.focal_den > 0) and ((ex.focal_num + (ex.focal_den // 2)) // ex.focal_den) or 58),
    lens = ex.lens_model,
    desc = string.sub(string.format('Film Lab %s EV%+.1f%s (%s)', rr.name, rdev.ev / 10.0, dq_tag, rdev.src_name), 1, 63),
  }
  local jpath, jsz
  if desq_idx > 0 and (not rdev.has_crop()) and rdev.sz_i == 1 and cam.prime_write_dcim_desqueeze_jpeg then
    -- Slice #78: Full-resolution 2-half HW DRI desqueeze (5152/5824/6976/7744 x 2592, up to 20.1 MP!)
    ok, jpath, jsz, out_w, out_h, err = cam.prime_write_dcim_desqueeze_jpeg(desq_idx, rdev.q_i - 1, meta_tbl)
    rdev.full_ready_gen = 0
  else
    local raw_len
    ok, raw_len, err = cam.prime_jpeg_encode({ w = out_w, h = out_h, quality = rdev.q_i - 1 })
    if not ok then apply_recipe_hw(); cam.sd_led(false); rdev.msg = 'FAILED JPEG: ' .. tostring(err); return false end
    ok, jpath, jsz, err = cam.prime_write_dcim_jpeg(raw_len, meta_tbl)
  end
  apply_recipe_hw()
  cam.sd_led(false)
  if not ok then rdev.msg = 'FAILED Save: ' .. tostring(err); return false end
  cam.prime_decode_last_layer_a()
  rdev.last_saved_path = jpath
  if pz.dir_path and not string.find(string.upper(pz.dir_path), '100PENTX', 1, true) then
    pz.dir_path = nil
    pz.dir_name = nil
  end
  load_shot_log(true)
  if jpath and jpath ~= '' then
    local jp_up = string.upper(tostring(jpath))
    for i, e in ipairs(shot_lines) do
      if string.upper(tostring(e.path)) == jp_up then
        shot_sel = i
        break
      end
    end
  end
  local nm = string.match(tostring(jpath), '([^\\]+)$') or tostring(jpath)
  rdev.msg = string.format('Saved %s (%dx%d, %s) | MENU:View', nm, out_w, out_h, fmt_bytes(jsz))
  return true
end

function rdev.save_k10()
  if not cam.k10f_save then rdev.msg = 'K10F save unavailable'; return false end
  local rr = recipes[rdev.rec_i] or recipes[1]
  local use_k10 = (rr.k10_path ~= nil) and recipes.ensure_k10(rr.k10_path)
  local bw = rdev.bw_presets[rdev.bw_i or 1] or rdev.bw_presets[1]
  if use_k10 then
    cam.k10f_apply_b2y()
  else
    cam.prime_set_ccm(1, bw.ccm or rr.ccm)
    cam.prime_set_chroma(true, bw.ccm and { 0, 0, 0, 0 } or rr.chr)
  end
  if cam.lab_apply_dev then
    cam.lab_apply_dev(rdev.opts(), rdev.scene)
  end
  if bw.ccm then
    cam.prime_set_ccm(1, bw.ccm)
    cam.prime_set_chroma(true, { 0, 0, 0, 0 })
  end

  local existing = {}
  local flist = cam.list_dir('C:\\RECIPES', '*.K10', false) or {}
  for _, f in ipairs(flist) do existing[string.upper(tostring(f.name or ''))] = true end
  local slot = 1
  while slot < 99 and existing[string.format('MYLOOK%02d.K10', slot)] do slot = slot + 1 end
  local fname = string.format('MYLOOK%02d.K10', slot)
  local path  = 'C:\\RECIPES\\' .. fname
  local short_base = string.sub(rr.name or 'Custom', 1, 10)
  local disp_name = bw.tag
    and string.format('My %s %s #%02d', short_base, bw.tag, slot)
    or  string.format('My %s #%02d', short_base, slot)
  local wb_r = (rdev.scene and rdev.scene.awb_r) or 0x01b8
  local wb_b = (rdev.scene and rdev.scene.awb_b) or 0x018c
  local force_mono = (rr.tag == 'B&W') or (bw.ccm ~= nil)
  local g_amt = (rdev.grain_presets[rdev.grain_i] or rdev.grain_presets[1])[2]
  local v_amt = (rdev.vig_presets[rdev.vig_i] or rdev.vig_presets[1])[2]
  local ok, nb = cam.k10f_save(path, disp_name, wb_r, wb_b, use_k10, force_mono, g_amt, v_amt, rdev.date_on)
  apply_recipe_hw()
  if not ok then
    rdev.msg = 'Save .K10 ERR: ' .. tostring(nb)
    return false
  end
  if not recipes._sd_scanned then recipes.scan_k10() end
  for i = recipes.base_count + 1, #recipes do
    if recipes[i].k10_path and string.upper(recipes[i].k10_path) == string.upper(path) then
      rdev.rec_i = i
      recipe_idx = i
      rdev.grain_i = 1
      rdev.vig_i = 1
      rdev.bw_i = 1
      rdev.date_on = false
      recipes.save_state()
      break
    end
  end
  rdev.msg = string.format('Saved %s (%.1f KB) -> Film Recipes!', fname, (tonumber(nb) or 0) / 1024.0)
  return true
end

function rdev.save_ram_dng()
  if not rdev.src_is_ram or not rdev.raw_loaded then
    rdev.msg = 'Already on SD card (only needed for Warm RAM shots)'
    return false
  end
  local ex = rdev.src_meta or {}
  local fnum = tonumber(string.match(rdev.src_name or '', '(%d+)'))
  cam.sd_led(true)
  local ok, rp, rsz, _, err = cam.prime_write_dcim_raw({
    ext = 'DNG',
    frame_num = fnum,
    preview_raw_len = 0,
    iso = ex.iso or 200,
    exp_num = ex.exp_num or 1,
    exp_den = ex.exp_den or 250,
    fnum_x10 = ex.fnum_x10 or 28,
    focal_mm = ex.focal_mm or 58,
    desc = string.sub('Retroactive RAM RAW (' .. tostring(rdev.src_name) .. ')', 1, 63),
  })
  cam.sd_led(false)
  if not ok then
    rdev.msg = 'Archive .DNG ERR: ' .. tostring(err)
    return false
  end
  load_shot_log(true)
  local nm = string.match(tostring(rp), '([^\\]+)$') or tostring(rp)
  rdev.msg = string.format('Archived 12-bit RAW: %s (%s)!', nm, fmt_bytes(rsz or 0))
  return true
end

-- ---- Slice #24/#31: One-Click Batch RAW-to-JPEG Develop Queue (with Aspect Crop & Warm RAM!) ----
rdev.batch = { row = 1, rec_i = 1, aspect_i = 1, sz_i = 1, q_i = 1, bw_i = 1, running = false, done = 0, total = 0, cur = '', msg = '' }

function rdev.batch.collect_raws()
  local list = {}
  for _, e in ipairs(shot_lines) do
    if e.kind == 'dng' or e.kind == 'pef' then list[#list + 1] = e end
  end
  return list
end

function rdev.batch.open()
  local bd = rdev.batch
  load_shot_log()
  bd.row = 1
  bd.rec_i = recipe_idx or 1
  bd.aspect_i = (tabs[1].items[15] and tabs[1].items[15].idx) or 1
  bd.sz_i = 1
  bd.q_i = 1
  bd.bw_i = 1
  bd.running = false
  bd.done = 0
  bd.total = #bd.collect_raws()
  bd.cur = ''
  bd.msg = (bd.total > 0) and string.format('Ready: %d RAW file(s) on SD card', bd.total) or 'No .DNG / .PEF RAW files found on SD'
end

function rdev.batch.draw()
  local bd = rdev.batch
  chrome.begin()
  local rr = recipes[bd.rec_i] or recipes[1]
  local ap = rdev.aspect_presets[bd.aspect_i or 1] or rdev.aspect_presets[1]
  chrome.header('BATCH RAW DEVELOP', string.format('%d RAWs', bd.total), T.pro, T.value)
  chrome.body(T.pro)
  local sz_names = { '10M', '6M', '2M' }
  local q_names  = { '*** Best', '** Better', '* Good' }
  local sz_lbl = ((bd.aspect_i or 1) > 1)
    and string.format('%dx%d %s', ap.w, ap.h, q_names[bd.q_i] or '***')
    or  ((sz_names[bd.sz_i] or '10M') .. ' ' .. (q_names[bd.q_i] or '***'))
  local bw = rdev.bw_presets[bd.bw_i or 1] or rdev.bw_presets[1]
  local rows = {
    { lbl = 'Film Recipe',     val = rr.name },
    { lbl = 'Aspect Crop',     val = ap.name },
    { lbl = 'Size / Quality',  val = sz_lbl },
    { lbl = 'B&W Lens Filter', val = bw.name },
    { lbl = 'Start Batch',     val = string.format('Develop All %d RAWs ->', bd.total) },
  }
  for idx, r in ipairs(rows) do
    local y = 84 + (idx - 1) * 44
    local sel = (idx == bd.row) and (not bd.running)
    ui.box(24, y, 592, 38, sel and T.sel_bg or ((idx % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 6, sel and 2 or 1)
    ui.label(r.lbl, 38, y + 9, sel and T.sel_fg or T.text, 16)
    local vtxt = (sel and idx < #rows) and ('< ' .. r.val .. ' >') or r.val
    ui.label(string.sub(vtxt, 1, 28), 270, y + 9, sel and T.white or (idx == #rows and T.ok or T.value), 16)
  end
  local pct = (bd.total > 0) and math.min(100, (bd.done * 100) // bd.total) or 0
  ui.box(24, 310, 592, 90, T.surface, bd.running and T.pro or T.border, 6, 2)
  ui.label(bd.running and ('Developing: ' .. bd.cur) or string.sub(bd.msg, 1, 56), 38, 322, bd.running and T.value or T.ok, 16)
  ui.bar(38, 354, 470, 22, pct, T.pro)
  ui.label(string.format('%d/%d', bd.done, bd.total), 520, 354, T.white, 18)
  chrome.footer('U/D:Row | L/R:Pick | OK:Develop All | MENU:Back')
  ui.render()
end

function rdev.batch.run()
  local bd = rdev.batch
  local raws = bd.collect_raws()
  bd.total = #raws
  if bd.total == 0 then bd.msg = 'No .DNG / .PEF RAW files to develop!'; return false end
  local sz_tbl = { {3872, 2592}, {3008, 2000}, {1824, 1216} }
  local res = sz_tbl[bd.sz_i] or sz_tbl[1]
  local ap  = rdev.aspect_presets[bd.aspect_i or 1] or rdev.aspect_presets[1]
  local use_asp = ((bd.aspect_i or 1) > 1 and cam.prime_crop ~= nil)
  local rr  = recipes[bd.rec_i] or recipes[1]
  local bw  = rdev.bw_presets[bd.bw_i or 1] or rdev.bw_presets[1]
  local use_k10 = (rr.k10_path ~= nil) and recipes.ensure_k10(rr.k10_path)
  local ok_cnt = 0
  bd.running = true
  bd.done = 0
  for i, e in ipairs(raws) do
    bd.cur = string.format('%s [%s%s%s]', e.name, rr.name, use_asp and (' ' .. ap.name) or '', bw.tag and (' ' .. bw.tag) or '')
    bd.draw()
    cam.sd_led(true)
    local lok = (cam.raw_ring_has and cam.raw_ring_has(e.path) and cam.raw_ring_load(e.path)) or cam.prime_load_raw(e.path)
    if lok then
      if use_k10 then
        cam.k10f_apply_b2y()
        if bw.ccm then
          cam.prime_set_ccm(1, bw.ccm)
          cam.prime_set_chroma(true, { 0, 0, 0, 0 })
        end
        if cam.lab_analyze_raw and cam.prime_set_awb then
          local sc = cam.lab_analyze_raw()
          if sc and (sc.awb_r or 0) >= 0x80 and (sc.awb_b or 0) >= 0x80 then
            cam.prime_set_awb(sc.awb_r, sc.awb_b)
          end
        end
      else
        cam.prime_set_ccm(1, bw.ccm or rr.ccm)
        cam.prime_set_chroma(true, bw.ccm and { 0, 0, 0, 0 } or rr.chr)
        if cam.lab_analyze_raw and cam.lab_apply_dev then
          local sc = cam.lab_analyze_raw()
          if sc then
            cam.lab_apply_dev({
              ev = 0, black_pt = 0, contrast = 0, shadows = 0,
              highlights = 0, vibrance = 0, clarity = 0,
              wb = 0, ba = 0, gm = 0, bw_filter = (bd.bw_i or 1) - 1,
            }, sc)
          end
        end
      end
      local bok = cam.prime_b2y({ wb = 0, ba = 0, gm = 0 })
      if bok then
        local ow, oh = res[1], res[2]
        if use_asp then
          local cok, cw, ch = cam.prime_crop(ap.w, ap.h)
          if cok then ow, oh = cw, ch end
        end
        if use_k10 and cam.k10f_run_post then cam.k10f_run_post(recipes.rtc_ymd()) end
        local eok, rlen = cam.prime_jpeg_encode({ w = ow, h = oh, quality = bd.q_i - 1 })
        if eok then
          local ex = cam.raw_exif(e.path) or {}
          local bw_tag = bw.tag and (' BW:' .. bw.tag) or ''
          local wok = cam.prime_write_dcim_jpeg(rlen, {
            w = ow, h = oh,
            iso = ex.iso or 200, exp_num = ex.exp_num or 1, exp_den = ex.exp_den or 250,
            fnum_x10 = (ex.fnum_num and ex.fnum_den and ex.fnum_den > 0) and ((ex.fnum_num * 10 + (ex.fnum_den // 2)) // ex.fnum_den) or 28,
            focal_mm = (ex.focal_num and ex.focal_den and ex.focal_den > 0) and ((ex.focal_num + (ex.focal_den // 2)) // ex.focal_den) or 58,
            lens = ex.lens_model,
            desc = string.sub(string.format('Batch %s%s%s (%s)', rr.name, use_asp and (' [' .. ap.name .. ']') or '', bw_tag, e.name), 1, 63),
          })
          if wok then ok_cnt = ok_cnt + 1 end
        end
      end
    end
    cam.sd_led(false)
    bd.done = i
  end
  apply_recipe_hw()
  bd.running = false
  load_shot_log(true)
  bd.msg = string.format('Batch done: %d/%d JPEGs saved [%s]!', ok_cnt, bd.total, use_asp and ap.name or rr.name)
  return ok_cnt > 0
end

local function draw_crop_overlay(sx, sy, sw, sh, show_thirds)
  -- 4 frosted edge masks around the crop frame (fixed slot count: 0-size masks auto-hide in C!)
  ui.box(0, 0, 640, (sy > 0) and sy or 0, T.frost, T.frost, 0, 0)
  ui.box(0, sy + sh, 640, (sy + sh < 480) and (480 - (sy + sh)) or 0, T.frost, T.frost, 0, 0)
  ui.box(0, sy, (sx > 0) and sx or 0, sh, T.frost, T.frost, 0, 0)
  ui.box(sx + sw, sy, (sx + sw < 640) and (640 - (sx + sw)) or 0, sh, T.frost, T.frost, 0, 0)
  -- Bright gold crop frame border (hollow: transparent bg with 2px border)
  ui.box(sx, sy, sw, sh, T.key_trans, T.value, 0, 2)
  local th_on = show_thirds and sw >= 60 and sh >= 45
  local x1, x2 = sx + (sw // 3), sx + ((sw * 2) // 3)
  local y1, y2 = sy + (sh // 3), sy + ((sh * 2) // 3)
  ui.box(x1, sy + 2, th_on and 1 or 0, th_on and (sh - 4) or 0, T.border_hi, T.border_hi, 0, 0)
  ui.box(x2, sy + 2, th_on and 1 or 0, th_on and (sh - 4) or 0, T.border_hi, T.border_hi, 0, 0)
  ui.box(sx + 2, y1, th_on and (sw - 4) or 0, th_on and 1 or 0, T.border_hi, T.border_hi, 0, 0)
  ui.box(sx + 2, y2, th_on and (sw - 4) or 0, th_on and 1 or 0, T.border_hi, T.border_hi, 0, 0)
end

local function draw_raw_dev()
  local ap_cur = rdev.aspect_presets[rdev.aspect_i or 1] or rdev.aspect_presets[1]
  local desq_idx = math.max(0, math.min(4, (rdev.desq_i or 1) - 1))
  local z = rdev.zoom or 0
  local z_tags = { '', ' [2x]', ' [3x]', ' [1:1]' }
  local cx0, cy0, ccw, cch, sx, sy, sw, sh = rdev.crop_rect()
  local ap_tag = rdev.has_crop() and string.format(' [%s %d%%]', ap_cur.name, rdev.crop_scale or 100)
    or ((desq_idx > 0) and (' [' .. (lab_desq[rdev.desq_i] or '') .. ']') or '')
  local src_tag = (rdev.src_is_ram and ('[RAM] ' .. rdev.src_name) or rdev.src_name) .. ap_tag
  local show_crop = (z == 0 and rdev.in_crop_ui() and rdev.has_crop()) and true or false

  if rdev.crop_edit and rdev.raw_loaded then
    built_screen = nil
    ui.frame('rdev:crop')
    ui.set_bg(T.key_trans)
    draw_crop_overlay(sx, sy, sw, sh, true)
    ui.box(0, 0, 640, 40, T.frost, T.value, 0, 1)
    local chdr = rdev.has_crop()
      and string.format('CROP FRAME: %s (%d%%)  %dx%d  @ %d,%d',
            ap_cur.name, rdev.crop_scale or 100, ccw, cch, cx0, cy0)
      or  'CROP: 3:2 Full (100%) - Turn Front:Shrink | Rear:Aspect'
    ui.label(chdr, 14, 11, T.value, 16)
    ui.box(0, 442, 640, 38, T.frost, T.border, 0, 1)
    ui.label('D-Pad:Move | Front:Resize | Rear:Aspect | G:Reset | OK:Done', 14, 452, T.white, 14)
    ui.render()
    return
  end

  local hide_deck = (rdev.preview_only or z > 0) and rdev.raw_loaded
  if hide_deck and not rdev.force_deck then
    -- Clean fullscreen live Layer A preview / Rear-Dial Zoom view
    built_screen = nil
    ui.frame('rdev:fs:' .. (rdev.split_cmp and '1' or '0') .. ':' .. (z > 0 and '1' or '0') .. ':' .. (show_crop and 'c' or 'n'))
    ui.set_bg(T.key_trans)
    if show_crop then draw_crop_overlay(sx, sy, sw, sh, false) end
    ui.box(0, 0, 640, 42, T.frost, T.pro, 0, 1)
    if rdev.split_cmp then
      ui.label('BEFORE: RAW' .. (z_tags[z + 1] or ''), 14, 11, T.info, 16)
      ui.label('AFTER: ' .. string.sub((recipes[rdev.rec_i] or recipes[1]).name, 1, 20), 336, 11, T.value, 16)
    else
      ui.label('FILM LAB' .. (z_tags[z + 1] or ''), 14, 11, z > 0 and T.value or T.pro, 16)
      local rlbl = (z > 0) and string.format('Pan %+d,%+d | %s', rdev.pan_x or 0, rdev.pan_y or 0, rdev.src_name) or src_tag
      ui.label(rlbl, 220, 11, T.value, 16)
    end
    if rdev.hist and z == 0 then
      ui.box(464, 354, 164, 60, T.frost, T.pro, 0, 1)
      ui.label('LIVE HIST', 470, 358, T.value, 14)
      for i = 1, 16 do
        local h = rdev.hist[i] or 0
        ui.box(470 + (i - 1) * 9, 410 - h, (h > 0) and 7 or 0, h, T.text, T.text, 0, 0)
      end
    end
    ui.box(0, 426, 640, 54, T.frost, T.border, 0, 1)
    ui.label(string.format('EV %+.1f | Con %+d | Sh %+d | Hi %+d | Vib %+d | %s',
      rdev.ev / 10.0, rdev.contrast, rdev.shadows, rdev.highlights, rdev.vibrance,
      (recipes[rdev.rec_i] or recipes[1]).name), 14, 434, T.white, 14)
    local ftr
    if rdev.split_cmp then
      ftr = (z > 0)
        and 'Front:Move Split | Rear:Zoom | D-Pad:Pan | INFO:Sliders | RAW:Exit Split'
        or  'Front:Move Split | Rear:Zoom | INFO:Sliders | RAW:Exit Split | OK:Export'
    else
      ftr = (z > 0)
        and 'Rear:Zoom | D-Pad:Pan | Front:Adj Slider | INFO:Sliders | G:Center'
        or  'Rear:Zoom | INFO:Sliders | RAW:Split | G:Auto | OK:Export | MENU:Exit'
    end
    ui.label(ftr, 14, 456, T.muted, 14)
    ui.render()
    return
  end

  -- Split Live Preview + Compact Translucent Film Lab Control Deck!
  built_screen = nil
  ui.frame((rdev.mod_open and ('rdev:m:' .. tostring(rdev.mod_open)) or 'rdev:rack') .. ':' .. (show_crop and 'c' or 'n') .. ':' .. (rdev.hist and 'h' or '0'))
  ui.set_bg(rdev.raw_loaded and T.key_trans or T.bg)
  if show_crop then draw_crop_overlay(sx, sy, sw, sh, false) end
  ui.box(0, 0, 640, 44, T.frost, T.pro, 0, 1)
  local fl_hdr = (rdev.split_cmp and 'BEFORE | AFTER' or 'FILM LAB') .. (z_tags[z + 1] or '')
  ui.label(fl_hdr, 14, 12, (z > 0 or rdev.split_cmp) and T.value or T.white, 18)
  ui.label(src_tag, 220, 13, rdev.src_is_ram and T.info or T.value, 16)

  -- Compact live histogram badge (fixed 16 bar slots -> zero deck shift!)
  if rdev.hist then
    ui.box(468, 52, 162, 58, T.frost, T.border_hi, 4, 1)
    for i = 1, 16 do
      local h = rdev.hist[i] or 0
      local bc = (i >= 14) and T.value or ((i <= 3) and T.info or T.text)
      ui.box(474 + (i - 1) * 9, 105 - h, (h > 0) and 7 or 0, h, bc, bc, 0, 0)
    end
  end

  -- Slice #79: Darktable-style Module Rack OR Focused Split-View Module Settings!
  if rdev.mod_open then
    local mid = rdev.mod_open
    local mname = mid
    for _, m in ipairs(rdev.mod_list) do if m.id == mid then mname = m.lbl; break end end
    local srows = rdev.mod_rows(mid)
    local total = #srows
    if (rdev.sub_row or 1) > total then rdev.sub_row = total end
    if (rdev.sub_row or 1) < 1 then rdev.sub_row = 1 end
    local mon = (mid == 'export') or rdev.mod_active(mid)
    local vis = math.min(5, total)
    local top = math.max(1, math.min(total - vis + 1, rdev.sub_row - 2))
    local deck_h = 56 + vis * 34
    local deck_y = 426 - deck_h
    ui.box(10, deck_y, 620, deck_h, T.frost, mon and T.value or T.pro, 6, 2)
    -- Module header strip
    local dot = (mid == 'export') and '>>>' or (mon and '[ON]' or '[OFF]')
    ui.label(dot .. ' ' .. string.upper(mname), 22, deck_y + 7, mon and T.value or T.muted, 16)
    ui.label(rdev.split_cmp and 'SPLIT: Front Dial' or 'RAW: Split View', 430, deck_y + 7, rdev.split_cmp and T.ok or T.info, 14)
    for slot = 0, vis - 1 do
      local idx = top + slot
      local r = srows[idx]
      local y = deck_y + 30 + slot * 34
      local sel = (idx == rdev.sub_row)
      ui.box(18, y, 604, 30, sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 4, sel and 2 or 1)
      ui.label(r.lbl, 28, y + 6, sel and T.sel_fg or T.text, 16)
      local vtxt = (sel and not r.is_act) and ('< ' .. r.val .. ' >') or r.val
      ui.label(vtxt, 275, y + 6, sel and T.white or (r.is_act and T.ok or T.value), 16)
    end
    if rdev.msg ~= '' then
      ui.label(string.sub(rdev.msg, 1, 68), 22, deck_y + deck_h - 22, T.ok, 14)
    else
      ui.label('L/R:Adjust | Front:Split Line | Rear:Zoom | AE-L:Reset Mod | MENU:Back', 22, deck_y + deck_h - 22, T.info, 14)
    end
    chrome.footer('U/D:Param | L/R:Adj | Front:Split | Rear:Zoom | MENU:Modules')
    ui.render()
    return
  end

  local total = #rdev.mod_list
  if (rdev.row or 1) > total then rdev.row = total end
  local vis = 5
  local top = math.max(1, math.min(total - vis + 1, rdev.row - 2))

  -- Frosted lower Module Rack (leaves upper half open to watch live photo changes!)
  ui.box(10, 194, 620, 232, T.frost, T.pro, 6, 2)
  for slot = 0, vis - 1 do
    local idx = top + slot
    local m = rdev.mod_list[idx]
    local y = 202 + slot * 36
    local sel = (idx == rdev.row)
    local is_exp = (m.id == 'export')
    local active = rdev.mod_active(m.id)
    ui.box(18, y, 604, 32, sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 4, sel and 2 or 1)
    -- Fixed-slot power indicator (box auto-hidden for Export, '>>>' empty for non-Export)
    ui.box(26, y + 10, is_exp and 0 or 12, is_exp and 0 or 12, active and T.value or T.bg, active and T.white or T.border_hi, 6, 1)
    ui.label(is_exp and '>>>' or '', 24, y + 7, T.ok, 16)
    ui.label(m.lbl, 46, y + 7, sel and T.sel_fg or (active and T.white or T.text), 16)
    local summ = rdev.mod_summary(m.id)
    ui.label(summ, 275, y + 7, sel and T.white or (is_exp and T.ok or (active and T.value or T.muted)), 16)
  end
  if rdev.msg ~= '' then
    ui.label(string.sub(rdev.msg, 1, 68), 22, 392, T.ok, 16)
  else
    ui.label('OK:Open Module (Split) | L/R:Toggle ON/OFF | Rear:Zoom | G:Auto', 22, 392, T.info, 16)
  end
  chrome.footer(rdev.split_cmp
    and 'U/D:Module | OK:Open | L/R:Toggle | Front:Split | MENU:Exit'
    or  'U/D:Module | OK:Open+Split | L/R:Enable/Disable | AE-L:Reset All')
  ui.render()
end
