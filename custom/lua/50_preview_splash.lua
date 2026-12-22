local prev_assist_idx = 1
local prev_assist_names = { 'CLEAN', 'PEAKING [RED]', 'ZEBRAS [90%+]' }
local prev_aspect_names = { '4:3 FULL', '1.33x 16:9', '1.50x CINE', '1.80x 2.40:1', '2.00x SCOPE' }
local prev_matte_y      = { 44, 60, 80, 106, 120 }
local prev_zoom2x       = false
local drive_mode        = 1 -- 1=SINGLE, 2=AEB3 (-1/0/+1 EV), 3=TL3 (3-Frame Timelapse)
local drive_tags        = { '', 'AEB3 ', 'TL3 ' }

local function draw_preview()
  local hist = cam.layer_a_preview(prev_assist_idx - 1, lab.desq_i - 1, ev_steps, prev_zoom2x)
  ui.clear()
  ui.set_bg(0xFF00FF) -- 0xF81F -> 4-bit hardware alpha 0x0 (transparent Layer A viewport!)
  local lens = m42_lenses[m42_idx]
  local r = recipes[recipe_idx]
  local iso_i = get_item_idx(fn_items.right)
  local tv_i = 2 + lens.stop_i + (iso_i - 2) + (ev_steps // 3)
  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end
  local ev_str = (ev_labels[ev_steps + 7] or '0.0') .. 'EV'
  -- Top frosted-glass HUD bar (0x080810 -> RGB565 0x0842 -> 4-bit alpha 0xB!)
  ui.box(0, 0, 640, 44, 0x080810, 0xD49B2A, 0, 1)
  ui.label(prev_zoom2x and 'MF LOUPE [2.0x]' or 'LIVE PREVIEW [A+B]', 16, 12, prev_zoom2x and 0x00FF88 or 0xFFFFFF, 16)
  local acol = (prev_assist_idx == 2) and 0xFF4D4D or ((prev_assist_idx == 3) and 0xF5C76B or 0x34D399)
  ui.label(prev_assist_names[prev_assist_idx], 208, 12, acol, 16)
  local dcol = (drive_mode == 2) and 0x38BDF8 or ((drive_mode == 3) and 0x00FF88 or 0xF5C76B)
  ui.label((drive_tags[drive_mode] or '') .. r.tag .. '  ' .. ev_str, 412, 12, dcol, 16)
  -- Dynamic cinema frame-guide bars & aspect badge synced with Anamorphic De-Squeeze
  local gy = prev_matte_y[lab.desq_i] or 100
  if lab.desq_i > 1 then
    ui.box(0, gy, 640, 2, 0xF5C76B, 0xF5C76B, 0, 0)
    ui.box(0, 480 - gy - 2, 640, 2, 0xF5C76B, 0xF5C76B, 0, 0)
  end
  ui.box(10, gy + 5, 132, 22, 0x080810, 0xF5C76B, 0, 1)
  ui.label(prev_aspect_names[lab.desq_i], 16, gy + 8, 0xF5C76B, 14)
  -- Picture-in-Picture 2x Loupe crop minimap when 2x MF Loupe is active
  if prev_zoom2x then
    ui.box(10, gy + 32, 84, 60, 0x080810, 0x9AA5B4, 0, 1)
    ui.box(31, gy + 45, 42, 30, 0x080810, 0x00FF88, 0, 2)
    ui.label('2x', 44, gy + 52, 0x00FF88, 14)
  end
  -- Center SAFOX MF focus confirmation bracket
  ui.box(296, 216, 48, 48, 0xFF00FF, mf_locked and 0x00FF88 or 0xF5C76B, 0, 2)
  -- Live 16-bin Layer A Luma Histogram (frosted-glass bottom-right overlay)
  ui.box(464, 356, 164, 60, 0x080810, 0x64748B, 0, 1)
  ui.label('LUMA HIST [A]', 472, 360, 0x9AA5B4, 14)
  if hist then
    for i = 1, 16 do
      local h = hist[i] or 0
      if h > 0 then
        local bcol = (i >= 14) and 0xF5C76B or ((i <= 3) and 0x60A5FA or 0xE2E8F0)
        ui.box(470 + (i - 1) * 9, 412 - h, 7, h, bcol, bcol, 0, 0)
      end
    end
  end
  -- Bottom frosted-glass exposure telemetry strip
  ui.box(0, 424, 640, 56, 0x080810, 0x3A404D, 0, 1)
  ui.label(tv_table[tv_i] .. '  F ' .. lens.stops[lens.stop_i] .. '  ' .. (fn_items.right.vals[iso_i] or 'ISO 200') .. '  ' .. ev_str .. '  ' .. lens.name, 16, 434, 0xFFFFFF, 16)
  if last_shot_msg ~= '' and last_shot_ttl > 0 then
    ui.label(last_shot_msg, 16, 456, 0x00FF88, 14)
  else
    ui.label('S:2x Loupe | L/R:Peak/Zeb | OK:Desq | G:Drive | SPC:Shoot', 16, 456, 0x9AA5B4, 14)
  end
  ui.render()
end

local function draw_splash()
  local pct = math.min(100, splash_step * 25)
  local stages = {
    'Init Milbeaut M-4 PRIME & Companion CPU...',
    'Mounting FAT SD Card & Loading Profiles...',
    'Applying PRIME 3x3 CCM Hardware LUT...',
    'Ready - Press any key to continue'
  }
  local stxt = stages[splash_step] or stages[4]
  if built_screen == 'splash' and splash_lbl_ui and splash_bar_ui then
    ui.set_text(splash_lbl_ui, stxt)
    ui.set_bar(splash_bar_ui, pct)
    ui.render()
    return
  end
  ui.clear()
  if splash_has_bmp then
    ui.set_bg(0xFF00FF) -- 0xF81F -> transparent alpha over C:\SPLASH.BMP on Layer A!
    ui.box(0, 0, 640, 44, 0x080810, 0xD49B2A, 0, 1)
    ui.label('PENTH4X   |   FREE YOUR PERSPECTIVES', 16, 12, 0xFFFFFF, 16)
    ui.label('C:\\SPLASH.BMP', 500, 12, 0xF5C76B, 14)
    ui.box(0, 412, 640, 68, 0x080810, 0x3A404D, 0, 1)
    splash_lbl_ui = ui.label(stxt, 24, 422, 0xD0D7E2, 14)
    splash_bar_ui = ui.bar(24, 448, 592, 12, pct, 0xF5A623)
    built_screen = 'splash'
    ui.render()
    return
  end
  ui.set_bg(0x070A0F)
  -- Outer studio frame with subtle gold corner accents
  ui.box(16, 16, 608, 448, 0x0E131C, 0x263042, 10, 2)
  ui.box(16, 16, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(16, 16, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(596, 16, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(621, 16, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(16, 461, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(16, 436, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(596, 461, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)
  ui.box(621, 436, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)
  -- Geometric Pentax DSLR Pentaprism + Lens Mount Emblem
  ui.box(276, 44, 88, 22, 0x1A2230, 0xD49B2A, 4, 2)
  ui.box(242, 62, 156, 88, 0x151C28, 0xD49B2A, 10, 2)
  ui.box(254, 72, 20, 8, 0xF5A623, 0xF5A623, 2, 0)
  ui.box(366, 72, 18, 10, 0x2E8B57, 0x7ED321, 2, 1)
  ui.box(286, 72, 68, 68, 0x0B0F17, 0xF5C76B, 34, 3)
  ui.box(298, 84, 44, 44, 0x142238, 0x38BDF8, 22, 2)
  ui.box(310, 96, 20, 20, 0x091322, 0x7ED321, 10, 2)
  ui.box(316, 102, 8, 8, 0xF5C76B, 0xF5C76B, 4, 0)
  -- Title & Branding (mathematically centered!)
  ui.label_center('P  E  N  T  H  4  X', 164, 0xFFFFFF, 20)
  ui.label_center('FREE YOUR PERSPECTIVES', 196, 0xF5C76B, 16)
  ui.box(160, 226, 320, 2, 0xD49B2A, 0xD49B2A, 0, 0)
  -- Live Boot Telemetry Card
  local lens = m42_lenses[m42_idx]
  local fkb, tkb = cam.sd_free_kb()
  local sd_str = (tkb > 0) and (tostring(fkb) .. ' / ' .. tostring(tkb) .. ' KB free') or 'No SD Card'
  ui.box(64, 244, 512, 120, 0x131924, 0x2D3748, 8, 1)
  ui.label('K10D Open FW ' .. cam.fw_version() .. '  |  FR30 / PRIME  |  LVGL 9 + Lua 5.4', 84, 258, 0xE5E9F0, 14)
  ui.label('Lens: ' .. lens.name .. ' @ F' .. lens.stops[lens.stop_i] .. '   |   LUT: ' .. recipes[recipe_idx].name, 84, 286, 0x88C0D0, 14)
  ui.label('SD: ' .. sd_str .. '   |   ' .. tostring(#shot_lines) .. ' shots logged', 84, 314, 0x7ED321, 14)
  ui.label('Drop C:\\SPLASH.BMP or C:\\LUA\\MENU.LUA on SD to customize', 84, 340, 0x64748B, 14)
  -- Animated Boot Progress Bar
  splash_lbl_ui = ui.label(stxt, 64, 380, 0xD0D7E2, 14)
  splash_bar_ui = ui.bar(64, 406, 512, 14, pct, 0xF5A623)
  ui.label_center('Any key to skip  |  M: Menu  I: Info  D: Preview  Backspace: Photos', 432, 0x9AA5B4, 14)
  built_screen = 'splash'
  ui.render()
end

