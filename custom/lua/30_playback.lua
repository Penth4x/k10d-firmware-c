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
local pz = { levels = {1, 2, 4, 8, 12, 16, 20}, zi = 1, px = 0, py = 0, dir_path = nil, dir_name = 'ALL', dirs = {}, dir_sel = 1 }

local function format_exif_summary(ex, fsz)
  if not ex then return string.format('%d KB', (fsz or 0) // 1024) end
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

local function load_dcim_dirs()
  pz.dirs = cam.list_dcim_dirs() or {}
  if #pz.dirs == 0 then
    pz.dir_sel = 1
  elseif pz.dir_sel > #pz.dirs then
    pz.dir_sel = #pz.dirs
  elseif pz.dir_sel < 1 then
    pz.dir_sel = 1
  end
end

local function load_shot_log()
  shot_lines = {}
  local dcim = pz.dir_path and cam.list_dcim(pz.dir_path) or cam.list_dcim()
  if dcim and #dcim > 0 then
    for _, f in ipairs(dcim) do
      shot_lines[#shot_lines + 1] = {
        path = f.path, name = f.name, size = f.size or 0,
        kind = f.kind or 'jpg', protected = f.protected and true or false,
      }
    end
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
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'jpg'
      photo_protected = entry.protected
      photo_exif = ex
      local sum = format_exif_summary(ex, photo_bytes)
      local desc = (ex and ex.description and ex.description ~= '') and (' | ' .. ex.description) or ''
      photo_info = sum .. desc
      photo_hist = h
      photo_rgb = cam.layer_a_rgb_stats()
      photo_dev_msg = ''
      pz.zi = 1; pz.px = 0; pz.py = 0
      screen = 'photo'
      return true
    end
    photo_dev_msg = err or 'JPEG decode error'
    return false
  elseif entry.kind == 'dng' or entry.kind == 'pef' then
    photo_path = entry.path
    photo_bytes = entry.size or 0
    photo_kind = entry.kind
    photo_protected = entry.protected
    photo_exif = cam.raw_exif(entry.path)
    local sum = format_exif_summary(photo_exif, photo_bytes)
    photo_info = string.upper(entry.kind) .. ' 12-bit RAW  |  ' .. sum
    photo_hist = nil
    photo_rgb = nil
    photo_view_mode = 3 -- Open straight to EXIF metadata sheet for RAW files
    photo_dev_msg = ''
    pz.zi = 1; pz.px = 0; pz.py = 0
    screen = 'photo'
    return true
  else
    local ok, fsz, h = cam.load_bmp_layer_a(entry.path)
    if ok then
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'bmp'
      photo_protected = entry.protected
      photo_exif = nil
      photo_info = entry.name .. '  320x240 BMP'
      photo_hist = h
      photo_rgb = cam.layer_a_rgb_stats()
      photo_dev_msg = ''
      pz.zi = 1; pz.px = 0; pz.py = 0
      screen = 'photo'
      return true
    end
    return false
  end
end

-- ---- Hardware Layer A Photo Playback (4 Modes) ----
local function draw_photo_view()
  ui.clear()
  ui.set_bg(T.key_trans) -- Transparent alpha 0x0 revealing decoded Hardware Layer A!
  local z = pz.levels[pz.zi] or 1
  if photo_view_mode == 4 and z == 1 then
    -- Clean borderless fullscreen playback
    ui.render()
    return
  end
  local short_name = string.match(photo_path, '([^\\]+)$') or photo_path
  local lock_tag = photo_protected and ' [LOCK]' or ''
  -- Frosted top HUD strip
  ui.box(0, 0, 640, 44, T.frost, (z > 1) and T.setup or T.play, 0, 1)
  local mode_titles = {
    (photo_kind == 'jpg') and 'PLAYBACK [HW JPEG]' or ((photo_kind == 'dng' or photo_kind == 'pef') and ('PLAYBACK [RAW ' .. string.upper(photo_kind) .. ']') or 'PLAYBACK [BMP]'),
    'PLAYBACK [RGB PARADE]',
    (photo_kind == 'dng' or photo_kind == 'pef') and ('RAW ' .. string.upper(photo_kind) .. ' [EXIF SHEET]') or 'PLAYBACK [EXIF SHEET]',
  }
  local hdr_title = (z > 1) and string.format('ZOOM %dx  (PAN %s,%s)', z, fmt_signed(pz.px), fmt_signed(pz.py)) or (mode_titles[photo_view_mode] or 'PLAYBACK')
  ui.label(hdr_title, 14, 12, (z > 1) and T.value or T.ok, 16)
  ui.label(string.format('%d/%d  %s (%d KB)%s', shot_sel, #shot_lines, short_name, (photo_bytes // 1024), lock_tag),
    284, 12, photo_protected and T.warn or T.value, 16)

  if z > 1 then
    -- Authentic Pentax K10D zoom crop navigation minimap (bottom-right)
    local mw, mh = 128, 96
    local mx, my = 496, 316
    ui.box(mx, my, mw, mh, T.frost, T.border_hi, 4, 1)
    local rw = math.max(10, mw // z)
    local rh = math.max(8, mh // z)
    local rx = mx + ((mw - rw) * (pz.px + 100)) // 200
    local ry = my + ((mh - rh) * (pz.py + 100)) // 200
    ui.box(rx, ry, rw, rh, T.sel_bg, T.white, 2, 2)
    ui.box(0, 424, 640, 56, T.frost, T.setup, 0, 1)
    ui.label(string.format('Zoom: %dx / 20x  |  Rear Dial: Zoom In/Out (Out @ 1x -> Gallery -> Folders)', z), 14, 434, T.value, 14)
    ui.label('4-Way: Pan Frame  |  GREEN / OK: Reset 1x  |  MENU: Gallery', 14, 456, T.muted, 14)
    ui.render()
    return
  end

  if photo_view_mode == 2 and photo_rgb then
    ui.box(446, 56, 182, 238, T.frost, T.diag, 0, 1)
    ui.label('RGB HISTOGRAM [HW]', 456, 62, T.diag, 14)
    local chs = {
      { lbl = 'R', arr = photo_rgb.r, col = 0xEF4444, y0 = 114 },
      { lbl = 'G', arr = photo_rgb.g, col = 0x22C55E, y0 = 158 },
      { lbl = 'B', arr = photo_rgb.b, col = 0x3B82F6, y0 = 202 },
    }
    for _, ch in ipairs(chs) do
      ui.label(ch.lbl, 454, ch.y0 - 20, ch.col, 14)
      for i = 1, 16 do
        local h = ch.arr[i] or 0
        if h > 0 then ui.box(472 + (i - 1) * 9, ch.y0 - h, 7, h, ch.col, ch.col, 0, 0) end
      end
    end
    ui.label(string.format('Mean Y: %d / 255', photo_rgb.mean_y or 0), 456, 214, T.text, 14)
    ui.label(string.format('Hi-Clip: %d%%  Shad: %d%%', photo_rgb.clip_pct or 0, photo_rgb.shad_pct or 0), 456, 238, T.value, 14)
    ui.label('G: Re-Dev -> ' .. recipes[redev_idx].tag, 456, 264, T.ok, 14)
  elseif photo_view_mode == 3 then
    -- Detailed EXIF metadata overlay sheet
    ui.box(24, 58, 592, 350, T.frost, T.setup, 6, 1)
    ui.label('EXIF 2.21 METADATA & FILE DETAILS', 40, 70, T.value, 16)
    local ex = photo_exif or {}
    local rows = {
      { 'File Path',   photo_path .. lock_tag },
      { 'Camera',      ((ex.make and ex.make ~= '') and ex.make or 'PENTAX') .. '  /  ' .. ((ex.model and ex.model ~= '') and ex.model or 'K10D') },
      { 'Software',    (ex.software and ex.software ~= '') and ex.software or 'K10D PentH4X' },
      { 'Captured',    (ex.datetime and ex.datetime ~= '') and ex.datetime or '(no timestamp)' },
      { 'Dimensions',  string.format('%d x %d px  (%d bytes)', ex.width or 0, ex.height or 0, photo_bytes or 0) },
      { 'Exposure',    string.format('%s  %s  ISO%d  %dmm',
                         ((ex.exp_num or 0) > 0 and (ex.exp_den or 0) > 0) and (tostring(ex.exp_num) .. '/' .. tostring(ex.exp_den) .. 's') or '-',
                         ((ex.fnum_num or 0) > 0 and (ex.fnum_den or 0) > 0) and (function() local f10=(ex.fnum_num*10+(ex.fnum_den//2))//ex.fnum_den; return string.format('F%d.%d', f10//10, f10%10) end)() or '-',
                         ex.iso or 0,
                         ((ex.focal_num or 0) > 0 and (ex.focal_den or 0) > 0) and ((ex.focal_num + (ex.focal_den // 2)) // ex.focal_den) or 0) },
      { 'Recipe/Note', (ex.description and ex.description ~= '') and ex.description or '(none)' },
      { 'Protect',     photo_protected and 'LOCKED (FAT Read-Only - press Fn to unlock)' or 'Unlocked (press Fn to protect)' },
    }
    for i, r in ipairs(rows) do
      local y = 102 + (i - 1) * 36
      ui.label(r[1] .. ':', 40, y, T.muted, 14)
      ui.label(string.sub(r[2], 1, 52), 166, y, (i == 8 and photo_protected) and T.warn or T.text, 14)
    end
  else
    -- Mode 1: Compact Luma Histogram overlay
    ui.box(464, 356, 164, 60, T.frost, T.play, 0, 1)
    ui.label('LUMA HIST [LAYER A]', 470, 360, T.ok, 14)
    if photo_hist then
      for i = 1, 16 do
        local h = photo_hist[i] or 0
        if h > 0 then
          local bcol = (i >= 14) and T.value or ((i <= 3) and T.info or T.text)
          ui.box(470 + (i - 1) * 9, 412 - h, 7, h, bcol, bcol, 0, 0)
        end
      end
    end
  end

  ui.box(0, 424, 640, 56, T.frost, T.border, 0, 1)
  if photo_dev_msg ~= '' then
    ui.label(string.sub(photo_dev_msg, 1, 74), 14, 434, T.ok, 14)
  else
    ui.label(string.sub(photo_info, 1, 74), 14, 434, T.white, 14)
  end
  ui.label('Rear Dial: Zoom/Grid | U/D: View | L/R: Prev/Next | Fn: Lock | ERASE: Del', 14, 456, T.muted, 14)
  ui.render()
end

-- ---- Real Delete Photo Confirmation Dialog ----
local function draw_delete_photo()
  local entry = shot_lines[shot_sel]
  local pth = entry and entry.path or photo_path
  local det = string.format('File: %s   (%d KB)   %s', pth, ((entry and entry.size or photo_bytes) // 1024),
    (entry and entry.protected) and '[PROTECTED]' or '[Unlocked]')
  local l1 = (entry and entry.protected)
    and 'This photo is PROTECTED (FAT Read-Only) and cannot be erased.'
    or 'Permanently delete this file from the SD card?'
  local l2 = (entry and entry.protected)
    and 'Press Fn in Playback to unlock before deleting.'
    or 'Uses SDFS sdfs_locked_remove() directly on FAT16/32.'
  chrome.confirm_dialog('DELETE PHOTO', 'ERASE', l1, l2, det, del_confirm, tr('delete'), T.danger, del_msg)
end

-- ---- DCIM Directory / Folder View (Rear E-Dial Zoom Out from Gallery: 100 / 101 / 102) ----
local function draw_dcim_dirs()
  chrome.begin()
  local total = #pz.dirs
  chrome.header('DCIM FOLDERS (ZOOM OUT)', string.format('%d folder%s', total, (total == 1) and '' or 's'), T.play, T.value)
  chrome.body(T.play)
  if total == 0 then
    ui.label('No DCIM folders on SD card yet (press Spacebar to shoot).', 34, 120, T.value, 16)
  else
    local cols = 3
    for i = 1, math.min(6, total) do
      local d = pz.dirs[i]
      local col = (i - 1) % cols
      local row = (i - 1) // cols
      local x = 26 + col * 198
      local y = 86 + row * 162
      local sel = (i == pz.dir_sel)
      ui.box(x, y, 186, 146, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 8, sel and 3 or 1)
      -- Folder tab silhouette + bold DCF number (100 / 101 / 102)
      ui.box(x + 14, y + 12, 72, 16, sel and T.white or T.play, sel and T.white or T.play, 3, 0)
      ui.box(x + 14, y + 24, 158, 60, T.bg, sel and T.white or T.border, 5, 1)
      ui.label(d.num or d.name, x + 28, y + 42, sel and T.value or T.white, 20)
      ui.label(d.name, x + 16, y + 94, sel and T.sel_fg or T.text, 14)
      ui.label(string.format('%d file%s', d.count or 0, (d.count == 1) and '' or 's'), x + 16, y + 116, sel and T.white or T.info, 14)
    end
  end
  chrome.footer('4-Way: Select Folder  |  Rear Dial CW / OK: Open Gallery  |  MENU: Status')
  ui.render()
end

-- ---- 4-Up Thumbnail Index Grid (2x2 Cards) ----
local function draw_thumb_grid()
  chrome.begin()
  local total = #shot_lines
  local per_page = 4
  local total_pages = math.max(1, (total + per_page - 1) // per_page)
  local page = (total > 0) and (((shot_sel - 1) // per_page) + 1) or 1
  chrome.header('GALLERY [' .. (pz.dir_name or 'ALL') .. ']', string.format('%d files (%d/%d)', total, page, total_pages), T.play, T.ok)
  chrome.body(T.play)
  chrome.scrollbar(page, total_pages, T.play)

  if total == 0 then
    ui.label('No photos on SD card yet (press Spacebar to capture real JPEG).', 34, 114, T.value, 16)
  else
    local first_i = (page - 1) * per_page + 1
    local coords = {
      { x = 24,  y = 82 },  { x = 318, y = 82 },
      { x = 24,  y = 252 }, { x = 318, y = 252 },
    }
    for slot = 1, 4 do
      local idx = first_i + slot - 1
      if idx <= total then
        local e = shot_lines[idx]
        local c = coords[slot]
        local sel = (idx == shot_sel)
        ui.box(c.x, c.y, 282, 156, sel and T.sel_bg or T.card, sel and T.sel_bd or T.border_hi, 6, sel and 3 or 1)
        -- Top badge strip inside tile
        ui.box(c.x + 10, c.y + 10, 262, 68, T.bg, sel and T.white or T.border, 4, 1)
        ui.label(e.name, c.x + 22, c.y + 24, sel and T.value or T.text, 20)
        ui.label(string.format('#%02d  [%s]  %s', idx, string.upper(e.kind), e.protected and 'LOCKED' or 'OPEN'),
          c.x + 22, c.y + 52, e.protected and T.warn or T.info, 14)
        ui.label(string.format('Size: %d KB (%d B)', (e.size // 1024), e.size), c.x + 14, c.y + 92, sel and T.sel_fg or T.text, 14)
        ui.label(e.path, c.x + 14, c.y + 120, sel and T.white or T.muted, 14)
      end
    end
  end
  chrome.footer('Rear Dial: CW=Photo CCW=Folders | 4-Way: Tile | OK: View | Fn: Lock | MENU: Back')
  ui.render()
end

-- ---- Unified Scrollable DCIM Photo Gallery (List View) ----
local function draw_shots()
  local total = #shot_lines
  local total_pages = math.max(1, (total + SHOTS_PAGE_SIZE - 1) // SHOTS_PAGE_SIZE)
  local page = (total > 0) and (((shot_sel - 1) // SHOTS_PAGE_SIZE) + 1) or 1
  local first_i = (page - 1) * SHOTS_PAGE_SIZE + 1
  local last_i = math.min(total, first_i + SHOTS_PAGE_SIZE - 1)

  if built_screen == 'shots' and shots_ui and shots_ui.n == total and shots_built_page == page and total > 0 then
    for _, rw in ipairs(shots_ui.rows) do
      local sel = (rw.idx == shot_sel)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and T.sel_bg or ((rw.slot % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, sel and 2 or 1)
        if rw.l1 then ui.set_color(rw.l1, sel and T.sel_fg or T.text) end
        if rw.l2 then ui.set_color(rw.l2, sel and T.white or T.muted) end
        rw.sel = sel
      end
    end
    ui.render()
    return
  end

  chrome.begin()
  chrome.header('DCIM PHOTO GALLERY', string.format('%d files (%d/%d)', total, page, total_pages), T.play, T.ok)
  chrome.body(T.play)
  chrome.scrollbar(page, total_pages, T.play)
  shots_ui = { n = total, rows = {} }
  if total == 0 then
    ui.label('No photos on SD card yet (press Spacebar to capture real JPEG).', 32, 112, T.value, 16)
  else
    local rw_w = (total_pages > 1) and 580 or 592
    for slot = 1, (last_i - first_i + 1) do
      local i = first_i + slot - 1
      local y = 80 + (slot - 1) * 54
      local e = shot_lines[i]
      local sel = (i == shot_sel)
      local bx = ui.box(24, y, rw_w, 46, sel and T.sel_bg or ((slot % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
      local ltag = e.protected and ' [LOCK]' or ''
      local l1 = ui.label(string.format('#%02d  %s  [%s]%s', i, e.path, string.upper(e.kind), ltag), 36, y + 6, sel and T.sel_fg or T.text, 14)
      local l2 = ui.label(string.format('%d KB  (%d bytes)', (e.size // 1024), e.size), 36, y + 24, sel and T.white or T.muted, 14)
      shots_ui.rows[#shots_ui.rows + 1] = { idx = i, slot = slot, box = bx, l1 = l1, l2 = l2, sel = sel }
    end
  end
  if photo_dev_msg ~= '' then
    ui.label(photo_dev_msg, 28, 398, T.warn, 14)
  end
  chrome.footer('U/D: Select  |  OK: View HW JPEG  |  LEFT: 4-Up Grid  |  Fn: Lock  |  MENU: Back')
  built_screen = 'shots'
  shots_built_page = page
  ui.render()
end

-- ---- Authentic Pentax K10D Playback Digital Filters (PRIME HW Redevelop -> Save EXIF JPEG) ----
local pfilt = {
  idx = 1,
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
  if entry.kind == 'jpg' then
    local ok = cam.load_jpeg_layer_a(entry.path)
    if not ok then pfilt.msg = 'Decode failed: ' .. entry.name; return false end
  elseif entry.kind == 'bmp' then
    local ok = cam.load_bmp_layer_a(entry.path)
    if not ok then pfilt.msg = 'BMP load failed: ' .. entry.name; return false end
  else
    pfilt.msg = 'Select a JPEG/BMP photo for Digital Filter'
    return false
  end
  local f = pfilt.list[pfilt.idx]
  cam.prime_set_ccm(1, f.ccm)
  photo_hist = cam.layer_a_redevelop()
  photo_rgb  = cam.layer_a_rgb_stats()
  local desc = string.format('Digital Filter: %s (%s)', f.name, entry.name)
  local jok, jpath, jsz, jerr = cam.save_layer_a_jpeg({ desc = desc })
  apply_recipe_hw()
  if jok then
    load_shot_log()
    pfilt.msg = string.format('Saved %s (%d KB) [%s]', jpath, (jsz or 0) // 1024, f.name)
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
    local y = 78 + (i - 1) * 46
    local sel = (i == pfilt.idx)
    ui.box(24, y, 592, 40, sel and T.sel_bg or ((i % 2 == 0) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
    ui.label(f.name, 38, y + 10, sel and T.sel_fg or T.text, 16)
    ui.label(f.desc, 268, y + 11, sel and T.white or T.muted, 14)
  end
  ui.box(24, 360, 592, 52, T.card, (pfilt.msg ~= '') and T.ok or T.border_hi, 6, 1)
  if pfilt.msg ~= '' then
    ui.label(string.sub(pfilt.msg, 1, 70), 38, 378, T.ok, 14)
  else
    local f = pfilt.list[pfilt.idx]
    ui.label(f.name .. ': ' .. f.desc .. '  |  OK: Save EXIF JPEG', 38, 378, T.info, 14)
  end
  chrome.footer('U/D: Filter  |  OK: Redevelop & Save EXIF JPEG  |  MENU: ' .. tr('back'))
  ui.render()
end
