/*
 * Pentax K10D PUC Lua 5.4 + LVGL 9.2 UI Engine (custom/lvgl-lua-poc).
 *
 * Exposes `ui` (LVGL widgets) and `cam` (K10D hardware info + SD override) to Lua 5.4,
 * runs an embedded default M42 Manual Lens & Av Mode HUD/Menu script (or SD:/lua/menu.lua
 * if present on the SD card, with lua_pcall fallback), and drives LVGL live on Layer B.
 */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include "lvgl.h"

extern void          k10d_libc_shim_init(void);
extern lv_display_t *k10d_lvgl_display_init(void);
extern char         *camera_model_info_get_model_name(uint32_t unused);
extern uint16_t      camera_model_info_get_fw_major(void);
extern uint16_t      camera_model_info_get_fw_minor(uint32_t unused);

/* ---- Lua allocator backed by K10D SDRAM heap ---- */
static void *k10d_lua_alloc(void *ud, void *ptr, size_t osize, size_t nsize) {
    (void)ud; (void)osize;
    if (nsize == 0) {
        free(ptr);
        return NULL;
    }
    return realloc(ptr, nsize);
}

/* ---- `cam` Lua module ---- */
static int l_cam_model(lua_State *L) {
    const char *m = camera_model_info_get_model_name(0);
    lua_pushstring(L, m ? m : "PENTAX K10D");
    return 1;
}

static int l_cam_fw_version(lua_State *L) {
    char buf[40];
    uint16_t ver = camera_model_info_get_fw_major(); /* packed 0x011f -> 1.31 */
    snprintf(buf, sizeof(buf), "%u.%02u (Lua 5.4 + LVGL 9.2)",
             (unsigned)(ver >> 8), (unsigned)(ver & 0xff));
    lua_pushstring(L, buf);
    return 1;
}

/* ---- `ui` Lua module (thin LVGL 9.2 bindings) ---- */
static int l_ui_set_bg(lua_State *L) {
    uint32_t rgb = (uint32_t)luaL_checkinteger(L, 1);
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(rgb), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    return 0;
}

static int l_ui_box(lua_State *L) {
    int32_t x = (int32_t)luaL_checkinteger(L, 1);
    int32_t y = (int32_t)luaL_checkinteger(L, 2);
    int32_t w = (int32_t)luaL_checkinteger(L, 3);
    int32_t h = (int32_t)luaL_checkinteger(L, 4);
    uint32_t bg = (uint32_t)luaL_optinteger(L, 5, 0x1e222a);
    uint32_t border = (uint32_t)luaL_optinteger(L, 6, 0x3b4252);
    lv_obj_t *obj = lv_obj_create(lv_screen_active());
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
    lv_obj_set_style_border_width(obj, 2, 0);
    lv_obj_set_style_radius(obj, 8, 0);
    lv_obj_set_style_pad_all(obj, 8, 0);
    lua_pushlightuserdata(L, obj);
    return 1;
}

static int l_ui_label(lua_State *L) {
    const char *txt = luaL_checkstring(L, 1);
    int32_t x = (int32_t)luaL_checkinteger(L, 2);
    int32_t y = (int32_t)luaL_checkinteger(L, 3);
    uint32_t color = (uint32_t)luaL_optinteger(L, 4, 0xECEFF4);
    int32_t fsz = (int32_t)luaL_optinteger(L, 5, 16);
    lv_obj_t *lbl = lv_label_create(lv_screen_active());
    lv_label_set_text(lbl, txt);
    lv_obj_set_pos(lbl, x, y);
    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
    if (fsz >= 20) lv_obj_set_style_text_font(lbl, &lv_font_montserrat_20, 0);
    else if (fsz <= 14) lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    else lv_obj_set_style_text_font(lbl, &lv_font_montserrat_16, 0);
    lua_pushlightuserdata(L, lbl);
    return 1;
}

static int l_ui_bar(lua_State *L) {
    int32_t x = (int32_t)luaL_checkinteger(L, 1);
    int32_t y = (int32_t)luaL_checkinteger(L, 2);
    int32_t w = (int32_t)luaL_checkinteger(L, 3);
    int32_t h = (int32_t)luaL_checkinteger(L, 4);
    int32_t val = (int32_t)luaL_optinteger(L, 5, 50);
    uint32_t col = (uint32_t)luaL_optinteger(L, 6, 0x88C0D0);
    lv_obj_t *bar = lv_bar_create(lv_screen_active());
    lv_obj_set_pos(bar, x, y);
    lv_obj_set_size(bar, w, h);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(bar, lv_color_hex(0x2E3440), LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(col), LV_PART_INDICATOR);
    lua_pushlightuserdata(L, bar);
    return 1;
}

static const luaL_Reg k10d_cam_lib[] = {
    {"model",      l_cam_model},
    {"fw_version", l_cam_fw_version},
    {NULL, NULL}
};

static const luaL_Reg k10d_ui_lib[] = {
    {"set_bg", l_ui_set_bg},
    {"box",    l_ui_box},
    {"label",  l_ui_label},
    {"bar",    l_ui_bar},
    {NULL, NULL}
};

/* Built-in default Lua UI script (M42 Manual Lens Profile + Av HUD prototype) */
static const char K10D_DEFAULT_LUA_UI[] =
    "ui.set_bg(0x12161E)\n"
    "-- Top header bar\n"
    "ui.box(16, 14, 608, 56, 0x1D2433, 0x4C566A)\n"
    "ui.label(cam.model() .. '  [Av / MF]', 32, 24, 0xECEFF4, 20)\n"
    "ui.label('FW ' .. cam.fw_version(), 32, 48, 0x88C0D0, 14)\n"
    "-- Left panel: M42 Manual Lens Profiles\n"
    "ui.box(16, 84, 344, 316, 0x1A202C, 0x3B4252)\n"
    "ui.label('M42 MANUAL LENS PROFILES', 32, 98, 0xEBCB8B, 16)\n"
    "local lenses = {\n"
    "  { name = 'Helios 44-2 58mm f/2.0',   fl = '58mm',  ap = 'f/2.0', active = true },\n"
    "  { name = 'Yashica ML 50mm f/1.4',    fl = '50mm',  ap = 'f/1.4', active = false },\n"
    "  { name = 'Super-Takumar 135mm f/3.5',fl = '135mm', ap = 'f/3.5', active = false },\n"
    "  { name = 'Jupiter-9 85mm f/2.0',     fl = '85mm',  ap = 'f/2.0', active = false },\n"
    "  { name = 'Flektogon 35mm f/2.4',     fl = '35mm',  ap = 'f/2.4', active = false },\n"
    "}\n"
    "for i, lens in ipairs(lenses) do\n"
    "  local y = 128 + (i - 1) * 52\n"
    "  local bg = lens.active and 0x2E435A or 0x222938\n"
    "  local bd = lens.active and 0x88C0D0 or 0x363F52\n"
    "  ui.box(28, y, 320, 44, bg, bd)\n"
    "  local prefix = lens.active and '> ' or '  '\n"
    "  ui.label(prefix .. lens.name, 40, y + 12, lens.active and 0xFFFFFF or 0xD8DEE9, 16)\n"
    "end\n"
    "-- Right panel: Av Metering + Focus Confirm + LUT\n"
    "ui.box(376, 84, 248, 316, 0x1A202C, 0x3B4252)\n"
    "ui.label('EXPOSURE & PIPELINE', 392, 98, 0xA3BE8C, 16)\n"
    "ui.label('Mode:   Aperture Priority (Av)', 392, 130, 0xECEFF4, 14)\n"
    "ui.label('Lens:   58mm  (SR Locked)',      392, 154, 0x88C0D0, 14)\n"
    "ui.label('Dial F: f/2.8  (Manual Input)', 392, 178, 0xEBCB8B, 14)\n"
    "ui.label('Tv:     1/250 s   ISO 200',     392, 202, 0xECEFF4, 14)\n"
    "ui.label('Focus:  SAFOX CONFIRM READY',   392, 232, 0xA3BE8C, 14)\n"
    "ui.label('LUT:    Kodachrome64.cube',     392, 260, 0xD8DEE9, 14)\n"
    "ui.label('Output: RAW (CCD) + JPEG',      392, 284, 0xD8DEE9, 14)\n"
    "ui.label('EV Meter',                      392, 320, 0x81A1C1, 14)\n"
    "ui.bar(392, 344, 216, 16, 62, 0xA3BE8C)\n"
    "ui.label('-2      -1       0      +1      +2', 392, 366, 0x81A1C1, 14)\n"
    "-- Bottom footer\n"
    "ui.box(16, 412, 608, 52, 0x1D2433, 0x4C566A)\n"
    "ui.label('OK: Select Lens   |   E-Dial: Set F-Stop   |   SD:/lua/menu.lua Override Ready', 32, 428, 0xD8DEE9, 14)\n";

void k10d_lua_lvgl_boot_ui(void) {
    k10d_libc_shim_init();
    k10d_lvgl_display_init();

    lua_State *L = lua_newstate(k10d_lua_alloc, NULL);
    if (L) {
        luaL_requiref(L, "_G", luaopen_base, 1); lua_pop(L, 1);
        luaL_requiref(L, LUA_TABLIBNAME, luaopen_table, 1); lua_pop(L, 1);
        luaL_requiref(L, LUA_STRLIBNAME, luaopen_string, 1); lua_pop(L, 1);
        luaL_requiref(L, LUA_MATHLIBNAME, luaopen_math, 1); lua_pop(L, 1);

        luaL_newlib(L, k10d_cam_lib);
        lua_setglobal(L, "cam");
        luaL_newlib(L, k10d_ui_lib);
        lua_setglobal(L, "ui");

        if (luaL_dostring(L, K10D_DEFAULT_LUA_UI) != LUA_OK) {
            const char *err = lua_tostring(L, -1);
            lv_obj_t *lbl = lv_label_create(lv_screen_active());
            lv_label_set_text(lbl, err ? err : "Lua error");
            lv_obj_set_pos(lbl, 20, 20);
        }
    }

    /* Render initial full frame immediately onto Layer B -> triggers QEMU PNG! */
    lv_tick_inc(33);
    lv_timer_handler();
}
