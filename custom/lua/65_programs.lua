-- Programmable Exposure Programs & Recipes (Fn -> D+R, plus SD C:\PROGRAMS\*.LUA)
-- Placed at 65_programs.lua (after 35_recipes.lua, 50_preview_splash.lua, 60_capture.lua)
-- so all lexical state (recipes, recipe_idx, ev_steps, last_ccd_seq, capture_single_frame)
-- is in scope, with ZERO extra top-level locals!
penth4x = {
  _st = { title = '', snap = nil, aborted = false },
  _wb = { awb=1, auto=1, daylight=2, shade=3, cloudy=4, tungsten=5, fluorescent=6, flash=7, manual=8 },
  _nr = { auto=1, off=2, fast=3, astro=4 },
  _fmt = { jpg=0, jpeg=0, raw=1, ['raw+jpg']=2, ['raw+jpeg']=2 },
  _iso = { [0]=1, [50]=2, [100]=3, [200]=4, [400]=5, [800]=6, [1600]=7, [3200]=8, [6400]=9, [12800]=10 },
  _cfg = { idx = 1, msg = '', list = {} },
}

function penth4x.aborted()
  if penth4x._st.aborted then return true end
  if cam.ui_aborted and cam.ui_aborted() then
    penth4x._st.aborted = true
    return true
  end
  local ev = cam.poll_input and cam.poll_input() or nil
  if ev and ev.menu then
    penth4x._st.aborted = true
    return true
  end
  return false
end

function penth4x.status(title, step_txt, sub_txt, pct)
  penth4x._st.title = title or penth4x._st.title or 'Exposure Program'
  local tc, tok = 0, false
  if cam.temp_c then tc, tok = cam.temp_c() end
  local tbadge = tok and string.format('%dC', tc) or 'LIVE'
  chrome.begin()
  chrome.header('PROGRAM: ' .. penth4x._st.title, tbadge, T.ok, T.value)
  chrome.body(T.ok)
  ui.box(24, 96, 592, 198, T.card, T.ok, 8, 2)
  ui.label(step_txt or 'Running...', 42, 120, T.white, 20)
  ui.label(sub_txt or '', 42, 160, T.info, 16)
  local p = math.max(0, math.min(100, tonumber(pct) or 0))
  ui.box(42, 214, 556, 26, T.bg, T.border_hi, 6, 1)
  local fw = math.floor((552 * p) / 100)
  if fw > 4 then ui.box(44, 216, fw, 22, T.ok, T.ok, 5, 0) end
  ui.label(string.format('%d%%', p), 548, 250, T.value, 16)
  ui.box(24, 314, 592, 76, T.card_alt, T.border, 6, 1)
  ui.label('Hands-free program running - triggers shutter & restores settings.', 42, 332, T.muted, 14)
  ui.label('Press MENU at any time to abort safely.', 42, 356, T.warn, 14)
  chrome.footer('MENU: Abort Program Safely')
  built_screen = nil
  ui.render()
  if cam.set_spinner then cam.set_spinner(true, 584, 134) end
end

function penth4x.sleep(sec, step_txt, pct)
  local total_ms = math.max(0, math.floor((tonumber(sec) or 0) * 1000))
  local rem = total_ms
  while rem > 0 do
    if penth4x.aborted() then return false end
    if step_txt and (rem % 1000 == 0 or rem == total_ms) then
      penth4x.status(penth4x._st.title, step_txt, string.format('Settling... %.1fs remaining', rem / 1000), pct)
    end
    local chunk = math.min(100, rem)
    cam.sleep(chunk)
    rem = rem - chunk
  end
  return not penth4x.aborted()
end

function penth4x.snapshot()
  local ae = cam.ae_info and cam.ae_info() or nil
  penth4x._st.snap = {
    wb_idx  = fn_items.left.idx,
    iso_idx = fn_items.right.idx,
    nr_idx  = (tabs[1].items[17] and tabs[1].items[17].idx) or 1,
    fmt_idx = cam.setting_get(0x51) or 0,
    rec_idx = recipe_idx,
    ev_orig = ev_steps,
    tv_num  = (ae and (ae.tv_num or 0) > 0) and ae.tv_num or nil,
    tv_den  = (ae and (ae.tv_den or 0) > 0) and ae.tv_den or nil,
  }
end

function penth4x.restore()
  if cam.set_spinner then cam.set_spinner(false) end
  if cam.set_menu_abort then cam.set_menu_abort(false) end
  local s = penth4x._st.snap
  if not s then return end
  fn_items.left.idx  = s.wb_idx
  fn_items.right.idx = s.iso_idx
  if tabs[1].items[17] then tabs[1].items[17].idx = s.nr_idx end
  cam.setting_set(0x51, s.fmt_idx)
  recipe_idx = s.rec_idx
  ev_steps = s.ev_orig
  apply_iso_to_hw()
  if s.tv_num and s.tv_den and cam.set_tv then cam.set_tv(s.tv_num, s.tv_den) end
  if cam.set_ev then cam.set_ev(math.floor((s.ev_orig * 10) / 3)) end
  cam.sync_companion()
  penth4x._st.snap = nil
end

-- Exact NPF Rule for pinpoint stars on K10D Sony ICX493AQA (6.05 um pixel pitch):
--   t_sec = (35 * N + 30 * 6.05) / f_mm   (snapped conservatively to real Pentax Tv stops)
-- Reads focal length & f-stop live from K-mount KAF lens or active M42 lens picker!
penth4x._npf_stops = {
  {1,2}, {6,10}, {8,10}, {1,1}, {13,10}, {16,10}, {2,1}, {25,10}, {3,1},
  {4,1}, {5,1}, {6,1}, {8,1}, {10,1}, {13,1}, {15,1}, {20,1}, {25,1}, {30,1}
}

function penth4x.npf_tv(factor)
  local ae = cam.ae_info and cam.ae_info() or nil
  local is_smart = ae and (ae.smart_lens == true or ((ae.lens_id or 0) ~= 0))
  local f_mm, fnum = 50, 2.8
  if is_smart then
    if (ae.lens_focal_mm or 0) > 0 then f_mm = ae.lens_focal_mm end
    if (ae.fnum_x10 or 0) > 0 then fnum = ae.fnum_x10 / 10.0 end
  elseif m42_lenses and m42_lenses[m42_idx] then
    local l = m42_lenses[m42_idx]
    f_mm = tonumber(string.match(l.fl or '50mm', '(%d+)')) or 50
    fnum = tonumber(l.stops and l.stops[l.stop_i]) or 2.8
  end
  local t = ((35.0 * fnum + 181.5) / math.max(8, f_mm)) * (tonumber(factor) or 1.0)
  local best = penth4x._npf_stops[1]
  for _, st in ipairs(penth4x._npf_stops) do
    local s = st[1] / st[2]
    if s <= t * 1.08 then best = st else break end
  end
  local lbl = (best[2] == 1) and string.format('%ds', best[1]) or string.format('%.1fs', best[1] / best[2])
  return best[1], best[2], lbl, f_mm, fnum
end

-- Automatic temperature-matched silent closed-shutter dark calibration:
-- Checks active dark map (loading from SD if present) vs live sensor temp (cam.temp_c).
-- If missing or >max_delta_c (default 5C) off, silently shoots closed-shutter darks (no lens cap!)
-- across ISO 1600/3200/6400/12800 and persists C:\PENTH4X\CAL\<BODYID>.BIN to SD.
function penth4x.ensure_darks(max_delta_c)
  local thresh = tonumber(max_delta_c) or 5
  local ci = cam.dark_cal_info and cam.dark_cal_info() or nil
  if (not ci or not ci.valid) and cam.dark_cal_load then
    cam.dark_cal_load()
    ci = cam.dark_cal_info and cam.dark_cal_info() or nil
  end
  local tc, tok = 0, false
  if cam.temp_c then tc, tok = cam.temp_c() end
  local need = (not ci or not ci.valid)
  if not need and tok and math.abs(tc - (ci.cal_temp_c or 0)) > thresh then
    need = true
  end
  if not need then
    return true, string.format('Darks fresh (%dC)', (ci and ci.cal_temp_c) or tc)
  end
  if not cam.calibrate_dark then return false, 'calibrate_dark unavailable' end
  local sub = tok
    and string.format('Sensor %dC (cal %s) - silent closed shutter, no cap!', tc, (ci and ci.valid) and (tostring(ci.cal_temp_c) .. 'C') or 'none')
    or 'No dark map loaded - shooting silent closed-shutter darks!'
  penth4x.status(penth4x._st.title, 'Calibrating Sensor Darks...', sub, 8)
  local cok, cinfo = cam.calibrate_dark(0, 2, 50)
  if cok then
    local nh = (type(cinfo) == 'table' and cinfo.n_hot) or 0
    return true, string.format('Fresh darks saved (%d hot px)', nh)
  end
  return false, 'Dark cal skipped'
end

-- Closed-loop 12-bit RAW scout to pick optimal astro ISO (1600 / 3200 / 6400) for NPF Tv:
function penth4x.auto_astro_iso(tn, td, tlbl, fmm, fn)
  penth4x.status(penth4x._st.title, string.format('Scouting Sky @ %s ISO 3200...', tlbl),
    string.format('Auto NPF (%dmm f/%.1f) | RAM-only 12-bit RAW meter', fmm, fn), 18)
  local sc = penth4x.scout({ iso = 3200, tv_num = tn, tv_den = td })
  if not sc then return 3200, 0, 0 end
  local p50 = tonumber(sc.p50) or 300
  local p99 = tonumber(sc.p99) or 2000
  local iso = 3200
  if p99 > 3400 or p50 > 950 then
    iso = 1600
  elseif p50 < 210 and p99 < 1100 then
    iso = 6400
  end
  return iso, p50, p99
end

function penth4x.setup(cfg)
  cfg = cfg or {}
  if not penth4x._st.snap then penth4x.snapshot() end
  if cfg.wb then
    local w = type(cfg.wb) == 'number' and cfg.wb or penth4x._wb[string.lower(tostring(cfg.wb))]
    if w then fn_items.left.idx = w end
  end
  if cfg.nr and tabs[1].items[17] then
    local n = type(cfg.nr) == 'number' and cfg.nr or penth4x._nr[string.lower(tostring(cfg.nr))]
    if n then tabs[1].items[17].idx = n end
  end
  if cfg.format ~= nil then
    local f = type(cfg.format) == 'number' and cfg.format or penth4x._fmt[string.lower(tostring(cfg.format))]
    if f ~= nil then cam.setting_set(0x51, f) end
  end
  if cfg.profile and recipes then
    local want = string.lower(tostring(cfg.profile))
    for i, r in ipairs(recipes) do
      if string.find(string.lower(r.name or ''), want, 1, true) then
        recipe_idx = i; break
      end
    end
  end
  if cfg.iso ~= nil then
    local idx = penth4x._iso[tonumber(cfg.iso) or 0]
    if idx then fn_items.right.idx = idx; apply_iso_to_hw() end
  end
  if cfg.tv_num and cam.set_tv then
    local tn, td = tonumber(cfg.tv_num), tonumber(cfg.tv_den) or 1
    local ae = cam.ae_info and cam.ae_info() or nil
    if not ae or ae.tv_num ~= tn or ae.tv_den ~= td then
      cam.set_tv(tn, td)
    end
  end
  if cfg.ev ~= nil and cam.set_ev then
    cam.set_ev(math.floor(tonumber(cfg.ev) * 10 + 0.5))
  end
  cam.sync_companion()
  cam.sleep(120)
end

function penth4x._fire_wait(opts)
  opts = opts or {}
  local ae = cam.ae_info and cam.ae_info() or nil
  local tv_num = tonumber(opts.tv_num) or (ae and ae.tv_num) or 1
  local tv_den = tonumber(opts.tv_den) or (ae and ae.tv_den) or 60
  local exp_ms = math.floor((tv_num * 1000) / math.max(1, tv_den))
  local wait_ms = tonumber(opts.wait_ms) or math.max(6000, math.min(40000, exp_ms + 6000))

  if cam.arm_ccd then cam.arm_ccd(true) end
  local prev_seq = cam.ccd_seq and (cam.ccd_seq() or 0) or 0
  local mode = tonumber(opts.af_mode) or 0
  for attempt = 1, 2 do
    if penth4x.aborted() then return false, 'Aborted by user' end
    if cam.arm_ccd then cam.arm_ccd(true) end
    if cam.shutter_fire then
      -- Real-silicon proven sequence: 0x78 half-press wakes Companion meter (0x3c066.b0=1),
      -- 250ms settle lets meter/AE stabilize, then 0x79 fires mechanical shutter cleanly!
      cam.shutter_fire(1, 800)
      cam.sleep(250)
      cam.shutter_fire(mode, 3000)
    end
    if cam.wait_ccd then
      local cur_seq = cam.ccd_seq and (cam.ccd_seq() or 0) or 0
      local got, new_seq = (cur_seq ~= prev_seq), cur_seq
      if not got then
        got, new_seq = cam.wait_ccd(prev_seq, wait_ms)
      end
      if got then
        last_ccd_seq = new_seq or prev_seq
        local ok, _, _, _, err = cam.prime_deint()
        if cam.arm_ccd then cam.arm_ccd(true) end
        if not ok then return false, err end
        return true, nil
      end
    end
    if attempt == 1 and not penth4x.aborted() then
      cam.sleep(300)
    end
  end
  if penth4x.aborted() then return false, 'Aborted by user' end
  return false, 'Exposure timeout'
end

function penth4x.shoot(opts)
  opts = opts or {}
  if penth4x.aborted() then return false, 'Aborted' end
  if opts.iso or opts.tv_num or opts.ev ~= nil or opts.nr or opts.wb or opts.format or opts.profile then
    penth4x.setup(opts)
  end
  if opts.settle and opts.settle > 0 then
    if not penth4x.sleep(opts.settle, opts.label or 'Preparing exposure', opts.pct) then
      return false, 'Aborted'
    end
  end
  if opts.label then
    penth4x.status(penth4x._st.title, opts.label, opts.sub or 'Exposing...', opts.pct)
  end
  local ok, err = penth4x._fire_wait(opts)
  if not ok then return false, err end
  local base_pct = tonumber(opts.pct) or 0
  local function on_stage(st_title, st_sub, st_idx)
    if penth4x.aborted() then return false end
    penth4x.status(penth4x._st.title, st_title, (opts.label and (opts.label .. ' | ') or '') .. (st_sub or ''),
      math.min(98, base_pct + (st_idx or 1) * 3))
    return true
  end
  local cok, path, _, _, _, cerr = capture_single_frame(ev_steps, { skip_wait = true, tag = opts.tag, on_stage = on_stage })
  return cok, path or cerr
end

function penth4x.scout(opts)
  opts = opts or {}
  if penth4x.aborted() then return nil, 'Aborted' end
  if opts.iso or opts.tv_num or opts.ev ~= nil then penth4x.setup(opts) end
  local ok, err = penth4x._fire_wait(opts)
  if not ok then return nil, err end
  if cam.lab_analyze_raw then
    return cam.lab_analyze_raw(), nil
  end
  return nil, 'lab_analyze_raw unavailable'
end

function penth4x.stack(n_frames, opts)
  opts = opts or {}
  local n = math.max(2, math.min(16, tonumber(n_frames) or 4))
  local mode = (opts.mode == 'max') and 'max' or 'mean'
  local align = (opts.align ~= nil) and (opts.align == true) or (mode == 'mean')
  local settle = tonumber(opts.settle) or 2
  if not (cam.stack_clear and cam.stack_clear()) then
    return false, 'Stack SDRAM alloc failed'
  end
  local done = 0
  local last_align_txt = ''
  for i = 1, n do
    if penth4x.aborted() then return false, 'Aborted' end
    local pct = math.floor(((i - 1) * 82) / n)
    if settle > 0 then
      if not penth4x.sleep(settle, string.format('Frame %d/%d (%s stack)', i, n, mode), pct) then
        return false, 'Aborted'
      end
    end
    penth4x.status(penth4x._st.title, string.format('Exposing Frame %d/%d', i, n),
      (last_align_txt ~= '') and last_align_txt or string.format('Mode: %s | 12-bit RAW in SDRAM', string.upper(mode)), pct + 4)
    local ok, err = penth4x._fire_wait(opts)
    if not ok then return false, err end
    penth4x.status(penth4x._st.title, string.format(align and 'Aligning & Stacking %d/%d...' or 'Stacking Frame %d/%d...', i, n),
      align and 'Bayer star-registration + 16-bit accumulate' or '16-bit Bayer accumulate (zero rounding loss)', pct + 11)
    local aok, _, dx, dy, votes = cam.stack_add(mode, align)
    if not aok then return false, 'Stack add aborted' end
    if align and i == 1 then
      last_align_txt = string.format('Ref frame locked %d stars for alignment', votes or 0)
    elseif align and (votes or 0) >= 3 then
      last_align_txt = string.format('Aligned %d/%d: (%+d,%+d px | %d stars)', i, n, dx or 0, dy or 0, votes or 0)
    elseif align then
      last_align_txt = string.format('Frame %d/%d: (0,0 px | static stack)', i, n)
    end
    done = i
  end
  penth4x.status(penth4x._st.title, string.format('Packing %dx Stacked RAW...', done),
    (last_align_txt ~= '') and last_align_txt or '16-bit -> 12-bit Bayer RAW', 86)
  if not cam.stack_finish() then return false, 'Stack finish failed' end
  local tag = opts.tag or string.format('%s%dx', (mode == 'max') and 'TRAIL' or 'STACK', done)
  local function on_stage(st_title, st_sub, st_idx)
    if penth4x.aborted() then return false end
    penth4x.status(penth4x._st.title, st_title, st_sub or last_align_txt, math.min(99, 86 + (st_idx or 1) * 2))
    return true
  end
  local cok, path, _, _, _, cerr = capture_single_frame(ev_steps, { skip_wait = true, tag = tag, on_stage = on_stage })
  return cok, path or cerr
end

penth4x._builtins = {
  {
    name  = 'Full Auto Astro (4x)',
    tag   = 'AUTO',
    desc1 = '1-button astro: auto temp-matched silent darks + NPF Tv + auto ISO!',
    desc2 = 'Scouts 12-bit sky, stacks 4x RAW in SDRAM -> Astro NR DNG + JPG.',
    run   = function()
      local tn, td, tlbl, fmm, fn = penth4x.npf_tv(1.0)
      penth4x.ensure_darks(5)
      if penth4x.aborted() then return false, 'Aborted' end
      penth4x.setup({ wb = 'daylight', nr = 'astro', format = 'raw+jpg', profile = 'natural', tv_num = tn, tv_den = td })
      local iso, p50, p99 = penth4x.auto_astro_iso(tn, td, tlbl, fmm, fn)
      if penth4x.aborted() then return false, 'Aborted' end
      penth4x.setup({ iso = iso, tv_num = tn, tv_den = td })
      penth4x.status('Full Auto Astro (4x)', string.format('Picked ISO %d @ %s (%dmm f/%.1f)', iso, tlbl, fmm, fn),
        string.format('Sky p50=%d p99=%d -> stacking 4x 12-bit RAW...', p50, p99), 26)
      local ok, res = penth4x.stack(4, { mode = 'mean', settle = 2, tv_num = tn, tv_den = td, tag = 'ASTRO4' })
      if not ok then return false, tostring(res) end
      return true, string.format('Auto Astro: 4x @ %s ISO %d saved!', tlbl, iso)
    end,
  },
  {
    name  = 'Astro ISO Sweep (4x)',
    tag   = 'SWEEP',
    desc1 = 'Auto darks + NPF Tv! Daylight WB, Astro NR, Stock Natural, RAW+JPG.',
    desc2 = 'Fires ISO 1600 -> 3200 -> 6400 -> 12800 (2s settle); restores all.',
    run   = function()
      local tn, td, tlbl, fmm, fn = penth4x.npf_tv(1.0)
      penth4x.ensure_darks(5)
      if penth4x.aborted() then return false, 'Aborted' end
      penth4x.setup({ wb = 'daylight', nr = 'astro', format = 'raw+jpg', profile = 'natural', tv_num = tn, tv_den = td })
      local isos = { 1600, 3200, 6400, 12800 }
      local saved = 0
      for i, iso in ipairs(isos) do
        local ok, res = penth4x.shoot({
          iso = iso, tv_num = tn, tv_den = td, settle = 2, tag = 'ASTRO',
          label = string.format('Shot %d/4: ISO %d @ %s', i, iso, tlbl),
          sub   = string.format('Auto NPF (%dmm f/%.1f) | Astro 2D Cal | RAW+JPG', fmm, fn),
          pct   = math.floor(((i - 1) * 100) / #isos),
        })
        if not ok then return false, string.format('Stopped at %d/4: %s', i, tostring(res)) end
        saved = saved + 1
      end
      return true, string.format('Astro Sweep @ %s done (%d/4 saved!)', tlbl, saved)
    end,
  },
  {
    name  = 'Astro NR Compare (3x)',
    tag   = 'NR-ABC',
    desc1 = 'Auto darks + NPF Tv + ISO 6400, Daylight WB, Natural, RAW+JPG.',
    desc2 = 'Sweeps High-ISO NR: Off -> Fast NR -> Astro (2D Cal) on same stars.',
    run   = function()
      local tn, td, tlbl, fmm, fn = penth4x.npf_tv(1.0)
      penth4x.ensure_darks(5)
      if penth4x.aborted() then return false, 'Aborted' end
      penth4x.setup({ wb = 'daylight', iso = 6400, format = 'raw+jpg', profile = 'natural', tv_num = tn, tv_den = td })
      local modes = { { 'off', 'NR Off' }, { 'fast', 'Fast NR' }, { 'astro', 'Astro 2D Cal' } }
      local saved = 0
      for i, m in ipairs(modes) do
        local ok, res = penth4x.shoot({
          nr = m[1], iso = 6400, tv_num = tn, tv_den = td, settle = 2, tag = string.upper(m[1]),
          label = string.format('Shot %d/3: %s @ %s', i, m[2], tlbl),
          sub   = string.format('Auto NPF (%dmm f/%.1f) | ISO 6400 | RAW+JPG', fmm, fn),
          pct   = math.floor(((i - 1) * 100) / #modes),
        })
        if not ok then return false, string.format('Stopped at %d/3: %s', i, tostring(res)) end
        saved = saved + 1
      end
      return true, string.format('NR A/B/C @ %s ISO 6400 done (%d/3)!', tlbl, saved)
    end,
  },
  {
    name  = 'Star Trails / Aurora (6x)',
    tag   = 'MAX6',
    desc1 = 'Auto darks + NPF Tv + ISO 3200 x 6 Live Composite max-blend.',
    desc2 = 'Builds bright star trails or aurora curtains into DNG + JPEG.',
    run   = function()
      local tn, td, tlbl, fmm, fn = penth4x.npf_tv(1.0)
      penth4x.ensure_darks(5)
      if penth4x.aborted() then return false, 'Aborted' end
      penth4x.setup({ wb = 'daylight', iso = 3200, nr = 'astro', format = 'raw+jpg', profile = 'natural', tv_num = tn, tv_den = td })
      local ok, res = penth4x.stack(6, { mode = 'max', settle = 1, tv_num = tn, tv_den = td, tag = 'TRAIL6x' })
      if not ok then return false, tostring(res) end
      return true, string.format('6x Composite @ %s ISO 3200 saved!', tlbl)
    end,
  },
  {
    name  = 'Auto-ETTR (Closed-Loop)',
    tag   = 'ETTR',
    desc1 = 'Fires a RAM-only scout shot & reads 12-bit highlight headroom.',
    desc2 = 'Automatically shifts EV for max SNR without clipping highlights.',
    run   = function()
      penth4x.setup({ format = 'raw+jpg' })
      penth4x.status('Auto-ETTR', 'Step 1/2: Scout Frame (RAM only)', 'Measuring 12-bit RAW highlight headroom...', 25)
      local sc, err = penth4x.scout({})
      if not sc then return false, 'Scout failed: ' .. tostring(err) end
      local p99 = tonumber(sc.p99 or sc.p98 or 2048) or 2048
      local ev_shift = 0.0
      if p99 < 1800 then ev_shift = 1.0
      elseif p99 < 2600 then ev_shift = 0.5
      elseif p99 > 3950 then ev_shift = -1.0
      elseif p99 > 3750 then ev_shift = -0.5 end
      local ok, res = penth4x.shoot({
        ev = ev_shift, settle = 1, tag = 'ETTR',
        label = string.format('Step 2/2: Keeper (EV %+.1f)', ev_shift),
        sub   = string.format('Scout 12-bit p99=%d -> optimal SNR exposure', p99),
        pct   = 65,
      })
      if not ok then return false, tostring(res) end
      return true, string.format('Auto-ETTR (%+.1f EV) saved!', ev_shift)
    end,
  },
}

function penth4x.scan()
  local cfg = penth4x._cfg
  cfg.list = {}
  for _, p in ipairs(penth4x._builtins) do
    cfg.list[#cfg.list + 1] = p
  end
  local dirs = { 'C:\\PROGRAMS', 'C:\\LUA\\PROGRAMS' }
  for _, d in ipairs(dirs) do
    local entries = cam.list_dir and cam.list_dir(d) or nil
    if entries then
      for _, e in ipairs(entries) do
        if not e.is_dir and string.match(string.upper(e.name or ''), '%.LUA$') then
          local full = d .. '\\' .. e.name
          cfg.list[#cfg.list + 1] = {
            name  = e.name,
            tag   = 'SD LUA',
            desc1 = 'Custom SD Exposure Recipe: ' .. full,
            desc2 = 'Full access to penth4x.setup / shoot / scout / stack + sensors.',
            sd_path = full,
          }
        end
      end
    end
  end
  if cfg.idx > #cfg.list then cfg.idx = 1 end
end

fn_items.ext.prog_label = function()
  return 'Astro/Auto'
end

function penth4x.run_selected()
  local cfg = penth4x._cfg
  local p = cfg.list[cfg.idx]
  if not p then return end
  penth4x._st.aborted = false
  penth4x._st.snap = nil
  if cam.abort_clear then cam.abort_clear() end
  if cam.set_menu_abort then cam.set_menu_abort(true) end
  penth4x.status(p.name, 'Initializing...', p.desc1 or '', 0)
  local ok, msg
  if p.sd_path then
    local rok, rerr = cam.run_sd_script(p.sd_path)
    ok = rok
    msg = rok and ('Completed SD program: ' .. p.name) or tostring(rerr or 'Script error')
  else
    local pok, rok, rmsg = pcall(p.run)
    if not pok then ok, msg = false, 'Lua error: ' .. tostring(rok)
    else ok, msg = rok, rmsg end
  end
  penth4x.restore()
  cfg.msg = (ok and '' or 'STOP: ') .. tostring(msg or (ok and 'Done' or 'Aborted'))
  last_shot_msg = cfg.msg
  last_shot_ttl = 40
  built_screen = nil
end

function penth4x.draw()
  local cfg = penth4x._cfg
  if #cfg.list == 0 then penth4x.scan() end
  local reused = chrome.begin(nil, 'programs')
  if not reused or not cfg._hdr_r then
    local tc, tok = 0, false
    if cam.temp_c then tc, tok = cam.temp_c() end
    cfg._hdr_r = tok and string.format('%d Prog | %dC', #cfg.list, tc) or string.format('%d Programs', #cfg.list)
    local _, _, tlbl, fmm, fn = penth4x.npf_tv(1.0)
    cfg._npf_txt = string.format('Live NPF Tv: %s (%dmm f/%.1f) - auto-restores when done.', tlbl, fmm, fn)
  end
  chrome.header('EXPOSURE PROGRAMS', cfg._hdr_r, T.ok, T.value)
  chrome.body(T.ok)
  local max_vis = 5
  local start_i = math.max(1, math.min(cfg.idx - 2, math.max(1, #cfg.list - max_vis + 1)))
  for row = 0, max_vis - 1 do
    local i = start_i + row
    local p = cfg.list[i]
    local y = 76 + row * 46
    local sel = (i == cfg.idx)
    if p then
      ui.box(24, y, 592, 40, sel and T.sel_bg or ((row % 2 == 1) and T.card or T.card_alt), sel and T.sel_bd or T.border, 5, sel and 2 or 1)
      ui.label(p.name, 38, y + 10, sel and T.sel_fg or T.text, 16)
      ui.box(508, y + 7, 94, 26, sel and T.bg or T.card_alt, sel and T.value or T.ok, 4, 1)
      ui.label(p.tag or 'PROG', 518, y + 12, sel and T.value or T.ok, 14)
    else
      ui.box(24, y, 0, 0, T.card, T.border, 5, 1)
      ui.label('', 38, y + 10, T.text, 16)
      ui.box(508, y + 7, 0, 0, T.card_alt, T.ok, 4, 1)
      ui.label('', 518, y + 12, T.ok, 14)
    end
  end
  local cur = cfg.list[cfg.idx]
  ui.box(24, 310, 592, 58, T.card, T.border_hi, 6, 1)
  ui.label(cur and cur.desc1 or 'Drop custom .LUA recipes into C:\\PROGRAMS\\ on SD card.', 38, 318, T.info, 14)
  ui.label(cur and cur.desc2 or '', 38, 340, T.muted, 14)
  ui.box(24, 374, 592, 38, T.card_alt, (cfg.msg ~= '') and T.ok or T.border, 5, 1)
  local st_txt = (cfg.msg ~= '') and string.sub(cfg.msg, 1, 56) or (cfg._npf_txt or '')
  ui.label(st_txt, 38, 385, (cfg.msg ~= '') and T.ok or T.muted, 14)
  chrome.footer('U/D: Select  |  OK: Launch Program  |  RAW: Rescan SD  |  MENU: ' .. tr('back'))
  ui.render()
end
