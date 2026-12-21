/*
 * Pentax K10D PUC Lua 5.4 + LVGL 9.2 Interactive UI Engine (custom/lvgl-lua-poc).
 *
 * Runs as a dedicated REALOS RTOS task alongside K10D core subsystems (CPUCOM, SDFS,
 * CameraSettingsStore, Display/OSD).
 *
 * Default built-in UI replicates the authentic Pentax K10D menus first:
 *   - 4-tab Main Menu (Rec Mode / Playback / Set-up / Custom Setting)
 *   - Shooting Info status screen (toggle with MENU / INFO)
 *   - Live CameraSettingsStore reads/writes (setting_get / setting_set)
 *   - Live Companion CPU button & e-dial input (CpucomStatusChannel Packet 'A')
 *   - SD:/LUA/MENU.LUA ("C:\\LUA\\MENU.LUA") override with lua_pcall fallback
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#include "lvgl.h"

/* K10D cleaned hardware / RTOS / SDFS / CPUCOM / Settings APIs */
extern void          k10d_libc_shim_init(void);
extern lv_display_t *k10d_lvgl_display_init(void);
extern void         *heap_alloc(void *size);
extern int           __trap_allocate_kernel_task_slot_1000dac0(void *tcb);
extern int           __trap_check_task_state_transition(int task_id, uint32_t exinf);
extern uint32_t      check_kernel_call_success_10459fea(uint32_t ms); /* REALOS dly_tsk(ms) */

/* CameraModelInfo (cleaned) */
extern char         *camera_model_info_get_model_name(uint32_t unused);
extern uint16_t      camera_model_info_get_fw_major(void);

/* CameraSettingsMgr + CameraSettingsStore (cleaned) */
extern uint32_t      camera_settings_mgr_get_instance(void);
extern bool          camera_settings_store_is_dirty(void *store);
extern void          settings_refresh_working_copy(void *store);
extern uint32_t      setting_get(void *store, int id);
extern void          setting_set(void *store, int id, uint32_t val);

/* CpucomChannelMgr + CpucomStatusChannel + CpucomButtonStatus (cleaned) */
extern uint32_t      cpucom_channel_mgr_get_instance(void);
extern void          cpucom_status_get_pkt_a(void *status_ch, void *dst_pkt);
extern void         *cpucom_button_status_new(void *self);

/* MediaRootMgr + SDFS + SdFileInfo (cleaned) */
extern void         *media_root_mgr_get_instance(void);
extern void         *sd_file_info_new(void *self);
extern void          sd_file_info_delete(void *self, uint32_t flags);
extern int           sdfs_locked_mount(void *sd_fs, const void *drive);
extern int           sdfs_locked_is_mounted(void *sd_fs, const void *drive);
extern int           sdfs_locked_stat(void *sd_fs, const void *path, void *info_out);

typedef struct {
    int16_t adj;
    int16_t pad;
    int (*fn)();
} k10d_vtbl_entry;

/* Minimal ABI-matched views of K10D structs (verified by _Static_assert in cpu/include/) */
typedef struct {
    uint32_t vtable;
    uint8_t  data[9];
    uint8_t  pad[3];
} k10d_btn_pkt_t;

typedef struct {
    char     name[13];
    uint8_t  attr;
    uint8_t  pad[2];
    uint32_t file_size;
    uint16_t mtime[4];
    uint32_t vtable;
} k10d_sd_info_t;

/* Track previous active-low button bytes + dial counters in custom SDRAM .bss */
static uint8_t g_prev_btn[9];
static uint8_t g_btn_inited;
static uint8_t g_sd_mount_tried;
static char    g_sd_override_status[64];

static void *get_settings_store(void) {
    uint32_t mgr = camera_settings_mgr_get_instance();
    if (!mgr) return NULL;
    void *store = *(void **)(uintptr_t)(mgr + 0x04U); /* stores[0] */
    if (store && camera_settings_store_is_dirty(store)) {
        settings_refresh_working_copy(store);
    }
    return store;
}

static void *get_status_channel(void) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    if (!mgr) return NULL;
    return *(void **)(uintptr_t)(mgr + 0x1cU); /* CpucomChannelMgr::status_ch */
}

static void *get_sdfs(void) {
    uint8_t *media = (uint8_t *)media_root_mgr_get_instance();
    if (!media) return NULL;
    return *(void **)(uintptr_t)(media + 0x0cU);
}

static int k10d_sdfs_open(void *sd_fs, const char *path, int mode, uint32_t *handle_out) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)sd_fs;
    return vt[5].fn((uint8_t *)sd_fs + vt[5].adj, path, mode, handle_out);
}
static void k10d_sdfs_close(void *sd_fs, uint32_t handle) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)sd_fs;
    vt[6].fn((uint8_t *)sd_fs + vt[6].adj, handle);
}
static int k10d_sdfs_read(void *sd_fs, uint32_t handle, void *buf, uint32_t size) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)sd_fs;
    return vt[7].fn((uint8_t *)sd_fs + vt[7].adj, handle, buf, size);
}

static char *read_sd_text_file(const char *path, size_t *out_len) {
    if (out_len) *out_len = 0;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return NULL;
    if (!g_sd_mount_tried) {
        g_sd_mount_tried = 1;
        /* sdfs_driver_mount checks drive_mount_table_is_mounted internally; call directly like fw_updater.c:191 */
        (void)sdfs_locked_mount(sd_fs, "C");
    }

    k10d_sd_info_t info;
    memset(&info, 0, sizeof(info));
    sd_file_info_new(&info);
    int st = sdfs_locked_stat(sd_fs, path, &info);
    uint32_t fsz = info.file_size;
    sd_file_info_delete(&info, 2U);

    if (st == 0 || fsz == 0 || fsz > 65536U) return NULL;

    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) return NULL;

    char *buf = (char *)malloc(fsz + 1U);
    if (!buf) {
        k10d_sdfs_close(sd_fs, handle);
        return NULL;
    }
    int ok = k10d_sdfs_read(sd_fs, handle, buf, fsz);
    k10d_sdfs_close(sd_fs, handle);
    if (ok == 0) {
        free(buf);
        return NULL;
    }
    buf[fsz] = '\0';
    if (out_len) *out_len = (size_t)fsz;
    return buf;
}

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
    snprintf(buf, sizeof(buf), "%u.%02u", (unsigned)(ver >> 8), (unsigned)(ver & 0xff));
    lua_pushstring(L, buf);
    return 1;
}

static int l_cam_override_status(lua_State *L) {
    lua_pushstring(L, g_sd_override_status[0] ? g_sd_override_status : "ROM Default (C:\\LUA\\MENU.LUA not found)");
    return 1;
}

static int l_cam_setting_get(lua_State *L) {
    int id = (int)luaL_checkinteger(L, 1);
    void *store = get_settings_store();
    if (!store) {
        lua_pushinteger(L, 0);
        return 1;
    }
    lua_pushinteger(L, (lua_Integer)setting_get(store, id));
    return 1;
}

static int l_cam_setting_set(lua_State *L) {
    int id = (int)luaL_checkinteger(L, 1);
    uint32_t val = (uint32_t)luaL_checkinteger(L, 2);
    void *store = get_settings_store();
    if (store) {
        setting_set(store, id, val);
    }
    return 0;
}

static int l_cam_read_sd_file(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    size_t len = 0;
    char *data = read_sd_text_file(path, &len);
    if (!data) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushlstring(L, data, len);
    free(data);
    return 1;
}

static int l_cam_sleep(lua_State *L) {
    uint32_t ms = (uint32_t)luaL_optinteger(L, 1, 20);
    if (ms < 1U) ms = 1U;
    check_kernel_call_success_10459fea(ms);
    return 0;
}

/*
 * Poll live Companion CPU Packet 'A' (CpucomButtonStatus).
 * Hardware active-low bit map (verified in qemu-frn/hw/frn/k10d_display.c & key_record.c):
 *   byte 3: 0x01=RIGHT, 0x02=LEFT, 0x04=DOWN, 0x08=UP, 0x10=OK(RET), 0x80=MENU(M)
 *   byte 0: 0x01=SWS(shutter half)
 *   byte 2: 0x10=INFO, 0x20=DISP, 0x02=GREEN
 *   byte 5: 0x01=RAW, 0x04=SR, 0x08=FN, 0x40=ERASE
 *   byte 7: front e-dial signed int8 delta
 *   byte 8: rear  e-dial signed int8 delta
 */
static int l_cam_poll_input(lua_State *L) {
    void *st = get_status_channel();
    if (!st) {
        lua_pushnil(L);
        return 1;
    }
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    cpucom_status_get_pkt_a(st, &pkt);

    /* Ignore all-zero uninitialized packets before first Companion CPU handshake */
    uint8_t any_nz = 0;
    for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
    if (any_nz == 0) {
        lua_pushnil(L);
        return 1;
    }

    if (!g_btn_inited) {
        memcpy(g_prev_btn, pkt.data, 9);
        g_btn_inited = 1;
        lua_pushnil(L);
        return 1;
    }

    /* Newly pressed (active-low: was 1, now 0) */
    uint8_t press0 = (uint8_t)(g_prev_btn[0] & (uint8_t)~pkt.data[0]);
    uint8_t press2 = (uint8_t)(g_prev_btn[2] & (uint8_t)~pkt.data[2]);
    uint8_t press3 = (uint8_t)(g_prev_btn[3] & (uint8_t)~pkt.data[3]);
    uint8_t press5 = (uint8_t)(g_prev_btn[5] & (uint8_t)~pkt.data[5]);
    int8_t  fdial  = (int8_t)((int8_t)pkt.data[7] - (int8_t)g_prev_btn[7]);
    int8_t  rdial  = (int8_t)((int8_t)pkt.data[8] - (int8_t)g_prev_btn[8]);
    memcpy(g_prev_btn, pkt.data, 9);

    if ((press0 | press2 | press3 | press5) == 0 && fdial == 0 && rdial == 0) {
        lua_pushnil(L);
        return 1;
    }

    lua_newtable(L);
    if (press3 & 0x08) { lua_pushboolean(L, 1); lua_setfield(L, -2, "up"); }
    if (press3 & 0x04) { lua_pushboolean(L, 1); lua_setfield(L, -2, "down"); }
    if (press3 & 0x02) { lua_pushboolean(L, 1); lua_setfield(L, -2, "left"); }
    if (press3 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "right"); }
    if (press3 & 0x10) { lua_pushboolean(L, 1); lua_setfield(L, -2, "ok"); }
    if (press3 & 0x80) { lua_pushboolean(L, 1); lua_setfield(L, -2, "menu"); }
    if (press2 & 0x10) { lua_pushboolean(L, 1); lua_setfield(L, -2, "info"); }
    if (press2 & 0x02) { lua_pushboolean(L, 1); lua_setfield(L, -2, "green"); }
    if (press5 & 0x08) { lua_pushboolean(L, 1); lua_setfield(L, -2, "fn"); }
    if (press5 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "raw"); }
    if (press5 & 0x04) { lua_pushboolean(L, 1); lua_setfield(L, -2, "sr"); }
    if (press0 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "shutter_half"); }
    if (fdial != 0)    { lua_pushinteger(L, fdial); lua_setfield(L, -2, "front_dial"); }
    if (rdial != 0)    { lua_pushinteger(L, rdial); lua_setfield(L, -2, "rear_dial"); }
    return 1;
}

/* ---- `ui` Lua module (thin LVGL 9.2 bindings) ---- */
static int l_ui_clear(lua_State *L) {
    (void)L;
    lv_obj_clean(lv_screen_active());
    return 0;
}

static int l_ui_set_bg(lua_State *L) {
    uint32_t rgb = (uint32_t)luaL_checkinteger(L, 1);
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(rgb), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(scr, 0, 0);
    return 0;
}

static int l_ui_box(lua_State *L) {
    int32_t x = (int32_t)luaL_checkinteger(L, 1);
    int32_t y = (int32_t)luaL_checkinteger(L, 2);
    int32_t w = (int32_t)luaL_checkinteger(L, 3);
    int32_t h = (int32_t)luaL_checkinteger(L, 4);
    uint32_t bg = (uint32_t)luaL_optinteger(L, 5, 0x1e222a);
    uint32_t border = (uint32_t)luaL_optinteger(L, 6, 0x3b4252);
    int32_t rad = (int32_t)luaL_optinteger(L, 7, 6);
    int32_t bw  = (int32_t)luaL_optinteger(L, 8, 2);
    lv_obj_t *obj = lv_obj_create(lv_screen_active());
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
    lv_obj_set_style_border_width(obj, bw, 0);
    lv_obj_set_style_radius(obj, rad, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);
    lua_pushlightuserdata(L, obj);
    return 1;
}

static int l_ui_label(lua_State *L) {
    const char *txt = luaL_checkstring(L, 1);
    int32_t x = (int32_t)luaL_checkinteger(L, 2);
    int32_t y = (int32_t)luaL_checkinteger(L, 3);
    uint32_t color = (uint32_t)luaL_optinteger(L, 4, 0xF0F0F0);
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
    uint32_t col = (uint32_t)luaL_optinteger(L, 6, 0xF5A623);
    lv_obj_t *bar = lv_bar_create(lv_screen_active());
    lv_obj_set_pos(bar, x, y);
    lv_obj_set_size(bar, w, h);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(bar, lv_color_hex(0x2A2D34), LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(col), LV_PART_INDICATOR);
    lua_pushlightuserdata(L, bar);
    return 1;
}

static int l_ui_render(lua_State *L) {
    (void)L;
    /* Full-screen invalidate guarantees all 30 bands draw cleanly into the new double buffer */
    lv_obj_invalidate(lv_screen_active());
    lv_tick_inc(33);
    lv_timer_handler();
    return 0;
}

static const luaL_Reg k10d_cam_lib[] = {
    {"model",           l_cam_model},
    {"fw_version",      l_cam_fw_version},
    {"override_status", l_cam_override_status},
    {"setting_get",     l_cam_setting_get},
    {"setting_set",     l_cam_setting_set},
    {"read_sd_file",    l_cam_read_sd_file},
    {"poll_input",      l_cam_poll_input},
    {"sleep",           l_cam_sleep},
    {NULL, NULL}
};

static const luaL_Reg k10d_ui_lib[] = {
    {"clear",  l_ui_clear},
    {"set_bg", l_ui_set_bg},
    {"box",    l_ui_box},
    {"label",  l_ui_label},
    {"bar",    l_ui_bar},
    {"render", l_ui_render},
    {NULL, NULL}
};

/*
 * Built-in ROM Lua UI replicating the authentic Pentax K10D stock menus:
 *   - 4-tab Main Menu: Rec Mode | Playback | Set-up | Custom Setting
 *   - Shooting Info screen (toggle with MENU / INFO)
 *   - Wired to live CameraSettingsStore + live K10D keypad & e-dials!
 */
static const char K10D_STOCK_MENUS_LUA[] =
"local screen = 'menu'\n"
"local tab_idx = 1\n"
"local row_idx = 1\n"
"\n"
"local tabs = {\n"
"  {\n"
"    name = 'Rec Mode', short = 'REC', accent = 0xD93829,\n"
"    items = {\n"
"      { name = 'File Format',         vals = {'JPEG', 'RAW', 'RAW+JPEG'}, idx = 3 },\n"
"      { name = 'RAW File Format',     vals = {'PEF', 'DNG'}, idx = 2 },\n"
"      { name = 'Recorded Pixels',     vals = {'10M (3872x2592)', '6M', '2M'}, idx = 1 },\n"
"      { name = 'Quality Level',       vals = {'*** Best', '** Better', '* Good'}, idx = 1 },\n"
"      { name = 'Color Space',         vals = {'sRGB', 'AdobeRGB'}, idx = 1 },\n"
"      { name = 'Image Tone',          vals = {'Bright', 'Natural'}, idx = 2 },\n"
"      { name = 'Digital Preview',     vals = {'Optical', 'Digital'}, idx = 2 },\n"
"    }\n"
"  },\n"
"  {\n"
"    name = 'Playback', short = 'PLAY', accent = 0x2E8B57,\n"
"    items = {\n"
"      { name = 'Instant Review',      vals = {'Off', '1 sec', '3 sec', '5 sec'}, idx = 3 },\n"
"      { name = 'Histogram Display',   vals = {'Off', 'Brightness', 'RGB'}, idx = 2 },\n"
"      { name = 'Bright/Dark Area',    vals = {'Off', 'On'}, idx = 2 },\n"
"      { name = 'Auto Image Rotation', vals = {'Off', 'On'}, idx = 2 },\n"
"      { name = 'Slideshow Interval',  vals = {'3 sec', '5 sec', '10 sec'}, idx = 1 },\n"
"      { name = 'Quick Zoom',          vals = {'Off', '4x', '8x', '12x'}, idx = 2 },\n"
"    }\n"
"  },\n"
"  {\n"
"    name = 'Set-up', short = 'SETUP', accent = 0xD49B2A,\n"
"    items = {\n"
"      { name = 'LCD Brightness',      sid = 0x98, vals = {'-3','-2','-1','0','+1','+2','+3'}, idx = 4, offset = 4 },\n"
"      { name = 'Language',            vals = {'English','Deutsch','Francais','Japanese'}, idx = 1 },\n"
"      { name = 'Video Out',           sid = 0xaa, vals = {'NTSC', 'PAL'}, idx = 1 },\n"
"      { name = 'Text Size',           vals = {'Standard', 'Large'}, idx = 1 },\n"
"      { name = 'Beep',                vals = {'Off', 'On'}, idx = 2 },\n"
"      { name = 'Auto Power Off',      vals = {'1 min', '3 min', '5 min', 'Off'}, idx = 2 },\n"
"      { name = 'Format SD Card',      vals = {'Ready'}, idx = 1 },\n"
"    }\n"
"  },\n"
"  {\n"
"    name = 'Custom Setting', short = 'CUSTOM', accent = 0x3A7BD5,\n"
"    items = {\n"
"      { name = 'EV Steps',            vals = {'1/2 EV', '1/3 EV'}, idx = 2 },\n"
"      { name = 'Sensitivity Steps',   vals = {'1 EV', 'As EV Steps'}, idx = 2 },\n"
"      { name = 'Using Aperture Ring', vals = {'Prohibited', 'Permitted'}, idx = 2 },\n"
"      { name = 'Focus Confirm (MF)',  vals = {'Off', 'On (SAFOX)'}, idx = 2 },\n"
"      { name = 'Catch-in Focus',      vals = {'Off', 'On'}, idx = 1 },\n"
"      { name = 'SR Focal Length',     vals = {'35mm','50mm','58mm','85mm','135mm'}, idx = 3 },\n"
"      { name = 'E-Dial in Av Mode',   vals = {'Av / EV Comp', 'Av / ISO'}, idx = 1 },\n"
"    }\n"
"  }\n"
"}\n"
"\n"
"local function get_item_idx(it)\n"
"  if it.sid then\n"
"    local raw = cam.setting_get(it.sid)\n"
"    local v = (raw - (it.offset or 0)) + 1\n"
"    if v >= 1 and v <= #it.vals then return v end\n"
"  end\n"
"  return it.idx\n"
"end\n"
"\n"
"local function step_item(it, delta)\n"
"  local n = #it.vals\n"
"  local cur = get_item_idx(it)\n"
"  local nxt = ((cur - 1 + delta) % n) + 1\n"
"  it.idx = nxt\n"
"  if it.sid then\n"
"    cam.setting_set(it.sid, (nxt - 1) + (it.offset or 0))\n"
"  end\n"
"end\n"
"\n"
"local function draw_menu()\n"
"  ui.clear()\n"
"  ui.set_bg(0x101216)\n"
"  local t = tabs[tab_idx]\n"
"  -- Top K10D 4-tab bar\n"
"  for i, tb in ipairs(tabs) do\n"
"    local x = 14 + (i - 1) * 154\n"
"    local active = (i == tab_idx)\n"
"    local bg = active and tb.accent or 0x22262E\n"
"    local bd = active and 0xFFFFFF or 0x3A404D\n"
"    ui.box(x, 12, 148, 44, bg, bd, 6, active and 2 or 1)\n"
"    ui.label(tb.name, x + 12, 24, active and 0xFFFFFF or 0xB8C0CC, 16)\n"
"  end\n"
"  -- Main menu body panel\n"
"  ui.box(14, 62, 612, 356, 0x181B22, t.accent, 6, 2)\n"
"  for i, it in ipairs(t.items) do\n"
"    local y = 74 + (i - 1) * 48\n"
"    local sel = (i == row_idx)\n"
"    local bg = sel and 0xC97A10 or ((i % 2 == 0) and 0x1D212A or 0x181B22)\n"
"    local bd = sel and 0xFFD27D or 0x2A303C\n"
"    ui.box(24, y, 592, 42, bg, bd, 5, sel and 2 or 1)\n"
"    ui.label(it.name, 38, y + 11, sel and 0x101216 or 0xECEFF4, 16)\n"
"    local val = it.vals[get_item_idx(it)] or '?'\n"
"    local vtxt = sel and ('< ' .. val .. ' >') or val\n"
"    ui.label(vtxt, 382, y + 11, sel and 0xFFFFFF or 0xF5C76B, 16)\n"
"  end\n"
"  -- Bottom Pentax K10D key legend bar\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label(cam.model() .. ' FW ' .. cam.fw_version() .. '  |  L/R: Tab   U/D: Select   OK: Change   MENU: Info', 26, 438, 0xD0D7E2, 14)\n"
"  ui.render()\n"
"end\n"
"\n"
"local function draw_info()\n"
"  ui.clear()\n"
"  ui.set_bg(0x0D1117)\n"
"  ui.box(14, 14, 612, 54, 0x1A202C, 0xD49B2A, 6, 2)\n"
"  ui.label(cam.model() .. '   SHOOTING INFO   [Av]', 28, 28, 0xFFFFFF, 20)\n"
"  ui.label('FW ' .. cam.fw_version() .. ' Lua/LVGL', 440, 32, 0xF5C76B, 14)\n"
"  -- Exposure readout block\n"
"  ui.box(14, 78, 360, 178, 0x161B24, 0x3A404D, 6, 2)\n"
"  ui.label('1/250', 34, 96, 0xFFFFFF, 20)\n"
"  ui.label('F 2.8', 150, 96, 0xF5C76B, 20)\n"
"  ui.label('ISO 200', 260, 96, 0x88C0D0, 20)\n"
"  ui.label('EV Comp  0.0', 34, 142, 0xB8C0CC, 16)\n"
"  ui.bar(34, 170, 316, 18, 50, 0xF5A623)\n"
"  ui.label('-2      -1       0      +1      +2', 34, 196, 0x9AA5B4, 14)\n"
"  ui.label('Focus: MF  (SAFOX Confirm Ready)', 34, 224, 0x7ED321, 14)\n"
"  -- Status badges right column\n"
"  ui.box(386, 78, 240, 178, 0x161B24, 0x3A404D, 6, 2)\n"
"  local ff = tabs[1].items[1].vals[get_item_idx(tabs[1].items[1])]\n"
"  local cs = tabs[1].items[5].vals[get_item_idx(tabs[1].items[5])]\n"
"  local fl = tabs[4].items[6].vals[get_item_idx(tabs[4].items[6])]\n"
"  local ap = tabs[4].items[3].vals[get_item_idx(tabs[4].items[3])]\n"
"  ui.label('Format:  ' .. ff, 402, 96, 0xECEFF4, 16)\n"
"  ui.label('Color:   ' .. cs, 402, 126, 0xECEFF4, 16)\n"
"  ui.label('SR Lens: ' .. fl, 402, 156, 0x88C0D0, 16)\n"
"  ui.label('Ap Ring: ' .. ap, 402, 186, 0xF5C76B, 14)\n"
"  ui.label('Meter:   Center-Weighted', 402, 214, 0xD0D7E2, 14)\n"
"  -- Bottom quick status strip\n"
"  ui.box(14, 268, 612, 148, 0x161B24, 0x3A404D, 6, 1)\n"
"  ui.label('SD Override: ' .. cam.override_status(), 28, 286, 0x88C0D0, 14)\n"
"  ui.label('LCD Brightness Setting (0x98): ' .. tostring(cam.setting_get(0x98)), 28, 316, 0xECEFF4, 16)\n"
"  ui.label('Video Out Setting      (0xAA): ' .. tostring(cam.setting_get(0xaa)), 28, 346, 0xECEFF4, 16)\n"
"  ui.label('Press MENU to return to 4-Tab Pentax K10D Main Menu', 28, 382, 0xF5C76B, 14)\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('MENU: Main Menu   |   INFO: Toggle Info   |   E-Dial: Adjust', 26, 438, 0xD0D7E2, 14)\n"
"  ui.render()\n"
"end\n"
"\n"
"function on_draw()\n"
"  if screen == 'info' then draw_info() else draw_menu() end\n"
"end\n"
"\n"
"function on_input(ev)\n"
"  if ev.menu or ev.info then\n"
"    screen = (screen == 'menu') and 'info' or 'menu'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if screen ~= 'menu' then return end\n"
"  local items = tabs[tab_idx].items\n"
"  if ev.down or (ev.rear_dial and ev.rear_dial > 0) then\n"
"    row_idx = (row_idx % #items) + 1\n"
"    on_draw()\n"
"  elseif ev.up or (ev.rear_dial and ev.rear_dial < 0) then\n"
"    row_idx = ((row_idx - 2) % #items) + 1\n"
"    on_draw()\n"
"  elseif ev.right then\n"
"    tab_idx = (tab_idx % #tabs) + 1\n"
"    row_idx = 1\n"
"    on_draw()\n"
"  elseif ev.left then\n"
"    tab_idx = ((tab_idx - 2) % #tabs) + 1\n"
"    row_idx = 1\n"
"    on_draw()\n"
"  elseif ev.ok or (ev.front_dial and ev.front_dial ~= 0) then\n"
"    local d = (ev.front_dial and ev.front_dial < 0) and -1 or 1\n"
"    step_item(items[row_idx], d)\n"
"    on_draw()\n"
"  end\n"
"end\n"
"\n"
"on_draw()\n";

static char *read_sd_override_script(size_t *out_len, const char **used_path) {
    static const char *const paths[2] = { "C:\\LUA\\MENU.LUA", "C:\\MENU.LUA" };
    for (int i = 0; i < 2; i++) {
        char *src = read_sd_text_file(paths[i], out_len);
        if (src && *out_len > 0) {
            if (used_path) *used_path = paths[i];
            return src;
        }
        if (src) free(src);
    }
    return NULL;
}

static void k10d_lua_ui_task_entry(uint32_t exinf) {
    (void)exinf;

    k10d_lvgl_display_init();

    lua_State *L = lua_newstate(k10d_lua_alloc, NULL);
    if (!L) {
        for (;;) { check_kernel_call_success_10459fea(100); }
    }

    luaL_requiref(L, "_G", luaopen_base, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_TABLIBNAME, luaopen_table, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_STRLIBNAME, luaopen_string, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_MATHLIBNAME, luaopen_math, 1); lua_pop(L, 1);

    luaL_newlib(L, k10d_cam_lib);
    lua_setglobal(L, "cam");
    luaL_newlib(L, k10d_ui_lib);
    lua_setglobal(L, "ui");

    /* Try SD:/LUA/MENU.LUA or SD:/MENU.LUA override (with automatic lua_pcall fallback to built-in UI) */
    int loaded_sd = 0;
    int sd_probe_tries = 0;
    {
        size_t sd_len = 0;
        const char *sd_path = NULL;
        char *sd_src = read_sd_override_script(&sd_len, &sd_path);
        if (sd_src && sd_len > 0) {
            if (luaL_loadbuffer(L, sd_src, sd_len, sd_path) == LUA_OK &&
                lua_pcall(L, 0, 0, 0) == LUA_OK) {
                snprintf(g_sd_override_status, sizeof(g_sd_override_status), "ACTIVE (%s, %u B)", sd_path, (unsigned)sd_len);
                loaded_sd = 1;
            } else {
                const char *err = lua_tostring(L, -1);
                snprintf(g_sd_override_status, sizeof(g_sd_override_status), "SD ERR -> ROM fallback: %.30s", err ? err : "lua");
                lua_pop(L, 1);
                sd_probe_tries = 100; /* don't retry a broken script */
            }
            free(sd_src);
        }
    }

    if (!loaded_sd) {
        if (luaL_dostring(L, K10D_STOCK_MENUS_LUA) != LUA_OK) {
            const char *err = lua_tostring(L, -1);
            lv_obj_clean(lv_screen_active());
            lv_obj_t *lbl = lv_label_create(lv_screen_active());
            lv_label_set_text(lbl, err ? err : "Lua error");
            lv_obj_set_pos(lbl, 20, 20);
            lv_obj_invalidate(lv_screen_active());
            lv_tick_inc(33);
            lv_timer_handler();
            lua_pop(L, 1);
        }
    }

    /* Live interactive RTOS event loop: poll Companion CPU Packet 'A' at ~200 Hz (5 ms) */
    for (;;) {
        check_kernel_call_success_10459fea(5);
        /* Hot-load C:\LUA\MENU.LUA or C:\MENU.LUA once SD card finishes mounting after boot */
        if (!loaded_sd && sd_probe_tries < 60) {
            sd_probe_tries++;
            if ((sd_probe_tries & 3) == 0) {
                size_t sd_len = 0;
                const char *sd_path = NULL;
                char *sd_src = read_sd_override_script(&sd_len, &sd_path);
                if (sd_src && sd_len > 0) {
                    if (luaL_loadbuffer(L, sd_src, sd_len, sd_path) == LUA_OK &&
                        lua_pcall(L, 0, 0, 0) == LUA_OK) {
                        snprintf(g_sd_override_status, sizeof(g_sd_override_status), "ACTIVE (%s, %u B)", sd_path, (unsigned)sd_len);
                        loaded_sd = 1;
                    } else {
                        const char *err = lua_tostring(L, -1);
                        snprintf(g_sd_override_status, sizeof(g_sd_override_status), "SD ERR -> ROM fallback: %.30s", err ? err : "lua");
                        lua_pop(L, 1);
                        sd_probe_tries = 100;
                    }
                    free(sd_src);
                }
            }
        }
        lua_getglobal(L, "on_input");
        if (lua_isfunction(L, -1)) {
            l_cam_poll_input(L);
            if (lua_istable(L, -1)) {
                if (lua_pcall(L, 1, 0, 0) != LUA_OK) {
                    lua_pop(L, 1);
                }
            } else {
                lua_pop(L, 2); /* pop nil + function */
            }
        } else {
            lua_pop(L, 1);
        }
    }
}

/* Called from app_main_boot_mgr_launch_app_subsystems() under #ifdef K10D_CUSTOM_LVGL_LUA */
void k10d_lua_lvgl_boot_ui(void) {
    k10d_libc_shim_init();

    const uint32_t stk_size = 32768U;
    uint32_t *stk = (uint32_t *)heap_alloc((void *)(uintptr_t)stk_size);
    if (!stk) return;
    *stk = 0x5aa55aa5U;

    struct {
        uint32_t attr;
        uint32_t exinf;
        uint32_t task_fn;
        uint32_t prio_hi16;
        uint32_t stksz;
        uint32_t stk;
    } tcb;

    tcb.attr      = 0U;
    tcb.exinf     = 0U;
    tcb.task_fn   = (uint32_t)(uintptr_t)k10d_lua_ui_task_entry;
    tcb.prio_hi16 = 24U << 16; /* UI priority (big-endian lduh) */
    tcb.stksz     = stk_size;
    tcb.stk       = (uint32_t)(uintptr_t)stk;

    int tid = __trap_allocate_kernel_task_slot_1000dac0(&tcb.attr);
    if (tid > 0) {
        __trap_check_task_state_transition((int)(short)tid, 0U);
    }
}
