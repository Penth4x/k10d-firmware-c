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
#include "k10d_usb.h"

/* K10D cleaned hardware / RTOS / SDFS / CPUCOM / Settings APIs */
extern void          k10d_libc_shim_init(void);
extern void          k10d_heap_get_stats(uint32_t *cur, uint32_t *peak,
                                         uint32_t *allocs, uint32_t *frees,
                                         uint32_t *bss_bytes);
extern lv_display_t *k10d_lvgl_display_init(void);
extern void          k10d_lvgl_mark_full_redraw(void);
extern void         *heap_alloc(void *size);
extern void         *get_system_heap(void); /* RtosHeapPool * (cpu/include/rtos_heap_pool.h) */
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

/* CpucomChannelMgr + CpucomStatusChannel + CpucomButtonStatus/BodyStatus/SrStatus/AeInfo/AfInfo (cleaned) */
extern uint32_t      cpucom_channel_mgr_get_instance(void);
extern void          cpucom_status_get_pkt_a(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_b(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_c(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_d(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_r(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_y(void *status_ch, void *dst_pkt);
extern void         *cpucom_button_status_new(void *self);
extern void         *cpucom_body_status_new(void *self);
extern uint8_t       cpucom_body_status_get_mode(void *self);
extern void         *cpucom_sr_status_new(void *self);
extern void         *cpucom_ae_info_new(void *self);
extern uint8_t       cpucom_ae_get_tvd(void *self);
extern uint8_t       cpucom_ae_get_avd(void *self);
extern uint8_t       cpucom_ae_get_svd(void *self);
extern uint8_t       cpucom_ae_get_xvd(void *self);
extern uint8_t       cpucom_ae_get_aeb_xvd(void *self);
extern void         *cpucom_af_info_new(void *self);
extern int           cpucom_af_info_get_field(void *self, int field_idx);
extern void         *cpucom_af_pint_pkt_new(void *self);
extern int           cpucom_af_pint_pkt_get_field(void *self, int index);
extern void         *cpucom_pint_shift_pkt_new(void *self);
extern int           cpucom_pint_shift_pkt_get_field(void *self);
extern uint8_t       cpucom_sr_status_get_field(void *self, int field_idx);
extern bool          cpucom_sr_status_has_field(void *self, int field_idx);
extern void          cpucom_status_get_pkt_w(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_gi(void *status_ch, void *dst_pkt);
extern int           cpucom_lens_info_get_field(void *self, int field_idx);
extern void         *cpucom_strobe_info_new(void *self);
extern int           cpucom_strobe_info_get_field(void *self, int field_idx);

/* CalendarDate + EvDisplayMapping (cleaned & unit-tested in Stage 2) */
extern void          calendar_date_new(void *date, uint32_t year, uint32_t month, uint32_t day,
                                       uint8_t weekday, uint8_t hour, uint8_t minute, uint8_t second);
extern uint8_t       calendar_days_in_month(void *self, unsigned int year, int month);
extern uint32_t      calendar_is_leap_year(void *self, unsigned int year);
extern uint32_t      ev_map_code_to_value(uint32_t unused_first, uint32_t input_code);
extern uint32_t      ev_map_index_to_code_value(uint32_t unused_ctx, uint32_t ev_index);

/* CpucomBattChannel + CpucomBattInfo (cleaned) */
extern void          cpucom_batt_get_info(void *batt_ch, void *dst_pkt);
extern void         *cpucom_batt_info_new(void *self);
extern uint32_t      cpucom_batt_get_active_level(void *self);
extern uint32_t      cpucom_batt_get_active_noload_ad(void *self);
extern uint32_t      cpucom_batt_get_active_load_ad(void *self);
extern uint8_t       cpucom_batt_get_kind(void *self);

/* RtcClockMgr + RtcClock + TopLcdSubsystem + TopLcdCtrl + BatteryMonitor (cleaned) */
extern void         *rtc_clock_mgr_get_instance(void);
extern void          rtc_clock_get_local_time(void *clk, void *date_out);
extern void          rtc_clock_set_local_time(void *clk, void *date_in);
extern uint32_t      rtc_clock_get_unix_sec(void *clk, void *sec_out);
extern void          rtc_clock_get_sys_ms_fwd(void *clk, uint16_t *out_ms);
extern void         *top_lcd_subsystem_get_instance(void);
extern void          top_lcd_subsystem_init(void *sub);
extern void          top_lcd_ctrl_set_backlight(void *top_lcd, uint8_t mode, int enable);
extern void          top_lcd_ctrl_set_mode_flag(void *top_lcd, uint8_t flag);
extern void          top_lcd_ctrl_set_icon_pair(void *top_lcd, int icon);
extern void          top_lcd_ctrl_set_numeric_pair(void *top_lcd, uint32_t hi, uint32_t lo);
extern void          top_lcd_ctrl_flush(void *top_lcd);
/* MediaRootMgr + SDFS + SdFileInfo (cleaned) */
extern void         *media_root_mgr_get_instance(void);
/* Milbeaut PRIME B2Y / Color LUT hardware driver (kept stock routines) */
/* Clean typed Milbeaut PRIME B2Y/LUT hardware driver APIs (from OG master #102B) */
extern void          prime_b2y_lut_set_ccm_ctrl(uint32_t self, uint16_t ctrl);
extern void          prime_b2y_lut_set_ccm_matrix(uint32_t self, uint16_t *ccm9);
extern void          prime_b2y_lut_set_chroma_enable(uint32_t self, int enable);
extern void          prime_b2y_lut_set_chroma_matrix(uint32_t self, uint16_t *chroma9);
/* OsdDisplayDriver + extra Companion CPU telemetry packets (cleaned) */
extern uint32_t      osd_blitter_get_sensor(void);
extern uint32_t      osd_display_driver_get_layer_a_fb(void *self);
extern uint32_t      osd_display_driver_get_layer_b_fb(void *self);
extern void          osd_display_driver_set_brightness(void *self, uint32_t level);
extern uint32_t      k10d_lvgl_get_front_fb(void);
extern void          k10d_layer_a_render_ccm_scene(int assist_mode, int desq_idx, int ev_steps, int zoom2x, uint8_t hist16[16]);
extern void          k10d_layer_a_read_bgr_row(int y_half, uint8_t bgr_row[320 * 3]);
extern void          k10d_layer_a_write_bgr_row(int y_half, const uint8_t bgr_row[320 * 3], uint32_t bins[16]);
extern void          k10d_layer_a_normalize_hist(const uint32_t bins[16], uint8_t hist16[16]);
extern void          k10d_layer_a_compute_rgb_stats(uint8_t hr[16], uint8_t hg[16], uint8_t hb[16],
                                                    uint32_t *out_mean_y, uint32_t *out_clip_pct, uint32_t *out_shad_pct);
extern void          k10d_layer_a_redevelop_ccm(uint8_t hist16[16]);
extern void          cpucom_status_get_pkt_s(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_v(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_fh(void *status_ch, void *dst_pkt);
extern void         *cpucom_temp_pkt_new(void *self);
extern void         *cpucom_release_count_new(void *self);
extern uint32_t      cpucom_release_count_get_value(void *self);
extern void         *cpucom_lens_info_new(void *self);
/* ServiceRegistry + SdActivityLedDriver (cleaned, service ID 0xcd) */
extern uint32_t      service_registry_get_instance(void);
extern uint32_t      service_registry_lookup(void *reg, uint32_t service_id);
extern void          sd_activity_led_driver_on(void *led);
extern void          sd_activity_led_driver_off(void *led);
extern void         *sd_file_info_new(void *self);
extern void          sd_file_info_delete(void *self, uint32_t flags);
extern int           sdfs_locked_mount(void *sd_fs, const void *drive);
extern int           sdfs_locked_is_mounted(void *sd_fs, const void *drive);
extern int           sdfs_locked_stat(void *sd_fs, const void *path, void *info_out);
extern bool          sdfs_locked_get_free_space(void *sd_fs, uint32_t drive_name, uint32_t *out3);
extern uint32_t      sdfs_locked_find_first(void *sd_fs, void *dir_path, char *pattern, uint32_t dirs_only, uint32_t find_ctx);
extern uint32_t      sdfs_locked_find_next(void *sd_fs, void *find_ctx);
extern void          sdfs_locked_find_close(void *sd_fs, void *find_ctx);
extern uint32_t      sdfs_locked_write(void *sd_fs, uint32_t handle, uint32_t buf, uint32_t size);

typedef struct {
    uint16_t year;
    uint8_t  month;
    uint8_t  day;
    uint8_t  weekday;
    uint8_t  hour;
    uint8_t  minute;
    uint8_t  second;
} k10d_date_t;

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
    uint32_t vtable;
    uint8_t  data[23];
    uint8_t  pad[1];
} k10d_body_pkt_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[4];
} k10d_sr_pkt_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[6];
    uint8_t  pad[2];
} k10d_batt_pkt_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[16];
} k10d_ae_pkt_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[12];
} k10d_af_pkt_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[4];
} k10d_af_pint_t;

typedef struct {
    uint32_t vtable;
    uint8_t  data[2];
    uint8_t  pad[2];
} k10d_pint_shift_t;

typedef struct {
    uint8_t  in_use;
    uint8_t  flags;
    uint8_t  pad_02[2];
    uint32_t start;
    uint32_t end;
    int32_t  pool_id;
    uint32_t size;
} k10d_rtos_pool_slot_t;

typedef struct {
    k10d_rtos_pool_slot_t slots[7];
    int32_t               active_count;
} k10d_rtos_heap_pool_t;
_Static_assert(sizeof(k10d_rtos_heap_pool_t) == 0x90, "k10d_rtos_heap_pool_t ABI size");

typedef struct {
    char     name[13];
    uint8_t  attr;
    uint8_t  pad[2];
    uint32_t file_size;
    uint16_t mtime[4];
    uint32_t vtable;
} k10d_sd_info_t;

typedef struct {
    uint32_t       flags;
    uint32_t       dir_handle;
    uint8_t        pattern[16];
    k10d_sd_info_t info;
} k10d_sd_find_ctx_t;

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

static void set_sd_activity_led(int on) {
    void *reg = (void *)(uintptr_t)service_registry_get_instance();
    if (!reg) return;
    void *led = (void *)(uintptr_t)service_registry_lookup(reg, 0xcdU);
    if (!led) return;
    if (on) sd_activity_led_driver_on(led);
    else    sd_activity_led_driver_off(led);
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

static void ensure_sd_mounted(void *sd_fs) {
    if (sd_fs && !g_sd_mount_tried) {
        g_sd_mount_tried = 1;
        /* sdfs_driver_mount checks drive_mount_table_is_mounted internally; call directly like fw_updater.c:191 */
        (void)sdfs_locked_mount(sd_fs, "C");
    }
}

static char *read_sd_text_file(const char *path, size_t *out_len) {
    if (out_len) *out_len = 0;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return NULL;
    ensure_sd_mounted(sd_fs);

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
        /* field_setter gates Custom Settings 0xb1..0xd7 on setting 0xb0 (offset 0x148) */
        if (id >= 0xb1 && id <= 0xd7) {
            setting_set(store, 0xb0, 1U);
        }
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

static int l_cam_write_sd_file(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    size_t len = 0;
    const char *data = luaL_checklstring(L, 2, &len);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    /* mode 0 -> O_CREAT | O_RDWR (sdfs_driver_map_open_mode) */
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    set_sd_activity_led(1);
    uint32_t ok = 1U;
    if (len > 0) {
        ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)data, (uint32_t)len);
    }
    k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
    lua_pushboolean(L, ok != 0U);
    return 1;
}

static int l_cam_append_sd_file(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    size_t len = 0;
    const char *data = luaL_checklstring(L, 2, &len);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ensure_sd_mounted(sd_fs);
    k10d_sd_info_t info;
    memset(&info, 0, sizeof(info));
    sd_file_info_new(&info);
    int exists = (sdfs_locked_stat(sd_fs, path, &info) != 0);
    sd_file_info_delete(&info, 0);
    uint32_t handle = 0;
    /* mode 3 = O_APPEND|O_RDWR if file exists; mode 0 = O_CREAT|O_RDWR if creating */
    int mode = exists ? 3 : 0;
    if (k10d_sdfs_open(sd_fs, path, mode, &handle) == 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    set_sd_activity_led(1);
    uint32_t ok = 1U;
    if (len > 0) {
        ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)data, (uint32_t)len);
    }
    k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
    lua_pushboolean(L, ok != 0U);
    return 1;
}

static int l_cam_sd_led(lua_State *L) {
    set_sd_activity_led(lua_toboolean(L, 1) ? 1 : 0);
    return 0;
}

static int l_cam_layer_a_preview(lua_State *L) {
    int assist_mode = (int)luaL_optinteger(L, 1, 0);
    int desq_idx    = (int)luaL_optinteger(L, 2, 0);
    int ev_steps    = (int)luaL_optinteger(L, 3, 0);
    int zoom2x      = lua_toboolean(L, 4) ? 1 : 0;
    uint8_t hist16[16];
    k10d_layer_a_render_ccm_scene(assist_mode, desq_idx, ev_steps, zoom2x, hist16);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static void put_le16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
}

static void put_le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
    p[2] = (uint8_t)((v >> 16) & 0xffU);
    p[3] = (uint8_t)((v >> 24) & 0xffU);
}

static uint32_t get_le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* Streaming 4096-byte (exact 1-cluster / 8-sector) aligned I/O buffer + 1-row BGR staging */
static uint8_t g_bmp_io[4096];
static uint8_t g_bmp_row[320 * 3];

/* Capture Hardware Layer A (0x8FA7AC00) as a standard 320x240 24-bit Windows .BMP
 * directly onto the SD card (230,454 B) using exact 4096-byte cluster-aligned writes,
 * pulsing the real SD Activity LED. */
static int l_cam_capture_bmp(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        lua_pushinteger(L, 0);
        return 2;
    }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) {
        lua_pushboolean(L, 0);
        lua_pushinteger(L, 0);
        return 2;
    }
    set_sd_activity_led(1);

    uint32_t pos = 0;
    memset(g_bmp_io, 0, 54);
    g_bmp_io[0] = 'B'; g_bmp_io[1] = 'M';
    put_le32(g_bmp_io + 2,  54U + 320U * 240U * 3U); /* file size = 230,454 B */
    put_le32(g_bmp_io + 10, 54U);                    /* pixel array offset */
    put_le32(g_bmp_io + 14, 40U);                    /* BITMAPINFOHEADER size */
    put_le32(g_bmp_io + 18, 320U);                   /* width */
    put_le32(g_bmp_io + 22, 240U);                   /* height (bottom-up) */
    put_le16(g_bmp_io + 26, 1U);                     /* planes */
    put_le16(g_bmp_io + 28, 24U);                    /* bits per pixel */
    put_le32(g_bmp_io + 34, 320U * 240U * 3U);       /* image data size */
    pos = 54U;

    uint32_t ok = 1U;
    for (int y = 239; ok != 0U && y >= 0; y--) {
        k10d_layer_a_read_bgr_row(y, g_bmp_row);
        uint32_t off = 0;
        while (off < sizeof(g_bmp_row) && ok != 0U) {
            uint32_t space = (uint32_t)sizeof(g_bmp_io) - pos;
            uint32_t take  = (uint32_t)sizeof(g_bmp_row) - off;
            if (take > space) take = space;
            memcpy(g_bmp_io + pos, g_bmp_row + off, take);
            pos += take;
            off += take;
            if (pos == sizeof(g_bmp_io)) {
                ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)g_bmp_io, sizeof(g_bmp_io));
                pos = 0;
            }
        }
    }
    if (ok != 0U && pos > 0U) {
        ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)g_bmp_io, pos);
    }
    k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
    lua_pushboolean(L, ok != 0U);
    lua_pushinteger(L, (ok != 0U) ? (lua_Integer)(54U + 320U * 240U * 3U) : 0);
    return 2;
}

/* Read a 320x240 24-bit .BMP off the SD card using exact 4096-byte cluster-aligned
 * reads straight into Hardware Layer A (0x8FA7AC00) YCbCr420 and return (ok, file_size, hist16). */
static int l_cam_load_bmp_layer_a(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        return 1;
    }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const uint32_t total_sz = 54U + 320U * 240U * 3U;
    uint32_t rem = total_sz;
    uint32_t first_n = (rem > sizeof(g_bmp_io)) ? (uint32_t)sizeof(g_bmp_io) : rem;
    if (k10d_sdfs_read(sd_fs, handle, g_bmp_io, first_n) == 0 ||
        g_bmp_io[0] != 'B' || g_bmp_io[1] != 'M' ||
        get_le32(g_bmp_io + 18) != 320U || get_le32(g_bmp_io + 22) != 240U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0);
        return 1;
    }
    uint32_t fsz = get_le32(g_bmp_io + 2);
    uint32_t io_pos = 54U;
    uint32_t io_len = first_n;
    rem -= first_n;

    uint32_t bins[16];
    memset(bins, 0, sizeof(bins));
    int ok = 1;
    for (int y = 239; ok && y >= 0; y--) {
        uint32_t off = 0;
        while (off < sizeof(g_bmp_row)) {
            if (io_pos >= io_len) {
                uint32_t n = (rem > sizeof(g_bmp_io)) ? (uint32_t)sizeof(g_bmp_io) : rem;
                if (n == 0U || k10d_sdfs_read(sd_fs, handle, g_bmp_io, n) == 0) {
                    ok = 0;
                    break;
                }
                io_pos = 0;
                io_len = n;
                rem -= n;
            }
            uint32_t avail = io_len - io_pos;
            uint32_t need  = (uint32_t)sizeof(g_bmp_row) - off;
            if (need > avail) need = avail;
            memcpy(g_bmp_row + off, g_bmp_io + io_pos, need);
            io_pos += need;
            off += need;
        }
        if (ok) {
            k10d_layer_a_write_bgr_row(y, g_bmp_row, bins);
        }
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) {
        lua_pushboolean(L, 0);
        return 1;
    }
    uint8_t hist16[16];
    k10d_layer_a_normalize_hist(bins, hist16);
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)fsz);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 3;
}

static int l_cam_layer_a_rgb_stats(lua_State *L) {
    uint8_t hr[16], hg[16], hb[16];
    uint32_t mean_y = 0, clip_pct = 0, shad_pct = 0;
    k10d_layer_a_compute_rgb_stats(hr, hg, hb, &mean_y, &clip_pct, &shad_pct);
    lua_newtable(L);
    const char *names[3] = { "r", "g", "b" };
    uint8_t *arrs[3] = { hr, hg, hb };
    for (int c = 0; c < 3; c++) {
        lua_createtable(L, 16, 0);
        for (int i = 0; i < 16; i++) {
            lua_pushinteger(L, (lua_Integer)arrs[c][i]);
            lua_rawseti(L, -2, i + 1);
        }
        lua_setfield(L, -2, names[c]);
    }
    lua_pushinteger(L, (lua_Integer)mean_y);   lua_setfield(L, -2, "mean_y");
    lua_pushinteger(L, (lua_Integer)clip_pct); lua_setfield(L, -2, "clip_pct");
    lua_pushinteger(L, (lua_Integer)shad_pct); lua_setfield(L, -2, "shad_pct");
    return 1;
}

static int l_cam_layer_a_redevelop(lua_State *L) {
    uint8_t hist16[16];
    k10d_layer_a_redevelop_ccm(hist16);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int l_cam_list_dir(lua_State *L) {
    const char *dir = luaL_optstring(L, 1, "C:");
    const char *pat = luaL_optstring(L, 2, "*.*");
    uint32_t dirs_only = lua_toboolean(L, 3) ? 1U : 0U;
    lua_newtable(L);
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 1;
    ensure_sd_mounted(sd_fs);

    char dir_buf[64];
    char pat_buf[24];
    snprintf(dir_buf, sizeof(dir_buf), "%s", dir);
    snprintf(pat_buf, sizeof(pat_buf), "%s", pat);

    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    int idx = 1;
    if (sdfs_locked_find_first(sd_fs, dir_buf, pat_buf, dirs_only, (uint32_t)(uintptr_t)&ctx) == 1U) {
        do {
            lua_newtable(L);
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            lua_pushstring(L, nm);
            lua_setfield(L, -2, "name");
            lua_pushinteger(L, (lua_Integer)ctx.info.file_size);
            lua_setfield(L, -2, "size");
            lua_pushboolean(L, (ctx.info.attr & 0x10U) != 0U);
            lua_setfield(L, -2, "is_dir");
            lua_rawseti(L, -2, idx++);
        } while (idx <= 32 && sdfs_locked_find_next(sd_fs, &ctx) != 0U);
        sdfs_locked_find_close(sd_fs, &ctx);
    }
    sd_file_info_delete(&ctx.info, 2U);
    return 1;
}

static int l_cam_sd_free_kb(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        return 2;
    }
    ensure_sd_mounted(sd_fs);
    uint32_t info[3] = {0, 0, 0}; /* [0]=cluster_bytes, [1]=total_clusters, [2]=free_clusters */
    static char drv[] = "C";
    if (!sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, info)) {
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        return 2;
    }
    uint32_t ckb = info[0] >> 10;
    uint32_t free_kb  = (ckb > 0U) ? (info[2] * ckb) : ((info[2] * info[0]) >> 10);
    uint32_t total_kb = (ckb > 0U) ? (info[1] * ckb) : ((info[1] * info[0]) >> 10);
    lua_pushinteger(L, (lua_Integer)free_kb);
    lua_pushinteger(L, (lua_Integer)total_kb);
    return 2;
}

static int l_cam_sd_info(lua_State *L) {
    lua_newtable(L);
    void *sd_fs = get_sdfs();
    int mounted = 0;
    uint32_t free_kb = 0U, total_kb = 0U, cluster_b = 0U;
    if (sd_fs) {
        ensure_sd_mounted(sd_fs);
        static char drv[] = "C";
        mounted = sdfs_locked_is_mounted(sd_fs, drv) ? 1 : 0;
        uint32_t info[3] = {0, 0, 0};
        if (sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, info)) {
            cluster_b = info[0];
            uint32_t ckb = info[0] >> 10;
            free_kb  = (ckb > 0U) ? (info[2] * ckb) : ((info[2] * info[0]) >> 10);
            total_kb = (ckb > 0U) ? (info[1] * ckb) : ((info[1] * info[0]) >> 10);
        }
    }
    lua_pushboolean(L, mounted);                  lua_setfield(L, -2, "mounted");
    lua_pushinteger(L, (lua_Integer)free_kb);     lua_setfield(L, -2, "free_kb");
    lua_pushinteger(L, (lua_Integer)total_kb);    lua_setfield(L, -2, "total_kb");
    lua_pushinteger(L, (lua_Integer)cluster_b);   lua_setfield(L, -2, "cluster_bytes");
    return 1;
}

static int l_cam_mem_info(lua_State *L) {
    int lua_kb = lua_gc(L, LUA_GCCOUNT);
    int lua_rem = lua_gc(L, LUA_GCCOUNTB);
    uint32_t h_cur = 0U, h_peak = 0U, h_allocs = 0U, h_frees = 0U, bss_b = 0U;
    k10d_heap_get_stats(&h_cur, &h_peak, &h_allocs, &h_frees, &bss_b);

    k10d_rtos_heap_pool_t *hp = (k10d_rtos_heap_pool_t *)get_system_heap();
    int32_t active = hp ? hp->active_count : 0;
    uint32_t total_rtos = 0U;

    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)lua_kb);                     lua_setfield(L, -2, "lua_kb");
    lua_pushinteger(L, (lua_Integer)(lua_kb * 1024 + lua_rem));  lua_setfield(L, -2, "lua_bytes");
    lua_pushinteger(L, (lua_Integer)h_cur);                      lua_setfield(L, -2, "heap_cur");
    lua_pushinteger(L, (lua_Integer)h_peak);                     lua_setfield(L, -2, "heap_peak");
    lua_pushinteger(L, (lua_Integer)h_allocs);                   lua_setfield(L, -2, "heap_allocs");
    lua_pushinteger(L, (lua_Integer)h_frees);                    lua_setfield(L, -2, "heap_frees");
    lua_pushinteger(L, (lua_Integer)bss_b);                      lua_setfield(L, -2, "custom_bss");
    lua_pushinteger(L, (lua_Integer)active);                     lua_setfield(L, -2, "rtos_pools");

    lua_createtable(L, 7, 0);
    int idx = 1;
    if (hp) {
        for (int i = 0; i < 7; i++) {
            const k10d_rtos_pool_slot_t *sl = &hp->slots[i];
            if (sl->in_use) {
                total_rtos += sl->size;
                lua_newtable(L);
                lua_pushinteger(L, (lua_Integer)sl->pool_id); lua_setfield(L, -2, "id");
                lua_pushinteger(L, (lua_Integer)sl->start);   lua_setfield(L, -2, "start");
                lua_pushinteger(L, (lua_Integer)sl->end);     lua_setfield(L, -2, "end_addr");
                lua_pushinteger(L, (lua_Integer)sl->size);    lua_setfield(L, -2, "size");
                lua_pushboolean(L, 1);                        lua_setfield(L, -2, "in_use");
                lua_rawseti(L, -2, idx++);
            }
        }
    }
    lua_setfield(L, -2, "pools");
    lua_pushinteger(L, (lua_Integer)total_rtos); lua_setfield(L, -2, "rtos_total_bytes");
    lua_pushinteger(L, (lua_Integer)(hp && hp->slots[3].in_use ? hp->slots[3].size : 0U));
    lua_setfield(L, -2, "sys_heap_bytes");
    return 1;
}

static const char K10D_STOCK_MENUS_LUA[];

static int l_cam_reload_default_ui(lua_State *L) {
    if (luaL_dostring(L, K10D_STOCK_MENUS_LUA) != LUA_OK) {
        lua_pushboolean(L, 0);
        lua_insert(L, -2);
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_run_sd_script(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    size_t len = 0;
    char *src = read_sd_text_file(path, &len);
    if (!src || len == 0) {
        if (src) free(src);
        lua_pushboolean(L, 0);
        lua_pushstring(L, "file not found");
        return 2;
    }
    int st = luaL_loadbuffer(L, src, len, path);
    free(src);
    if (st == LUA_OK) st = lua_pcall(L, 0, 0, 0);
    if (st != LUA_OK) {
        lua_pushboolean(L, 0);
        lua_insert(L, -2);
        return 2;
    }
    snprintf(g_sd_override_status, sizeof(g_sd_override_status), "ACTIVE (%s, %u B)", path, (unsigned)len);
    lua_pushboolean(L, 1);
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

    /* Newly pressed (active-low: was 1, now 0) + lever/dial state changes */
    uint8_t press0 = (uint8_t)(g_prev_btn[0] & (uint8_t)~pkt.data[0]);
    uint8_t press2 = (uint8_t)(g_prev_btn[2] & (uint8_t)~pkt.data[2]);
    uint8_t press3 = (uint8_t)(g_prev_btn[3] & (uint8_t)~pkt.data[3]);
    uint8_t press5 = (uint8_t)(g_prev_btn[5] & (uint8_t)~pkt.data[5]);
    uint8_t lever_chg = (uint8_t)(((g_prev_btn[4] ^ pkt.data[4]) & 0x7eU) |
                                  ((g_prev_btn[3] ^ pkt.data[3]) & 0x60U));
    /* Packet 'A' bytes 7/8 carry signed per-event dial deltas (returning to 0 after each tick):
     * emit only on transition to non-zero (or delta change) so the return-to-0 never undoes the click! */
    int8_t  cur_f  = (int8_t)pkt.data[7];
    int8_t  cur_r  = (int8_t)pkt.data[8];
    int8_t  fdial  = (cur_f != 0 && cur_f != (int8_t)g_prev_btn[7]) ? cur_f : 0;
    int8_t  rdial  = (cur_r != 0 && cur_r != (int8_t)g_prev_btn[8]) ? cur_r : 0;
    memcpy(g_prev_btn, pkt.data, 9);

    if ((press0 | press2 | press3 | press5 | lever_chg) == 0 && fdial == 0 && rdial == 0) {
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
    if (press2 & 0x20) { lua_pushboolean(L, 1); lua_setfield(L, -2, "disp"); }
    if (press2 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "ael"); }
    if (press2 & 0x02) { lua_pushboolean(L, 1); lua_setfield(L, -2, "green"); }
    if (press2 & 0x04) { lua_pushboolean(L, 1); lua_setfield(L, -2, "prv"); }
    if (press5 & 0x08) { lua_pushboolean(L, 1); lua_setfield(L, -2, "fn"); }
    if (press5 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "raw"); }
    if (press5 & 0x04) { lua_pushboolean(L, 1); lua_setfield(L, -2, "sr"); }
    if (press5 & 0x40) { lua_pushboolean(L, 1); lua_setfield(L, -2, "erase"); }
    if (press0 & 0x01) { lua_pushboolean(L, 1); lua_setfield(L, -2, "shutter_half"); }
    if (press0 & 0x02) { lua_pushboolean(L, 1); lua_setfield(L, -2, "shutter_full"); }
    if (lever_chg)     { lua_pushboolean(L, 1); lua_setfield(L, -2, "lever"); }
    if (fdial != 0)    { lua_pushinteger(L, fdial); lua_setfield(L, -2, "front_dial"); }
    if (rdial != 0)    { lua_pushinteger(L, rdial); lua_setfield(L, -2, "rear_dial"); }
    return 1;
}

static int l_cam_rtc_now(lua_State *L) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    if (clk) {
        rtc_clock_get_local_time(clk, &d);
    }
    char buf[32];
    snprintf(buf, sizeof(buf), "%04u-%02u-%02u %02u:%02u:%02u",
             (unsigned)d.year, (unsigned)d.month, (unsigned)d.day,
             (unsigned)d.hour, (unsigned)d.minute, (unsigned)d.second);
    lua_pushstring(L, buf);
    return 1;
}

static int l_cam_rtc_table(lua_State *L) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    int32_t unix_sec = 0;
    if (clk) {
        rtc_clock_get_local_time(clk, &d);
        rtc_clock_get_unix_sec(clk, &unix_sec);
    }
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)d.year);     lua_setfield(L, -2, "year");
    lua_pushinteger(L, (lua_Integer)d.month);    lua_setfield(L, -2, "month");
    lua_pushinteger(L, (lua_Integer)d.day);      lua_setfield(L, -2, "day");
    lua_pushinteger(L, (lua_Integer)d.weekday);  lua_setfield(L, -2, "weekday");
    lua_pushinteger(L, (lua_Integer)d.hour);     lua_setfield(L, -2, "hour");
    lua_pushinteger(L, (lua_Integer)d.minute);   lua_setfield(L, -2, "minute");
    lua_pushinteger(L, (lua_Integer)d.second);   lua_setfield(L, -2, "second");
    lua_pushinteger(L, (lua_Integer)unix_sec);   lua_setfield(L, -2, "unix_sec");
    return 1;
}

static int l_cam_rtc_set(lua_State *L) {
    uint32_t y  = (uint32_t)luaL_checkinteger(L, 1);
    int      mo = (int)luaL_checkinteger(L, 2);
    int      da = (int)luaL_checkinteger(L, 3);
    int      ho = (int)luaL_optinteger(L, 4, 0);
    int      mi = (int)luaL_optinteger(L, 5, 0);
    int      se = (int)luaL_optinteger(L, 6, 0);
    if (y < 2000U) y = 2000U; else if (y > 2099U) y = 2099U;
    if (mo < 1) mo = 1; else if (mo > 12) mo = 12;
    uint8_t max_d = calendar_days_in_month(NULL, (unsigned int)y, mo);
    if (max_d == 0U) max_d = 31U;
    if (da < 1) da = 1; else if (da > (int)max_d) da = (int)max_d;
    if (ho < 0) ho = 0; else if (ho > 23) ho = 23;
    if (mi < 0) mi = 0; else if (mi > 59) mi = 59;
    if (se < 0) se = 0; else if (se > 59) se = 59;

    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!clk) {
        lua_pushboolean(L, 0);
        return 1;
    }
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    calendar_date_new(&d, y, (uint32_t)mo, (uint32_t)da, 0U, (uint8_t)ho, (uint8_t)mi, (uint8_t)se);
    rtc_clock_set_local_time(clk, &d);
    char buf[32];
    snprintf(buf, sizeof(buf), "%04u-%02d-%02d %02d:%02d:%02d", (unsigned)y, mo, da, ho, mi, se);
    lua_pushboolean(L, 1);
    lua_pushstring(L, buf);
    return 2;
}

static int l_cam_uptime_ms(lua_State *L) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    struct {
        uint16_t hi16;
        uint16_t pad;
        uint32_t lo32;
    } ms48 = { 0U, 0U, 0U };
    if (clk) {
        rtc_clock_get_sys_ms_fwd(clk, &ms48.hi16);
    }
    lua_pushinteger(L, (lua_Integer)ms48.lo32);
    lua_pushinteger(L, (lua_Integer)ms48.hi16);
    return 2;
}

static int l_cam_calendar_days_in_month(lua_State *L) {
    unsigned int y = (unsigned int)luaL_checkinteger(L, 1);
    int m = (int)luaL_checkinteger(L, 2);
    lua_pushinteger(L, (lua_Integer)calendar_days_in_month(NULL, y, m));
    return 1;
}

static int l_cam_calendar_is_leap(lua_State *L) {
    unsigned int y = (unsigned int)luaL_checkinteger(L, 1);
    lua_pushboolean(L, calendar_is_leap_year(NULL, y) != 0U);
    return 1;
}

static int l_cam_ev_code_to_tenths(lua_State *L) {
    uint32_t code = (uint32_t)luaL_checkinteger(L, 1);
    int32_t tenths = (int32_t)ev_map_code_to_value(0U, code);
    lua_pushinteger(L, (lua_Integer)tenths);
    return 1;
}

static int l_cam_ev_index_to_code(lua_State *L) {
    uint32_t idx = (uint32_t)luaL_checkinteger(L, 1);
    lua_pushinteger(L, (lua_Integer)ev_map_index_to_code_value(0U, idx));
    return 1;
}

static int l_cam_battery(lua_State *L) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    void *batt_ch = mgr ? *(void **)(uintptr_t)(mgr + 0x24U) : NULL;
    uint32_t lvl = 0U, noload = 0U, load = 0U, kind = 0U;
    if (batt_ch) {
        k10d_batt_pkt_t pkt;
        memset(&pkt, 0, sizeof(pkt));
        cpucom_batt_info_new(&pkt);
        cpucom_batt_get_info(batt_ch, &pkt);
        lvl    = cpucom_batt_get_active_level(&pkt);
        noload = cpucom_batt_get_active_noload_ad(&pkt);
        load   = cpucom_batt_get_active_load_ad(&pkt);
        kind   = cpucom_batt_get_kind(&pkt);
    }
    lua_pushinteger(L, (lua_Integer)lvl);
    lua_pushinteger(L, (lua_Integer)noload);
    lua_pushinteger(L, (lua_Integer)load);
    lua_pushinteger(L, (lua_Integer)kind);
    return 4;
}

static int l_cam_top_lcd(lua_State *L) {
    int icon = (int)luaL_optinteger(L, 1, 1);
    uint32_t count = (uint32_t)luaL_optinteger(L, 2, 999);
    uint8_t *sub = (uint8_t *)top_lcd_subsystem_get_instance();
    if (sub && *(void **)(uintptr_t)(sub + 0x04U) == NULL) {
        top_lcd_subsystem_init(sub);
    }
    void *lcd = sub ? *(void **)(uintptr_t)(sub + 0x04U) : NULL;
    if (lcd) {
        top_lcd_ctrl_set_backlight(lcd, 1U, 1);
        top_lcd_ctrl_set_icon_pair(lcd, icon);
        top_lcd_ctrl_set_numeric_pair(lcd, 0U, count & 0xffffU);
        top_lcd_ctrl_flush(lcd);
    }
    return 0;
}

static int l_cam_telemetry(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;

    k10d_btn_pkt_t btn;
    memset(&btn, 0, sizeof(btn));
    cpucom_button_status_new(&btn);
    cpucom_status_get_pkt_a(st, &btn);

    k10d_body_pkt_t body;
    memset(&body, 0, sizeof(body));
    cpucom_body_status_new(&body);
    cpucom_status_get_pkt_b(st, &body);

    k10d_sr_pkt_t sr;
    memset(&sr, 0, sizeof(sr));
    cpucom_sr_status_new(&sr);
    cpucom_status_get_pkt_y(st, &sr);

    int mode_code = (btn.data[4] >> 1) & 0x0f;
    int meter_raw = btn.data[4] & 0x60;
    const char *meter_str = (meter_raw == 0x20) ? "Spot" :
                            (meter_raw == 0x40) ? "Center-Weighted" : "Multi-Segment";
    int af_raw = btn.data[3] & 0x60;
    const char *af_str = (af_raw == 0x60) ? "Center" :
                         (af_raw == 0x20) ? "Select" : "Auto (11-pt)";
    int sr_switch = ((btn.data[5] & 0x04) == 0) ? 1 : 0;

    lua_pushinteger(L, mode_code);                          lua_setfield(L, -2, "mode_code");
    lua_pushstring(L, meter_str);                           lua_setfield(L, -2, "metering");
    lua_pushstring(L, af_str);                              lua_setfield(L, -2, "af_point");
    lua_pushboolean(L, sr_switch);                          lua_setfield(L, -2, "sr_switch");
    lua_pushinteger(L, (int)cpucom_body_status_get_mode(&body)); lua_setfield(L, -2, "body_mode");
    lua_pushinteger(L, (int)sr.data[0]);                    lua_setfield(L, -2, "sr_status");
    return 1;
}

static int l_cam_ae_info(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    k10d_ae_pkt_t ae;
    memset(&ae, 0, sizeof(ae));
    cpucom_ae_info_new(&ae);
    cpucom_status_get_pkt_c(st, &ae);
    lua_pushinteger(L, (int)cpucom_ae_get_tvd(&ae));     lua_setfield(L, -2, "tvd");
    lua_pushinteger(L, (int)cpucom_ae_get_avd(&ae));     lua_setfield(L, -2, "avd");
    lua_pushinteger(L, (int)cpucom_ae_get_svd(&ae));     lua_setfield(L, -2, "svd");
    lua_pushinteger(L, (int)cpucom_ae_get_xvd(&ae));     lua_setfield(L, -2, "xvd");
    lua_pushinteger(L, (int)cpucom_ae_get_aeb_xvd(&ae)); lua_setfield(L, -2, "aeb_xvd");
    return 1;
}

static int l_cam_af_info(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    k10d_af_pkt_t af;
    memset(&af, 0, sizeof(af));
    cpucom_af_info_new(&af);
    cpucom_status_get_pkt_d(st, &af);
    /* Packet 'V' = CpucomAfPintPkt (ICCD PINT [um] + OBJ DIST [mm]) */
    k10d_af_pint_t pint;
    memset(&pint, 0, sizeof(pint));
    cpucom_af_pint_pkt_new(&pint);
    cpucom_status_get_pkt_v(st, &pint);
    /* Packet 'W' = CpucomPintShiftPkt (AF PINT SHIFT [signed um]) */
    k10d_pint_shift_t shift;
    memset(&shift, 0, sizeof(shift));
    cpucom_pint_shift_pkt_new(&shift);
    cpucom_status_get_pkt_w(st, &shift);
    lua_pushinteger(L, (int)af.data[0]);                           lua_setfield(L, -2, "af0");
    lua_pushinteger(L, (int)af.data[1]);                           lua_setfield(L, -2, "af1");
    lua_pushinteger(L, (int)af.data[2]);                           lua_setfield(L, -2, "af2");
    lua_pushinteger(L, (int)pint.data[0]);                         lua_setfield(L, -2, "pint0");
    lua_pushinteger(L, (int)pint.data[1]);                         lua_setfield(L, -2, "pint1");
    lua_pushinteger(L, cpucom_af_pint_pkt_get_field(&pint, 0));    lua_setfield(L, -2, "pint_um");
    lua_pushinteger(L, cpucom_af_pint_pkt_get_field(&pint, 1));    lua_setfield(L, -2, "obj_dist_mm");
    lua_pushinteger(L, cpucom_pint_shift_pkt_get_field(&shift));   lua_setfield(L, -2, "pint_shift_um");
    lua_pushinteger(L, cpucom_af_info_get_field(&af, 0));          lua_setfield(L, -2, "af_mask0");
    lua_pushinteger(L, cpucom_af_info_get_field(&af, 3));          lua_setfield(L, -2, "af_mask1");
    lua_pushinteger(L, cpucom_af_info_get_field(&af, 8));          lua_setfield(L, -2, "af_word8");
    return 1;
}

static int l_cam_lens_info(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    struct { uint32_t vt; uint8_t d[72]; } ln;
    memset(&ln, 0, sizeof(ln));
    cpucom_lens_info_new(&ln);
    cpucom_status_get_pkt_fh(st, &ln);
    lua_pushinteger(L, (int)ln.d[0]);                       lua_setfield(L, -2, "lens_id");
    lua_pushboolean(L, ln.d[0] != 0U);                      lua_setfield(L, -2, "has_lens");
    lua_pushinteger(L, cpucom_lens_info_get_field(&ln, 8)); lua_setfield(L, -2, "word8");
    lua_createtable(L, 12, 0);
    for (int i = 0; i < 12; i++) {
        lua_pushinteger(L, cpucom_lens_info_get_field(&ln, i));
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "fields");
    return 1;
}

static int l_cam_strobe_info(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    struct { uint32_t vt; uint8_t d[28]; } sb;
    memset(&sb, 0, sizeof(sb));
    cpucom_strobe_info_new(&sb);
    cpucom_status_get_pkt_gi(st, &sb);
    lua_pushinteger(L, (int)sb.d[0]);                         lua_setfield(L, -2, "raw0");
    lua_pushinteger(L, (int)sb.d[1]);                         lua_setfield(L, -2, "raw1");
    lua_pushinteger(L, cpucom_strobe_info_get_field(&sb, 12)); lua_setfield(L, -2, "word12");
    lua_pushinteger(L, cpucom_strobe_info_get_field(&sb, 13)); lua_setfield(L, -2, "word13");
    lua_createtable(L, 12, 0);
    for (int i = 0; i < 12; i++) {
        lua_pushinteger(L, cpucom_strobe_info_get_field(&sb, i));
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "fields");
    return 1;
}

static int l_cam_sr_info(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    k10d_sr_pkt_t sr;
    memset(&sr, 0, sizeof(sr));
    cpucom_sr_status_new(&sr);
    cpucom_status_get_pkt_y(st, &sr);
    lua_pushinteger(L, (int)sr.data[0]);                  lua_setfield(L, -2, "status");
    lua_pushinteger(L, (int)sr.data[0]);                  lua_setfield(L, -2, "raw0");
    lua_pushinteger(L, (int)sr.data[1]);                  lua_setfield(L, -2, "raw1");
    lua_pushinteger(L, (int)sr.data[2]);                  lua_setfield(L, -2, "raw2");
    lua_pushinteger(L, (int)sr.data[3]);                  lua_setfield(L, -2, "raw3");
    lua_pushboolean(L, cpucom_sr_status_has_field(&sr, 0)); lua_setfield(L, -2, "ready");
    lua_createtable(L, 10, 0);
    for (int i = 0; i < 10; i++) {
        lua_pushinteger(L, (int)cpucom_sr_status_get_field(&sr, i));
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "fields");
    return 1;
}

static int l_cam_mmio_read16(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    if (addr < 0x40000000U || addr >= 0x40200000U || (addr & 1U) != 0U) {
        lua_pushnil(L);
        return 1;
    }
    uint16_t val = *(volatile uint16_t *)(uintptr_t)addr;
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_mmio_read32(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    if (addr < 0x40000000U || addr >= 0x40200000U || (addr & 3U) != 0U) {
        lua_pushnil(L);
        return 1;
    }
    uint32_t val = *(volatile uint32_t *)(uintptr_t)addr;
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_prime_set_ccm(lua_State *L) {
    uint16_t ctrl = (uint16_t)luaL_checkinteger(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    uint16_t mat[9];
    for (int i = 0; i < 9; i++) {
        lua_rawgeti(L, 2, i + 1);
        mat[i] = (uint16_t)(lua_tointeger(L, -1) & 0xfff);
        lua_pop(L, 1);
    }
    prime_b2y_lut_set_ccm_ctrl(0U, ctrl);
    prime_b2y_lut_set_ccm_matrix(0U, mat);
    return 0;
}

static int l_cam_prime_set_chroma(lua_State *L) {
    int en = lua_toboolean(L, 1);
    luaL_checktype(L, 2, LUA_TTABLE);
    uint16_t mat[9];
    for (int i = 0; i < 9; i++) {
        lua_rawgeti(L, 2, i + 1);
        mat[i] = (uint16_t)(lua_tointeger(L, -1) & 0x1ff);
        lua_pop(L, 1);
    }
    prime_b2y_lut_set_chroma_enable(0U, en ? 1 : 0);
    prime_b2y_lut_set_chroma_matrix(0U, mat);
    return 0;
}

/* Read live 3x3 12-bit signed Q2.10 CCM directly from Milbeaut PRIME MMIO 0x40100402..0x40100412 */
static int l_cam_prime_eval_ccm(lua_State *L) {
    int32_t r = (int32_t)luaL_checkinteger(L, 1);
    int32_t g = (int32_t)luaL_checkinteger(L, 2);
    int32_t b = (int32_t)luaL_checkinteger(L, 3);
    int32_t m[9];
    for (int i = 0; i < 9; i++) {
        uint16_t raw = *(volatile uint16_t *)(uintptr_t)(0x40100402U + (uint32_t)(i * 2)) & 0xfffU;
        m[i] = (raw & 0x800U) ? (int32_t)(raw | 0xfffff000U) : (int32_t)raw;
    }
    int32_t ro = (m[0] * r + m[1] * g + m[2] * b) >> 10;
    int32_t go = (m[3] * r + m[4] * g + m[5] * b) >> 10;
    int32_t bo = (m[6] * r + m[7] * g + m[8] * b) >> 10;
    if (ro < 0) ro = 0; else if (ro > 255) ro = 255;
    if (go < 0) go = 0; else if (go > 255) go = 255;
    if (bo < 0) bo = 0; else if (bo > 255) bo = 255;
    lua_pushinteger(L, (lua_Integer)(((uint32_t)ro << 16) | ((uint32_t)go << 8) | (uint32_t)bo));
    return 1;
}

static int l_cam_display_info(lua_State *L) {
    lua_newtable(L);
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    uint32_t fb_a = drv ? osd_display_driver_get_layer_a_fb(drv) : 0U;
    uint32_t fb_b = k10d_lvgl_get_front_fb();
    lua_pushinteger(L, (lua_Integer)fb_a); lua_setfield(L, -2, "layer_a");
    lua_pushinteger(L, (lua_Integer)fb_b); lua_setfield(L, -2, "layer_b");
    return 1;
}

static int l_cam_set_lcd_brightness(lua_State *L) {
    uint32_t lvl = (uint32_t)luaL_checkinteger(L, 1);
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    if (drv) {
        osd_display_driver_set_brightness(drv, lvl);
    }
    return 0;
}

static int l_cam_hw_sensors(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    if (!st) return 1;
    struct { uint32_t vt; uint8_t d[4]; } tp;
    memset(&tp, 0, sizeof(tp));
    cpucom_temp_pkt_new(&tp);
    cpucom_status_get_pkt_s(st, &tp);
    struct { uint32_t vt; uint8_t d[4]; } rc;
    memset(&rc, 0, sizeof(rc));
    cpucom_release_count_new(&rc);
    cpucom_status_get_pkt_r(st, &rc); /* Packet 'R' = CpucomReleaseCount */
    struct { uint32_t vt; uint8_t d[72]; } ln;
    memset(&ln, 0, sizeof(ln));
    cpucom_lens_info_new(&ln);
    cpucom_status_get_pkt_fh(st, &ln);
    lua_pushinteger(L, (int8_t)tp.d[0]); lua_setfield(L, -2, "temp_c");
    lua_pushinteger(L, (lua_Integer)cpucom_release_count_get_value(&rc)); lua_setfield(L, -2, "shutter_cnt");
    lua_pushinteger(L, (int)ln.d[0]); lua_setfield(L, -2, "lens_id");
    return 1;
}

/* ---- `ui` Lua module (thin LVGL 9.2 bindings) ---- */
static int l_ui_clear(lua_State *L) {
    (void)L;
    lv_obj_clean(lv_screen_active());
    lv_obj_invalidate(lv_screen_active());
    k10d_lvgl_mark_full_redraw();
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

static int l_ui_label_center(lua_State *L) {
    const char *txt = luaL_checkstring(L, 1);
    int32_t y = (int32_t)luaL_checkinteger(L, 2);
    uint32_t color = (uint32_t)luaL_optinteger(L, 3, 0xF0F0F0);
    int32_t fsz = (int32_t)luaL_optinteger(L, 4, 16);
    lv_obj_t *lbl = lv_label_create(lv_screen_active());
    lv_label_set_text(lbl, txt);
    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
    if (fsz >= 20) lv_obj_set_style_text_font(lbl, &lv_font_montserrat_20, 0);
    else if (fsz <= 14) lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    else lv_obj_set_style_text_font(lbl, &lv_font_montserrat_16, 0);
    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, y);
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

static int l_ui_set_box(lua_State *L) {
    lv_obj_t *obj = (lv_obj_t *)lua_touserdata(L, 1);
    uint32_t bg = (uint32_t)luaL_checkinteger(L, 2);
    uint32_t border = (uint32_t)luaL_checkinteger(L, 3);
    int32_t bw = (int32_t)luaL_optinteger(L, 4, 1);
    if (obj) {
        lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
        lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
        lv_obj_set_style_border_width(obj, bw, 0);
    }
    return 0;
}

static int l_ui_set_text(lua_State *L) {
    lv_obj_t *lbl = (lv_obj_t *)lua_touserdata(L, 1);
    const char *txt = luaL_checkstring(L, 2);
    if (lbl) {
        lv_label_set_text(lbl, txt);
    }
    return 0;
}

static int l_ui_set_color(lua_State *L) {
    lv_obj_t *lbl = (lv_obj_t *)lua_touserdata(L, 1);
    uint32_t col = (uint32_t)luaL_checkinteger(L, 2);
    if (lbl) {
        lv_obj_set_style_text_color(lbl, lv_color_hex(col), 0);
    }
    return 0;
}

static int l_ui_set_bar(lua_State *L) {
    lv_obj_t *bar = (lv_obj_t *)lua_touserdata(L, 1);
    int32_t val = (int32_t)luaL_checkinteger(L, 2);
    if (bar) {
        lv_bar_set_value(bar, val, LV_ANIM_OFF);
    }
    return 0;
}

static int l_ui_render(lua_State *L) {
    (void)L;
    /* Let LVGL's native dirty-rect tracker flush ONLY invalidated regions! */
    lv_tick_inc(33);
    lv_timer_handler();
    return 0;
}

static int l_cam_usb_mode(lua_State *L) {
    if (lua_gettop(L) >= 1 && lua_isstring(L, 1)) {
        const char *m = lua_tostring(L, 1);
        if (strcmp(m, "msc") == 0) k10d_usb_set_mode(K10D_USB_MODE_MSC);
        else if (strcmp(m, "cdc") == 0) k10d_usb_set_mode(K10D_USB_MODE_CDC);
        else if (strcmp(m, "off") == 0) k10d_usb_set_mode(K10D_USB_MODE_OFF);
    }
    k10d_usb_mode_t cur = k10d_usb_get_mode();
    lua_pushstring(L, cur == K10D_USB_MODE_MSC ? "msc" :
                      (cur == K10D_USB_MODE_CDC ? "cdc" : "off"));
    return 1;
}

static int l_cam_usb_stats(lua_State *L) {
    uint32_t rx = 0, tx = 0, rd = 0, wr = 0, cmds = 0;
    k10d_usb_get_stats(&rx, &tx, &rd, &wr, &cmds);
    k10d_usb_mode_t cur = k10d_usb_get_mode();
    lua_newtable(L);
    lua_pushstring(L, cur == K10D_USB_MODE_MSC ? "msc" :
                      (cur == K10D_USB_MODE_CDC ? "cdc" : "off"));
    lua_setfield(L, -2, "mode");
    lua_pushboolean(L, k10d_usb_is_configured());
    lua_setfield(L, -2, "configured");
    lua_pushinteger(L, (lua_Integer)rx);   lua_setfield(L, -2, "rx");
    lua_pushinteger(L, (lua_Integer)tx);   lua_setfield(L, -2, "tx");
    lua_pushinteger(L, (lua_Integer)rd);   lua_setfield(L, -2, "msc_reads");
    lua_pushinteger(L, (lua_Integer)wr);   lua_setfield(L, -2, "msc_writes");
    lua_pushinteger(L, (lua_Integer)cmds); lua_setfield(L, -2, "cdc_cmds");
    return 1;
}

static int l_cam_usb_cdc_write(lua_State *L) {
    size_t len = 0;
    const char *s = luaL_checklstring(L, 1, &len);
    k10d_usb_cdc_write(s, len);
    return 0;
}

static const luaL_Reg k10d_cam_lib[] = {
    {"model",             l_cam_model},
    {"fw_version",        l_cam_fw_version},
    {"override_status",   l_cam_override_status},
    {"setting_get",       l_cam_setting_get},
    {"setting_set",       l_cam_setting_set},
    {"read_sd_file",      l_cam_read_sd_file},
    {"write_sd_file",     l_cam_write_sd_file},
    {"append_sd_file",    l_cam_append_sd_file},
    {"list_dir",          l_cam_list_dir},
    {"sd_free_kb",        l_cam_sd_free_kb},
    {"sd_info",           l_cam_sd_info},
    {"mem_info",          l_cam_mem_info},
    {"run_sd_script",     l_cam_run_sd_script},
    {"reload_default_ui", l_cam_reload_default_ui},
    {"poll_input",        l_cam_poll_input},
    {"telemetry",         l_cam_telemetry},
    {"ae_info",           l_cam_ae_info},
    {"af_info",           l_cam_af_info},
    {"lens_info",         l_cam_lens_info},
    {"strobe_info",       l_cam_strobe_info},
    {"sr_info",           l_cam_sr_info},
    {"ev_code_to_tenths", l_cam_ev_code_to_tenths},
    {"ev_index_to_code",  l_cam_ev_index_to_code},
    {"mmio_read16",       l_cam_mmio_read16},
    {"mmio_read32",       l_cam_mmio_read32},
    {"prime_set_ccm",     l_cam_prime_set_ccm},
    {"prime_set_chroma",  l_cam_prime_set_chroma},
    {"prime_eval_ccm",    l_cam_prime_eval_ccm},
    {"display_info",      l_cam_display_info},
    {"set_lcd_brightness",l_cam_set_lcd_brightness},
    {"hw_sensors",        l_cam_hw_sensors},
    {"sd_led",            l_cam_sd_led},
    {"layer_a_preview",   l_cam_layer_a_preview},
    {"capture_bmp",       l_cam_capture_bmp},
    {"load_bmp_layer_a",  l_cam_load_bmp_layer_a},
    {"layer_a_rgb_stats", l_cam_layer_a_rgb_stats},
    {"layer_a_redevelop", l_cam_layer_a_redevelop},
    {"rtc_now",           l_cam_rtc_now},
    {"rtc_table",         l_cam_rtc_table},
    {"rtc_set",           l_cam_rtc_set},
    {"uptime_ms",         l_cam_uptime_ms},
    {"calendar_days_in_month", l_cam_calendar_days_in_month},
    {"calendar_is_leap",  l_cam_calendar_is_leap},
    {"battery",           l_cam_battery},
    {"top_lcd",           l_cam_top_lcd},
    {"usb_mode",          l_cam_usb_mode},
    {"usb_stats",         l_cam_usb_stats},
    {"usb_cdc_write",     l_cam_usb_cdc_write},
    {"sleep",             l_cam_sleep},
    {NULL, NULL}
};

static const luaL_Reg k10d_ui_lib[] = {
    {"clear",  l_ui_clear},
    {"set_bg", l_ui_set_bg},
    {"box",    l_ui_box},
    {"label",        l_ui_label},
    {"label_center", l_ui_label_center},
    {"bar",          l_ui_bar},
    {"set_box",      l_ui_set_box},
    {"set_text",     l_ui_set_text},
    {"set_color",    l_ui_set_color},
    {"set_bar",      l_ui_set_bar},
    {"render",       l_ui_render},
    {NULL, NULL}
};

/*
 * Built-in ROM Lua UI replicating the authentic Pentax K10D stock menus:
 *   - 4-tab Main Menu: Rec Mode | Playback | Set-up | Custom Setting
 *   - Shooting Info screen (toggle with MENU / INFO)
 *   - Wired to live CameraSettingsStore + live K10D keypad & e-dials!
 */
static const char K10D_STOCK_MENUS_LUA[] =
"local screen = 'splash'\n"
"local splash_step = 1\n"
"local splash_has_bmp = false\n"
"local tab_idx = 1\n"
"local row_idx = 1\n"
"local built_screen = nil\n"
"local menu_built_tab = 0\n"
"local menu_rows_ui = {}\n"
"local m42_rows_ui = {}\n"
"local fn_cards_ui = {}\n"
"local lab_ui = nil\n"
"local lut_ui = nil\n"
"local info_ui = nil\n"
"local shots_ui = nil\n"
"local splash_lbl_ui = nil\n"
"local splash_bar_ui = nil\n"
"local _raw_clear = ui.clear\n"
"ui.clear = function() built_screen = nil; _raw_clear() end\n"
"\n"
"local tabs = {\n"
"  {\n"
"    name = 'Rec Mode', short = 'REC', accent = 0xD93829,\n"
"    items = {\n"
"      { name = 'File Format',         sid = 0x51, vals = {'JPEG', 'RAW', 'RAW+JPEG'}, idx = 3, offset = 0 },\n"
"      { name = 'RAW File Format',     sid = 0x5b, vals = {'PEF', 'DNG'}, idx = 2, offset = 0 },\n"
"      { name = 'Recorded Pixels',     sid = 0x53, vals = {'10M (3872x2592)', '6M', '2M'}, idx = 1, offset = 0 },\n"
"      { name = 'Quality Level',       sid = 0x52, vals = {'*** Best', '** Better', '* Good'}, idx = 1, offset = 0 },\n"
"      { name = 'Color Space',         sid = 0x54, vals = {'sRGB', 'AdobeRGB'}, idx = 1, offset = 0 },\n"
"      { name = 'Image Tone',          vals = {'Bright', 'Natural'}, idx = 2 },\n"
"      { name = 'Digital Preview',     action = 'preview', vals = {'Open Layer A ->'}, idx = 1 },\n"
"    }\n"
"  },\n"
"  {\n"
"    name = 'Playback', short = 'PLAY', accent = 0x2E8B57,\n"
"    items = {\n"
"      { name = 'Shot Log Viewer',     action = 'shots', vals = {'Open ->'}, idx = 1 },\n"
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
"      { name = 'LCD Brightness',      sid = 0x98, vals = {'-7','-6','-5','-4','-3','-2','-1','0','+1','+2','+3','+4','+5','+6','+7'}, idx = 8, offset = 0 },\n"
"      { name = 'USB Connection',      usb = true, vals = {'CDC Serial (REPL)', 'Mass Storage (SD)', 'Off'}, idx = 1 },\n"
"      { name = 'Language',            vals = {'English','Deutsch','Francais','Japanese'}, idx = 1 },\n"
"      { name = 'Video Out',           sid = 0xaa, vals = {'NTSC', 'PAL'}, idx = 1 },\n"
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
"      { name = 'Using Aperture Ring', sid = 0xd2, vals = {'Prohibited', 'Permitted'}, idx = 2, offset = 0 },\n"
"      { name = 'Focus Confirm (MF)',  vals = {'Off', 'On (SAFOX)'}, idx = 2 },\n"
"      { name = 'Catch-in Focus',      vals = {'Off', 'On'}, idx = 1 },\n"
"      { name = 'SR Focal Length',     vals = {'35mm','50mm','58mm','85mm','135mm'}, idx = 3 },\n"
"      { name = 'RAW Button Action',   vals = {'M42 Lens Menu', 'SD Lua Browser', 'HW Diagnostics', 'Fn Quick Menu'}, idx = 1 },\n"
"    }\n"
"  }\n"
"}\n"
"\n"
"local function get_item_idx(it)\n"
"  if it.usb then\n"
"    local m = cam.usb_mode()\n"
"    if m == 'cdc' then return 1 elseif m == 'msc' then return 2 else return 3 end\n"
"  end\n"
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
"  if it.usb then\n"
"    cam.usb_mode(nxt == 1 and 'cdc' or (nxt == 2 and 'msc' or 'off'))\n"
"    return\n"
"  end\n"
"  if it.sid then\n"
"    local val = (nxt - 1) + (it.offset or 0)\n"
"    cam.setting_set(it.sid, val)\n"
"    if it.sid == 0x98 then cam.set_lcd_brightness(val) end\n"
"  end\n"
"end\n"
"\n"
"local function draw_menu()\n"
"  local t = tabs[tab_idx]\n"
"  if built_screen == 'menu' and menu_built_tab == tab_idx then\n"
"    -- Fast dirty-rect update: touch ONLY changed row widgets (no full-screen repaint!)\n"
"    for i, it in ipairs(t.items) do\n"
"      local rw = menu_rows_ui[i]\n"
"      local sel = (i == row_idx)\n"
"      local val = it.vals[get_item_idx(it)] or '?'\n"
"      local vtxt = sel and ('< ' .. val .. ' >') or val\n"
"      if rw.sel ~= sel then\n"
"        local bg = sel and 0xC97A10 or ((i % 2 == 0) and 0x1D212A or 0x181B22)\n"
"        local bd = sel and 0xFFD27D or 0x2A303C\n"
"        ui.set_box(rw.box, bg, bd, sel and 2 or 1)\n"
"        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)\n"
"        ui.set_color(rw.vlbl, sel and 0xFFFFFF or 0xF5C76B)\n"
"        rw.sel = sel\n"
"      end\n"
"      if rw.vtxt ~= vtxt then\n"
"        ui.set_text(rw.vlbl, vtxt)\n"
"        rw.vtxt = vtxt\n"
"      end\n"
"    end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x101216)\n"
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
"  menu_rows_ui = {}\n"
"  for i, it in ipairs(t.items) do\n"
"    local y = 74 + (i - 1) * 48\n"
"    local sel = (i == row_idx)\n"
"    local bg = sel and 0xC97A10 or ((i % 2 == 0) and 0x1D212A or 0x181B22)\n"
"    local bd = sel and 0xFFD27D or 0x2A303C\n"
"    local bx = ui.box(24, y, 592, 42, bg, bd, 5, sel and 2 or 1)\n"
"    local nl = ui.label(it.name, 38, y + 11, sel and 0x101216 or 0xECEFF4, 16)\n"
"    local val = it.vals[get_item_idx(it)] or '?'\n"
"    local vtxt = sel and ('< ' .. val .. ' >') or val\n"
"    local vl = ui.label(vtxt, 382, y + 11, sel and 0xFFFFFF or 0xF5C76B, 16)\n"
"    menu_rows_ui[i] = { box = bx, nlbl = nl, vlbl = vl, sel = sel, vtxt = vtxt }\n"
"  end\n"
"  -- Bottom Pentax K10D key legend bar\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label(cam.model() .. ' FW ' .. cam.fw_version() .. '  |  L/R: Tab   U/D: Select   OK: Change   MENU: Info', 26, 438, 0xD0D7E2, 14)\n"
"  built_screen = 'menu'\n"
"  menu_built_tab = tab_idx\n"
"  ui.render()\n"
"end\n"
"\n"
"local fn_items = {\n"
"  up    = { title = 'Drive Mode',    vals = {'Single', 'Continuous', 'Self-Timer 12s', 'Self-Timer 2s', 'Auto Bracket'}, idx = 1 },\n"
"  down  = { title = 'White Balance', vals = {'AWB', 'Daylight', 'Shade', 'Cloudy', 'Tungsten', 'Manual K'}, idx = 1 },\n"
"  left  = { title = 'Flash Mode',    vals = {'Auto', 'Flash On', 'Slow Sync', 'Wireless', 'Off'}, idx = 5 },\n"
"  right = { title = 'ISO Speed',     vals = {'ISO 100', 'ISO 200', 'ISO 400', 'ISO 800', 'ISO 1600'}, idx = 2 },\n"
"}\n"
"local fn_sel = 'right'\n"
"\n"
"local function draw_fn()\n"
"  local layout = {\n"
"    { key = 'up',    x = 180, y = 84,  w = 280, h = 92, tag = '[UP]' },\n"
"    { key = 'left',  x = 20,  y = 194, w = 280, h = 92, tag = '[LEFT]' },\n"
"    { key = 'right', x = 340, y = 194, w = 280, h = 92, tag = '[RIGHT]' },\n"
"    { key = 'down',  x = 180, y = 304, w = 280, h = 92, tag = '[DOWN]' },\n"
"  }\n"
"  if built_screen == 'fn' then\n"
"    for _, b in ipairs(layout) do\n"
"      local it = fn_items[b.key]\n"
"      local uiw = fn_cards_ui[b.key]\n"
"      local sel = (fn_sel == b.key)\n"
"      local v = it.vals[it.idx]\n"
"      local vtxt = sel and ('< ' .. v .. ' >') or v\n"
"      if uiw.sel ~= sel then\n"
"        ui.set_box(uiw.box, sel and 0xC97A10 or 0x1B212C, sel and 0xFFD27D or 0x3A4354, sel and 3 or 1)\n"
"        ui.set_color(uiw.tlbl, sel and 0x101216 or 0x9AA5B4)\n"
"        ui.set_color(uiw.vlbl, sel and 0xFFFFFF or 0xF5C76B)\n"
"        uiw.sel = sel\n"
"      end\n"
"      if uiw.vtxt ~= vtxt then\n"
"        ui.set_text(uiw.vlbl, vtxt)\n"
"        uiw.vtxt = vtxt\n"
"      end\n"
"    end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0E1218)\n"
"  ui.box(14, 14, 612, 50, 0x1A202C, 0xD49B2A, 6, 2)\n"
"  ui.label(cam.model() .. '  Fn MENU', 28, 26, 0xFFFFFF, 20)\n"
"  ui.label('4-Way: Pick  |  E-Dial/OK: Change', 378, 30, 0xF5C76B, 14)\n"
"  fn_cards_ui = {}\n"
"  for _, b in ipairs(layout) do\n"
"    local it = fn_items[b.key]\n"
"    local sel = (fn_sel == b.key)\n"
"    local bx = ui.box(b.x, b.y, b.w, b.h, sel and 0xC97A10 or 0x1B212C, sel and 0xFFD27D or 0x3A4354, 8, sel and 3 or 1)\n"
"    local tl = ui.label(b.tag .. ' ' .. it.title, b.x + 14, b.y + 14, sel and 0x101216 or 0x9AA5B4, 14)\n"
"    local v = it.vals[it.idx]\n"
"    local vtxt = sel and ('< ' .. v .. ' >') or v\n"
"    local vl = ui.label(vtxt, b.x + 14, b.y + 44, sel and 0xFFFFFF or 0xF5C76B, 20)\n"
"    fn_cards_ui[b.key] = { box = bx, tlbl = tl, vlbl = vl, sel = sel, vtxt = vtxt }\n"
"  end\n"
"  ui.box(14, 424, 612, 44, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('OK / E-Dial: Step Value   |   Fn / INFO: Shooting Info   |   MENU: Main Menu', 26, 437, 0xD0D7E2, 14)\n"
"  built_screen = 'fn'\n"
"  ui.render()\n"
"end\n"
"\n"
"local m42_lenses = {\n"
"  { name = 'Helios 44-2 58mm f/2.0',    fl = '58mm', stops = {'1.4','2.0','2.8','4.0','5.6','8.0','11','16'}, min_i = 2, stop_i = 3 },\n"
"  { name = 'Yashica ML 50mm f/1.4',     fl = '50mm', stops = {'1.4','2.0','2.8','4.0','5.6','8.0','11','16'}, min_i = 1, stop_i = 1 },\n"
"  { name = 'Super-Takumar 55mm f/1.8',  fl = '55mm', stops = {'1.8','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },\n"
"  { name = 'SMC Takumar 35mm f/2.0',    fl = '35mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },\n"
"  { name = 'Jupiter-9 85mm f/2.0',      fl = '85mm', stops = {'2.0','2.8','4.0','5.6','8.0','11','16'},       min_i = 1, stop_i = 2 },\n"
"  { name = 'Super-Takumar 135mm f/2.5', fl = '135mm',stops = {'2.5','4.0','5.6','8.0','11','16','22'},        min_i = 1, stop_i = 2 },\n"
"}\n"
"local m42_idx = 1\n"
"local ev_steps = 0 -- in 1/3 EV (-6..+6 => -2.0..+2.0)\n"
"local ev_labels = {'-2.0','-1.7','-1.3','-1.0','-0.7','-0.3','0.0','+0.3','+0.7','+1.0','+1.3','+1.7','+2.0'}\n"
"local mf_locked = false\n"
"local tv_table = {'1/4000','1/2000','1/1000','1/500','1/250','1/125','1/60','1/30','1/15','1/8','1/4','1/2','1s'}\n"
"\n"
"local function load_m42_state()\n"
"  local txt = cam.read_sd_file('C:\\\\M42LENS.TXT')\n"
"  if not txt then return end\n"
"  cam.setting_set(0xd2, 1)\n"
"  for i, l in ipairs(m42_lenses) do\n"
"    if string.find(txt, l.name, 1, true) then\n"
"      m42_idx = i\n"
"      for si, st in ipairs(l.stops) do\n"
"        if string.find(txt, '@ F' .. st .. ' ', 1, true) then l.stop_i = si; break end\n"
"      end\n"
"      break\n"
"    end\n"
"  end\n"
"end\n"
"\n"
"local function save_m42_state()\n"
"  local l = m42_lenses[m42_idx]\n"
"  cam.setting_set(0xd2, 1)\n"
"  cam.write_sd_file('C:\\\\M42LENS.TXT', l.name .. ' @ F' .. l.stops[l.stop_i] .. ' (' .. l.fl .. ')\\n')\n"
"end\n"
"\n"
"local function draw_m42_menu()\n"
"  if built_screen == 'm42' then\n"
"    for i, l in ipairs(m42_lenses) do\n"
"      local rw = m42_rows_ui[i]\n"
"      local sel = (i == m42_idx)\n"
"      local ftxt = 'F ' .. l.stops[l.stop_i] .. '  (' .. l.fl .. ')'\n"
"      if rw.sel ~= sel then\n"
"        ui.set_box(rw.box, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, sel and 2 or 1)\n"
"        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)\n"
"        ui.set_color(rw.flbl, sel and 0xFFFFFF or 0x88C0D0)\n"
"        rw.sel = sel\n"
"      end\n"
"      if rw.ftxt ~= ftxt then\n"
"        ui.set_text(rw.flbl, ftxt)\n"
"        rw.ftxt = ftxt\n"
"      end\n"
"    end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0D1117)\n"
"  ui.box(14, 14, 612, 52, 0x1A202C, 0xD49B2A, 6, 2)\n"
"  ui.label('M42 / MANUAL LENS PROFILES', 28, 28, 0xFFFFFF, 20)\n"
"  ui.label('SR + Av Metering', 462, 32, 0xF5C76B, 14)\n"
"  ui.box(14, 76, 612, 340, 0x161B24, 0x3A404D, 6, 2)\n"
"  m42_rows_ui = {}\n"
"  for i, l in ipairs(m42_lenses) do\n"
"    local y = 88 + (i - 1) * 52\n"
"    local sel = (i == m42_idx)\n"
"    local ftxt = 'F ' .. l.stops[l.stop_i] .. '  (' .. l.fl .. ')'\n"
"    local bx = ui.box(26, y, 588, 44, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, 5, sel and 2 or 1)\n"
"    local nl = ui.label(l.name, 40, y + 12, sel and 0x101216 or 0xECEFF4, 16)\n"
"    local fl = ui.label(ftxt, 440, y + 12, sel and 0xFFFFFF or 0x88C0D0, 16)\n"
"    m42_rows_ui[i] = { box = bx, nlbl = nl, flbl = fl, sel = sel, ftxt = ftxt }\n"
"  end\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('U/D: Pick Lens  |  Front Dial: F-Stop  |  OK: Activate & Save to SD', 26, 438, 0xD0D7E2, 14)\n"
"  built_screen = 'm42'\n"
"  ui.render()\n"
"end\n"
"\n"
"local recipes = {\n"
"  { name = 'Stock Neutral',    tag = 'STD',  con = '0',  sat = '0',  desq = '1.00x', c1 = 0xD9534F, c2 = 0x5CB85C, c3 = 0x428BCA, desc = 'Balanced sRGB CCM',       desc2 = 'Linear tone curve',\n"
"    ccm = {0x400,0x000,0x000, 0x000,0x400,0x000, 0x000,0x000,0x400}, chr = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100} },\n"
"  { name = 'Kodachrome 64',    tag = 'K64',  con = '+2', sat = '+1', desq = '1.00x', c1 = 0xE05A2B, c2 = 0xD4A23A, c3 = 0x2C6B8A, desc = 'Warm amber/red slide',    desc2 = 'Deep shadow contrast',\n"
"    ccm = {0x480,0x040,0xfc0, 0x020,0x3f0,0xfe0, 0xfd0,0x010,0x420}, chr = {0x120,0x010,0x000, 0x000,0x110,0x000, 0x000,0x000,0x118} },\n"
"  { name = 'Tri-X 400 B&W',    tag = 'BW',   con = '+3', sat = '-4', desq = '1.00x', c1 = 0xE5E5E5, c2 = 0x8C8C8C, c3 = 0x333333, desc = 'High-contrast mono',      desc2 = 'Red filter R55/G35/B10',\n"
"    ccm = {0x233,0x166,0x066, 0x233,0x166,0x066, 0x233,0x166,0x066}, chr = {0x140,0x000,0x000, 0x000,0x000,0x000, 0x000,0x000,0x000} },\n"
"  { name = 'Portra 400',       tag = 'P400', con = '-1', sat = '0',  desq = '1.00x', c1 = 0xE89B74, c2 = 0xC8B48A, c3 = 0x6F9BB8, desc = 'Soft highlight rolloff',  desc2 = 'Warm natural skin tones',\n"
"    ccm = {0x430,0x020,0xff0, 0x010,0x400,0xff0, 0xff0,0x020,0x3d0}, chr = {0x0f0,0x008,0x000, 0x000,0x0f8,0x000, 0x000,0x000,0x0f0} },\n"
"  { name = 'CineStill 800T',   tag = '800T', con = '+1', sat = '+1', desq = '1.33x', c1 = 0xE24A3B, c2 = 0x3BA3A8, c3 = 0x1E4B7A, desc = 'Tungsten cool shadows',   desc2 = 'Anamorphic 1.33x mode',\n"
"    ccm = {0x3c0,0x020,0x020, 0xff0,0x410,0x020, 0xfe0,0x030,0x490}, chr = {0x110,0x000,0x000, 0x000,0x120,0x010, 0x000,0x000,0x130} },\n"
"  { name = 'Velvia 50',        tag = 'V50',  con = '+2', sat = '+3', desq = '1.00x', c1 = 0xD92B6B, c2 = 0x28A745, c3 = 0x1D5FD6, desc = 'Vivid landscape slide',   desc2 = 'Rich greens & deep blues',\n"
"    ccm = {0x4c0,0xfa0,0xfa0, 0xfb0,0x4a0,0xfb0, 0xfa0,0xfb0,0x4b0}, chr = {0x138,0x000,0x000, 0x000,0x150,0x000, 0x000,0x000,0x148} },\n"
"  { name = 'Custom SD LUT',    tag = 'CUST', con = 'SD', sat = 'SD', desq = '1.00x', c1 = 0xA855F7, c2 = 0x38BDF8, c3 = 0xF59E0B, desc = 'Loaded from C:\\\\CUSTOM.LUT', desc2 = 'Edit live in Custom CCM Lab',\n"
"    ccm = {0x400,0x000,0x000, 0x000,0x400,0x000, 0x000,0x000,0x400}, chr = {0x100,0x000,0x000, 0x000,0x100,0x000, 0x000,0x000,0x100} },\n"
"}\n"
"local recipe_idx = 1\n"
"local redev_idx = 3\n"
"local lab = { r = 0, g = 0, b = 0, warm = 0, desq_i = 1 }\n"
"local lab_desq = {'1.00x', '1.33x', '1.50x', '1.80x', '2.00x'}\n"
"local lab_row = 1\n"
"local lab_msg = ''\n"
"\n"
"local function lab_build_ccm()\n"
"  local rr = 0x400 + lab.r * 0x30 + lab.warm * 0x20\n"
"  local gg = 0x400 + lab.g * 0x30\n"
"  local bb = 0x400 + lab.b * 0x30 - lab.warm * 0x20\n"
"  if rr < 0x100 then rr = 0x100 elseif rr > 0x700 then rr = 0x700 end\n"
"  if gg < 0x100 then gg = 0x100 elseif gg > 0x700 then gg = 0x700 end\n"
"  if bb < 0x100 then bb = 0x100 elseif bb > 0x700 then bb = 0x700 end\n"
"  return { rr, 0, 0, 0, gg, 0, 0, 0, bb }\n"
"end\n"
"\n"
"local function sync_custom_recipe()\n"
"  local m = lab_build_ccm()\n"
"  recipes[7].ccm = m\n"
"  recipes[7].desq = lab_desq[lab.desq_i]\n"
"  recipes[7].desc = string.format('SD LUT R:%+d G:%+d B:%+d W:%+d', lab.r, lab.g, lab.b, lab.warm)\n"
"  recipes[7].desc2 = string.format('CCM %03X/%03X/%03X %s', m[1], m[5], m[9], lab_desq[lab.desq_i])\n"
"end\n"
"\n"
"local function load_lab_lut()\n"
"  local txt = cam.read_sd_file('C:\\\\CUSTOM.LUT')\n"
"  if not txt then sync_custom_recipe(); return end\n"
"  local rr, gg, bb, ww, dq = string.match(txt, 'r=([%-]?%d+)%s+g=([%-]?%d+)%s+b=([%-]?%d+)%s+warm=([%-]?%d+)%s+desq=([%d%.x]+)')\n"
"  if rr then\n"
"    lab.r = tonumber(rr) or 0\n"
"    lab.g = tonumber(gg) or 0\n"
"    lab.b = tonumber(bb) or 0\n"
"    lab.warm = tonumber(ww) or 0\n"
"    for i, s in ipairs(lab_desq) do\n"
"      if s == dq then lab.desq_i = i; break end\n"
"    end\n"
"  end\n"
"  sync_custom_recipe()\n"
"end\n"
"\n"
"local function apply_lab_hw()\n"
"  sync_custom_recipe()\n"
"  cam.prime_set_ccm(1, lab_build_ccm())\n"
"  cam.prime_set_chroma(true, {0x100,0,0, 0,0x100,0, 0,0,0x100})\n"
"end\n"
"\n"
"local function save_lab_lut()\n"
"  sync_custom_recipe()\n"
"  local m = lab_build_ccm()\n"
"  local s = string.format('LAB r=%d g=%d b=%d warm=%d desq=%s CCM=%03X,%03X,%03X\\n', lab.r, lab.g, lab.b, lab.warm, lab_desq[lab.desq_i], m[1], m[5], m[9])\n"
"  cam.write_sd_file('C:\\\\CUSTOM.LUT', s)\n"
"  lab_msg = string.format('Saved C:\\\\CUSTOM.LUT (CCM %03X/%03X/%03X)', m[1], m[5], m[9])\n"
"end\n"
"\n"
"local function draw_lab()\n"
"  local rows = {\n"
"    { name = 'Red Gain',   val = string.format('%+d', lab.r),    bar = 50 + lab.r * 12,    col = 0xEF4444 },\n"
"    { name = 'Green Gain', val = string.format('%+d', lab.g),    bar = 50 + lab.g * 12,    col = 0x22C55E },\n"
"    { name = 'Blue Gain',  val = string.format('%+d', lab.b),    bar = 50 + lab.b * 12,    col = 0x3B82F6 },\n"
"    { name = 'Warmth R/B', val = string.format('%+d', lab.warm), bar = 50 + lab.warm * 12, col = 0xF59E0B },\n"
"    { name = 'De-Squeeze', val = lab_desq[lab.desq_i],           bar = lab.desq_i * 20,    col = 0xA855F7 },\n"
"  }\n"
"  local cc = {{0xc2,0x96,0x82},{0x62,0x7a,0x9d},{0x57,0x6c,0x43},{0xaf,0x36,0x3c},{0xe7,0xc7,0x1f},{0x38,0x3d,0x96}}\n"
"  local c0 = cam.mmio_read16(0x40100402) or 0\n"
"  local c4 = cam.mmio_read16(0x4010040a) or 0\n"
"  local c8 = cam.mmio_read16(0x40100412) or 0\n"
"  if built_screen == 'lab' and lab_ui then\n"
"    for i, r in ipairs(rows) do\n"
"      local rw = lab_ui.rows[i]\n"
"      local sel = (i == lab_row)\n"
"      if rw.sel ~= sel then\n"
"        ui.set_box(rw.box, sel and 0x2B2142 or 0x1C222E, sel and 0xC084FC or 0x2D3442, sel and 2 or 1)\n"
"        ui.set_color(rw.nlbl, sel and 0xFFFFFF or 0xD0D7E2)\n"
"        ui.set_color(rw.vlbl, sel and 0xF5C76B or 0x88C0D0)\n"
"        rw.sel = sel\n"
"      end\n"
"      if rw.val ~= r.val then ui.set_text(rw.vlbl, r.val); rw.val = r.val end\n"
"      if rw.bar_v ~= r.bar then ui.set_bar(rw.bar, r.bar); rw.bar_v = r.bar end\n"
"    end\n"
"    if lab_ui.msg ~= lab_msg then ui.set_text(lab_ui.msg_lbl, lab_msg); lab_ui.msg = lab_msg end\n"
"    if lab_ui.c0 ~= c0 or lab_ui.c4 ~= c4 or lab_ui.c8 ~= c8 then\n"
"      for pi, p in ipairs(cc) do\n"
"        local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])\n"
"        ui.set_box(lab_ui.out_sw[pi], out_c, 0xFFFFFF, 1)\n"
"      end\n"
"      ui.set_text(lab_ui.r_lbl, string.format('R Gain: 0x%03X', c0))\n"
"      ui.set_text(lab_ui.g_lbl, string.format('G Gain: 0x%03X', c4))\n"
"      ui.set_text(lab_ui.b_lbl, string.format('B Gain: 0x%03X', c8))\n"
"      lab_ui.c0 = c0; lab_ui.c4 = c4; lab_ui.c8 = c8\n"
"    end\n"
"    local dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]\n"
"    if lab_ui.dtxt ~= dtxt then ui.set_text(lab_ui.d_lbl, dtxt); lab_ui.dtxt = dtxt end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0B0F17)\n"
"  ui.box(14, 14, 612, 50, 0x1A202C, 0xA855F7, 6, 2)\n"
"  ui.label('CUSTOM CCM LAB (LIVE PRIME HW)', 28, 27, 0xFFFFFF, 20)\n"
"  ui.label('0x40100402', 524, 31, 0xC084FC, 14)\n"
"  ui.box(14, 74, 356, 342, 0x151B26, 0x3A404D, 6, 2)\n"
"  lab_ui = { rows = {}, out_sw = {}, c0 = c0, c4 = c4, c8 = c8, msg = lab_msg }\n"
"  for i, r in ipairs(rows) do\n"
"    local y = 86 + (i - 1) * 58\n"
"    local sel = (i == lab_row)\n"
"    local bx = ui.box(24, y, 336, 50, sel and 0x2B2142 or 0x1C222E, sel and 0xC084FC or 0x2D3442, 5, sel and 2 or 1)\n"
"    local nl = ui.label(r.name, 34, y + 6, sel and 0xFFFFFF or 0xD0D7E2, 14)\n"
"    local vl = ui.label(r.val, 290, y + 6, sel and 0xF5C76B or 0x88C0D0, 14)\n"
"    local br = ui.bar(34, y + 28, 314, 12, r.bar, r.col)\n"
"    lab_ui.rows[i] = { box = bx, nlbl = nl, vlbl = vl, bar = br, sel = sel, val = r.val, bar_v = r.bar }\n"
"  end\n"
"  lab_ui.msg_lbl = ui.label(lab_msg, 24, 386, 0x7ED321, 14)\n"
"  ui.box(382, 74, 244, 342, 0x151B26, 0xA855F7, 6, 2)\n"
"  ui.label('Live MMIO Output', 396, 90, 0xFFFFFF, 16)\n"
"  for pi, p in ipairs(cc) do\n"
"    local px = 396 + (pi - 1) * 36\n"
"    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]\n"
"    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])\n"
"    ui.box(px, 124, 32, 30, src_c, 0x4C566A, 3, 1)\n"
"    lab_ui.out_sw[pi] = ui.box(px, 160, 32, 36, out_c, 0xFFFFFF, 3, 1)\n"
"  end\n"
"  lab_ui.r_lbl = ui.label(string.format('R Gain: 0x%03X', c0), 396, 218, 0xEF4444, 16)\n"
"  lab_ui.g_lbl = ui.label(string.format('G Gain: 0x%03X', c4), 396, 248, 0x22C55E, 16)\n"
"  lab_ui.b_lbl = ui.label(string.format('B Gain: 0x%03X', c8), 396, 278, 0x3B82F6, 16)\n"
"  lab_ui.dtxt = 'Anamorphic: ' .. lab_desq[lab.desq_i]\n"
"  lab_ui.d_lbl = ui.label(lab_ui.dtxt, 396, 314, 0xF5C76B, 14)\n"
"  ui.label('OK -> C:\\\\CUSTOM.LUT', 396, 376, 0x7ED321, 14)\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('U/D: Param | L/R or Dial: Tune Live CCM | OK: Export LUT | MENU: Back', 26, 438, 0xD0D7E2, 14)\n"
"  built_screen = 'lab'\n"
"  ui.render()\n"
"end\n"
"local shot_count = 0\n"
"local last_shot_msg = ''\n"
"local shot_lines = {}\n"
"local shot_sel = 1\n"
"local photo_path = ''\n"
"local photo_info = ''\n"
"local photo_bytes = 0\n"
"local photo_hist = nil\n"
"local photo_rgb = nil\n"
"local photo_view_mode = 1 -- 1=EXIF+Luma, 2=RGB 3-Ch Parade+Stats, 3=Clean Fullscreen\n"
"local photo_dev_msg = ''\n"
"\n"
"local function load_shot_log()\n"
"  shot_lines = {}\n"
"  local txt = cam.read_sd_file('C:\\\\SHOTLOG.TXT')\n"
"  if not txt then return end\n"
"  for ln in string.gmatch(txt, '[^\\r\\n]+') do\n"
"    if string.sub(ln, 1, 1) == '#' then\n"
"      shot_lines[#shot_lines + 1] = ln\n"
"    end\n"
"  end\n"
"  if #shot_lines > shot_count then shot_count = #shot_lines end\n"
"  if #shot_lines > 0 then shot_sel = #shot_lines else shot_sel = 1 end\n"
"end\n"
"\n"
"local function open_shot_photo(idx)\n"
"  if #shot_lines == 0 then return false end\n"
"  if idx < 1 then idx = 1 elseif idx > #shot_lines then idx = #shot_lines end\n"
"  shot_sel = idx\n"
"  local ln = shot_lines[idx]\n"
"  local fname = string.match(ln, '(K10D_%d+%.BMP)')\n"
"  if not fname then\n"
"    local num = tonumber(string.match(ln, '^#(%d+)')) or idx\n"
"    fname = string.format('K10D_%03d.BMP', num)\n"
"  end\n"
"  local full = 'C:\\\\' .. fname\n"
"  local ok, fsz, h = cam.load_bmp_layer_a(full)\n"
"  if ok then\n"
"    photo_path = full\n"
"    photo_info = ln\n"
"    photo_bytes = fsz or 0\n"
"    photo_hist = h\n"
"    photo_rgb = cam.layer_a_rgb_stats()\n"
"    photo_dev_msg = ''\n"
"    screen = 'photo'\n"
"    return true\n"
"  end\n"
"  return false\n"
"end\n"
"\n"
"local function draw_photo_view()\n"
"  ui.clear()\n"
"  ui.set_bg(0xFF00FF) -- 0xF81F -> 4-bit alpha 0x0 showing real SD .BMP decoded in Layer A!\n"
"  if photo_view_mode == 3 then\n"
"    -- Clean borderless fullscreen playback (ZERO HUD over Hardware Layer A!)\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.box(0, 0, 640, 44, 0x080810, 0x2E8B57, 0, 1)\n"
"  ui.label(photo_view_mode == 2 and 'SD PLAYBACK [RGB PARADE]' or 'SD PLAYBACK [BMP -> LAYER A]', 16, 12, 0x7ED321, 16)\n"
"  ui.label(string.format('%s (%d KB)', photo_path, (photo_bytes // 1024)), 340, 12, 0xF5C76B, 16)\n"
"  if photo_view_mode == 2 and photo_rgb then\n"
"    -- Frosted-glass 3-Channel R / G / B Histogram + Exposure Telemetry panel\n"
"    ui.box(446, 56, 182, 238, 0x080810, 0x38BDF8, 0, 1)\n"
"    ui.label('RGB HISTOGRAM [BMP]', 456, 62, 0x38BDF8, 14)\n"
"    local chs = {\n"
"      { lbl = 'R', arr = photo_rgb.r, col = 0xEF4444, y0 = 114 },\n"
"      { lbl = 'G', arr = photo_rgb.g, col = 0x22C55E, y0 = 158 },\n"
"      { lbl = 'B', arr = photo_rgb.b, col = 0x3B82F6, y0 = 202 },\n"
"    }\n"
"    for _, ch in ipairs(chs) do\n"
"      ui.label(ch.lbl, 454, ch.y0 - 20, ch.col, 14)\n"
"      for i = 1, 16 do\n"
"        local h = ch.arr[i] or 0\n"
"        if h > 0 then ui.box(472 + (i - 1) * 9, ch.y0 - h, 7, h, ch.col, ch.col, 0, 0) end\n"
"      end\n"
"    end\n"
"    ui.label(string.format('Mean Y: %d / 255', photo_rgb.mean_y or 0), 456, 214, 0xECEFF4, 14)\n"
"    ui.label(string.format('Hi-Clip: %d%%  Shad: %d%%', photo_rgb.clip_pct or 0, photo_rgb.shad_pct or 0), 456, 238, 0xF5C76B, 14)\n"
"    ui.label('G: Re-Dev -> ' .. recipes[redev_idx].tag, 456, 264, 0x7ED321, 14)\n"
"  else\n"
"    -- Live 16-bin Luma Histogram computed directly from decoded SD .BMP pixels\n"
"    ui.box(464, 356, 164, 60, 0x080810, 0x2E8B57, 0, 1)\n"
"    ui.label('LUMA HIST [BMP]', 470, 360, 0x7ED321, 14)\n"
"    if photo_hist then\n"
"      for i = 1, 16 do\n"
"        local h = photo_hist[i] or 0\n"
"        if h > 0 then\n"
"          local bcol = (i >= 14) and 0xF5C76B or ((i <= 3) and 0x60A5FA or 0xE2E8F0)\n"
"          ui.box(470 + (i - 1) * 9, 412 - h, 7, h, bcol, bcol, 0, 0)\n"
"        end\n"
"      end\n"
"    end\n"
"  end\n"
"  ui.box(0, 424, 640, 56, 0x080810, 0x3A404D, 0, 1)\n"
"  if photo_dev_msg ~= '' then\n"
"    ui.label(photo_dev_msg, 16, 434, 0x00FF88, 14)\n"
"  else\n"
"    ui.label(string.sub(photo_info, 1, 74), 16, 434, 0xFFFFFF, 14)\n"
"  end\n"
"  ui.label('U/D: RGB/Full | L/R: Photo | Dial: ' .. recipes[redev_idx].tag .. ' | G: Re-Dev | OK: Back', 16, 456, 0x9AA5B4, 14)\n"
"  ui.render()\n"
"end\n"
"\n"
"local function draw_shots()\n"
"  if built_screen == 'shots' and shots_ui and shots_ui.n == #shot_lines and #shot_lines > 0 then\n"
"    for _, rw in ipairs(shots_ui.rows) do\n"
"      local sel = (rw.idx == shot_sel)\n"
"      if rw.sel ~= sel then\n"
"        ui.set_box(rw.box, sel and 0x1F2D24 or 0x1C222E, sel and 0x7ED321 or 0x2D3442, sel and 2 or 1)\n"
"        if rw.l1 then ui.set_color(rw.l1, sel and 0x7ED321 or 0xF5C76B) end\n"
"        rw.sel = sel\n"
"      end\n"
"    end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0B0F17)\n"
"  ui.box(14, 14, 612, 50, 0x1A202C, 0x2E8B57, 6, 2)\n"
"  ui.label('SHOT LOG & SD BMP PLAYBACK', 28, 27, 0xFFFFFF, 20)\n"
"  ui.label(tostring(#shot_lines) .. ' shots', 524, 31, 0x7ED321, 14)\n"
"  ui.box(14, 74, 612, 342, 0x151B26, 0x3A404D, 6, 2)\n"
"  shots_ui = { n = #shot_lines, rows = {} }\n"
"  if #shot_lines == 0 then\n"
"    ui.label('No shots logged yet (press Spacebar on Info or Live Preview).', 32, 112, 0xF5C76B, 16)\n"
"  else\n"
"    local start_i = math.max(1, #shot_lines - 5)\n"
"    local row = 0\n"
"    for i = #shot_lines, start_i, -1 do\n"
"      local y = 86 + row * 53\n"
"      local ln = shot_lines[i]\n"
"      local sel = (i == shot_sel)\n"
"      local p1, p2, p3 = string.match(ln, '^([^|]+)|([^|]+)|(.+)$')\n"
"      local bx = ui.box(24, y, 592, 46, sel and 0x1F2D24 or 0x1C222E, sel and 0x7ED321 or 0x2D3442, 5, sel and 2 or 1)\n"
"      local l1 = nil\n"
"      if p1 and p2 and p3 then\n"
"        l1 = ui.label(p1 .. '  ' .. p3, 34, y + 6, sel and 0x7ED321 or 0xF5C76B, 14)\n"
"        ui.label(p2, 34, y + 24, 0xECEFF4, 14)\n"
"      else\n"
"        ui.label(string.sub(ln, 1, 70), 34, y + 14, 0xECEFF4, 14)\n"
"      end\n"
"      shots_ui.rows[#shots_ui.rows + 1] = { idx = i, box = bx, l1 = l1, sel = sel }\n"
"      row = row + 1\n"
"    end\n"
"  end\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('U/D: Select  |  OK: View BMP on Layer A  |  MENU: Back', 26, 438, 0xD0D7E2, 14)\n"
"  built_screen = 'shots'\n"
"  ui.render()\n"
"end\n"
"\n"
"local function apply_recipe_hw()\n"
"  local r = recipes[recipe_idx]\n"
"  cam.prime_set_ccm(1, r.ccm)\n"
"  cam.prime_set_chroma(true, r.chr)\n"
"end\n"
"\n"
"local function load_recipe_state()\n"
"  local txt = cam.read_sd_file('C:\\\\RECIPE.TXT')\n"
"  if txt then\n"
"    for i, r in ipairs(recipes) do\n"
"      if string.find(txt, r.name, 1, true) then recipe_idx = i; break end\n"
"    end\n"
"  end\n"
"  apply_recipe_hw()\n"
"end\n"
"\n"
"local function save_recipe_state()\n"
"  local r = recipes[recipe_idx]\n"
"  apply_recipe_hw()\n"
"  cam.write_sd_file('C:\\\\RECIPE.TXT', r.name .. ' [' .. r.tag .. '] desq=' .. r.desq .. '\\n')\n"
"end\n"
"\n"
"local function draw_lut_menu()\n"
"  local cc = {{0xc2,0x96,0x82},{0x62,0x7a,0x9d},{0x57,0x6c,0x43},{0xaf,0x36,0x3c},{0xe7,0xc7,0x1f},{0x38,0x3d,0x96}}\n"
"  local cur = recipes[recipe_idx]\n"
"  if built_screen == 'lut' and lut_ui then\n"
"    for i, r in ipairs(recipes) do\n"
"      local rw = lut_ui.rows[i]\n"
"      local sel = (i == recipe_idx)\n"
"      if rw.sel ~= sel then\n"
"        ui.set_box(rw.box, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, sel and 2 or 1)\n"
"        ui.set_color(rw.nlbl, sel and 0x101216 or 0xECEFF4)\n"
"        ui.set_color(rw.tlbl, sel and 0xFFFFFF or 0x88C0D0)\n"
"        rw.sel = sel\n"
"      end\n"
"    end\n"
"    ui.set_box(lut_ui.card, 0x161B24, cur.c1, 2)\n"
"    ui.set_text(lut_ui.name_lbl, cur.name)\n"
"    for pi, p in ipairs(cc) do\n"
"      local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])\n"
"      ui.set_box(lut_ui.out_sw[pi], out_c, 0xFFFFFF, 1)\n"
"    end\n"
"    ui.set_text(lut_ui.con_lbl, 'Contrast:    ' .. cur.con)\n"
"    ui.set_text(lut_ui.sat_lbl, 'Saturation:  ' .. cur.sat)\n"
"    ui.set_text(lut_ui.desq_lbl, 'De-Squeeze:  ' .. cur.desq)\n"
"    ui.set_text(lut_ui.desc_lbl, cur.desc)\n"
"    ui.set_text(lut_ui.desc2_lbl, cur.desc2)\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0D1117)\n"
"  ui.box(14, 14, 612, 50, 0x1A202C, 0xE05A2B, 6, 2)\n"
"  ui.label('FILM RECIPES & COLOR LUTS', 28, 27, 0xFFFFFF, 20)\n"
"  ui.label('PRIME 0x40104000', 462, 31, 0xF5C76B, 14)\n"
"  ui.box(14, 74, 340, 342, 0x161B24, 0x3A404D, 6, 2)\n"
"  lut_ui = { rows = {}, out_sw = {} }\n"
"  for i, r in ipairs(recipes) do\n"
"    local y = 82 + (i - 1) * 46\n"
"    local sel = (i == recipe_idx)\n"
"    local bx = ui.box(24, y, 320, 40, sel and 0xC97A10 or 0x1E2430, sel and 0xFFD27D or 0x2D3442, 5, sel and 2 or 1)\n"
"    local nl = ui.label(r.name, 36, y + 10, sel and 0x101216 or 0xECEFF4, 16)\n"
"    local tl = ui.label(r.tag, 286, y + 12, sel and 0xFFFFFF or 0x88C0D0, 14)\n"
"    lut_ui.rows[i] = { box = bx, nlbl = nl, tlbl = tl, sel = sel }\n"
"  end\n"
"  lut_ui.card = ui.box(366, 74, 260, 342, 0x161B24, cur.c1, 6, 2)\n"
"  lut_ui.name_lbl = ui.label(cur.name, 382, 88, 0xFFFFFF, 20)\n"
"  ui.label('Live PRIME CCM Preview (MMIO)', 382, 118, 0x9AA5B4, 14)\n"
"  for pi, p in ipairs(cc) do\n"
"    local px = 382 + (pi - 1) * 38\n"
"    local src_c = (p[1] << 16) | (p[2] << 8) | p[3]\n"
"    local out_c = cam.prime_eval_ccm(p[1], p[2], p[3])\n"
"    ui.box(px, 140, 34, 26, src_c, 0x4C566A, 3, 1)\n"
"    lut_ui.out_sw[pi] = ui.box(px, 170, 34, 30, out_c, 0xFFFFFF, 3, 1)\n"
"  end\n"
"  lut_ui.con_lbl = ui.label('Contrast:    ' .. cur.con, 382, 212, 0xECEFF4, 16)\n"
"  lut_ui.sat_lbl = ui.label('Saturation:  ' .. cur.sat, 382, 240, 0xECEFF4, 16)\n"
"  lut_ui.desq_lbl = ui.label('De-Squeeze:  ' .. cur.desq, 382, 268, 0xF5C76B, 16)\n"
"  lut_ui.desc_lbl = ui.label(cur.desc, 382, 304, 0x88C0D0, 14)\n"
"  lut_ui.desc2_lbl = ui.label(cur.desc2, 382, 326, 0x88C0D0, 14)\n"
"  ui.label('HW 0x40100402 Live + SD Save', 382, 378, 0x7ED321, 14)\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('U/D: Pick | RIGHT: Custom CCM Lab | OK: Save SD | MENU: Back', 26, 438, 0xD0D7E2, 14)\n"
"  built_screen = 'lut'\n"
"  ui.render()\n"
"end\n"
"\n"
"local function draw_info()\n"
"  local tel = cam.telemetry()\n"
"  local lens = m42_lenses[m42_idx]\n"
"  local f_str = lens.stops[lens.stop_i]\n"
"  local tv_i = 2 + lens.stop_i + (fn_items.right.idx - 2) + (ev_steps // 3)\n"
"  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end\n"
"  local tv_txt = tv_table[tv_i]\n"
"  local f_txt = 'F ' .. f_str\n"
"  local iso_txt = fn_items.right.vals[fn_items.right.idx]\n"
"  local ev_txt = 'EV Comp ' .. (ev_labels[ev_steps + 7] or '0.0') .. '  WB: ' .. fn_items.down.vals[fn_items.down.idx]\n"
"  local bar_v = 50 + ev_steps * 8\n"
"  if bar_v < 0 then bar_v = 0 elseif bar_v > 100 then bar_v = 100 end\n"
"  local mf_txt = mf_locked and 'SAFOX FOCUS LOCK [OK]' or ('AF-Pt: ' .. (tel.af_point or 'Center') .. ' | MF Confirm')\n"
"  local drv_txt = 'Drive:  ' .. fn_items.up.vals[fn_items.up.idx]\n"
"  local shot_txt = (last_shot_msg ~= '') and last_shot_msg or 'Live Hardware: Front=F-Stop | Rear=EV | S=HalfPress | SPC=Shutter'\n"
"  local shot_col = (last_shot_msg ~= '') and 0x00FF88 or 0x9AA5B4\n"
"  if built_screen == 'info' and info_ui then\n"
"    if info_ui.mf ~= mf_locked then\n"
"      ui.set_box(info_ui.exp_box, 0x161B24, mf_locked and 0x7ED321 or 0x3A404D, 2)\n"
"      ui.set_color(info_ui.mf_lbl, mf_locked and 0x00FF88 or 0x7ED321)\n"
"      info_ui.mf = mf_locked\n"
"    end\n"
"    if info_ui.tv ~= tv_txt then ui.set_text(info_ui.tv_lbl, tv_txt); info_ui.tv = tv_txt end\n"
"    if info_ui.f ~= f_txt then ui.set_text(info_ui.f_lbl, f_txt); info_ui.f = f_txt end\n"
"    if info_ui.iso ~= iso_txt then ui.set_text(info_ui.iso_lbl, iso_txt); info_ui.iso = iso_txt end\n"
"    if info_ui.ev ~= ev_txt then ui.set_text(info_ui.ev_lbl, ev_txt); info_ui.ev = ev_txt end\n"
"    if info_ui.bar_v ~= bar_v then ui.set_bar(info_ui.ev_bar, bar_v); info_ui.bar_v = bar_v end\n"
"    if info_ui.mf_txt ~= mf_txt then ui.set_text(info_ui.mf_lbl, mf_txt); info_ui.mf_txt = mf_txt end\n"
"    if info_ui.drv ~= drv_txt then ui.set_text(info_ui.drv_lbl, drv_txt); info_ui.drv = drv_txt end\n"
"    if info_ui.shot ~= shot_txt then\n"
"      ui.set_text(info_ui.shot_lbl, shot_txt)\n"
"      ui.set_color(info_ui.shot_lbl, shot_col)\n"
"      info_ui.shot = shot_txt\n"
"    end\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  ui.set_bg(0x0D1117)\n"
"  ui.box(14, 14, 612, 54, 0x1A202C, 0xD49B2A, 6, 2)\n"
"  ui.label(cam.model() .. '   SHOOTING INFO   [Av]', 28, 28, 0xFFFFFF, 20)\n"
"  ui.label('FW ' .. cam.fw_version() .. ' Lua/LVGL', 440, 32, 0xF5C76B, 14)\n"
"  -- Exposure readout block (Front Dial = Manual F-stop, Rear Dial = EV Comp)\n"
"  local exp_bx = ui.box(14, 78, 360, 178, 0x161B24, mf_locked and 0x7ED321 or 0x3A404D, 6, 2)\n"
"  local tv_l = ui.label(tv_txt, 34, 96, 0xFFFFFF, 20)\n"
"  local f_l = ui.label(f_txt, 150, 96, 0xF5C76B, 20)\n"
"  local iso_l = ui.label(iso_txt, 250, 96, 0x88C0D0, 20)\n"
"  local ev_l = ui.label(ev_txt, 34, 140, 0xB8C0CC, 14)\n"
"  local ev_b = ui.bar(34, 168, 316, 18, bar_v, 0xF5A623)\n"
"  ui.label('-2      -1       0      +1      +2', 34, 194, 0x9AA5B4, 14)\n"
"  local mf_l = ui.label(mf_txt, 34, 222, mf_locked and 0x00FF88 or 0x7ED321, 14)\n"
"  -- Status badges right column (live Companion CPU + M42 Lens + settings!)\n"
"  ui.box(386, 78, 240, 178, 0x161B24, 0x3A404D, 6, 2)\n"
"  local ff = tabs[1].items[1].vals[get_item_idx(tabs[1].items[1])]\n"
"  local cs = tabs[1].items[5].vals[get_item_idx(tabs[1].items[5])]\n"
"  ui.label('Format: ' .. ff, 400, 94, 0xECEFF4, 16)\n"
"  local drv_l = ui.label(drv_txt, 400, 122, 0xECEFF4, 14)\n"
"  ui.label('Meter:  ' .. (tel.metering or 'Multi'), 400, 148, 0xF5C76B, 14)\n"
"  ui.label('SR:     ' .. (tel.sr_switch and 'ON' or 'OFF') .. ' (' .. lens.fl .. ')', 400, 174, 0x88C0D0, 14)\n"
"  ui.label('Color:  ' .. recipes[recipe_idx].tag .. ' (' .. cs .. ')', 400, 200, 0xD0D7E2, 14)\n"
"  local us = cam.usb_stats()\n"
"  local usb_tag = (us.mode == 'off') and 'OFF' or (string.upper(us.mode) .. (us.configured and ' [HOST]' or ' [WAIT]'))\n"
"  ui.label('USB:    ' .. usb_tag, 400, 226, us.configured and 0x7ED321 or 0x9AA5B4, 14)\n"
"  -- (Top LCD sync available via cam.top_lcd(icon, count) once companion enters shooting mode)\n"
"  -- Bottom quick status strip\n"
"  ui.box(14, 268, 612, 148, 0x161B24, 0x3A404D, 6, 1)\n"
"  ui.label('Lens: ' .. lens.name .. '  [Front Dial = F-Stop | RAW = Lens Menu]', 28, 282, 0xF5C76B, 14)\n"
"  local fkb, tkb = cam.sd_free_kb()\n"
"  local sd_str = (tkb > 0) and (tostring(fkb) .. '/' .. tostring(tkb) .. ' KB free') or 'No SD Card'\n"
"  ui.label('SD: ' .. sd_str .. '  |  RTC: ' .. cam.rtc_now(), 28, 310, 0x88C0D0, 14)\n"
"  ui.label('LCD (0x98): ' .. tostring(cam.setting_get(0x98)) .. ' | ApRing (0xD2): ' .. tostring(cam.setting_get(0xd2)) .. ' | Fmt (0x51): ' .. tostring(cam.setting_get(0x51)), 28, 338, 0xECEFF4, 14)\n"
"  local shot_l = ui.label(shot_txt, 28, 376, shot_col, 14)\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('MENU: Main | Fn: Quick | RAW: M42 | PRV: Film LUT | GREEN: SD', 26, 438, 0xD0D7E2, 14)\n"
"  info_ui = { exp_box = exp_bx, tv_lbl = tv_l, f_lbl = f_l, iso_lbl = iso_l, ev_lbl = ev_l, ev_bar = ev_b, mf_lbl = mf_l, drv_lbl = drv_l, shot_lbl = shot_l, mf = mf_locked, tv = tv_txt, f = f_txt, iso = iso_txt, ev = ev_txt, bar_v = bar_v, mf_txt = mf_txt, drv = drv_txt, shot = shot_txt }\n"
"  built_screen = 'info'\n"
"  ui.render()\n"
"end\n"
"\n"
"local sd_files = {}\n"
"local sd_idx = 1\n"
"local sd_msg = ''\n"
"local function scan_sd_scripts()\n"
"  sd_files = {}\n"
"  local roots = { {'C:\\\\', 'C:\\\\', '*.LUA'}, {'C:\\\\LUA', 'C:\\\\LUA\\\\', '*.LUA'} }\n"
"  for _, r in ipairs(roots) do\n"
"    local list = cam.list_dir(r[1], r[3], false)\n"
"    for _, f in ipairs(list) do\n"
"      sd_files[#sd_files + 1] = { path = r[2] .. f.name, name = f.name, size = f.size }\n"
"    end\n"
"  end\n"
"  if sd_idx > #sd_files then sd_idx = 1 end\n"
"end\n"
"\n"
"local function draw_sd_browser()\n"
"  ui.clear()\n"
"  ui.set_bg(0x0D1117)\n"
"  ui.box(14, 14, 612, 52, 0x1A202C, 0x2E8B57, 6, 2)\n"
"  ui.label('SD CARD LUA SCRIPTS', 28, 28, 0xFFFFFF, 20)\n"
"  local fkb, tkb = cam.sd_free_kb()\n"
"  ui.label((tkb > 0) and (tostring(fkb) .. ' KB free') or 'No SD', 470, 32, 0x7ED321, 14)\n"
"  ui.box(14, 78, 612, 336, 0x161B24, 0x3A404D, 6, 2)\n"
"  if #sd_files == 0 then\n"
"    ui.label('No *.LUA scripts found on C:\\\\ or C:\\\\LUA', 36, 110, 0xF5C76B, 16)\n"
"    ui.label('Drop any MENU.LUA onto SD card to override or extend menus.', 36, 146, 0x9AA5B4, 14)\n"
"  else\n"
"    for i = 1, math.min(#sd_files, 6) do\n"
"      local f = sd_files[i]\n"
"      local y = 92 + (i - 1) * 50\n"
"      local sel = (i == sd_idx)\n"
"      ui.box(26, y, 588, 42, sel and 0x2E8B57 or 0x1E2430, sel and 0xFFFFFF or 0x2D3442, 4, sel and 2 or 1)\n"
"      ui.label(f.path, 40, y + 11, sel and 0xFFFFFF or 0xE5E9F0, 16)\n"
"      ui.label(tostring(f.size) .. ' B', 480, y + 12, sel and 0xFFFFFF or 0x88C0D0, 14)\n"
"    end\n"
"  end\n"
"  if sd_msg ~= '' then\n"
"    ui.label(sd_msg, 28, 390, 0xF5A623, 14)\n"
"  end\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('U/D: Select   |   OK: Run Script   |   MENU: Back to Main Menu', 26, 438, 0xD0D7E2, 14)\n"
"  ui.render()\n"
"end\n"
"\n"
"local function draw_diag()\n"
"  ui.clear()\n"
"  ui.set_bg(0x0B0F17)\n"
"  ui.box(14, 14, 612, 50, 0x1A202C, 0x38BDF8, 6, 2)\n"
"  ui.label('K10D HW TELEMETRY', 28, 27, 0xFFFFFF, 20)\n"
"  ui.label('Live MMIO + CPUCOM', 448, 31, 0x38BDF8, 14)\n"
"  local tel = cam.telemetry()\n"
"  local ae  = cam.ae_info()\n"
"  local af  = cam.af_info()\n"
"  ui.box(14, 74, 612, 112, 0x151B26, 0x3A404D, 6, 1)\n"
"  ui.label('COMPANION CPU PACKETS (A/B/C/D/R/Y)', 28, 86, 0xF5C76B, 14)\n"
"  ui.label('AE (Pkt C): TvD=' .. tostring(ae.tvd) .. '  AvD=' .. tostring(ae.avd) .. '  SvD=' .. tostring(ae.svd) .. '  XvD=' .. tostring(ae.xvd), 28, 112, 0xECEFF4, 16)\n"
"  ui.label('AF (Pkt D/V/W): pint=' .. tostring(af.pint_um) .. 'um  shift=' .. tostring(af.pint_shift_um) .. 'um  SR=' .. tostring(tel.sr_status), 28, 144, 0x88C0D0, 16)\n"
"  ui.box(14, 198, 612, 134, 0x151B26, 0x3A404D, 6, 1)\n"
"  ui.label('MILBEAUT M-4 / PRIME LIVE MMIO REGISTERS', 28, 210, 0x7ED321, 14)\n"
"  local r_ccm0 = cam.mmio_read16(0x40100402) or 0\n"
"  local r_ccm4 = cam.mmio_read16(0x4010040a) or 0\n"
"  local r_ccm8 = cam.mmio_read16(0x40100412) or 0\n"
"  local r_chr0 = cam.mmio_read16(0x40100b02) or 0\n"
"  local di     = cam.display_info()\n"
"  local hs     = cam.hw_sensors()\n"
"  local mi     = cam.mem_info()\n"
"  ui.label(string.format('PRIME CCM [R,G,B]: 0x%03X / 0x%03X / 0x%03X  |  Chr: 0x%03X', r_ccm0, r_ccm4, r_ccm8, r_chr0), 28, 238, 0xECEFF4, 16)\n"
"  ui.label(string.format('LayerB FB: 0x%08X  |  LayerA: 0x%08X', di.layer_b or 0, di.layer_a or 0), 28, 270, 0xECEFF4, 16)\n"
"  ui.label(string.format('LensID: 0x%02X (%s) | Act: %d | Temp: %dC | D2=%d', hs.lens_id or 0, (hs.lens_id or 0) == 0 and 'M42' or 'K', hs.shutter_cnt or 0, hs.temp_c or 0, cam.setting_get(0xd2)), 28, 300, 0xF5C76B, 14)\n"
"  ui.box(14, 344, 612, 70, 0x151B26, 0x3A404D, 6, 1)\n"
"  local us = cam.usb_stats()\n"
"  ui.label(string.format('USB 2.0 HDC: %s (%s) | RX:%d TX:%d | MSC R:%d W:%d | REPL:%d', string.upper(us.mode), us.configured and 'HOST' or 'WAIT', us.rx or 0, us.tx or 0, us.msc_reads or 0, us.msc_writes or 0, us.cdc_cmds or 0), 28, 356, us.configured and 0x7ED321 or 0x88C0D0, 14)\n"
"  ui.label(string.format('MEM: Lua %dKB | Heap %d/%dKB (pool %dKB) | RTOS %d pools', mi.lua_kb or 0, (mi.heap_cur or 0)//1024, (mi.heap_peak or 0)//1024, (mi.sys_heap_bytes or 0)//1024, mi.rtos_pools or 0), 28, 382, 0x9AA5B4, 14)\n"
"  ui.box(14, 426, 612, 42, 0x1D212A, 0x3A404D, 6, 1)\n"
"  ui.label('AEL / DISP: Close   |   MENU: Main Menu   |   INFO: Shooting Info', 26, 438, 0xD0D7E2, 14)\n"
"  ui.render()\n"
"end\n"
"\n"
"local prev_assist_idx = 1\n"
"local prev_assist_names = { 'CLEAN', 'PEAKING [RED]', 'ZEBRAS [90%+]' }\n"
"local prev_aspect_names = { '4:3 FULL', '1.33x 16:9', '1.50x CINE', '1.80x 2.40:1', '2.00x SCOPE' }\n"
"local prev_matte_y      = { 44, 60, 80, 106, 120 }\n"
"local prev_zoom2x       = false\n"
"local drive_mode        = 1 -- 1=SINGLE, 2=AEB3 (-1/0/+1 EV), 3=TL3 (3-Frame Timelapse)\n"
"local drive_tags        = { '', 'AEB3 ', 'TL3 ' }\n"
"\n"
"local function draw_preview()\n"
"  local hist = cam.layer_a_preview(prev_assist_idx - 1, lab.desq_i - 1, ev_steps, prev_zoom2x)\n"
"  ui.clear()\n"
"  ui.set_bg(0xFF00FF) -- 0xF81F -> 4-bit hardware alpha 0x0 (transparent Layer A viewport!)\n"
"  local lens = m42_lenses[m42_idx]\n"
"  local r = recipes[recipe_idx]\n"
"  local tv_i = 2 + lens.stop_i + (fn_items.right.idx - 2) + (ev_steps // 3)\n"
"  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end\n"
"  local ev_str = (ev_labels[ev_steps + 7] or '0.0') .. 'EV'\n"
"  -- Top frosted-glass HUD bar (0x080810 -> RGB565 0x0842 -> 4-bit alpha 0xB!)\n"
"  ui.box(0, 0, 640, 44, 0x080810, 0xD49B2A, 0, 1)\n"
"  ui.label(prev_zoom2x and 'MF LOUPE [2.0x]' or 'LIVE PREVIEW [A+B]', 16, 12, prev_zoom2x and 0x00FF88 or 0xFFFFFF, 16)\n"
"  local acol = (prev_assist_idx == 2) and 0xFF4D4D or ((prev_assist_idx == 3) and 0xF5C76B or 0x34D399)\n"
"  ui.label(prev_assist_names[prev_assist_idx], 208, 12, acol, 16)\n"
"  local dcol = (drive_mode == 2) and 0x38BDF8 or ((drive_mode == 3) and 0x00FF88 or 0xF5C76B)\n"
"  ui.label((drive_tags[drive_mode] or '') .. 'CCM:' .. r.tag .. ' ' .. ev_str, 412, 12, dcol, 16)\n"
"  -- Dynamic cinema frame-guide bars & aspect badge synced with Anamorphic De-Squeeze\n"
"  local gy = prev_matte_y[lab.desq_i] or 100\n"
"  if lab.desq_i > 1 then\n"
"    ui.box(0, gy, 640, 2, 0xF5C76B, 0xF5C76B, 0, 0)\n"
"    ui.box(0, 480 - gy - 2, 640, 2, 0xF5C76B, 0xF5C76B, 0, 0)\n"
"  end\n"
"  ui.box(10, gy + 5, 132, 22, 0x080810, 0xF5C76B, 0, 1)\n"
"  ui.label(prev_aspect_names[lab.desq_i], 16, gy + 8, 0xF5C76B, 14)\n"
"  -- Picture-in-Picture 2x Loupe crop minimap when 2x MF Loupe is active\n"
"  if prev_zoom2x then\n"
"    ui.box(10, gy + 32, 84, 60, 0x080810, 0x9AA5B4, 0, 1)\n"
"    ui.box(31, gy + 45, 42, 30, 0x080810, 0x00FF88, 0, 2)\n"
"    ui.label('2x', 44, gy + 52, 0x00FF88, 14)\n"
"  end\n"
"  -- Center SAFOX MF focus confirmation bracket\n"
"  ui.box(296, 216, 48, 48, 0xFF00FF, mf_locked and 0x00FF88 or 0xF5C76B, 0, 2)\n"
"  -- Live 16-bin Layer A Luma Histogram (frosted-glass bottom-right overlay)\n"
"  ui.box(464, 356, 164, 60, 0x080810, 0x64748B, 0, 1)\n"
"  ui.label('LUMA HIST [A]', 472, 360, 0x9AA5B4, 14)\n"
"  if hist then\n"
"    for i = 1, 16 do\n"
"      local h = hist[i] or 0\n"
"      if h > 0 then\n"
"        local bcol = (i >= 14) and 0xF5C76B or ((i <= 3) and 0x60A5FA or 0xE2E8F0)\n"
"        ui.box(470 + (i - 1) * 9, 412 - h, 7, h, bcol, bcol, 0, 0)\n"
"      end\n"
"    end\n"
"  end\n"
"  -- Bottom frosted-glass exposure telemetry strip\n"
"  ui.box(0, 424, 640, 56, 0x080810, 0x3A404D, 0, 1)\n"
"  ui.label(tv_table[tv_i] .. '  F ' .. lens.stops[lens.stop_i] .. '  ' .. fn_items.right.vals[fn_items.right.idx] .. '  ' .. ev_str .. '  ' .. lens.name, 16, 434, 0xFFFFFF, 16)\n"
"  if last_shot_msg ~= '' then\n"
"    ui.label(last_shot_msg, 16, 456, 0x00FF88, 14)\n"
"  else\n"
"    ui.label('S:2x Loupe | L/R:Peak/Zeb | OK:Desq | G:Drive | SPC:Shoot', 16, 456, 0x9AA5B4, 14)\n"
"  end\n"
"  ui.render()\n"
"end\n"
"\n"
"local function draw_splash()\n"
"  local pct = math.min(100, splash_step * 25)\n"
"  local stages = {\n"
"    'Init Milbeaut M-4 PRIME & Companion CPU...',\n"
"    'Mounting FAT SD Card & Loading Profiles...',\n"
"    'Applying PRIME 3x3 CCM Hardware LUT...',\n"
"    'Ready - Press any key to continue'\n"
"  }\n"
"  local stxt = stages[splash_step] or stages[4]\n"
"  if built_screen == 'splash' and splash_lbl_ui and splash_bar_ui then\n"
"    ui.set_text(splash_lbl_ui, stxt)\n"
"    ui.set_bar(splash_bar_ui, pct)\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.clear()\n"
"  if splash_has_bmp then\n"
"    ui.set_bg(0xFF00FF) -- 0xF81F -> transparent alpha over C:\\SPLASH.BMP on Layer A!\n"
"    ui.box(0, 0, 640, 44, 0x080810, 0xD49B2A, 0, 1)\n"
"    ui.label('PENTH4X   |   FREE YOUR PERSPECTIVES', 16, 12, 0xFFFFFF, 16)\n"
"    ui.label('C:\\\\SPLASH.BMP', 500, 12, 0xF5C76B, 14)\n"
"    ui.box(0, 412, 640, 68, 0x080810, 0x3A404D, 0, 1)\n"
"    splash_lbl_ui = ui.label(stxt, 24, 422, 0xD0D7E2, 14)\n"
"    splash_bar_ui = ui.bar(24, 448, 592, 12, pct, 0xF5A623)\n"
"    built_screen = 'splash'\n"
"    ui.render()\n"
"    return\n"
"  end\n"
"  ui.set_bg(0x070A0F)\n"
"  -- Outer studio frame with subtle gold corner accents\n"
"  ui.box(16, 16, 608, 448, 0x0E131C, 0x263042, 10, 2)\n"
"  ui.box(16, 16, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(16, 16, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(596, 16, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(621, 16, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(16, 461, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(16, 436, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(596, 461, 28, 3, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  ui.box(621, 436, 3, 28, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  -- Geometric Pentax DSLR Pentaprism + Lens Mount Emblem\n"
"  ui.box(276, 44, 88, 22, 0x1A2230, 0xD49B2A, 4, 2)\n"
"  ui.box(242, 62, 156, 88, 0x151C28, 0xD49B2A, 10, 2)\n"
"  ui.box(254, 72, 20, 8, 0xF5A623, 0xF5A623, 2, 0)\n"
"  ui.box(366, 72, 18, 10, 0x2E8B57, 0x7ED321, 2, 1)\n"
"  ui.box(286, 72, 68, 68, 0x0B0F17, 0xF5C76B, 34, 3)\n"
"  ui.box(298, 84, 44, 44, 0x142238, 0x38BDF8, 22, 2)\n"
"  ui.box(310, 96, 20, 20, 0x091322, 0x7ED321, 10, 2)\n"
"  ui.box(316, 102, 8, 8, 0xF5C76B, 0xF5C76B, 4, 0)\n"
"  -- Title & Branding (mathematically centered!)\n"
"  ui.label_center('P  E  N  T  H  4  X', 164, 0xFFFFFF, 20)\n"
"  ui.label_center('FREE YOUR PERSPECTIVES', 196, 0xF5C76B, 16)\n"
"  ui.box(160, 226, 320, 2, 0xD49B2A, 0xD49B2A, 0, 0)\n"
"  -- Live Boot Telemetry Card\n"
"  local lens = m42_lenses[m42_idx]\n"
"  local fkb, tkb = cam.sd_free_kb()\n"
"  local sd_str = (tkb > 0) and (tostring(fkb) .. ' / ' .. tostring(tkb) .. ' KB free') or 'No SD Card'\n"
"  ui.box(64, 244, 512, 120, 0x131924, 0x2D3748, 8, 1)\n"
"  ui.label('K10D Open FW ' .. cam.fw_version() .. '  |  FR30 / PRIME  |  LVGL 9 + Lua 5.4', 84, 258, 0xE5E9F0, 14)\n"
"  ui.label('Lens: ' .. lens.name .. ' @ F' .. lens.stops[lens.stop_i] .. '   |   LUT: ' .. recipes[recipe_idx].name, 84, 286, 0x88C0D0, 14)\n"
"  ui.label('SD: ' .. sd_str .. '   |   ' .. tostring(#shot_lines) .. ' shots logged', 84, 314, 0x7ED321, 14)\n"
"  ui.label('Drop C:\\\\SPLASH.BMP or C:\\\\LUA\\\\MENU.LUA on SD to customize', 84, 340, 0x64748B, 14)\n"
"  -- Animated Boot Progress Bar\n"
"  splash_lbl_ui = ui.label(stxt, 64, 380, 0xD0D7E2, 14)\n"
"  splash_bar_ui = ui.bar(64, 406, 512, 14, pct, 0xF5A623)\n"
"  ui.label_center('Any key to skip  |  M: Menu  I: Info  D: Preview  Backspace: Photos', 432, 0x9AA5B4, 14)\n"
"  built_screen = 'splash'\n"
"  ui.render()\n"
"end\n"
"\n"
"function on_draw()\n"
"  if screen == 'splash' then draw_splash()\n"
"  elseif screen == 'info' then draw_info()\n"
"  elseif screen == 'fn' then draw_fn()\n"
"  elseif screen == 'sd' then draw_sd_browser()\n"
"  elseif screen == 'm42' then draw_m42_menu()\n"
"  elseif screen == 'lut' then draw_lut_menu()\n"
"  elseif screen == 'lab' then draw_lab()\n"
"  elseif screen == 'shots' then draw_shots()\n"
"  elseif screen == 'photo' then draw_photo_view()\n"
"  elseif screen == 'preview' then draw_preview()\n"
"  elseif screen == 'diag' then draw_diag()\n"
"  else draw_menu() end\n"
"end\n"
"\n"
"local function capture_single_frame(cap_ev)\n"
"  shot_count = shot_count + 1\n"
"  local lens = m42_lenses[m42_idx]\n"
"  local f_str = lens.stops[lens.stop_i]\n"
"  local tv_i = 2 + lens.stop_i + (fn_items.right.idx - 2) + (cap_ev // 3)\n"
"  if tv_i < 1 then tv_i = 1 elseif tv_i > #tv_table then tv_i = #tv_table end\n"
"  local c0 = cam.mmio_read16(0x40100402) or 0\n"
"  local c4 = cam.mmio_read16(0x4010040a) or 0\n"
"  local c8 = cam.mmio_read16(0x40100412) or 0\n"
"  cam.layer_a_preview(0, lab.desq_i - 1, cap_ev, false)\n"
"  local bname = string.format('K10D_%03d.BMP', shot_count)\n"
"  local bpath = 'C:\\\\' .. bname\n"
"  local bok, bsz = cam.capture_bmp(bpath)\n"
"  local ev_tag = (ev_labels[cap_ev + 7] or '0.0') .. 'EV'\n"
"  local rec = string.format('#%04d %s | %s F%s %s %s %s | %s %s CCM=%03X/%03X/%03X\\n',\n"
"    shot_count, cam.rtc_now(), lens.name, f_str, tv_table[tv_i], fn_items.right.vals[fn_items.right.idx],\n"
"    ev_tag, recipes[recipe_idx].tag, bok and bname or 'LOG', c0, c4, c8)\n"
"  cam.append_sd_file('C:\\\\SHOTLOG.TXT', rec)\n"
"  return bok, bpath, bsz, c0, c4, c8\n"
"end\n"
"\n"
"local function trigger_shutter_capture()\n"
"  if drive_mode == 2 then\n"
"    local s0 = shot_count + 1\n"
"    capture_single_frame(math.max(-6, ev_steps - 3))\n"
"    capture_single_frame(ev_steps)\n"
"    capture_single_frame(math.min(6, ev_steps + 3))\n"
"    last_shot_msg = string.format('AEB 3-SHOT SAVED: K10D_%03d..%03d.BMP (-1/0/+1 EV)', s0, shot_count)\n"
"    return\n"
"  elseif drive_mode == 3 then\n"
"    local s0 = shot_count + 1\n"
"    capture_single_frame(math.max(-6, ev_steps - 2))\n"
"    capture_single_frame(ev_steps)\n"
"    capture_single_frame(math.min(6, ev_steps + 2))\n"
"    last_shot_msg = string.format('TIMELAPSE 3x SAVED: K10D_%03d..%03d.BMP (Interval Sequence)', s0, shot_count)\n"
"    return\n"
"  end\n"
"  local bok, bpath, bsz, c0, c4, c8 = capture_single_frame(ev_steps)\n"
"  if bok then\n"
"    last_shot_msg = string.format('CAPTURED %s (%d KB) -> FAT SD [CCM %03X/%03X/%03X]', bpath, (bsz // 1024), c0, c4, c8)\n"
"  else\n"
"    last_shot_msg = string.format('SHUTTER #%04d LOGGED -> C:\\\\SHOTLOG.TXT (CCM %03X/%03X/%03X)', shot_count, c0, c4, c8)\n"
"  end\n"
"end\n"
"\n"
"function on_tick()\n"
"  -- Splash dismisses immediately when boot init finishes; no artificial wait ticks.\n"
"end\n"
"\n"
"function on_input(ev)\n"
"  if screen == 'splash' then\n"
"    screen = ev.menu and 'menu' or 'info'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.shutter_full then\n"
"    trigger_shutter_capture()\n"
"    if screen ~= 'preview' then screen = 'info' end\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.prv then\n"
"    screen = (screen == 'lut') and 'info' or 'lut'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.disp then\n"
"    screen = (screen == 'preview') and 'info' or 'preview'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.ael then\n"
"    screen = (screen == 'diag') and 'info' or 'diag'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.erase then\n"
"    if screen == 'shots' or screen == 'photo' then screen = 'info' else load_shot_log(); screen = 'shots' end\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if screen == 'preview' then\n"
"    if ev.menu or ev.info then screen = 'info'; on_draw(); return end\n"
"    if ev.right then prev_assist_idx = (prev_assist_idx % #prev_assist_names) + 1; on_draw(); return end\n"
"    if ev.left  then prev_assist_idx = ((prev_assist_idx - 2) % #prev_assist_names) + 1; on_draw(); return end\n"
"    if ev.ok    then lab.desq_i = (lab.desq_i % #lab_desq) + 1; on_draw(); return end\n"
"    if ev.down  then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end\n"
"    if ev.up    then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end\n"
"    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then\n"
"      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1\n"
"      ev_steps = math.max(-6, math.min(6, ev_steps + d))\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.green then drive_mode = (drive_mode % 3) + 1; on_draw(); return end\n"
"    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end\n"
"    if ev.shutter_full then trigger_shutter_capture(); on_draw(); return end\n"
"    return\n"
"  end\n"
"  if screen == 'lut' then\n"
"    if ev.menu or ev.info then screen = 'info'; on_draw(); return end\n"
"    if ev.right then lab_msg = ''; apply_lab_hw(); screen = 'lab'; on_draw(); return end\n"
"    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then recipe_idx = (recipe_idx % #recipes) + 1; apply_recipe_hw(); on_draw(); return end\n"
"    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then recipe_idx = ((recipe_idx - 2) % #recipes) + 1; apply_recipe_hw(); on_draw(); return end\n"
"    if ev.ok then save_recipe_state(); screen = 'info'; on_draw(); return end\n"
"    return\n"
"  end\n"
"  if screen == 'lab' then\n"
"    if ev.menu or ev.info then screen = 'lut'; apply_recipe_hw(); on_draw(); return end\n"
"    if ev.down then lab_row = (lab_row % 5) + 1; on_draw(); return end\n"
"    if ev.up   then lab_row = ((lab_row - 2) % 5) + 1; on_draw(); return end\n"
"    if ev.right or ev.left or (ev.front_dial and ev.front_dial ~= 0) then\n"
"      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1\n"
"      if lab_row == 1 then lab.r = math.max(-4, math.min(4, lab.r + d))\n"
"      elseif lab_row == 2 then lab.g = math.max(-4, math.min(4, lab.g + d))\n"
"      elseif lab_row == 3 then lab.b = math.max(-4, math.min(4, lab.b + d))\n"
"      elseif lab_row == 4 then lab.warm = math.max(-4, math.min(4, lab.warm + d))\n"
"      elseif lab_row == 5 then lab.desq_i = ((lab.desq_i - 1 + d) % #lab_desq) + 1 end\n"
"      apply_lab_hw()\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.ok then save_lab_lut(); on_draw(); return end\n"
"    return\n"
"  end\n"
"  if screen == 'photo' then\n"
"    if ev.menu or ev.info or ev.ok then load_shot_log(); screen = 'shots'; on_draw(); return end\n"
"    if ev.up   then photo_view_mode = (photo_view_mode % 3) + 1; on_draw(); return end\n"
"    if ev.down then photo_view_mode = ((photo_view_mode - 2) % 3) + 1; on_draw(); return end\n"
"    if (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then\n"
"      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1\n"
"      redev_idx = ((redev_idx - 1 + d) % #recipes) + 1\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.green then\n"
"      -- Authentic Pentax In-Camera PRIME CCM Re-Development with selected recipe -> saves new .BMP to SD!\n"
"      local rr = recipes[redev_idx]\n"
"      cam.prime_set_ccm(1, rr.ccm)\n"
"      photo_hist = cam.layer_a_redevelop()\n"
"      photo_rgb  = cam.layer_a_rgb_stats()\n"
"      shot_count = shot_count + 1\n"
"      local bname = string.format('K10D_%03d.BMP', shot_count)\n"
"      local bpath = 'C:\\\\' .. bname\n"
"      local bok, bsz = cam.capture_bmp(bpath)\n"
"      if bok then\n"
"        photo_path = bpath\n"
"        photo_bytes = bsz or 0\n"
"        local rec = string.format('#%04d %s | IN-CAM RE-DEV %s | %s %s CCM=%03X/%03X/%03X\\n',\n"
"          shot_count, cam.rtc_now(), rr.name, rr.tag, bname, rr.ccm[1], rr.ccm[5], rr.ccm[9])\n"
"        cam.append_sd_file('C:\\\\SHOTLOG.TXT', rec)\n"
"        photo_dev_msg = string.format('RE-DEV -> %s (%d KB) [%s PRIME CCM]', bpath, (photo_bytes // 1024), rr.name)\n"
"      end\n"
"      apply_recipe_hw()\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.left  and shot_sel > 1 then open_shot_photo(shot_sel - 1); on_draw(); return end\n"
"    if ev.right and shot_sel < #shot_lines then open_shot_photo(shot_sel + 1); on_draw(); return end\n"
"    return\n"
"  end\n"
"  if screen == 'shots' then\n"
"    if ev.menu or ev.info then screen = 'info'; on_draw(); return end\n"
"    if ev.down and shot_sel > 1 then shot_sel = shot_sel - 1; on_draw(); return end\n"
"    if ev.up   and shot_sel < #shot_lines then shot_sel = shot_sel + 1; on_draw(); return end\n"
"    if ev.ok or ev.right then\n"
"      if open_shot_photo(shot_sel) then on_draw(); return end\n"
"    end\n"
"    return\n"
"  end\n"
"  if ev.raw then\n"
"    local act = get_item_idx(tabs[4].items[7])\n"
"    local target = (act == 2) and 'sd' or ((act == 3) and 'diag' or ((act == 4) and 'fn' or 'm42'))\n"
"    if target == 'sd' then scan_sd_scripts(); sd_msg = '' end\n"
"    screen = (screen == target) and 'info' or target\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if screen == 'm42' then\n"
"    if ev.menu or ev.info then screen = 'info'; on_draw(); return end\n"
"    if ev.down or (ev.rear_dial and ev.rear_dial > 0) then m42_idx = (m42_idx % #m42_lenses) + 1; on_draw(); return end\n"
"    if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then m42_idx = ((m42_idx - 2) % #m42_lenses) + 1; on_draw(); return end\n"
"    if ev.left or ev.right or (ev.front_dial and ev.front_dial ~= 0) then\n"
"      local l = m42_lenses[m42_idx]\n"
"      local d = (ev.left or (ev.front_dial and ev.front_dial < 0)) and -1 or 1\n"
"      l.stop_i = l.stop_i + d\n"
"      if l.stop_i < l.min_i then l.stop_i = l.min_i elseif l.stop_i > #l.stops then l.stop_i = #l.stops end\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.ok then save_m42_state(); screen = 'info'; on_draw(); return end\n"
"    return\n"
"  end\n"
"  if ev.green then\n"
"    scan_sd_scripts()\n"
"    sd_msg = ''\n"
"    screen = (screen == 'sd') and 'menu' or 'sd'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if screen == 'sd' then\n"
"    if ev.menu or ev.info then screen = 'menu'; on_draw(); return end\n"
"    if #sd_files > 0 then\n"
"      if ev.down or (ev.rear_dial and ev.rear_dial > 0) then sd_idx = (sd_idx % #sd_files) + 1; on_draw(); return end\n"
"      if ev.up   or (ev.rear_dial and ev.rear_dial < 0) then sd_idx = ((sd_idx - 2) % #sd_files) + 1; on_draw(); return end\n"
"      if ev.ok then\n"
"        local ok, err = cam.run_sd_script(sd_files[sd_idx].path)\n"
"        if not ok then sd_msg = 'ERR: ' .. tostring(err); on_draw() end\n"
"        return\n"
"      end\n"
"    end\n"
"    return\n"
"  end\n"
"  if ev.fn then\n"
"    screen = (screen == 'fn') and 'info' or 'fn'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.menu then\n"
"    screen = (screen == 'menu') and 'info' or 'menu'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if ev.info then\n"
"    screen = (screen == 'info') and 'menu' or 'info'\n"
"    on_draw()\n"
"    return\n"
"  end\n"
"  if screen == 'info' then\n"
"    if ev.green then drive_mode = (drive_mode % 3) + 1; on_draw(); return end\n"
"    if ev.shutter_half then prev_zoom2x = not prev_zoom2x; mf_locked = prev_zoom2x; on_draw(); return end\n"
"    if ev.shutter_full then\n"
"      trigger_shutter_capture()\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.front_dial and ev.front_dial ~= 0 then\n"
"      local l = m42_lenses[m42_idx]\n"
"      local d = (ev.front_dial < 0) and -1 or 1\n"
"      l.stop_i = l.stop_i + d\n"
"      if l.stop_i < l.min_i then l.stop_i = l.min_i elseif l.stop_i > #l.stops then l.stop_i = #l.stops end\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.rear_dial and ev.rear_dial ~= 0 then\n"
"      local d = (ev.rear_dial < 0) and -1 or 1\n"
"      ev_steps = ev_steps + d\n"
"      if ev_steps < -6 then ev_steps = -6 elseif ev_steps > 6 then ev_steps = 6 end\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    if ev.lever then on_draw(); return end\n"
"  end\n"
"  if screen == 'fn' then\n"
"    if ev.up    then fn_sel = 'up';    on_draw(); return end\n"
"    if ev.down  then fn_sel = 'down';  on_draw(); return end\n"
"    if ev.left  then fn_sel = 'left';  on_draw(); return end\n"
"    if ev.right then fn_sel = 'right'; on_draw(); return end\n"
"    if ev.ok or (ev.front_dial and ev.front_dial ~= 0) or (ev.rear_dial and ev.rear_dial ~= 0) then\n"
"      local it = fn_items[fn_sel]\n"
"      local d = ((ev.front_dial and ev.front_dial < 0) or (ev.rear_dial and ev.rear_dial < 0)) and -1 or 1\n"
"      it.idx = ((it.idx - 1 + d) % #it.vals) + 1\n"
"      on_draw()\n"
"    end\n"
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
"    if items[row_idx].action == 'shots' then\n"
"      load_shot_log()\n"
"      screen = 'shots'\n"
"      on_draw()\n"
"      return\n"
"    elseif items[row_idx].action == 'preview' then\n"
"      screen = 'preview'\n"
"      on_draw()\n"
"      return\n"
"    end\n"
"    local d = (ev.front_dial and ev.front_dial < 0) and -1 or 1\n"
"    step_item(items[row_idx], d)\n"
"    on_draw()\n"
"  end\n"
"end\n"
"\n"
"function ui_goto(scr, t, r)\n"
"  if scr then screen = scr end\n"
"  if t and t >= 1 and t <= #tabs then tab_idx = t end\n"
"  if r and r >= 1 and r <= #tabs[tab_idx].items then row_idx = r end\n"
"  ui.clear()\n"
"  on_draw()\n"
"  return screen\n"
"end\n"
"\n"
"-- Show boot splash ONLY while real SD/profile/LUT initialization is running, then dismiss immediately when ready!\n"
"if cam.load_bmp_layer_a('C:\\\\SPLASH.BMP') then splash_has_bmp = true end\n"
"splash_step = 1; draw_splash()\n"
"load_m42_state()\n"
"splash_step = 2; draw_splash()\n"
"load_lab_lut()\n"
"load_recipe_state()\n"
"splash_step = 3; draw_splash()\n"
"load_shot_log()\n"
"screen = 'info'\n"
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

    /* Start MB86S02 USB 2.0 HDC in CDC-ACM Virtual Serial (Lua REPL) mode;
     * switchable at runtime to USB Mass Storage (BOT+SCSI) via !mode msc or cam.usb_mode("msc") */
    k10d_usb_init(K10D_USB_MODE_CDC);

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

    /* Live interactive RTOS event loop: poll Companion CPU Packet 'A' + MB86S02 USB at ~200 Hz (5 ms) */
    uint32_t ui_tick_div = 0;
    for (;;) {
        check_kernel_call_success_10459fea(5);
        k10d_usb_poll(L);
        ui_tick_div++;
        if (ui_tick_div >= 24U) {
            ui_tick_div = 0;
            lua_getglobal(L, "on_tick");
            if (lua_isfunction(L, -1)) {
                if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
                    lua_pop(L, 1);
                }
            } else {
                lua_pop(L, 1);
            }
        }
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
                    const char *err = lua_tostring(L, -1);
                    snprintf(g_sd_override_status, sizeof(g_sd_override_status), "INPUT ERR: %.40s", err ? err : "lua");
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
