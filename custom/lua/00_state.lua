local screen = 'splash'
local splash_step = 1
local splash_has_bmp = false
local tab_idx = 1
local row_idx = 1
local built_screen = nil
local menu_built_tab = 0
local menu_rows_ui = {}
local m42_rows_ui = {}
local fn_cards_ui = {}
local lab_ui = nil
local lut_ui = nil
local info_ui = nil
local shots_ui = nil
local splash_lbl_ui = nil
local splash_bar_ui = nil
local lab = { r = 0, g = 0, b = 0, warm = 0, desq_i = 1 }
local lab_desq = {'1.00x', '1.33x', '1.50x', '1.80x', '2.00x'}
local _raw_clear = ui.clear
ui.clear = function() built_screen = nil; _raw_clear() end

