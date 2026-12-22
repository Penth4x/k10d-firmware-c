local shot_count = 0
local last_shot_msg = ''
local shot_lines = {}     -- gallery entries: { path, name, size, kind, info }
local shot_sel = 1
local photo_path = ''
local photo_info = ''
local photo_exif = nil
local photo_bytes = 0
local photo_kind = 'jpg'
local photo_hist = nil
local photo_rgb = nil
local photo_view_mode = 1 -- 1=EXIF+Luma, 2=RGB 3-Ch Parade+Stats, 3=Clean Fullscreen
local photo_dev_msg = ''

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

local function load_shot_log()
  shot_lines = {}
  local dcim = cam.list_dcim()
  if dcim and #dcim > 0 then
    for _, f in ipairs(dcim) do
      local info = string.format('%s | %d KB', string.upper(f.kind or 'jpg'), (f.size or 0) // 1024)
      shot_lines[#shot_lines + 1] = {
        path = f.path, name = f.name, size = f.size or 0, kind = f.kind or 'jpg', info = info,
      }
    end
  end
  if #shot_lines > shot_count then shot_count = #shot_lines end
  if #shot_lines > 0 then shot_sel = #shot_lines else shot_sel = 1 end
end

local function open_shot_photo(idx)
  if #shot_lines == 0 then return false end
  if idx < 1 then idx = 1 elseif idx > #shot_lines then idx = #shot_lines end
  shot_sel = idx
  local entry = shot_lines[idx]
  if entry.kind == 'jpg' then
    local ok, fsz, h, ex, err = cam.load_jpeg_layer_a(entry.path)
    if ok then
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'jpg'
      photo_exif = ex
      local sum = format_exif_summary(ex, photo_bytes)
      local desc = (ex and ex.description and ex.description ~= '') and (' | ' .. ex.description) or ''
      photo_info = sum .. desc
      photo_hist = h
      photo_rgb = cam.layer_a_rgb_stats()
      photo_dev_msg = ''
      screen = 'photo'
      return true
    end
    photo_dev_msg = err or 'JPEG decode error'
    return false
  else
    local ok, fsz, h = cam.load_bmp_layer_a(entry.path)
    if ok then
      photo_path = entry.path
      photo_bytes = fsz or entry.size or 0
      photo_kind = 'bmp'
      photo_exif = nil
      photo_info = entry.name .. '  320x240 BMP'
      photo_hist = h
      photo_rgb = cam.layer_a_rgb_stats()
      photo_dev_msg = ''
      screen = 'photo'
      return true
    end
    return false
  end
end

local function draw_photo_view()
  ui.clear()
  ui.set_bg(0xFF00FF) -- 0xF81F -> 4-bit alpha 0x0 showing real SD photo decoded in Layer A!
  if photo_view_mode == 3 then
    -- Clean borderless fullscreen playback (ZERO HUD over Hardware Layer A!)
    ui.render()
    return
  end
  ui.box(0, 0, 640, 44, 0x080810, 0x2E8B57, 0, 1)
  local hdr = (photo_view_mode == 2) and 'DCIM PLAYBACK [RGB PARADE]'
    or ((photo_kind == 'jpg') and 'DCIM PLAYBACK [PRIME HW JPEG]' or 'SD PLAYBACK [BMP -> LAYER A]')
  ui.label(hdr, 14, 12, 0x7ED321, 16)
  local short_name = string.match(photo_path, '([^\\]+)$') or photo_path
  ui.label(string.format('%d/%d  %s (%d KB)', shot_sel, #shot_lines, short_name, (photo_bytes // 1024)), 330, 12, 0xF5C76B, 16)
  if photo_view_mode == 2 and photo_rgb then
    -- Frosted-glass 3-Channel R / G / B Histogram + Exposure Telemetry panel
    ui.box(446, 56, 182, 238, 0x080810, 0x38BDF8, 0, 1)
    ui.label('RGB HISTOGRAM [HW]', 456, 62, 0x38BDF8, 14)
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
    ui.label(string.format('Mean Y: %d / 255', photo_rgb.mean_y or 0), 456, 214, 0xECEFF4, 14)
    ui.label(string.format('Hi-Clip: %d%%  Shad: %d%%', photo_rgb.clip_pct or 0, photo_rgb.shad_pct or 0), 456, 238, 0xF5C76B, 14)
    ui.label('G: Re-Dev -> ' .. recipes[redev_idx].tag, 456, 264, 0x7ED321, 14)
  else
    -- Live 16-bin Luma Histogram computed directly from Hardware Layer A pixels
    ui.box(464, 356, 164, 60, 0x080810, 0x2E8B57, 0, 1)
    ui.label('LUMA HIST [LAYER A]', 470, 360, 0x7ED321, 14)
    if photo_hist then
      for i = 1, 16 do
        local h = photo_hist[i] or 0
        if h > 0 then
          local bcol = (i >= 14) and 0xF5C76B or ((i <= 3) and 0x60A5FA or 0xE2E8F0)
          ui.box(470 + (i - 1) * 9, 412 - h, 7, h, bcol, bcol, 0, 0)
        end
      end
    end
  end
  ui.box(0, 424, 640, 56, 0x080810, 0x3A404D, 0, 1)
  if photo_dev_msg ~= '' then
    ui.label(string.sub(photo_dev_msg, 1, 74), 16, 434, 0x00FF88, 14)
  else
    ui.label(string.sub(photo_info, 1, 74), 16, 434, 0xFFFFFF, 14)
  end
  ui.label('U/D: RGB/Full | L/R: Photo | Dial: ' .. recipes[redev_idx].tag .. ' | G: Re-Dev JPG | OK: Back', 14, 456, 0x9AA5B4, 14)
  ui.render()
end

local function draw_shots()
  if built_screen == 'shots' and shots_ui and shots_ui.n == #shot_lines and #shot_lines > 0 then
    for _, rw in ipairs(shots_ui.rows) do
      local sel = (rw.idx == shot_sel)
      if rw.sel ~= sel then
        ui.set_box(rw.box, sel and 0x1F2D24 or 0x1C222E, sel and 0x7ED321 or 0x2D3442, sel and 2 or 1)
        if rw.l1 then ui.set_color(rw.l1, sel and 0x7ED321 or 0xF5C76B) end
        rw.sel = sel
      end
    end
    ui.render()
    return
  end
  ui.clear()
  ui.set_bg(0x0B0F17)
  ui.box(14, 14, 612, 50, 0x1A202C, 0x2E8B57, 6, 2)
  ui.label('DCIM GALLERY (C:\\DCIM\\100PENTX)', 28, 27, 0xFFFFFF, 20)
  ui.label(tostring(#shot_lines) .. ' files', 524, 31, 0x7ED321, 14)
  ui.box(14, 74, 612, 342, 0x151B26, 0x3A404D, 6, 2)
  shots_ui = { n = #shot_lines, rows = {} }
  if #shot_lines == 0 then
    ui.label('No photos on SD card yet (press Spacebar to capture real JPEG).', 32, 112, 0xF5C76B, 16)
  else
    local start_i = math.max(1, #shot_lines - 5)
    local row = 0
    for i = #shot_lines, start_i, -1 do
      local y = 86 + row * 53
      local e = shot_lines[i]
      local sel = (i == shot_sel)
      local bx = ui.box(24, y, 592, 46, sel and 0x1F2D24 or 0x1C222E, sel and 0x7ED321 or 0x2D3442, 5, sel and 2 or 1)
      local l1 = ui.label(string.format('#%02d  %s  [%s]', i, e.path, string.upper(e.kind)), 34, y + 6, sel and 0x7ED321 or 0xF5C76B, 14)
      ui.label(string.format('%d KB  (%d bytes)', (e.size // 1024), e.size), 34, y + 24, 0xECEFF4, 14)
      shots_ui.rows[#shots_ui.rows + 1] = { idx = i, box = bx, l1 = l1, sel = sel }
      row = row + 1
    end
  end
  if photo_dev_msg ~= '' then
    ui.label(photo_dev_msg, 28, 396, 0xF5A623, 14)
  end
  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)
  ui.label('U/D: Select  |  OK: Hardware JPEG Decode -> Layer A  |  MENU: Back', 22, 438, 0xD0D7E2, 14)
  built_screen = 'shots'
  ui.render()
end
