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
#include "k10d_prime_media.h"
#include "k10d_photo_lab.h"
#include "k10d_k10f.h"
#include "k10d_usb.h"
#include "k10d_rtos_bridge.h"
#include "k10d_shooting.h"
#include "k10d_milbeaut_probes.h"
#include "k10d_boot_unlock.h"
#include "k10d_ram_kernel.h"
#include "k10d_core_bench.h"

/* K10D cleaned hardware / RTOS / SDFS / CPUCOM / Settings APIs */
extern void          k10d_libc_shim_init(void);
extern uint32_t      k10d_stripped_stub_get_stats(uint32_t callers_out[8]);
extern void          k10d_heap_get_stats(uint32_t *cur, uint32_t *peak,
                                         uint32_t *allocs, uint32_t *frees,
                                         uint32_t *bss_bytes);
extern lv_display_t *k10d_lvgl_display_init(void);
extern lv_display_t *k10d_lvgl_display_init_ex(int power_on);
extern void          k10d_lvgl_mark_full_redraw(void);
extern void          k10d_lvgl_get_perf(uint32_t *flush_calls, uint32_t *flush_px,
                                        uint32_t *band_skips, uint32_t *full_redraws,
                                        uint32_t *flush_ms, int reset);
extern void         *heap_alloc(void *size);
extern void         *get_system_heap(void); /* RtosHeapPool * (cpu/include/rtos_heap_pool.h) */
extern int           __trap_allocate_kernel_task_slot_1000dac0(void *tcb);
extern int           __trap_check_task_state_transition(int task_id, uint32_t exinf);

/* CameraModelInfo (cleaned) */
extern char         *camera_model_info_get_model_name(uint32_t unused);
extern uint16_t      camera_model_info_get_fw_major(void);

/* CameraSettingsMgr + CameraSettingsStore + NvSettingsSubsystem + CpucomCamCtrl (cleaned) */
extern uint32_t      camera_settings_mgr_get_instance(void);
extern bool          camera_settings_store_is_dirty(void *store);
extern void          settings_refresh_working_copy(void *store);
extern uint32_t      setting_get(void *store, int id);
extern void          setting_set(void *store, int id, uint32_t val);
extern uint32_t      nv_settings_subsystem_get_instance(void);
extern uint32_t      nv_settings_mgr_save_block0(void *mgr);
extern uint32_t      nv_settings_mgr_save_block1(void *mgr);
extern uint32_t      cpucom_cam_ctrl_mgr_instance(void);
extern int           init_and_start_timer_object(int aux_ctrl);
extern int           cpucom_button_status_get_field(void *self, int field_idx);
extern int           cpucom_cam_ctrl_disp06_settings(void *cam_ctrl, int store);
extern int           cpucom_cam_ctrl_disp1f_02_payload(void *cam_ctrl, uint32_t iso_val, int mode_flag);
extern int           cpucom_cam_ctrl_disp1f_10_11(void *cam_ctrl, uint16_t min_iso, uint16_t max_iso, int mode_flag);
extern int           cpucom_cam_ctrl_disp2f_02_ae(void *cam_ctrl, uint32_t num, uint32_t den);
extern int           cpucom_cam_ctrl_disp2f_04_body(void *cam_ctrl, int16_t ev_num, int16_t ev_den);
extern uint8_t       cpucom_ctrl_cmd_0x78_set_busy(void *ctrl_ch, void *reply_ctx);
extern uint8_t       cpucom_ctrl_cmd_0x79_set_flag(void *ctrl_ch, void *reply_ctx);
extern uint8_t       cpucom_ctrl_cmd_0x7a_set_flag(void *ctrl_ch, void *reply_ctx);
extern uint32_t      cpucom_ctrl_cmd_0x7c(void *ctrl_ch, void *reply_ctx, int enable);
extern void          async_listener_slot_detach(void *slot);
extern uint32_t      cpucom_cam_ctrl_query_ae_info(void *cam_ctrl);
extern uint32_t      storage_subsystem_get_instance(void);
extern uint32_t      format_service_format_drive(void *fmt_svc, uint32_t drive_key);
extern int           sdfs_locked_unmount(void *sd_fs, const void *drive);
extern int           fatfs_format_drive(void *drive_name, char *label_out); /* reads FAT volume label */

/* CpucomChannelMgr + CpucomStatusChannel + CpucomButtonStatus/BodyStatus/SrStatus/AeInfo/AfInfo (cleaned) */
extern uint32_t      cpucom_channel_mgr_get_instance(void);
extern int           cpucom_svc_read_companion_chunk(void *svc_ch, void *reply_ctx, void *req_ptr);
extern bool          async_listener_slot_attach(void *slot, void *reply_ctx);
extern void          async_listener_slot_dispatch_and_release(void *slot, uint32_t event_id, int ok);
extern void          cpucom_msg_set_cmd(void *tx_msg, uint32_t cmd);
extern void          cpucom_msg_set_data_len(void *tx_msg, uint32_t len);
extern void          cpucom_msg_set_data_ptr(void *tx_msg, void *ptr);
extern void          cpucom_msg_set_reply_ctx(void *tx_msg, void *ctx);
extern void          cpucom_msg_set_event_id(void *tx_msg, uint32_t event_id);
extern uint32_t      cpucom_ch_base_submit_msg(void *self, void *tx_msg);
extern void          rtos_event_flag_clear(void *flg, uint32_t pattern);
extern bool          rtos_event_flag_wait_and(void *flg, uint32_t pattern, uint32_t *out_pattern, int32_t timeout_ticks);
extern void          cpucom_status_get_pkt_a(void *status_ch, void *dst_pkt);
extern void          cpucom_cam_cmd_0xc4(void *cam_ch, int *pkt);
extern void          cpucom_status_get_pkt_b(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_c(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_d(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_r(void *status_ch, void *dst_pkt);
extern void          cpucom_status_get_pkt_y(void *status_ch, void *dst_pkt);
extern void         *cpucom_button_status_new(void *self);
extern void         *cpucom_body_status_new(void *self);
extern uint8_t       cpucom_body_status_get_mode(void *self);
extern int           cpucom_body_status_get_field(void *self, int field_idx);
extern void         *cpucom_sr_status_new(void *self);
extern void         *cpucom_ae_info_new(void *self);
extern int           cpucom_ae_info_get_field(void *self, int field_idx);
extern uint8_t       cpucom_ae_get_tvd(void *self);
extern uint8_t       cpucom_ae_get_avd(void *self);
extern uint8_t       cpucom_ae_get_svd(void *self);
extern uint8_t       cpucom_ae_get_xvd(void *self);
extern uint8_t       cpucom_ae_get_aeb_xvd(void *self);
extern uint32_t      dispatch_rtos_call_with_conditional_args(uint32_t ctx, uint32_t avd, uint32_t ev_step,
                                                              int ae_f10, uint8_t ae_f12, uint8_t ln_f29,
                                                              uint8_t ln_f1, uint16_t ln_f8, uint8_t ae_f13);
extern int           compute_exposure_value_from_table(uint32_t ctx, int ln_f14, uint32_t ln_f36,
                                                       int ln_f1, short ln_f8);
extern int           lookup_two_byte_table_entry_1045a89c(uint32_t ctx, uint32_t ev_step, int xvd);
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
extern void          rtc_clock_get_home_time(void *clk, uint16_t *date_out, uint32_t city_idx, uint8_t dst);
extern void          rtc_clock_set_epoch_default(void *clk);
extern int           rtc_clock_hw_write_time(void *clk, uint16_t *date_out);
extern void          rtc_clock_hw_read_time(void *clk, void *date_in);
extern int           rtc_clock_city_tz_offset_sec(void *clk, int city_idx, int dst);
extern uint32_t      rtc_clock_get_unix_sec(void *clk, void *sec_out);
extern void          rtc_clock_get_sys_ms_fwd(void *clk, uint16_t *out_ms);
extern uint32_t      camera_settings_store_is_init_magic_08(void *store);
extern void          camera_settings_store_set_init_magic_08(void *store, int val);
extern uint32_t      first_run_flag_a_done(void *store);
extern void          first_run_set_flag_a(void *store, int val);
extern uint32_t      first_run_flag_b_done(void *store);
extern void          first_run_set_flag_b(void *store, int val);
extern void         *top_lcd_subsystem_get_instance(void);
extern void          top_lcd_subsystem_init(void *sub);
extern int           battery_monitor_poll_sync(void *batt_mon);
extern void          top_lcd_ctrl_set_backlight(void *top_lcd, uint8_t mode, int enable);
extern void          top_lcd_ctrl_set_mode_flag(void *top_lcd, uint8_t flag);
extern void          top_lcd_ctrl_set_header_fields(void *top_lcd, uint32_t h0, uint32_t h1, uint32_t h2);
extern void          top_lcd_ctrl_set_icon_pair(void *top_lcd, int icon);
extern void          top_lcd_ctrl_set_numeric_pair(void *top_lcd, uint32_t hi, uint32_t lo);
extern void          top_lcd_ctrl_flush(void *top_lcd);
extern uint32_t      top_lcd_ctrl_get_pkt_x_field0(void *top_lcd);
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
extern void          k10d_lvgl_draw_spinner(int cx, int cy, uint8_t phase);
extern uint32_t      k10d_lvgl_get_layer_a_fb(void);
extern int           k10d_lvgl_display_is_on(void);
extern void          k10d_lvgl_display_set_power(int on);
extern void          k10d_lvgl_display_shutdown(void);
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
extern uint32_t      sdfs_locked_is_write_protected(void *sd_fs, uint32_t drive);
extern int           sdfs_locked_stat(void *sd_fs, const void *path, void *info_out);
extern bool          sdfs_locked_get_free_space(void *sd_fs, uint32_t drive_name, uint32_t *out3);
extern uint32_t      sdfs_locked_find_first(void *sd_fs, void *dir_path, char *pattern, uint32_t dirs_only, uint32_t find_ctx);
extern uint32_t      sdfs_locked_find_next(void *sd_fs, void *find_ctx);
extern void          sdfs_locked_find_close(void *sd_fs, void *find_ctx);
extern uint32_t      sdfs_locked_write(void *sd_fs, uint32_t handle, uint32_t buf, uint32_t size);
extern uint32_t      sdfs_locked_seek(void *sd_fs, uint32_t handle, uint32_t offset, uint32_t origin);
extern uint32_t      sdfs_locked_mkdir(void *sd_fs, uint32_t path_ptr);
extern uint32_t      sdfs_locked_remove(void *sd_fs, void *path_ptr);
extern uint32_t      sdfs_locked_set_attr(void *sd_fs, void *path_ptr, uint32_t attr);
extern uint32_t      camera_settings_store_start(void *store, uint32_t is_non_pentax);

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

/* Track previous active-low button bytes + resilience/watchdog state in custom SDRAM .bss */
static uint8_t   g_prev_btn[9];
static uint8_t   g_btn_inited;
static uint8_t   g_btn_cooldown[18];
static uint8_t   g_lever_cooldown;
static uint16_t  g_btn_held_ticks[18];
static uint32_t  g_stuck_mask;
static uint32_t  g_input_glitches;
static uint32_t  g_wd_timeouts;
static uint32_t  g_lua_err_recoveries;
static uint32_t  g_sd_dir_truncs;
static uint8_t   g_safe_mode;
static uint32_t *g_ui_stack_base;
static uint8_t   g_sd_mount_tried;
static uint32_t  g_sd_last_mount_ms;
static char      g_sd_override_status[64];

static uint32_t  g_mono_last_raw;
static uint32_t  g_mono_uptime_ms;
static uint8_t   g_mono_inited;

static uint32_t read_raw_sys_ms_lo(void) {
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
    return ms48.lo32;
}

uint32_t k10d_uptime_ms_low(void) {
    /* Slice #77c: 100% lock-free, zero shared mutable state, zero loc_cpu/unl_cpu at idle!
     * Stock REALOS get_tim returns the monotonic 48-bit millisecond tick counter directly. */
    uint32_t raw = read_raw_sys_ms_lo();
    return (raw != 0U) ? raw : g_mono_uptime_ms;
}

#define K10D_LUA_YIELD_QUANTUM 4096

static uint32_t g_lua_slice_count;
static uint32_t g_lua_slice_limit;
static uint32_t g_lua_yields;
static uint32_t g_ctx_violations;
static int32_t  g_lua_owner_tid;

typedef enum {
    K10D_UI_STAGE_NOT_STARTED = 0,
    K10D_UI_STAGE_DISPLAY_INIT = 1,
    K10D_UI_STAGE_RTC_SYNC = 2,
    K10D_UI_STAGE_PRIME_BUFS = 3,
    K10D_UI_STAGE_LUA_INIT = 4,
    K10D_UI_STAGE_SAFE_PROBE = 5,
    K10D_UI_STAGE_SD_OVERRIDE = 6,
    K10D_UI_STAGE_ROM_UI = 7,
    K10D_UI_STAGE_RUNNING = 8,
    K10D_UI_STAGE_PANIC = 9,
    K10D_UI_STAGE_POWER_OFF = 10,
} k10d_ui_stage_t;

static volatile uint32_t g_ui_boot_stage = K10D_UI_STAGE_NOT_STARTED;
/* Slice #61 C-level anti-wedge supervisor telemetry (all .bss, zero NOR .data!) */
static volatile uint32_t g_ui_heartbeat_ms;
static volatile uint32_t g_ui_op_start_ms;
static volatile uint32_t g_ui_op_deadline_ms;
static const char *volatile g_ui_op_name;
static volatile uint32_t g_ui_abort_req;
static volatile uint32_t g_ui_abort_count;
static volatile uint32_t g_ui_wd_auto_aborts;
static volatile uint32_t g_ui_bm_heals;
static volatile uint32_t g_usb_bm_heals;
static volatile uint32_t g_ui_op_depth;
static volatile uint8_t  g_ui_preempt_on_input;
static volatile uint8_t  g_ui_preempted;
static uint32_t          g_ui_preempt_last_ms;
static uint32_t          g_ui_pwroff_peek_ms;

static void *get_status_channel(void);
static void k10d_hw_power_off_exec(uint8_t mode_flag, int allow_wake_resume);

/* Live Packet 'A' reader: during Electronic-Shutter Live View Companion is in Factory Mode
 * (0x80) and pauses automatic Packet 'A' pushes, so cmd 0xc4 triggers a live hardware button
 * & E-dial scan (update_low_address_byte_state + update_two_counter_deltas -> 9B Packet 'A'). */
static void k10d_read_pkt_a_live(void *st, k10d_btn_pkt_t *pkt) {
    if (k10d_liveview_is_open() && k10d_rtos_dispatch_legal()) {
        uint32_t mgr = cpucom_channel_mgr_get_instance();
        void *cam_ch = mgr ? *(void **)(uintptr_t)(mgr + 0x28U) : NULL;
        if (cam_ch) {
            cpucom_cam_cmd_0xc4(cam_ch, (int *)pkt);
            return;
        }
    }
    if (st) cpucom_status_get_pkt_a(st, pkt);
}

/* Non-destructive live Companion Packet 'A' peek: returns 1 immediately when any
 * physical button is newly pressed, power switch goes OFF, or Front/Rear E-Dial moves,
 * WITHOUT mutating g_prev_btn so l_cam_poll_input() delivers the exact event cleanly. */
static int k10d_input_pending_nonblock(void) {
    if (!g_btn_inited) return 0;
    void *st = get_status_channel();
    if (!st) return 0;
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    cpucom_status_get_pkt_a(st, &pkt);
    uint8_t any_nz = 0U;
    for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
    if (any_nz == 0U) return 0;

    uint8_t p0 = (uint8_t)((g_prev_btn[0] & (uint8_t)~pkt.data[0]) & 0x03U);
    uint8_t p2 = (uint8_t)((g_prev_btn[2] & (uint8_t)~pkt.data[2]) & 0x37U);
    uint8_t p3 = (uint8_t)((g_prev_btn[3] & (uint8_t)~pkt.data[3]) & 0x9fU);
    uint8_t p4 = (uint8_t)((g_prev_btn[4] & (uint8_t)~pkt.data[4]) & 0x80U);
    uint8_t p5 = (uint8_t)((g_prev_btn[5] & (uint8_t)~pkt.data[5]) & 0x4dU);
    if (((p3 & 0x0cU) == 0x0cU) || ((p3 & 0x03U) == 0x03U)) return 0;
    if (p0 || p2 || p3 || p4 || p5) return 1;
    if ((g_prev_btn[0] & 0x04U) == 0U && (pkt.data[0] & 0x04U) != 0U) return 1;

    int32_t cf = (int32_t)(int8_t)pkt.data[7];
    int32_t cr = (int32_t)(int8_t)pkt.data[8];
    if (cf != 0 && cf != (int32_t)(int8_t)g_prev_btn[7] && cf >= -16 && cf <= 16) return 1;
    if (cr != 0 && cr != (int32_t)(int8_t)g_prev_btn[8] && cr >= -16 && cr <= 16) return 1;
    return 0;
}

void k10d_ui_heartbeat(void) {
    /* Read peer heartbeat BEFORE sampling now so higher-priority USB_TID preemption
     * can NEVER make (now - uhb) wrap negative to 0xFFFFFFFB >= 500U! */
    int utid = k10d_usb_get_tid();
    uint32_t uhb = k10d_usb_get_heartbeat_ms();
    uint32_t now = k10d_uptime_ms_low();
    g_ui_heartbeat_ms = now;
    if (g_ui_op_depth == 0U) {
        g_ui_op_name = NULL;
        g_ui_op_start_ms = 0U;
        g_ui_op_deadline_ms = 0U;
        g_ui_abort_req = 0U;
    }
    /* Symmetric REALOS ready-bitmap self-healer for USB_TID=23 (catches post-flash
     * prio-19 ready-bitmap desync observed in Body #2 DIAG.TXT where USB_TID sat
     * queued with EP2_STAT OUT_RDY pending while UI_TID ran normally). */
    if (utid > 0 && utid < 64 && uhb != 0U && (int32_t)(now - uhb) >= 500) {
        uint32_t tcb_addr = 0x6a001be8U + (uint32_t)utid * 0x44U;
        uint16_t prio = *(const volatile uint16_t *)(uintptr_t)(tcb_addr + 0x18U);
        if (prio >= 1U && prio <= 32U) {
            __trap_call_kernel_service_at_0x1000d3ce(); /* loc_cpu */
            uint32_t ht = *(const volatile uint32_t *)(uintptr_t)(0x6a0036d0U + (uint32_t)(prio - 1U) * 4U);
            uint32_t bit = 0x80000000U >> (prio - 1U);
            volatile uint32_t *bm = (volatile uint32_t *)0x6a003750U;
            if (ht != 0xffffffffU && ((*bm & bit) == 0U)) {
                *bm |= bit;
                g_usb_bm_heals++;
            }
            __trap_call_kernel_service_at_0x1000d3e8(); /* unl_cpu */
        }
    }
}

void k10d_ui_op_begin(const char *op_name, uint32_t deadline_ms) {
    uint32_t now = k10d_uptime_ms_low();
    g_ui_heartbeat_ms = now;
    if (g_ui_op_depth == 0U) {
        g_ui_abort_req = 0U;
        g_ui_op_start_ms = now;
        g_ui_op_deadline_ms = (deadline_ms > 0U) ? deadline_ms : 15000U;
    } else {
        /* Nested long op (e.g., wait_ccd / prime_b2y / sd_jpg inside a multi-shot Exposure Program):
         * advance start timestamp and expand deadline so multi-frame sequences don't trip on_input's 20s cap. */
        g_ui_op_start_ms = now;
        if (deadline_ms > g_ui_op_deadline_ms) {
            g_ui_op_deadline_ms = deadline_ms;
        }
    }
    g_ui_op_name = op_name;
    g_ui_op_depth++;
}

static void k10d_ui_op_keepalive(uint32_t min_deadline_ms) {
    uint32_t now = k10d_uptime_ms_low();
    g_ui_heartbeat_ms = now;
    g_lua_slice_count = 0U;
    if (g_ui_op_depth > 0U) {
        g_ui_op_start_ms = now;
        if (min_deadline_ms > g_ui_op_deadline_ms) {
            g_ui_op_deadline_ms = min_deadline_ms;
        }
    }
}

void k10d_ui_op_end(void) {
    if (g_ui_op_depth > 0U) g_ui_op_depth--;
    if (g_ui_op_depth == 0U) {
        g_ui_op_name = NULL;
        g_ui_op_start_ms = 0U;
        g_ui_op_deadline_ms = 0U;
        g_ui_abort_req = 0U;
        g_ui_heartbeat_ms = k10d_uptime_ms_low();
    }
}

static uint8_t  g_ui_menu_abort_en;
static uint8_t  g_ui_spinner_en;
static uint8_t  g_ui_spinner_phase;
static int16_t  g_ui_spinner_x;
static int16_t  g_ui_spinner_y;
static uint32_t g_ui_spinner_last_ms;

void k10d_ui_spinner_tick(void) {
    if (!g_ui_spinner_en) return;
    uint32_t now = k10d_uptime_ms_low();
    if (g_ui_spinner_last_ms != 0U && (uint32_t)(now - g_ui_spinner_last_ms) < 140U) return;
    g_ui_spinner_last_ms = now;
    g_ui_spinner_phase = (uint8_t)((g_ui_spinner_phase + 1U) & 7U);
    k10d_lvgl_draw_spinner((int)g_ui_spinner_x, (int)g_ui_spinner_y, g_ui_spinner_phase);
}

int k10d_ui_abort_requested(void) {
    k10d_ui_spinner_tick();
    if (g_ui_preempted || g_ui_abort_req) return 1;
    if (g_ui_preempt_on_input) {
        uint32_t now = k10d_uptime_ms_low();
        if (g_ui_preempt_last_ms == 0U || (uint32_t)(now - g_ui_preempt_last_ms) >= 4U) {
            g_ui_preempt_last_ms = now;
            if (k10d_input_pending_nonblock()) {
                g_ui_preempted = 1U;
                g_ui_abort_req = 1U;
                return 1;
            }
        }
    } else if (g_btn_inited) {
        /* Always abort long C ops immediately if the physical Power Switch is turned OFF,
         * or if physical MENU (active-low pkt.data[3] & 0x80) is pressed during an Exposure Program! */
        uint32_t now = k10d_uptime_ms_low();
        if (g_ui_pwroff_peek_ms == 0U || (uint32_t)(now - g_ui_pwroff_peek_ms) >= 25U) {
            g_ui_pwroff_peek_ms = now;
            void *st = get_status_channel();
            if (st) {
                k10d_btn_pkt_t pkt;
                memset(&pkt, 0, sizeof(pkt));
                cpucom_button_status_new(&pkt);
                cpucom_status_get_pkt_a(st, &pkt);
                uint8_t any_nz = 0U;
                for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
                if (any_nz != 0U &&
                    ((pkt.data[0] & 0x04U) != 0U ||
                     (g_ui_menu_abort_en && (pkt.data[3] & 0x80U) == 0U))) {
                    g_ui_abort_req = 1U;
                    return 1;
                }
            }
        }
    }
    if (g_ui_op_start_ms != 0U && g_ui_op_deadline_ms != 0U) {
        uint32_t elapsed = (uint32_t)(k10d_uptime_ms_low() - g_ui_op_start_ms);
        if (elapsed > g_ui_op_deadline_ms) {
            g_ui_abort_req = 1U;
            g_ui_wd_auto_aborts++;
            return 1;
        }
    }
    return 0;
}

void k10d_ui_request_abort(void) {
    g_ui_abort_req = 1U;
    g_ui_abort_count++;
}

/* Called every 5 ms from higher-priority USB_TID=23 (prio 19 > UI prio 21):
 * (1) Detects any C op exceeding its deadline even if UI_TID=24 is spinning without yielding.
 * (2) Self-heals REALOS ready-bitmap (0x6A003750) if UI_TID=24 is linked in ready_list[prio]
 *     with TTS_RDY while its bitmap bit was dropped. */
void k10d_ui_supervisor_tick(void) {
    if (g_ui_boot_stage != K10D_UI_STAGE_RUNNING) return;
    uint32_t uihb = g_ui_heartbeat_ms;
    uint32_t now = k10d_uptime_ms_low();
    if (g_ui_op_start_ms != 0U && g_ui_op_deadline_ms != 0U && !g_ui_abort_req) {
        int32_t elapsed = (int32_t)(now - g_ui_op_start_ms);
        if (elapsed > (int32_t)g_ui_op_deadline_ms) {
            g_ui_abort_req = 1U;
            g_ui_wd_auto_aborts++;
        }
    }
    if (g_ui_op_depth == 0U && uihb != 0U &&
        (int32_t)(now - uihb) >= 500 &&
        g_lua_owner_tid > 0 && g_lua_owner_tid < 64) {
        uint32_t tcb_addr = 0x6a001be8U + (uint32_t)g_lua_owner_tid * 0x44U;
        uint16_t prio = *(const volatile uint16_t *)(uintptr_t)(tcb_addr + 0x18U);
        if (prio >= 1U && prio <= 32U) {
            __trap_call_kernel_service_at_0x1000d3ce(); /* loc_cpu */
            uint32_t ht = *(const volatile uint32_t *)(uintptr_t)(0x6a0036d0U + (uint32_t)(prio - 1U) * 4U);
            uint32_t bit = 0x80000000U >> (prio - 1U);
            volatile uint32_t *bm = (volatile uint32_t *)0x6a003750U;
            if (ht != 0xffffffffU && ((*bm & bit) == 0U)) {
                *bm |= bit;
                g_ui_bm_heals++;
            }
            __trap_call_kernel_service_at_0x1000d3e8(); /* unl_cpu */
        }
    }
}

const char *k10d_ui_stage_name(void);

size_t k10d_ui_format_uipc(char *buf, size_t cap) {
    if (!buf || cap == 0U) return 0U;
    int tid = (int)g_lua_owner_tid;
    uint32_t now = k10d_uptime_ms_low();
    uint32_t hb_age = g_ui_heartbeat_ms ? (uint32_t)(now - g_ui_heartbeat_ms) : 0U;
    uint32_t op_el  = g_ui_op_start_ms  ? (uint32_t)(now - g_ui_op_start_ms)  : 0U;
    const char *op  = g_ui_op_name ? g_ui_op_name : "idle";
    uint32_t tcb_addr = 0U, tcb_st = 0U, usp = 0U, ctx_ptr = 0U, pc = 0U, ps = 0U, rp = 0U;
    if (tid > 0 && tid < 64) {
        tcb_addr = 0x6a001be8U + (uint32_t)tid * 0x44U;
        tcb_st   = *(const volatile uint16_t *)(uintptr_t)(tcb_addr + 0x00U);
        usp      = *(const volatile uint32_t *)(uintptr_t)(tcb_addr + 0x24U);
        ctx_ptr  = *(const volatile uint32_t *)(uintptr_t)(0x6a0018c0U + (uint32_t)tid * 4U);
        int ctx_ok = ((ctx_ptr >= 0x80000000U && ctx_ptr <= 0x8fffffe0U) ||
                      (ctx_ptr >= 0x6a000000U && ctx_ptr <= 0x6a007fe0U)) && ((ctx_ptr & 3U) == 0U);
        if (ctx_ok) {
            /* REALOS task context frame pushed on task stack (verified from 0x1000d444 / 0x1000d5cc):
             * ctx[0]=saved PC (or r4), ctx[1]=PS, ctx[2]=RP; scan up to 24 words for ROM PC/RP if needed. */
            pc = *(const volatile uint32_t *)(uintptr_t)(ctx_ptr + 0x00U);
            ps = *(const volatile uint32_t *)(uintptr_t)(ctx_ptr + 0x04U);
            rp = *(const volatile uint32_t *)(uintptr_t)(ctx_ptr + 0x08U);
        }
    }
    int n = snprintf(buf, cap,
        "UIPC: tid=%d stage=%s op=%s op_ms=%u/%u hb_age=%u abort=%u(req=%u,wd=%u) "
        "tcb=%08X st=%04X usp=%08X ctx=%08X pc=%08X ps=%08X rp=%08X\r\n",
        tid, k10d_ui_stage_name(), op, (unsigned)op_el, (unsigned)g_ui_op_deadline_ms,
        (unsigned)hb_age, (unsigned)g_ui_abort_req, (unsigned)g_ui_abort_count,
        (unsigned)g_ui_wd_auto_aborts, (unsigned)tcb_addr, (unsigned)tcb_st,
        (unsigned)usp, (unsigned)ctx_ptr, (unsigned)pc, (unsigned)ps, (unsigned)rp);
    return (n > 0) ? (size_t)n : 0U;
}

int k10d_ui_get_tid(void) {
    return (int)g_lua_owner_tid;
}

int k10d_ui_is_running(void) {
    return (g_ui_boot_stage == K10D_UI_STAGE_RUNNING) ? 1 : 0;
}

const char *k10d_ui_stage_name(void) {
    switch (g_ui_boot_stage) {
        case K10D_UI_STAGE_NOT_STARTED:  return "not_started";
        case K10D_UI_STAGE_DISPLAY_INIT: return "display_init";
        case K10D_UI_STAGE_RTC_SYNC:     return "rtc_sync";
        case K10D_UI_STAGE_PRIME_BUFS:   return "prime_bufs";
        case K10D_UI_STAGE_LUA_INIT:     return "lua_init";
        case K10D_UI_STAGE_SAFE_PROBE:   return "safe_probe";
        case K10D_UI_STAGE_SD_OVERRIDE:  return "sd_override";
        case K10D_UI_STAGE_ROM_UI:       return "rom_ui";
        case K10D_UI_STAGE_RUNNING:      return "running";
        case K10D_UI_STAGE_PANIC:        return "panic";
        case K10D_UI_STAGE_POWER_OFF:    return "power_off";
        default:                         return "unknown";
    }
}

static inline uint32_t k10d_read_fr30_ps(void) {
    uint32_t ps;
    __asm__ volatile ("mov ps, %0" : "=r"(ps));
    return ps;
}

int k10d_rtos_dispatch_legal(void) {
    /* Verified from REALOS dly_tsk (0x1000e4e0 -> 0x1000e758 -> stock 0x1000d3a2):
     *   - FR30 PS bits [20:16] ILM == 0x1f (not in hardware ISR)
     *   - FR30 PS bit 5 (S) == 1 (task stack, not interrupt stack)
     *   - FR30 PS bit 4 (I) == 1 (interrupts enabled, not loc_cpu)
     *   - REALOS dispatch-disable byte *(0x6a003aa8) == 0 (not dis_dsp) */
    uint32_t ps = k10d_read_fr30_ps();
    if (((ps >> 16) & 0x1fU) != 0x1fU) return 0;
    if ((ps & 0x30U) != 0x30U) return 0;
    if (*(volatile uint8_t *)(uintptr_t)0x6a003aa8U != 0U) return 0;
    return 1;
}

static void k10d_lua_watchdog_hook(lua_State *L, lua_Debug *ar) {
    (void)ar;
    /* Assert task context with dispatch enabled and single-owner Lua task before
     * issuing uITRON dly_tsk(1). Lua runs exclusively on k10d_lua_ui_task_entry
     * (zero ISR/cyclic/driver callbacks); if ever violated, skip yield & abort. */
    if (!k10d_rtos_dispatch_legal()) {
        g_ctx_violations++;
        lua_sethook(L, NULL, 0, 0);
        luaL_error(L, "watchdog: non-task/locked context");
        return;
    }
    int cur_tid = call_kernel_with_zero_arg(); /* verified 0x1000e9b4: REALOS get_tid() */
    if (cur_tid <= 0 || (g_lua_owner_tid > 0 && cur_tid != g_lua_owner_tid)) {
        g_ctx_violations++;
        lua_sethook(L, NULL, 0, 0);
        luaL_error(L, "watchdog: foreign task context");
        return;
    }
    /* Unconditionally yield to the uITRON RTOS scheduler every 4,096 Lua VM
     * instructions (~1-2 ms on real FR60 silicon) so Companion CPUCOM, power
     * switch, timers, and storage tasks NEVER starve no matter what Lua runs. */
    if (check_kernel_call_success_10459fea(1U) != 0U) {
        g_lua_yields++;
    } else {
        g_ctx_violations++;
    }
    g_lua_slice_count++;
    if (g_lua_slice_limit > 0U && g_lua_slice_count >= g_lua_slice_limit) {
        g_wd_timeouts++;
        lua_sethook(L, NULL, 0, 0);
        luaL_error(L, "watchdog: script timeout");
    }
}

int k10d_lua_pcall_guarded(lua_State *L, int nargs, int nresults, int instr_budget) {
    /* Re-entrant save/restore so nested calls (e.g. cam.run_sd_script inside
     * on_input) preserve outer hook and slice counters cleanly. */
    lua_Hook prev_hook  = lua_gethook(L);
    int      prev_mask  = lua_gethookmask(L);
    int      prev_count = lua_gethookcount(L);
    uint32_t prev_sc    = g_lua_slice_count;
    uint32_t prev_sl    = g_lua_slice_limit;

    if (instr_budget > 0) {
        uint32_t slices = (uint32_t)((instr_budget + K10D_LUA_YIELD_QUANTUM - 1) / K10D_LUA_YIELD_QUANTUM);
        if (slices < 2U) slices = 2U;
        g_lua_slice_count = 0U;
        g_lua_slice_limit = slices;
        lua_sethook(L, k10d_lua_watchdog_hook, LUA_MASKCOUNT, K10D_LUA_YIELD_QUANTUM);
    }
    int rc = lua_pcall(L, nargs, nresults, 0);
    g_lua_slice_count = prev_sc;
    g_lua_slice_limit = prev_sl;
    lua_sethook(L, prev_hook, prev_mask, prev_count);
    return rc;
}

static int k10d_lua_panic(lua_State *L) {
    const char *msg = lua_tostring(L, -1);
    g_ui_boot_stage = K10D_UI_STAGE_PANIC;
    snprintf(g_sd_override_status, sizeof(g_sd_override_status), "LUA PANIC: %.48s", msg ? msg : "fatal");
    /* USB runs in its own independent REALOS task (g_usb_tid) and stays 100% live
     * for !info, !diag, and !mode msc; never touch USB MMIO from the panicked UI task. */
    for (;;) {
        check_kernel_call_success_10459fea(50U);
    }
    return 0;
}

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
    /* Stock sdfs_driver mode 0 maps to O_CREAT|O_RDWR without O_TRUNC.
     * Unlink any pre-existing file on mode 0 so ALL shorter overwrites across the firmware
     * (.K10 recipes, BOOT.LOG, DIAG.TXT, ARTIST.TXT, RECIPE.TXT, JPEGs) truncate cleanly! */
    if (mode == 0 && sd_fs && path && path[0] != '\0') {
        char pbuf[64];
        snprintf(pbuf, sizeof(pbuf), "%s", path);
        (void)sdfs_locked_remove(sd_fs, pbuf);
    }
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

int k10d_sdfs_write_buf(const char *path, const void *buf, uint32_t len) {
    if (!path || !buf || len == 0U || !k10d_rtos_dispatch_legal()) return 0;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 0;
    char drv[2] = { 'C', '\0' };
    if (!sdfs_locked_is_mounted(sd_fs, drv)) return 0;
    if (sdfs_locked_is_write_protected(sd_fs, (uint32_t)(uintptr_t)drv) == 0) return 0;
    char pbuf[64];
    snprintf(pbuf, sizeof(pbuf), "%s", path);
    /* sdfs_driver mode 0 is O_CREAT|O_RDWR without O_TRUNC: remove old file first so shorter overwrites truncate cleanly */
    (void)sdfs_locked_remove(sd_fs, pbuf);
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) return 0;
    int wr = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)buf, len);
    k10d_sdfs_close(sd_fs, handle);
    return wr != 0 ? 1 : 0;
}

/* Verified from settings_mgr_168.c:746-749: sdfs_locked_is_write_protected returns
 * 0 when physical SD lock slider is LOCKED (write-protected) and non-zero when writable. */
static int sd_is_write_protected(void *sd_fs) {
    if (!sd_fs) return 0;
    char drv[2] = { 'C', '\0' };
    if (!sdfs_locked_is_mounted(sd_fs, drv)) return 0;
    return (sdfs_locked_is_write_protected(sd_fs, (uint32_t)(uintptr_t)drv) == 0U) ? 1 : 0;
}

static uint32_t g_boot_root_mask    = 0U;
static uint8_t  g_boot_root_scanned = 0U;

#define K10D_ROOT_DIR_LUA        (1U << 0)
#define K10D_ROOT_FILE_MENULUA   (1U << 1)
#define K10D_ROOT_FILE_SPLASH    (1U << 2)
#define K10D_ROOT_FILE_LENSES    (1U << 3)
#define K10D_ROOT_FILE_M42       (1U << 4)
#define K10D_ROOT_FILE_AFADJ     (1U << 5)
#define K10D_ROOT_FILE_MEMORY    (1U << 6)
#define K10D_ROOT_FILE_KEYMAP    (1U << 7)
#define K10D_ROOT_FILE_CUSTOMLUT (1U << 8)
#define K10D_ROOT_DIR_RECIPES    (1U << 9)
#define K10D_ROOT_DIR_PENTH4X    (1U << 10)
#define K10D_ROOT_FILE_RECIPE    (1U << 11)
#define K10D_ROOT_DIR_DCIM       (1U << 12)
#define K10D_ROOT_EXT_K10        (1U << 13)
#define K10D_ROOT_EXT_MEDIA      (1U << 14)

static void ensure_sd_mounted(void *sd_fs) {
    if (!sd_fs) return;
    char drv[2] = { 'C', '\0' };
    /* Wave 4 W4-3: While USB MSC owns raw SD block I/O, keep SDFS unmounted so host
     * MSC writes and camera FAT cache can never collide and corrupt the SD filesystem. */
    if (k10d_usb_get_mode() == K10D_USB_MODE_MSC) {
        if (g_sd_mount_tried == 2U) {
            (void)sdfs_locked_unmount(sd_fs, drv);
        }
        g_sd_mount_tried = 0U;
        g_boot_root_scanned = 0U;
        g_boot_root_mask = 0U;
        return;
    }
    /* Note: sdfs_locked_is_mounted() queries media_drv card-detect (present in slot),
     * not whether FATFS has mounted C: yet. Unmount cleanly when card leaves slot so
     * hot-swapped cards never see stale FAT cache, and retry mount (500ms cooldown). */
    if (!sdfs_locked_is_mounted(sd_fs, drv)) {
        if (g_sd_mount_tried == 2U) {
            (void)sdfs_locked_unmount(sd_fs, drv);
        }
        g_sd_mount_tried = 0U;
        g_boot_root_scanned = 0U;
        g_boot_root_mask = 0U;
        return;
    }
    if (g_sd_mount_tried == 2U) return; /* mounted OK and card still present */
    uint32_t now = k10d_uptime_ms_low();
    if (g_sd_mount_tried == 1U && (uint32_t)(now - g_sd_last_mount_ms) < 500U) return;
    g_sd_last_mount_ms = now;
    if (sdfs_locked_mount(sd_fs, drv) != 0) {
        g_sd_mount_tried = 2U;
    } else {
        g_sd_mount_tried = 1U;
    }
}

/* Slice #27: Unlimited high-speed streaming SD file pull directly to USB CDC-ACM
 * (runs on USB task -> streams 4 KB chunks straight into 512B USB 2.0 HS Bulk IN packets;
 * handles 5+ MB 10MP JPEGs & 16+ MB DNGs with zero heap/RPC size cap!). */
static uint8_t g_cdc_pull_chunk[4096]; /* SDRAM .bss, 0 stack pressure on 16KB USB task */

int k10d_sdfs_stream_range_to_cdc(const char *path, uint32_t offset, uint32_t max_len) {
    if (!path || !path[0]) {
        k10d_usb_cdc_write("ERR: usage !pullrange <path> <off> <len>\r\n", 42u);
        return 0;
    }
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        k10d_usb_cdc_write("ERR: SD unavailable\r\n", 21u);
        return 0;
    }
    ensure_sd_mounted(sd_fs);
    k10d_sd_info_t sinfo;
    memset(&sinfo, 0, sizeof(sinfo));
    sd_file_info_new(&sinfo);
    int st = sdfs_locked_stat(sd_fs, path, &sinfo);
    uint32_t fsz = sinfo.file_size;
    sd_file_info_delete(&sinfo, 2U);
    if (st == 0) {
        k10d_usb_cdc_write("ERR: not found\r\n", 16u);
        return 0;
    }
    uint32_t avail = (offset < fsz) ? (fsz - offset) : 0U;
    uint32_t want = (max_len < avail) ? max_len : avail;
    uint32_t handle = 0U;
    if (want > 0U) {
        if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) {
            k10d_usb_cdc_write("ERR: cannot open\r\n", 18u);
            return 0;
        }
        if (offset > 0U && sdfs_locked_seek(sd_fs, handle, offset, 0U) == 0U) {
            k10d_sdfs_close(sd_fs, handle);
            k10d_usb_cdc_write("ERR: seek failed\r\n", 18u);
            return 0;
        }
    }
    char hdr[64];
    int n = snprintf(hdr, sizeof(hdr), "OK %u\r\n", (unsigned)want);
    if (n > 0) k10d_usb_cdc_write(hdr, (size_t)n);
    int aborted = 0;
    if (want > 0U) {
        set_sd_activity_led(1);
        uint32_t rem = want;
        while (rem > 0U) {
            if (k10d_usb_cdc_tx_aborted()) {
                aborted = 1;
                break;
            }
            uint32_t ch = (rem > sizeof(g_cdc_pull_chunk)) ? (uint32_t)sizeof(g_cdc_pull_chunk) : rem;
            if (k10d_sdfs_read(sd_fs, handle, g_cdc_pull_chunk, ch) == 0) {
                memset(g_cdc_pull_chunk, 0, ch);
            }
            k10d_usb_cdc_write((const char *)g_cdc_pull_chunk, ch);
            rem -= ch;
        }
        k10d_sdfs_close(sd_fs, handle);
        set_sd_activity_led(0);
    }
    if (aborted || k10d_usb_cdc_tx_aborted()) {
        return 0;
    }
    k10d_usb_cdc_write("\r\nEND\r\n", 7u);
    return 1;
}

int k10d_sdfs_stream_to_cdc(const char *path) {
    if (!path || !path[0]) {
        k10d_usb_cdc_write("ERR: usage !pull <path>\r\n", 25u);
        return 0;
    }
    return k10d_sdfs_stream_range_to_cdc(path, 0U, 0xFFFFFFFFU);
}

/* Slice #55: Unlimited streaming SD file upload directly from USB CDC-ACM !put
 * (zero heap allocation, streams 16 KB chunks straight into SDFS using USB 2.0 NAK
 * flow control; handles 16+ MB DNGs and 8.65 MB FWDC162B.BIN over /dev/ttyACM0!). */
int k10d_sdfs_put_begin(const char *path, uint32_t *out_handle) {
    if (!path || !path[0] || !out_handle) return 0;
    *out_handle = 0U;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 0;
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) return 0;
    char pdir[64];
    size_t plen = strlen(path);
    if (plen >= sizeof(pdir)) return 0;
    memcpy(pdir, path, plen + 1U);
    for (size_t i = 3U; i < plen; i++) {
        if (pdir[i] == '\\' || pdir[i] == '/') {
            char sv = pdir[i];
            pdir[i] = '\0';
            sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)pdir);
            pdir[i] = sv;
        }
    }
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) return 0;
    set_sd_activity_led(1);
    *out_handle = handle;
    return 1;
}

int k10d_sdfs_put_write(uint32_t handle, const void *buf, uint32_t len) {
    if (!buf || len == 0U) return 1;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 0;
    return sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)buf, len) != 0 ? 1 : 0;
}

void k10d_sdfs_put_end(uint32_t handle) {
    void *sd_fs = get_sdfs();
    if (sd_fs) k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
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

    if (st == 0 || fsz == 0 || fsz > 524288U) return NULL;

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

static int l_cam_reset_settings(lua_State *L) {
    void *store = get_settings_store();
    if (!store) { lua_pushboolean(L, 0); return 1; }
    camera_settings_store_start(store, 0U);
    void *nv = (void *)(uintptr_t)nv_settings_subsystem_get_instance();
    void *mgr = nv ? *(void **)((uintptr_t)nv + 0x04U) : NULL;
    if (mgr) {
        nv_settings_mgr_save_block0(mgr);
        nv_settings_mgr_save_block1(mgr);
    }
    uint32_t cmgr = cpucom_cam_ctrl_mgr_instance();
    void *ctrl = cmgr ? *(void **)((uintptr_t)cmgr + 0x04U) : NULL;
    if (ctrl) cpucom_cam_ctrl_disp06_settings(ctrl, (uint32_t)(uintptr_t)store);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_get_file_attr(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushinteger(L, 0); return 1; }
    ensure_sd_mounted(sd_fs);
    k10d_sd_info_t st;
    memset(&st, 0, sizeof(st));
    sd_file_info_new(&st);
    if (sdfs_locked_stat(sd_fs, path, &st) == 0) { lua_pushinteger(L, 0); return 1; }
    lua_pushinteger(L, (lua_Integer)st.attr);
    return 1;
}

static int l_cam_set_file_protect(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    int protect = lua_toboolean(L, 2) ? 1 : 0;
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); return 1; }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) { lua_pushboolean(L, 0); return 1; }
    char pbuf[64];
    snprintf(pbuf, sizeof(pbuf), "%s", path);
    uint32_t ok = sdfs_locked_set_attr(sd_fs, pbuf, protect ? 0x01U : 0x00U);
    lua_pushboolean(L, ok != 0U);
    return 1;
}

static int l_cam_delete_file(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushstring(L, "SD unavailable"); return 2; }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SD card is write-protected");
        return 2;
    }
    k10d_sd_info_t st;
    memset(&st, 0, sizeof(st));
    sd_file_info_new(&st);
    if (sdfs_locked_stat(sd_fs, path, &st) != 0 && (st.attr & 0x01U) != 0U) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Protected file (unlock first)");
        return 2;
    }
    char pbuf[64];
    snprintf(pbuf, sizeof(pbuf), "%s", path);
    uint32_t ok = sdfs_locked_remove(sd_fs, pbuf);
    if (ok != 0U) k10d_thumb_cache_invalidate(path);
    lua_pushboolean(L, ok != 0U);
    lua_pushstring(L, ok != 0U ? "" : "Remove failed");
    return 2;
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
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    /* Auto-create parent directory (e.g. C:\RECIPES or C:\PENTH4X) so USB !put & Lua writes never fail on missing folders */
    char pdir[64];
    size_t plen = strlen(path);
    if (plen < sizeof(pdir)) {
        memcpy(pdir, path, plen + 1U);
        for (size_t i = 3U; i < plen; i++) {
            if (pdir[i] == '\\' || pdir[i] == '/') {
                char sv = pdir[i];
                pdir[i] = '\0';
                sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)pdir);
                pdir[i] = sv;
            }
        }
    }
    /* sdfs_driver mode 0 is O_CREAT|O_RDWR (0x102) without O_TRUNC: unlink any existing file first
     * so overwriting a longer file (ARTIST.TXT, RECIPE.TXT, BOOT.LUA, .K10) with a shorter one never leaves stale tail bytes. */
    if (plen < sizeof(pdir)) {
        (void)sdfs_locked_remove(sd_fs, pdir);
    }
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
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0);
        return 1;
    }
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

static int l_cam_layer_a_preview_real(lua_State *L) {
    int assist_mode = (int)luaL_optinteger(L, 1, 0);
    int desq_idx    = (int)luaL_optinteger(L, 2, 0);
    int zoom2x      = lua_toboolean(L, 3) ? 1 : 0;
    uint8_t hist16[16];
    memset(hist16, 0, sizeof(hist16));
    k10d_layer_a_apply_preview_assist(assist_mode, desq_idx, zoom2x, hist16);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int l_cam_prime_blit_cap_layer_a(lua_State *L) {
    lua_pushboolean(L, k10d_prime_blit_cap_ycbcr_to_layer_a() ? 1 : 0);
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
        get_le32(g_bmp_io + 10) != 54U ||
        get_le32(g_bmp_io + 18) != 320U || get_le32(g_bmp_io + 22) != 240U ||
        ((uint16_t)g_bmp_io[28] | ((uint16_t)g_bmp_io[29] << 8)) != 24U ||
        get_le32(g_bmp_io + 30) != 0U) {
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
        if (y == 120) check_kernel_call_success_10459fea(1U);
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
    k10d_layer_a_snapshot_orig();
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
    k10d_layer_a_snapshot_orig();
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int l_cam_layer_a_zoom(lua_State *L) {
    int zoom  = (int)luaL_optinteger(L, 1, 1);
    int pan_x = (int)luaL_optinteger(L, 2, 0);
    int pan_y = (int)luaL_optinteger(L, 3, 0);
    k10d_layer_a_apply_zoom(zoom, pan_x, pan_y);
    return 0;
}

static int l_cam_layer_a_clear(lua_State *L) {
    (void)L;
    k10d_layer_a_clear_dark();
    return 0;
}

/* Shared helper: read a standalone JPEG OR the embedded preview JPEG inside a
 * TIFF/DNG/PEF RAW file into dst (up to max_len bytes) without reading the 15 MB RAW strip!
 * When prefer_thumb != 0:
 *   - Standalone JPEGs use their ~10 KB EXIF IFD1 thumbnail inside APP1 when present.
 *   - Stock K10D DNGs can return 2 with their 160x120 RGB24 IFD0 thumbnail in dst
 *     (*rgb_w_out x *rgb_h_out x 3) for ~20 ms gallery tiles!
 * Returns: 1 = JPEG in dst, 2 = RGB24 thumbnail in dst, 0 = error/absent. */
static int read_image_jpeg_from_sdfs(void *sd_fs, const char *path,
                                     uint8_t *dst, uint32_t max_len,
                                     uint32_t *jpg_len_out, uint32_t *file_size_out,
                                     k10d_exif_info_t *raw_ex_out, int *is_raw_out,
                                     int prefer_thumb,
                                     uint16_t *rgb_w_out, uint16_t *rgb_h_out) {
    if (is_raw_out) *is_raw_out = 0;
    if (raw_ex_out) memset(raw_ex_out, 0, sizeof(*raw_ex_out));
    if (rgb_w_out) *rgb_w_out = 0U;
    if (rgb_h_out) *rgb_h_out = 0U;
    k10d_sd_info_t st;
    memset(&st, 0, sizeof(st));
    sd_file_info_new(&st);
    char pbuf[64];
    snprintf(pbuf, sizeof(pbuf), "%s", path);
    if (!sdfs_locked_stat(sd_fs, pbuf, &st)) return 0;
    uint32_t fsz = st.file_size;
    if (fsz < 64U || fsz > (32U * 1024U * 1024U)) return 0;
    if (file_size_out) *file_size_out = fsz;

    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) return 0;

    /* Scratch header buffer at top of Pool-1-allocated play buffer (zero stack/BSS usage!) */
    uint8_t *hdr = k10d_prime_get_hdr_scratch();
    if (!hdr) {
        k10d_sdfs_close(sd_fs, handle);
        return 0;
    }
    uint32_t hdr_n = (fsz < 4096U) ? fsz : 4096U;
    if (k10d_sdfs_read(sd_fs, handle, hdr, hdr_n) == 0) {
        k10d_sdfs_close(sd_fs, handle);
        return 0;
    }

    int is_tiff = ((hdr[0] == 'M' && hdr[1] == 'M' && hdr[2] == 0x00U && hdr[3] == 0x2aU) ||
                   (hdr[0] == 'I' && hdr[1] == 'I' && hdr[2] == 0x2aU && hdr[3] == 0x00U));
    if (is_tiff) {
        if (is_raw_out) *is_raw_out = 1;
        if (raw_ex_out) k10d_tiff_parse_exif(hdr, hdr_n, raw_ex_out);
        int le = (hdr[0] == 'I' && hdr[1] == 'I');
        uint32_t ifd0 = le
            ? ((uint32_t)hdr[4] | ((uint32_t)hdr[5] << 8) | ((uint32_t)hdr[6] << 16) | ((uint32_t)hdr[7] << 24))
            : (((uint32_t)hdr[4] << 24) | ((uint32_t)hdr[5] << 16) | ((uint32_t)hdr[6] << 8) | (uint32_t)hdr[7]);

        uint32_t best_joff = 0U, best_jlen = 0U;
        uint32_t rgb_off = 0U, rgb_len = 0U;
        uint16_t rgb_w = 0U, rgb_h = 0U;
        uint32_t queue[8];
        int q_head = 0, q_tail = 0;
        if (ifd0 >= 8U && ifd0 < fsz) queue[q_tail++] = ifd0;

        /* Scan local IFDs inside hdr[0..hdr_n] first, queueing any remote SubIFDs/next_ifd. */
        uint32_t remote[8];
        int n_rem = 0;
        while (q_head < q_tail) {
            uint32_t cur = queue[q_head++];
            if (cur >= hdr_n) {
                if (n_rem < 8 && cur < fsz) remote[n_rem++] = cur;
                continue;
            }
            k10d_tiff_ifd_scan_t sc;
            if (!k10d_tiff_scan_ifd_buf(hdr, hdr_n, 0U, cur, le, &sc)) continue;
            if (sc.jpg_off > 0U && sc.jpg_len > 0U && sc.jpg_off < fsz &&
                sc.jpg_len <= fsz - sc.jpg_off && sc.jpg_len <= max_len) {
                if (best_jlen == 0U ||
                    (prefer_thumb ? (sc.jpg_len < best_jlen) : (sc.jpg_len > best_jlen))) {
                    best_joff = sc.jpg_off;
                    best_jlen = sc.jpg_len;
                }
            }
            if (rgb_len == 0U && sc.rgb_off > 0U && sc.rgb_len > 0U &&
                sc.rgb_off < fsz && sc.rgb_len <= fsz - sc.rgb_off && sc.rgb_len <= max_len) {
                rgb_off = sc.rgb_off; rgb_len = sc.rgb_len;
                rgb_w = sc.rgb_w; rgb_h = sc.rgb_h;
            }
            if (sc.next_ifd >= 8U && sc.next_ifd < fsz && sc.next_ifd != cur && q_tail < 8)
                queue[q_tail++] = sc.next_ifd;
            for (int s = 0; s < sc.n_sub && q_tail < 8; s++) {
                uint32_t sub = sc.sub_ifds[s];
                if (sub >= 8U && sub < fsz && sub != cur) queue[q_tail++] = sub;
            }
        }

        /* Fast-path for gallery thumbnails of Stock K10D DNGs (160x120 RGB24 IFD0 = 57.6 KB):
         * avoids seeking remote SubIFDs and decoding 10 MP previews! */
        if (prefer_thumb && rgb_w_out && rgb_h_out && rgb_off > 0U && rgb_len > 0U &&
            (best_jlen == 0U || best_jlen > 196608U)) {
            int ok_r = 1;
            if (sdfs_locked_seek(sd_fs, handle, rgb_off, 0U) == 0U) ok_r = 0;
            uint32_t got = 0U;
            while (ok_r && got < rgb_len) {
                uint32_t ch = rgb_len - got;
                if (ch > 32768U) ch = 32768U;
                if (k10d_sdfs_read(sd_fs, handle, dst + got, ch) == 0) { ok_r = 0; break; }
                got += ch;
            }
            k10d_sdfs_close(sd_fs, handle);
            if (ok_r && got == rgb_len) {
                if (jpg_len_out) *jpg_len_out = rgb_len;
                *rgb_w_out = rgb_w;
                *rgb_h_out = rgb_h;
                return 2;
            }
            return 0;
        }

        /* Seek remote SubIFDs / next_ifd (e.g. Stock K10D DNG SubIFD0/1 @ ~78 KB) in 1 KB chunks! */
        uint8_t *rem_buf = hdr + 4096U;
        for (int r = 0; r < n_rem; r++) {
            uint32_t roff = remote[r];
            uint32_t rwant = (fsz - roff < 1024U) ? (fsz - roff) : 1024U;
            if (rwant < 14U) continue;
            if (sdfs_locked_seek(sd_fs, handle, roff, 0U) == 0U) continue;
            if (k10d_sdfs_read(sd_fs, handle, rem_buf, rwant) == 0) continue;
            k10d_tiff_ifd_scan_t sc;
            if (!k10d_tiff_scan_ifd_buf(rem_buf, rwant, roff, roff, le, &sc)) continue;
            if (sc.jpg_off > 0U && sc.jpg_len > 0U && sc.jpg_off < fsz &&
                sc.jpg_len <= fsz - sc.jpg_off && sc.jpg_len <= max_len) {
                if (best_jlen == 0U ||
                    (prefer_thumb ? (sc.jpg_len < best_jlen) : (sc.jpg_len > best_jlen))) {
                    best_joff = sc.jpg_off;
                    best_jlen = sc.jpg_len;
                }
            }
            if (sc.next_ifd >= hdr_n && sc.next_ifd < fsz && sc.next_ifd != roff && n_rem < 8)
                remote[n_rem++] = sc.next_ifd;
        }

        if (best_joff == 0U || best_jlen == 0U) {
            k10d_sdfs_close(sd_fs, handle);
            return 0;
        }
        uint32_t joff = best_joff, jlen = best_jlen;
        uint32_t copied = 0U;
        if (joff < hdr_n) {
            uint32_t avail = hdr_n - joff;
            uint32_t take = (avail < jlen) ? avail : jlen;
            memcpy(dst, hdr + joff, take);
            copied = take;
            if (copied < jlen && sdfs_locked_seek(sd_fs, handle, hdr_n, 0U) == 0U) {
                k10d_sdfs_close(sd_fs, handle);
                return 0;
            }
        } else {
            if (sdfs_locked_seek(sd_fs, handle, joff, 0U) == 0U) {
                k10d_sdfs_close(sd_fs, handle);
                return 0;
            }
        }
        int rok = 1;
        while (copied < jlen) {
            uint32_t ch = jlen - copied;
            if (ch > 32768U) ch = 32768U;
            if (k10d_sdfs_read(sd_fs, handle, dst + copied, ch) == 0) { rok = 0; break; }
            copied += ch;
            if ((copied & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
        }
        k10d_sdfs_close(sd_fs, handle);
        if (!rok || copied < 128U || dst[0] != 0xffU || dst[1] != 0xd8U) return 0;
        if (jpg_len_out) *jpg_len_out = copied;
        return 1;
    }

    /* Normal standalone JPEG — fast-path for embedded EXIF IFD1 thumbnail inside APP1:
     *   - Always preferred for gallery thumbnails (prefer_thumb != 0): ~10 KB instead of 5-15 MB!
     *   - Also used for >4096px full-res anamorphic JPEGs (e.g. 7744x2592) in 1x playback! */
    if (hdr[0] != 0xffU || hdr[1] != 0xd8U) {
        k10d_sdfs_close(sd_fs, handle);
        return 0;
    }
    if (hdr_n >= 16U && hdr[2] == 0xffU && hdr[3] == 0xe1U) {
        uint32_t app1_end = 4U + (((uint32_t)hdr[4] << 8) | (uint32_t)hdr[5]);
        if (app1_end <= 65536U && (prefer_thumb || app1_end > 4096U)) {
            uint32_t want = app1_end + 1024U;
            if (want > 65536U) want = 65536U;
            if (want > fsz) want = fsz;
            if (want > hdr_n) {
                uint32_t got = hdr_n;
                while (got < want) {
                    uint32_t ch = want - got;
                    if (ch > 16384U) ch = 16384U;
                    if (k10d_sdfs_read(sd_fs, handle, hdr + got, ch) == 0) break;
                    got += ch;
                }
                hdr_n = got;
            }
            k10d_exif_info_t jex;
            k10d_exif_parse(hdr, hdr_n, &jex);
            if ((prefer_thumb || jex.width > 4096U || fsz > max_len) &&
                jex.thumb_off > 0U && jex.thumb_len > 64U &&
                jex.thumb_off + jex.thumb_len <= hdr_n && jex.thumb_len <= max_len) {
                memcpy(dst, hdr + jex.thumb_off, jex.thumb_len);
                k10d_sdfs_close(sd_fs, handle);
                if (raw_ex_out) *raw_ex_out = jex;
                if (!prefer_thumb && is_raw_out) *is_raw_out = 1;
                if (jpg_len_out) *jpg_len_out = jex.thumb_len;
                return 1;
            }
        }
    }
    if (fsz > max_len) {
        k10d_sdfs_close(sd_fs, handle);
        return 0;
    }
    memcpy(dst, hdr, hdr_n);
    uint32_t off = hdr_n;
    int rok = 1;
    while (off < fsz) {
        uint32_t ch = fsz - off;
        if (ch > 32768U) ch = 32768U;
        if (k10d_sdfs_read(sd_fs, handle, dst + off, ch) == 0) { rok = 0; break; }
        off += ch;
        if ((off & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!rok) return 0;
    if (jpg_len_out) *jpg_len_out = fsz;
    return 1;
}

/* Hardware-decode a real DCIM .JPG (or embedded JPEG/RGB24 preview inside .DNG/.PEF)
 * into a (x, y, w, h) thumbnail tile directly on Layer A, backed by 64-slot SDRAM LRU cache! */
static int l_cam_layer_a_draw_thumb(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    int dx = (int)luaL_checkinteger(L, 2);
    int dy = (int)luaL_checkinteger(L, 3);
    int dw = (int)luaL_checkinteger(L, 4);
    int dh = (int)luaL_checkinteger(L, 5);
    uint32_t hint_sz = (uint32_t)luaL_optinteger(L, 6, 0);

    /* Fast-path: 64-slot SDRAM LRU thumbnail cache hit (< 1 ms, ZERO SD card I/O!) */
    if (hint_sz > 0U && k10d_thumb_cache_blit(path, hint_sz, dx, dy, dw, dh)) {
        lua_pushboolean(L, 1);
        return 1;
    }

    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); return 1; }
    ensure_sd_mounted(sd_fs);

    uint32_t max_play = 0U;
    uint8_t *dst = k10d_prime_get_play_buf(&max_play);
    if (!dst || max_play == 0U) { lua_pushboolean(L, 0); return 1; }
    uint32_t jlen = 0U, fsz = 0U;
    uint16_t rw = 0U, rh = 0U;
    int kind = read_image_jpeg_from_sdfs(sd_fs, path, dst, max_play, &jlen, &fsz,
                                         NULL, NULL, 1, &rw, &rh);
    int ok = 0;
    if (kind == 2) {
        ok = k10d_layer_a_draw_rgb24_thumb(dst, (int)rw, (int)rh, dx, dy, dw, dh);
    } else if (kind == 1) {
        ok = k10d_prime_decode_jpeg_to_thumb(dst, jlen, dx, dy, dw, dh);
    }
    if (ok) {
        k10d_thumb_cache_store(path, (fsz > 0U) ? fsz : hint_sz, dx, dy, dw, dh);
    }
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_layer_a_thumb_save(lua_State *L) {
    lua_pushboolean(L, k10d_layer_a_thumb_save() ? 1 : 0);
    return 1;
}

static int l_cam_layer_a_thumb_commit(lua_State *L) {
    int dx = (int)luaL_checkinteger(L, 1);
    int dy = (int)luaL_checkinteger(L, 2);
    int dw = (int)luaL_checkinteger(L, 3);
    int dh = (int)luaL_checkinteger(L, 4);
    const char *path = luaL_optstring(L, 5, NULL);
    uint32_t fsz = (uint32_t)luaL_optinteger(L, 6, 0);
    int ok = k10d_layer_a_thumb_commit(dx, dy, dw, dh);
    if (ok && path && dw >= 4 && dh >= 4) {
        k10d_thumb_cache_store(path, fsz, dx, dy, dw, dh);
    }
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static void push_exif_table(lua_State *L, const k10d_exif_info_t *ex) {
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)ex->width);       lua_setfield(L, -2, "width");
    lua_pushinteger(L, (lua_Integer)ex->height);      lua_setfield(L, -2, "height");
    lua_pushinteger(L, (lua_Integer)ex->subsampling); lua_setfield(L, -2, "subsampling");
    lua_pushboolean(L, ex->has_exif ? 1 : 0);         lua_setfield(L, -2, "has_exif");
    lua_pushinteger(L, (lua_Integer)ex->iso);         lua_setfield(L, -2, "iso");
    lua_pushinteger(L, (lua_Integer)ex->as_shot_wb_r);lua_setfield(L, -2, "as_shot_wb_r");
    lua_pushinteger(L, (lua_Integer)ex->as_shot_wb_b);lua_setfield(L, -2, "as_shot_wb_b");
    lua_pushinteger(L, (lua_Integer)ex->exp_num);     lua_setfield(L, -2, "exp_num");
    lua_pushinteger(L, (lua_Integer)ex->exp_den);     lua_setfield(L, -2, "exp_den");
    lua_pushinteger(L, (lua_Integer)ex->fnum_num);    lua_setfield(L, -2, "fnum_num");
    lua_pushinteger(L, (lua_Integer)ex->fnum_den);    lua_setfield(L, -2, "fnum_den");
    lua_pushinteger(L, (lua_Integer)ex->focal_num);   lua_setfield(L, -2, "focal_num");
    lua_pushinteger(L, (lua_Integer)ex->focal_den);   lua_setfield(L, -2, "focal_den");
    lua_pushstring(L, ex->make);                      lua_setfield(L, -2, "make");
    lua_pushstring(L, ex->model);                     lua_setfield(L, -2, "model");
    lua_pushstring(L, ex->software);                  lua_setfield(L, -2, "software");
    lua_pushstring(L, ex->datetime);                  lua_setfield(L, -2, "datetime");
    lua_pushstring(L, ex->description);               lua_setfield(L, -2, "description");
    lua_pushstring(L, ex->artist);                    lua_setfield(L, -2, "artist");
    lua_pushstring(L, ex->lens_model);                lua_setfield(L, -2, "lens_model");
}

static int parse_imgp_num(const char *nm) {
    if ((nm[0] == 'I' || nm[0] == 'i') && (nm[1] == 'M' || nm[1] == 'm') &&
        (nm[2] == 'G' || nm[2] == 'g') && (nm[3] == 'P' || nm[3] == 'p')) {
        int v = 0;
        for (int i = 4; i < 8; i++) {
            if (nm[i] < '0' || nm[i] > '9') return 0;
            v = v * 10 + (nm[i] - '0');
        }
        return v;
    }
    return 0;
}

static int ensure_dcim_dirs_and_next_num(void *sd_fs) {
    char d1[16] = "C:\\DCIM";
    char d2[24] = "C:\\DCIM\\100PENTX";
    sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d1);
    sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d2);

    static const char *const pats[3] = { "*.JPG", "*.DNG", "*.PEF" };
    int max_n = 0;
    for (int pi = 0; pi < 3; pi++) {
        char pat[8];
        snprintf(pat, sizeof(pat), "%s", pats[pi]);
        k10d_sd_find_ctx_t ctx;
        memset(&ctx, 0, sizeof(ctx));
        sd_file_info_new(&ctx.info);
        if (sdfs_locked_find_first(sd_fs, d2, pat, 0U, (uint32_t)(uintptr_t)&ctx) == 1U) {
            uint32_t seen = 0U;
            do {
                if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                    check_kernel_call_success_10459fea(1U);
                }
                char nm[14];
                memcpy(nm, ctx.info.name, 13);
                nm[13] = '\0';
                int n = parse_imgp_num(nm);
                if (n > max_n) max_n = n;
            } while (seen < 8192U && sdfs_locked_find_next(sd_fs, &ctx) == 1U);
            if (seen >= 8192U) g_sd_dir_truncs++;
            sdfs_locked_find_close(sd_fs, &ctx);
        }
    }
    return (max_n >= 9999) ? 9999 : (max_n + 1);
}

static void ensure_dcim_dirs_and_next_path(void *sd_fs, char *path_out, size_t path_sz) {
    int next_n = ensure_dcim_dirs_and_next_num(sd_fs);
    snprintf(path_out, path_sz, "C:\\DCIM\\100PENTX\\IMGP%04d.JPG", next_n);
}

static int write_buf_to_sdfs(void *sd_fs, const char *path, const uint8_t *data, uint32_t len) {
    if (sd_is_write_protected(sd_fs)) return 0;
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) return 0;
    uint32_t off = 0;
    int ok = 1;
    while (off < len) {
        uint32_t chunk = len - off;
        if (chunk > 32768U) chunk = 32768U;
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)(data + off), chunk) == 0U) {
            ok = 0;
            break;
        }
        off += chunk;
        if ((off & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) {
        char pbuf[64];
        snprintf(pbuf, sizeof(pbuf), "%s", path);
        sdfs_locked_remove(sd_fs, pbuf);
    }
    return ok;
}

static int write_raw_with_preview_to_sdfs(void *sd_fs, const char *path,
                                          const uint8_t *hdr, uint32_t hdr_len,
                                          const uint8_t *prev, uint32_t prev_len,
                                          const uint8_t *body, uint32_t body_len) {
    if (sd_is_write_protected(sd_fs)) return 0;
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) return 0;
    int ok = 1;
    if (hdr && hdr_len > 0U) {
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)hdr, hdr_len) == 0U) ok = 0;
    }
    if (ok && prev && prev_len > 0U) {
        uint32_t poff = 0;
        while (ok && poff < prev_len) {
            uint32_t chunk = prev_len - poff;
            if (chunk > 32768U) chunk = 32768U;
            if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)(prev + poff), chunk) == 0U) {
                ok = 0;
                break;
            }
            poff += chunk;
            if ((poff & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
        }
        uint32_t pad = ((prev_len + 511U) & ~511U) - prev_len;
        if (ok && pad > 0U) {
            static const uint8_t zeros[512] = {0};
            if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)zeros, pad) == 0U) ok = 0;
        }
    }
    uint32_t off = 0;
    while (ok && off < body_len) {
        uint32_t chunk = body_len - off;
        if (chunk > 65536U) chunk = 65536U;
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)(body + off), chunk) == 0U) {
            ok = 0;
            break;
        }
        off += chunk;
        if ((off & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) {
        char pbuf[64];
        snprintf(pbuf, sizeof(pbuf), "%s", path);
        sdfs_locked_remove(sd_fs, pbuf);
    }
    return ok;
}

static void fill_capture_params_from_lua(lua_State *L, int arg_idx,
                                         k10d_capture_params_t *cp,
                                         char dt_buf[24], char desc_buf[64],
                                         char lens_buf[44]) {
    memset(cp, 0, sizeof(*cp));
    /* Resolution & Quality & WB from real CameraSettingsStore */
    void *store = get_settings_store();
    uint32_t sz_idx = store ? setting_get(store, 0x52) : 0U;
    uint32_t q_idx  = store ? setting_get(store, 0x53) : 0U;
    /* Note: setting 0x68 is Companion EV Compensation (XvD), NOT White Balance;
     * Lua passes explicit wb_mode in cp when non-auto WB is selected. */
    uint32_t wb_idx = 0U;
    static const uint16_t res_w[3] = { 3872U, 3008U, 1824U };
    static const uint16_t res_h[3] = { 2592U, 2000U, 1216U };
    if (sz_idx > 2U) sz_idx = 0U;
    cp->out_w = res_w[sz_idx];
    cp->out_h = res_h[sz_idx];
    cp->quality_idx = (uint8_t)(q_idx <= 2U ? q_idx : 0U);
    cp->wb_mode     = (uint8_t)(wb_idx <= 5U ? wb_idx : 0U);
    cp->iso = 200U;
    cp->exp_num = 1U; cp->exp_den = 250U;
    cp->fnum_num = 28U; cp->fnum_den = 10U;
    cp->focal_mm = 58U;

    /* Real hardware RTC timestamp formatted as EXIF "YYYY:MM:DD HH:MM:SS" */
    k10d_date_t dt;
    memset(&dt, 0, sizeof(dt));
    void *rmgr = rtc_clock_mgr_get_instance();
    void *clk  = rmgr ? *(void **)((uintptr_t)rmgr + 0x04U) : NULL;
    if (clk) rtc_clock_get_local_time(clk, &dt);
    snprintf(dt_buf, 24, "%04u:%02u:%02u %02u:%02u:%02u",
             (unsigned)(dt.year ? dt.year : 2026),
             (unsigned)(dt.month ? dt.month : 1),
             (unsigned)(dt.day ? dt.day : 1),
             (unsigned)dt.hour, (unsigned)dt.minute, (unsigned)dt.second);
    cp->datetime = dt_buf;
    snprintf(desc_buf, 64, "K10D PentH4X");
    cp->description = desc_buf;
    lens_buf[0] = '\0';
    cp->lens_model = NULL;

    if (lua_istable(L, arg_idx)) {
        lua_getfield(L, arg_idx, "w");
        if (lua_isinteger(L, -1)) cp->out_w = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "h");
        if (lua_isinteger(L, -1)) cp->out_h = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "iso");
        if (lua_isinteger(L, -1)) cp->iso = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "exp_num");
        if (lua_isinteger(L, -1)) cp->exp_num = (uint32_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "exp_den");
        if (lua_isinteger(L, -1)) cp->exp_den = (uint32_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "fnum_x10");
        if (lua_isinteger(L, -1)) { cp->fnum_num = (uint32_t)lua_tointeger(L, -1); cp->fnum_den = 10U; }
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "focal_mm");
        if (lua_isinteger(L, -1)) cp->focal_mm = (uint32_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "focal_min_mm");
        if (lua_isinteger(L, -1)) cp->focal_min_mm = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "focal_max_mm");
        if (lua_isinteger(L, -1)) cp->focal_max_mm = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "max_ap_x10");
        if (lua_isinteger(L, -1)) cp->max_ap_x10 = (uint16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "ev_steps");
        if (lua_isinteger(L, -1)) cp->ev_bias_thirds = (int16_t)lua_tointeger(L, -1);
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "desc");
        if (lua_isstring(L, -1)) snprintf(desc_buf, 64, "%s", lua_tostring(L, -1));
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "lens");
        if (lua_isstring(L, -1)) {
            const char *ls = lua_tostring(L, -1);
            if (ls && ls[0]) {
                snprintf(lens_buf, 44, "%s", ls);
                cp->lens_model = lens_buf;
            }
        }
        lua_pop(L, 1);
        lua_getfield(L, arg_idx, "desq_idx");
        if (lua_isinteger(L, -1)) {
            lua_Integer di = lua_tointeger(L, -1);
            if (di >= 0 && di <= 4) cp->desq_idx = (uint8_t)di;
        }
        lua_pop(L, 1);
    }
}

/* ---- Granular Composable PRIME Driver Bindings (orchestrated from Lua!) ---- */
static int l_cam_prime_deint(lua_State *L) {
    uint32_t raw_addr = 0;
    uint16_t w = 0, h = 0;
    const char *err = NULL;
    if (!k10d_prime_stage_deint(&raw_addr, &w, &h, &err)) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "deint failed");
        return 5;
    }
    /* Fresh live CCD frame: clear any previously loaded DNG's AsShotNeutral WB */
    k10d_lab_set_as_shot_wb(0U, 0U);
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)raw_addr);
    lua_pushinteger(L, (lua_Integer)w);
    lua_pushinteger(L, (lua_Integer)h);
    lua_pushnil(L);
    return 5;
}

static int l_cam_prime_b2y(lua_State *L) {
    uint8_t wb = 0;
    int8_t ba = 0, gm = 0;
    k10d_prime_b2y_opts_t opts;
    opts.fe_8100   = -1;
    opts.fe_8102   = -1;
    opts.lut_0002  = -1;
    opts.fe_8108   = -1;
    opts.b2y_c00   = -1;
    opts.b2y_b00   = -1;
    opts.raw_va    = 0U;
    opts.skip_init = 0U;
    int has_opts = 0;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "wb"); if (lua_isinteger(L, -1)) wb = (uint8_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 1, "ba"); if (lua_isinteger(L, -1)) ba = (int8_t)lua_tointeger(L, -1);  lua_pop(L, 1);
        lua_getfield(L, 1, "gm"); if (lua_isinteger(L, -1)) gm = (int8_t)lua_tointeger(L, -1);  lua_pop(L, 1);
        lua_getfield(L, 1, "fe_8100");   if (lua_isinteger(L, -1)) { opts.fe_8100   = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "fe_8102");   if (lua_isinteger(L, -1)) { opts.fe_8102   = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "lut_0002");  if (lua_isinteger(L, -1)) { opts.lut_0002  = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "fe_8108");   if (lua_isinteger(L, -1)) { opts.fe_8108   = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "b2y_c00");   if (lua_isinteger(L, -1)) { opts.b2y_c00   = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "b2y_b00");   if (lua_isinteger(L, -1)) { opts.b2y_b00   = (int32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "raw_va");    if (lua_isinteger(L, -1)) { opts.raw_va    = (uint32_t)lua_tointeger(L, -1); has_opts = 1; } lua_pop(L, 1);
        lua_getfield(L, 1, "skip_init"); if (lua_toboolean(L, -1)) { opts.skip_init = 1U;                            has_opts = 1; } lua_pop(L, 1);
    }
    uint16_t w = 0, h = 0;
    const char *err = NULL;
    k10d_ui_op_begin("prime_b2y", 60000U);
    int b2y_ok = k10d_prime_stage_b2y_ex(wb, ba, gm, has_opts ? &opts : NULL, &w, &h, &err);
    k10d_ui_op_end();
    if (!b2y_ok) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "b2y failed");
        return 4;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)w);
    lua_pushinteger(L, (lua_Integer)h);
    lua_pushnil(L);
    return 4;
}

static int l_cam_prime_desqueeze(lua_State *L) {
    lua_Integer di = luaL_optinteger(L, 1, 0);
    if (di < 0) di = 0; else if (di > 4) di = 4;
    uint16_t h = 0U;
    const char *err = NULL;
    if (!k10d_prime_stage_desqueeze_ycbcr((uint8_t)di, &h, &err)) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "desqueeze failed");
        return 3;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)h);
    lua_pushnil(L);
    return 3;
}

static int l_cam_prime_jpeg_encode(lua_State *L) {
    uint16_t w = 3872U, h = 2592U;
    uint8_t q = 0U;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "w");       if (lua_isinteger(L, -1)) w = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 1, "h");       if (lua_isinteger(L, -1)) h = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 1, "quality"); if (lua_isinteger(L, -1)) q = (uint8_t)lua_tointeger(L, -1);  lua_pop(L, 1);
    }
    uint32_t raw_len = 0;
    const char *err = NULL;
    k10d_ui_op_begin("jpeg_enc", 60000U);
    int jenc_ok = k10d_prime_stage_jpeg_encode(w, h, q, &raw_len, &err);
    k10d_ui_op_end();
    if (!jenc_ok) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "jpeg encode failed");
        return 3;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)raw_len);
    lua_pushnil(L);
    return 3;
}

static int l_cam_prime_write_dcim_jpeg(lua_State *L) {
    uint32_t raw_len = (uint32_t)luaL_checkinteger(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD unavailable");
        return 4;
    }
    ensure_sd_mounted(sd_fs);
    k10d_capture_params_t cp;
    char dt_buf[24], desc_buf[64], lens_buf[44];
    fill_capture_params_from_lua(L, 2, &cp, dt_buf, desc_buf, lens_buf);
    const uint8_t *jpg_buf = NULL;
    uint32_t jpg_len = 0;
    const char *err = NULL;
    if (!k10d_prime_stage_package_exif(raw_len, &cp, &jpg_buf, &jpg_len, &err)) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "exif package failed");
        return 4;
    }
    int frame_num = 0;
    if (lua_istable(L, 2)) {
        lua_getfield(L, 2, "frame_num");
        if (lua_isinteger(L, -1)) frame_num = (int)lua_tointeger(L, -1);
        lua_pop(L, 1);
    }
    char path[48];
    if (frame_num >= 1 && frame_num <= 9999) {
        char d1[16] = "C:\\DCIM";
        char d2[24] = "C:\\DCIM\\100PENTX";
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d1);
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d2);
        snprintf(path, sizeof(path), "C:\\DCIM\\100PENTX\\IMGP%04d.JPG", frame_num);
    } else {
        ensure_dcim_dirs_and_next_path(sd_fs, path, sizeof(path));
    }
    k10d_ui_op_begin("sd_jpg", 60000U);
    int w_ok = write_buf_to_sdfs(sd_fs, path, jpg_buf, jpg_len);
    k10d_ui_op_end();
    if (!w_ok) {
        lua_pushboolean(L, 0); lua_pushstring(L, path); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD write failed");
        return 4;
    }
    lua_pushboolean(L, 1);
    lua_pushstring(L, path);
    lua_pushinteger(L, (lua_Integer)jpg_len);
    lua_pushnil(L);
    return 4;
}

typedef struct {
    void    *sd_fs;
    uint32_t handle;
} desq_sd_ctx_t;

static int desq_sd_stream_write(const uint8_t *buf, uint32_t len, void *vctx) {
    desq_sd_ctx_t *c = (desq_sd_ctx_t *)vctx;
    uint32_t off = 0U;
    while (off < len) {
        uint32_t ch = len - off;
        if (ch > 32768U) ch = 32768U;
        if (sdfs_locked_write(c->sd_fs, c->handle, (uint32_t)(uintptr_t)(buf + off), ch) == 0U) return 0;
        off += ch;
        check_kernel_call_success_10459fea(1U);
    }
    return 1;
}

/* Slice #78: Full-resolution horizontal anamorphic desqueeze (5152/5824/6976/7744 x 2592)
 * via 2-half Catmull-Rom + Milbeaut M-4 HW JPEG DRI row interleaving -> SD card!
 * Args: (desq_idx [1..4], quality [0..2], meta_table).
 * Returns: (ok, path, total_bytes, out_w, out_h, err). */
static int l_cam_prime_write_dcim_desqueeze_jpeg(lua_State *L) {
    uint8_t desq_idx = (uint8_t)luaL_checkinteger(L, 1);
    uint8_t quality  = (uint8_t)luaL_optinteger(L, 2, 0);
    void *sd_fs = get_sdfs();
    if (!sd_fs || sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0);
        lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, sd_fs ? "SD write-protected" : "SD unavailable");
        return 6;
    }
    ensure_sd_mounted(sd_fs);
    k10d_capture_params_t cp;
    char dt_buf[24], desc_buf[64], lens_buf[44];
    fill_capture_params_from_lua(L, 3, &cp, dt_buf, desc_buf, lens_buf);
    int frame_num = 0;
    if (lua_istable(L, 3)) {
        lua_getfield(L, 3, "frame_num");
        if (lua_isinteger(L, -1)) frame_num = (int)lua_tointeger(L, -1);
        lua_pop(L, 1);
    }
    char path[48];
    if (frame_num >= 1 && frame_num <= 9999) {
        char d1[16] = "C:\\DCIM";
        char d2[24] = "C:\\DCIM\\100PENTX";
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d1);
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d2);
        snprintf(path, sizeof(path), "C:\\DCIM\\100PENTX\\IMGP%04d.JPG", frame_num);
    } else {
        ensure_dcim_dirs_and_next_path(sd_fs, path, sizeof(path));
    }
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushstring(L, path); lua_pushinteger(L, 0);
        lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "SD open failed");
        return 6;
    }
    desq_sd_ctx_t sctx = { sd_fs, handle };
    uint16_t ow = 0U, oh = 0U;
    uint32_t total = 0U;
    const char *err = NULL;
    k10d_ui_op_begin("desq_jpg", 90000U);
    int ok = k10d_prime_desqueeze_encode_and_stream(desq_idx, quality, &cp,
                                                    desq_sd_stream_write, &sctx,
                                                    &ow, &oh, &total, &err);
    k10d_sdfs_close(sd_fs, handle);
    k10d_ui_op_end();
    if (!ok) {
        char pbuf[64];
        snprintf(pbuf, sizeof(pbuf), "%s", path);
        sdfs_locked_remove(sd_fs, pbuf);
        lua_pushboolean(L, 0); lua_pushstring(L, path); lua_pushinteger(L, 0);
        lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "Desqueeze encode failed");
        return 6;
    }
    lua_pushboolean(L, 1);
    lua_pushstring(L, path);
    lua_pushinteger(L, (lua_Integer)total);
    lua_pushinteger(L, (lua_Integer)ow);
    lua_pushinteger(L, (lua_Integer)oh);
    lua_pushnil(L);
    return 6;
}

/* Write the 3936x2624 12-bit packed RGGB Bayer RAW buffer (Pool 1 arena) captured by
 * cam.prime_deint() to C:\DCIM\100PENTX\IMGPxxxx.DNG (Adobe DNG 1.1+) or .PEF (TIFF-EP).
 * Returns (ok, path, total_bytes, frame_num, err). */
static int l_cam_prime_write_dcim_raw(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD unavailable");
        return 5;
    }
    ensure_sd_mounted(sd_fs);

    int is_dng = 1;
    int req_frame_num = 0;
    uint32_t prev_len = 0U;
    uint16_t prev_w = 1824U, prev_h = 1216U;
    if (lua_istable(L, 1)) {
        lua_getfield(L, 1, "ext");
        if (lua_isstring(L, -1)) {
            const char *ext = lua_tostring(L, -1);
            if (ext && (ext[0] == 'P' || ext[0] == 'p')) is_dng = 0;
        }
        lua_pop(L, 1);
        lua_getfield(L, 1, "frame_num");
        if (lua_isinteger(L, -1)) {
            lua_Integer fn = lua_tointeger(L, -1);
            if (fn >= 1 && fn <= 9999) req_frame_num = (int)fn;
        }
        lua_pop(L, 1);
        lua_getfield(L, 1, "preview_raw_len");
        if (lua_isinteger(L, -1)) {
            lua_Integer pl = lua_tointeger(L, -1);
            if (pl >= 128 && pl <= (2 * 1024 * 1024)) prev_len = (uint32_t)pl;
        }
        lua_pop(L, 1);
        lua_getfield(L, 1, "preview_w");
        if (lua_isinteger(L, -1)) {
            lua_Integer pw = lua_tointeger(L, -1);
            if (pw >= 160 && pw <= 3872) prev_w = (uint16_t)pw;
        }
        lua_pop(L, 1);
        lua_getfield(L, 1, "preview_h");
        if (lua_isinteger(L, -1)) {
            lua_Integer ph = lua_tointeger(L, -1);
            if (ph >= 120 && ph <= 2592) prev_h = (uint16_t)ph;
        }
        lua_pop(L, 1);
    }

    /* Check SD free space up front (~15.5 MB needed for 10MP 12-bit RAW + embedded preview) */
    char drv[4] = "C:";
    uint32_t info[3] = {0, 0, 0};
    uint32_t free_kb = 0;
    if (sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, info)) {
        uint32_t ckb = info[0] >> 10;
        free_kb = (ckb > 0U) ? (info[2] * ckb) : ((info[2] * info[0]) >> 10);
    }
    uint32_t need_kb = 15200U + ((prev_len + 1023U) >> 10);
    if (free_kb > 0U && free_kb < need_kb) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD FULL (RAW needs 15.5 MB free)");
        return 5;
    }

    k10d_capture_params_t cp;
    char dt_buf[24], desc_buf[64], lens_buf[44];
    fill_capture_params_from_lua(L, 1, &cp, dt_buf, desc_buf, lens_buf);

    static uint8_t s_raw_hdr_buf[1536];
    uint32_t raw_bytes = 0;
    uint32_t hdr_len = k10d_prime_build_raw_header(&cp, is_dng, prev_len, prev_w, prev_h, s_raw_hdr_buf, &raw_bytes);
    uint32_t buf_len = 0;
    const uint8_t *raw_buf = k10d_prime_get_raw_buf(&buf_len);
    const uint8_t *prev_buf = (prev_len > 0U) ? k10d_prime_get_raw_jpg_buf() : NULL;
    uint32_t prev_padded = (prev_len > 0U) ? ((prev_len + 511U) & ~511U) : 0U;

    int frame_num = ensure_dcim_dirs_and_next_num(sd_fs);
    if (req_frame_num > 0) frame_num = req_frame_num;
    char path[48];
    snprintf(path, sizeof(path), "C:\\DCIM\\100PENTX\\IMGP%04d.%s",
             frame_num, is_dng ? "DNG" : "PEF");

    if (!write_raw_with_preview_to_sdfs(sd_fs, path, s_raw_hdr_buf, hdr_len, prev_buf, prev_len, raw_buf, raw_bytes)) {
        lua_pushboolean(L, 0); lua_pushstring(L, path); lua_pushinteger(L, 0);
        lua_pushinteger(L, frame_num);
        lua_pushstring(L, "SD write failed (RAW needs 15.5 MB)");
        return 5;
    }
    lua_pushboolean(L, 1);
    lua_pushstring(L, path);
    lua_pushinteger(L, (lua_Integer)(hdr_len + prev_padded + raw_bytes));
    lua_pushinteger(L, frame_num);
    lua_pushnil(L);
    return 5;
}

/* Load a 12-bit packed RGGB Bayer RAW (.DNG / .PEF) off SD directly into the Pool 1
 * RAW buffer so Lua can orchestrate in-camera RAW->JPEG development via cam.prime_b2y()!
 * Parses IFD0 AND DNG SubIFDs (0x014A) up to 128 KB deep so both PentH4X RAWs
 * (StripOffsets=1024) AND real stock Pentax K10D DNGs (SubIFD[0] @ ~78 KB -> StripOffsets ~137 KB)
 * load pixel-perfectly with zero horizontal phase wrap! Returns (ok, raw_bytes, err). */
static int l_cam_prime_load_raw(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "SD unavailable");
        return 3;
    }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "Cannot open RAW");
        return 3;
    }
    uint32_t play_cap = 0U;
    uint8_t *hdr_buf = k10d_prime_get_play_buf(&play_cap);
    if (!hdr_buf || play_cap < 131072U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "Media buffer unavailable");
        return 3;
    }
    /* Read 128 KB TIFF/DNG header window in 32 KB chunks so SubIFD[0] (~78 KB in stock K10D DNG) is visible */
    const uint32_t hdr_n = 131072U;
    for (uint32_t p = 0U; p < hdr_n; p += 32768U) {
        if (k10d_sdfs_read(sd_fs, handle, hdr_buf + p, 32768U) == 0) {
            k10d_sdfs_close(sd_fs, handle);
            lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "RAW header read failed");
            return 3;
        }
    }
    if (!((hdr_buf[0] == 'M' && hdr_buf[1] == 'M' && hdr_buf[2] == 0x00U && hdr_buf[3] == 0x2aU) ||
          (hdr_buf[0] == 'I' && hdr_buf[1] == 'I' && hdr_buf[2] == 0x2aU && hdr_buf[3] == 0x00U))) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "Unsupported RAW header");
        return 3;
    }
    k10d_raw_info_t rinfo;
    memset(&rinfo, 0, sizeof(rinfo));
    rinfo.strip_off = 1024U;
    rinfo.compression = 1U;
    rinfo.width = 3936U;
    rinfo.height = 2624U;
    (void)k10d_tiff_find_raw_info(hdr_buf, hdr_n, &rinfo);
    uint32_t strip_off = rinfo.strip_off;

    /* Extract DNG AsShotNeutral WB (0xC628) or Pentax PEF MakerNote WB (0x0201) */
    k10d_exif_info_t raw_ex;
    k10d_tiff_parse_exif(hdr_buf, 4096U, &raw_ex);
    uint16_t as_r = raw_ex.as_shot_wb_r ? raw_ex.as_shot_wb_r : (rinfo.has_wb ? rinfo.wb_r : 0U);
    uint16_t as_b = raw_ex.as_shot_wb_b ? raw_ex.as_shot_wb_b : (rinfo.has_wb ? rinfo.wb_b : 0U);
    k10d_lab_set_as_shot_wb(as_r, as_b);

    uint32_t raw_len = 0;
    uint8_t *raw_dst = k10d_prime_get_raw_buf_mut(&raw_len);
    uint32_t off = 0;

    if (rinfo.compression == 65535U && rinfo.strip_len >= 64U) {
        /* Compressed Pentax PEF (Compression=65535): stage compressed bitstream into idle 20 MB
         * YCbCr scratch buffer, then hardware-decode via 0x40090000 straight into raw_dst! */
        uint32_t scr_cap = 0U;
        uint8_t *comp_buf = k10d_prime_get_ycbcr_scratch_buf(&scr_cap);
        uint32_t want = rinfo.strip_len;
        if (!comp_buf || want > scr_cap) {
            k10d_sdfs_close(sd_fs, handle);
            lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "PEF scratch too small");
            return 3;
        }
        if (strip_off < hdr_n) {
            uint32_t avail = hdr_n - strip_off;
            if (avail > want) avail = want;
            memcpy(comp_buf, hdr_buf + strip_off, avail);
            off = avail;
        } else if (strip_off > hdr_n) {
            uint32_t skip = strip_off - hdr_n;
            while (skip > 0U) {
                uint32_t ch = (skip > 32768U) ? 32768U : skip;
                if (k10d_sdfs_read(sd_fs, handle, hdr_buf, ch) == 0) {
                    k10d_sdfs_close(sd_fs, handle);
                    lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "PEF seek failed");
                    return 3;
                }
                skip -= ch;
                if ((skip & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
            }
        }
        int rok = 1;
        while (off < want) {
            if (k10d_ui_abort_requested()) { rok = 0; break; }
            uint32_t chunk = want - off;
            if (chunk > 65536U) chunk = 65536U;
            if (k10d_sdfs_read(sd_fs, handle, comp_buf + off, chunk) == 0) { rok = 0; break; }
            off += chunk;
            if ((off & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
        }
        k10d_sdfs_close(sd_fs, handle);
        if (!rok || !k10d_prime_decode_pef_hw(comp_buf, want, raw_dst, rinfo.width, rinfo.height, &rinfo)) {
            lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "HW 0x4009 PEF decode failed");
            return 3;
        }
        lua_pushboolean(L, 1);
        lua_pushinteger(L, (lua_Integer)raw_len);
        lua_pushnil(L);
        return 3;
    }

    if (strip_off < hdr_n) {
        /* Copy the already-read RAW prefix from hdr_buf before continuing sequential read */
        uint32_t avail = hdr_n - strip_off;
        if (avail > raw_len) avail = raw_len;
        memcpy(raw_dst, hdr_buf + strip_off, avail);
        off = avail;
    } else if (strip_off > hdr_n) {
        uint32_t skip = strip_off - hdr_n;
        while (skip > 0U) {
            uint32_t ch = (skip > 32768U) ? 32768U : skip;
            if (k10d_sdfs_read(sd_fs, handle, hdr_buf, ch) == 0) {
                k10d_sdfs_close(sd_fs, handle);
                lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "RAW seek failed");
                return 3;
            }
            skip -= ch;
            if ((skip & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
        }
    }

    int ok = 1;
    while (off < raw_len) {
        if (k10d_ui_abort_requested()) { ok = 0; break; }
        uint32_t chunk = raw_len - off;
        if (chunk > 65536U) chunk = 65536U;
        if (k10d_sdfs_read(sd_fs, handle, raw_dst + off, chunk) == 0) { ok = 0; break; }
        off += chunk;
        if ((off & 0x3ffffU) == 0U) check_kernel_call_success_10459fea(1U);
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "RAW read failed");
        return 3;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)raw_len);
    lua_pushnil(L);
    return 3;
}

static int l_cam_raw_exif(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushnil(L); return 1; }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) { lua_pushnil(L); return 1; }
    uint8_t hdr[2048];
    memset(hdr, 0, sizeof(hdr));
    int ok = k10d_sdfs_read(sd_fs, handle, hdr, sizeof(hdr));
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) { lua_pushnil(L); return 1; }
    k10d_exif_info_t ex;
    k10d_tiff_parse_exif(hdr, sizeof(hdr), &ex);
    push_exif_table(L, &ex);
    return 1;
}

static int l_cam_prime_decode_last_layer_a(lua_State *L) {
    /* Slice #50: Fast (~15 ms) direct blit from warm SDRAM YCbCr 4:2:2 capture buffer,
     * skipping the 1.2 s full-res JPEG decode round-trip on Instant Review! */
    if (k10d_prime_blit_cap_ycbcr_to_layer_a()) {
        lua_pushboolean(L, 1);
        return 1;
    }
    uint32_t jpg_len = 0;
    const uint8_t *jpg = k10d_prime_get_last_final_jpeg(&jpg_len);
    if (!jpg || jpg_len == 0U) { lua_pushboolean(L, 0); return 1; }
    k10d_exif_info_t ex;
    uint8_t hist16[16];
    int ok = k10d_prime_decode_jpeg_to_layer_a(jpg, jpg_len, &ex, hist16);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

/* ---- Slice #21: Mobile Photo Lab (Warm-RAW Ring + Auto-Filmic/MCAS + Mini Darktable + DCT Peaking) ---- */
static void lab_parse_dev_opts(lua_State *L, int idx, k10d_lab_dev_t *d) {
    k10d_lab_default_dev(d);
    if (!lua_istable(L, idx)) return;
    lua_getfield(L, idx, "ev");         if (lua_isinteger(L, -1)) d->exp_ev_tenths = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "contrast");   if (lua_isinteger(L, -1)) d->contrast      = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "shadows");    if (lua_isinteger(L, -1)) d->shadows       = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "highlights"); if (lua_isinteger(L, -1)) d->highlights    = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "black_pt");   if (lua_isinteger(L, -1)) d->black_pt      = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "vibrance");   if (lua_isinteger(L, -1)) d->vibrance      = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "saturation"); if (lua_isinteger(L, -1)) d->saturation    = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "brilliance"); if (lua_isinteger(L, -1)) d->brilliance    = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "clarity");    if (lua_isinteger(L, -1)) d->clarity       = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "split_sh");   if (lua_isinteger(L, -1)) d->split_sh      = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "split_hi");   if (lua_isinteger(L, -1)) d->split_hi      = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "dct_mode");   if (lua_isinteger(L, -1)) d->dct_mode      = (uint8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "wb");         if (lua_isinteger(L, -1)) d->wb_mode       = (uint8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "ba");         if (lua_isinteger(L, -1)) d->wb_ba         = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "gm");         if (lua_isinteger(L, -1)) d->wb_gm         = (int8_t)lua_tointeger(L, -1); lua_pop(L, 1);
    lua_getfield(L, idx, "bw_filter");  if (lua_isinteger(L, -1)) d->bw_filter     = (uint8_t)lua_tointeger(L, -1); lua_pop(L, 1);
}

static void push_ring_slot_table(lua_State *L, int slot_idx, const k10d_raw_ring_slot_t *sl) {
    lua_newtable(L);
    lua_pushinteger(L, slot_idx + 1); lua_setfield(L, -2, "slot");
    lua_pushstring(L, sl->path);      lua_setfield(L, -2, "path");
    lua_pushstring(L, sl->name);      lua_setfield(L, -2, "name");
    lua_pushinteger(L, sl->seq_id);   lua_setfield(L, -2, "seq");
    lua_pushinteger(L, sl->iso);      lua_setfield(L, -2, "iso");
    lua_pushinteger(L, sl->exp_num);  lua_setfield(L, -2, "exp_num");
    lua_pushinteger(L, sl->exp_den);  lua_setfield(L, -2, "exp_den");
    lua_pushinteger(L, sl->fnum_x10); lua_setfield(L, -2, "fnum_x10");
    lua_pushinteger(L, sl->focal_mm); lua_setfield(L, -2, "focal_mm");
    lua_pushinteger(L, sl->p01);      lua_setfield(L, -2, "p01");
    lua_pushinteger(L, sl->p50);      lua_setfield(L, -2, "p50");
    lua_pushinteger(L, sl->p99);      lua_setfield(L, -2, "p99");
    lua_pushinteger(L, sl->awb_r);    lua_setfield(L, -2, "awb_r");
    lua_pushinteger(L, sl->awb_b);    lua_setfield(L, -2, "awb_b");
}

static int l_cam_raw_ring_push(lua_State *L) {
    const char *path = luaL_optstring(L, 1, "");
    uint16_t iso = 200U, fnum_x10 = 28U, focal_mm = 50U;
    uint32_t exp_num = 1U, exp_den = 125U;
    if (lua_istable(L, 2)) {
        lua_getfield(L, 2, "iso");      if (lua_isinteger(L, -1)) iso      = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "exp_num");  if (lua_isinteger(L, -1)) exp_num  = (uint32_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "exp_den");  if (lua_isinteger(L, -1)) exp_den  = (uint32_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "fnum_x10"); if (lua_isinteger(L, -1)) fnum_x10 = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "focal_mm"); if (lua_isinteger(L, -1)) focal_mm = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
    }
    int slot = k10d_raw_ring_push(path, iso, exp_num, exp_den, fnum_x10, focal_mm);
    if (slot < 0) { lua_pushboolean(L, 0); return 1; }
    lua_pushinteger(L, slot + 1);
    return 1;
}

static int l_cam_raw_ring_has(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    int slot = k10d_raw_ring_find_by_path(path);
    if (slot < 0) { lua_pushboolean(L, 0); return 1; }
    const k10d_raw_ring_slot_t *sl = k10d_raw_ring_get(slot);
    if (!sl) { lua_pushboolean(L, 0); return 1; }
    lua_pushinteger(L, slot + 1);
    push_ring_slot_table(L, slot, sl);
    return 2;
}

static int l_cam_raw_ring_load(lua_State *L) {
    int slot = -1;
    if (lua_isinteger(L, 1)) {
        slot = (int)lua_tointeger(L, 1) - 1;
    } else if (lua_isstring(L, 1)) {
        slot = k10d_raw_ring_find_by_path(lua_tostring(L, 1));
    }
    if (slot < 0 || !k10d_raw_ring_load_to_cap(slot)) {
        lua_pushboolean(L, 0);
        return 1;
    }
    const k10d_raw_ring_slot_t *sl = k10d_raw_ring_get(slot);
    lua_pushboolean(L, 1);
    if (sl) push_ring_slot_table(L, slot, sl); else lua_pushnil(L);
    return 2;
}

static int l_cam_raw_ring_info(lua_State *L) {
    lua_newtable(L);
    lua_pushinteger(L, k10d_raw_ring_count());    lua_setfield(L, -2, "count");
    lua_pushinteger(L, k10d_raw_ring_capacity()); lua_setfield(L, -2, "capacity");
    lua_newtable(L);
    int k = 1;
    for (int i = 0; i < K10D_RAW_RING_MAX; i++) {
        const k10d_raw_ring_slot_t *sl = k10d_raw_ring_get(i);
        if (sl) {
            push_ring_slot_table(L, i, sl);
            lua_rawseti(L, -2, k++);
        }
    }
    lua_setfield(L, -2, "slots");
    return 1;
}

static void push_raw_hist_table(lua_State *L, const k10d_raw_hist_t *h) {
    lua_newtable(L);
    lua_newtable(L);
    for (int i = 0; i < 16; i++) { lua_pushinteger(L, h->luma[i]); lua_rawseti(L, -2, i + 1); }
    lua_setfield(L, -2, "luma");
    lua_newtable(L);
    for (int i = 0; i < 16; i++) { lua_pushinteger(L, h->r[i]); lua_rawseti(L, -2, i + 1); }
    lua_setfield(L, -2, "r");
    lua_newtable(L);
    for (int i = 0; i < 16; i++) { lua_pushinteger(L, h->g[i]); lua_rawseti(L, -2, i + 1); }
    lua_setfield(L, -2, "g");
    lua_newtable(L);
    for (int i = 0; i < 16; i++) { lua_pushinteger(L, h->b[i]); lua_rawseti(L, -2, i + 1); }
    lua_setfield(L, -2, "b");
    lua_pushinteger(L, h->mean_12);     lua_setfield(L, -2, "mean_y");
    lua_pushinteger(L, h->clip_pct);    lua_setfield(L, -2, "clip_pct");
    lua_pushinteger(L, h->shad_pct);    lua_setfield(L, -2, "shad_pct");
    lua_pushinteger(L, h->clip_r_pct);  lua_setfield(L, -2, "clip_r");
    lua_pushinteger(L, h->clip_g_pct);  lua_setfield(L, -2, "clip_g");
    lua_pushinteger(L, h->clip_b_pct);  lua_setfield(L, -2, "clip_b");
    lua_pushboolean(L, 1);              lua_setfield(L, -2, "is_raw");
}

/* Compute true 12-bit RAW histogram (0.5 EV/bar, -7.5..0 EV):
 * - cam.raw_hist()       -> from live SDRAM RAW buffer (<3 ms, Digital Preview / Film Lab)
 * - cam.raw_hist(path)   -> from Warm-RAW ring (<3 ms) or sparse 24-strip SD DNG read (~20 ms) */
static int l_cam_raw_hist(lua_State *L) {
    k10d_raw_hist_t h;
    if (lua_isnoneornil(L, 1)) {
        uint32_t raw_len = 0U;
        const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
        if (!raw || !k10d_lab_raw_hist_from_buf(raw, raw_len, &h)) {
            lua_pushnil(L);
            return 1;
        }
        push_raw_hist_table(L, &h);
        return 1;
    }

    const char *path = luaL_checkstring(L, 1);
    /* Fast-path 1: Warm-RAW SDRAM ring hit (0 SD I/O, <3 ms!) */
    int slot = k10d_raw_ring_find_by_path(path);
    if (slot >= 0) {
        const k10d_raw_ring_slot_t *sl = k10d_raw_ring_get(slot);
        if (sl && sl->valid && sl->raw_va &&
            k10d_lab_raw_hist_from_buf((const uint8_t *)(uintptr_t)sl->raw_va, 15492096U, &h)) {
            push_raw_hist_table(L, &h);
            return 1;
        }
    }

    /* Fast-path 2: Sparse 24-strip SD read of any uncompressed 12-bit DNG (PentH4X or Stock v1.31) */
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushnil(L); return 1; }
    ensure_sd_mounted(sd_fs);

    k10d_sd_info_t st;
    memset(&st, 0, sizeof(st));
    sd_file_info_new(&st);
    char pbuf[64];
    snprintf(pbuf, sizeof(pbuf), "%s", path);
    if (!sdfs_locked_stat(sd_fs, pbuf, &st) || st.file_size < 4096U || st.file_size > (32U * 1024U * 1024U)) {
        lua_pushnil(L);
        return 1;
    }
    uint32_t fsz = st.file_size;

    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) {
        lua_pushnil(L);
        return 1;
    }

    uint8_t *hdr = k10d_prime_get_hdr_scratch();
    uint32_t max_play = 0U;
    uint8_t *scratch = k10d_prime_get_play_buf(&max_play);
    if (!hdr || !scratch || max_play < 16384U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushnil(L);
        return 1;
    }

    uint32_t hdr_n = (fsz < 4096U) ? fsz : 4096U;
    if (k10d_sdfs_read(sd_fs, handle, hdr, hdr_n) == 0) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushnil(L);
        return 1;
    }

    int is_tiff = ((hdr[0] == 'M' && hdr[1] == 'M' && hdr[2] == 0x00U && hdr[3] == 0x2aU) ||
                   (hdr[0] == 'I' && hdr[1] == 'I' && hdr[2] == 0x2aU && hdr[3] == 0x00U));
    if (!is_tiff) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushnil(L);
        return 1;
    }
    int le = (hdr[0] == 'I' && hdr[1] == 'I');
    uint32_t ifd0 = le
        ? ((uint32_t)hdr[4] | ((uint32_t)hdr[5] << 8) | ((uint32_t)hdr[6] << 16) | ((uint32_t)hdr[7] << 24))
        : (((uint32_t)hdr[4] << 24) | ((uint32_t)hdr[5] << 16) | ((uint32_t)hdr[6] << 8) | (uint32_t)hdr[7]);

    uint32_t raw_off = 0U, raw_len = 0U;
    uint16_t raw_w = 0U, raw_h = 0U;
    uint32_t queue[8], remote[8];
    int q_head = 0, q_tail = 0, n_rem = 0;
    if (ifd0 >= 8U && ifd0 < fsz) queue[q_tail++] = ifd0;

    while (q_head < q_tail && raw_off == 0U) {
        uint32_t cur = queue[q_head++];
        if (cur >= hdr_n) {
            if (n_rem < 8 && cur < fsz) remote[n_rem++] = cur;
            continue;
        }
        k10d_tiff_ifd_scan_t sc;
        if (!k10d_tiff_scan_ifd_buf(hdr, hdr_n, 0U, cur, le, &sc)) continue;
        if (sc.raw_off > 0U && sc.raw_len > 0U && sc.raw_off < fsz && sc.raw_len <= fsz - sc.raw_off) {
            raw_off = sc.raw_off; raw_len = sc.raw_len; raw_w = sc.raw_w; raw_h = sc.raw_h;
            break;
        }
        if (sc.next_ifd >= 8U && sc.next_ifd < fsz && sc.next_ifd != cur && q_tail < 8)
            queue[q_tail++] = sc.next_ifd;
        for (int s = 0; s < sc.n_sub && q_tail < 8; s++) {
            uint32_t sub = sc.sub_ifds[s];
            if (sub >= 8U && sub < fsz && sub != cur) queue[q_tail++] = sub;
        }
    }

    uint8_t *rem_buf = hdr + 4096U;
    for (int r = 0; r < n_rem && raw_off == 0U; r++) {
        uint32_t roff = remote[r];
        uint32_t rwant = (fsz - roff < 1024U) ? (fsz - roff) : 1024U;
        if (rwant < 14U) continue;
        if (sdfs_locked_seek(sd_fs, handle, roff, 0U) == 0U) continue;
        if (k10d_sdfs_read(sd_fs, handle, rem_buf, rwant) == 0) continue;
        k10d_tiff_ifd_scan_t sc;
        if (!k10d_tiff_scan_ifd_buf(rem_buf, rwant, roff, roff, le, &sc)) continue;
        if (sc.raw_off > 0U && sc.raw_len > 0U && sc.raw_off < fsz && sc.raw_len <= fsz - sc.raw_off) {
            raw_off = sc.raw_off; raw_len = sc.raw_len; raw_w = sc.raw_w; raw_h = sc.raw_h;
            break;
        }
        if (sc.next_ifd >= hdr_n && sc.next_ifd < fsz && sc.next_ifd != roff && n_rem < 8)
            remote[n_rem++] = sc.next_ifd;
    }

    if (raw_off == 0U || raw_w < 3000U || raw_h < 2000U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushnil(L);
        return 1;
    }

    uint32_t row_bytes = ((uint32_t)raw_w * 3U) / 2U;
    uint32_t pair_bytes = row_bytes * 2U;
    if (pair_bytes > max_play || pair_bytes > raw_len) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushnil(L);
        return 1;
    }

    k10d_raw_hist_accum_t acc;
    memset(&acc, 0, sizeof(acc));
    uint32_t y_span = (raw_h > 32U) ? ((uint32_t)raw_h - 32U) : 2000U;
    for (uint32_t s = 0U; s < 24U; s++) {
        uint32_t y = (16U + (s * y_span) / 24U) & ~1U;
        uint32_t foff = raw_off + y * row_bytes;
        if (foff + pair_bytes > fsz) break;
        if (sdfs_locked_seek(sd_fs, handle, foff, 0U) == 0U) break;
        if (k10d_sdfs_read(sd_fs, handle, scratch, pair_bytes) == 0) break;
        k10d_lab_raw_hist_accum_pair(scratch, scratch + row_bytes, raw_w, &acc);
    }
    k10d_sdfs_close(sd_fs, handle);

    if (!k10d_lab_raw_hist_finish(&acc, &h)) {
        lua_pushnil(L);
        return 1;
    }
    push_raw_hist_table(L, &h);
    return 1;
}

static int l_cam_lab_analyze_raw(lua_State *L) {
    k10d_raw_scene_stats_t sc;
    if (!k10d_lab_analyze_raw(&sc)) { lua_pushnil(L); return 1; }
    lua_newtable(L);
    lua_pushinteger(L, sc.p01);             lua_setfield(L, -2, "p01");
    lua_pushinteger(L, sc.p50);             lua_setfield(L, -2, "p50");
    lua_pushinteger(L, sc.p99);             lua_setfield(L, -2, "p99");
    lua_pushinteger(L, sc.awb_r);           lua_setfield(L, -2, "awb_r");
    lua_pushinteger(L, sc.awb_b);           lua_setfield(L, -2, "awb_b");
    lua_pushinteger(L, sc.auto_ev_tenths);  lua_setfield(L, -2, "auto_ev");
    lua_pushinteger(L, sc.auto_black);      lua_setfield(L, -2, "auto_black");
    lua_pushinteger(L, sc.auto_contrast);   lua_setfield(L, -2, "auto_contrast");
    lua_pushinteger(L, sc.auto_shadows);    lua_setfield(L, -2, "auto_shadows");
    lua_pushinteger(L, sc.auto_highlights); lua_setfield(L, -2, "auto_highlights");
    lua_pushinteger(L, sc.auto_vibrance);   lua_setfield(L, -2, "auto_vibrance");
    return 1;
}

static int l_cam_lab_apply_dev(lua_State *L) {
    k10d_lab_dev_t d;
    lab_parse_dev_opts(L, 1, &d);
    k10d_raw_scene_stats_t sc;
    int have_sc = 0;
    if (lua_istable(L, 2)) {
        memset(&sc, 0, sizeof(sc));
        lua_getfield(L, 2, "p01");   if (lua_isinteger(L, -1)) sc.p01   = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "p50");   if (lua_isinteger(L, -1)) sc.p50   = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "p99");   if (lua_isinteger(L, -1)) sc.p99   = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "awb_r"); if (lua_isinteger(L, -1)) sc.awb_r = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        lua_getfield(L, 2, "awb_b"); if (lua_isinteger(L, -1)) sc.awb_b = (uint16_t)lua_tointeger(L, -1); lua_pop(L, 1);
        have_sc = 1;
    }
    k10d_lab_apply_dev_hw(&d, have_sc ? &sc : NULL);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_lab_preview_raw(lua_State *L) {
    k10d_lab_dev_t d;
    lab_parse_dev_opts(L, 1, &d);
    uint8_t hist16[16];
    memset(hist16, 0, sizeof(hist16));
    int ok = k10d_lab_preview_raw_to_layer_a(&d, NULL, hist16);
    if (!ok) { lua_pushboolean(L, 0); return 1; }
    lua_pushboolean(L, 1);
    lua_newtable(L);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 2;
}

static int l_cam_lab_run_dct(lua_State *L) {
    uint8_t mode = (uint8_t)luaL_optinteger(L, 1, 0);
    uint16_t iso = (uint16_t)luaL_optinteger(L, 2, 1600);
    int ok = k10d_lab_run_dct_post(mode, iso);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_lab_run_nr_layer_a(lua_State *L) {
    uint8_t mode = (uint8_t)luaL_optinteger(L, 1, 0);
    uint16_t iso = (uint16_t)luaL_optinteger(L, 2, 1600);
    int ok = k10d_lab_run_nr_layer_a(mode, iso);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_lab_measure_bot_ob(lua_State *L) {
    k10d_bot_ob_t ob;
    if (!k10d_lab_measure_bot_ob(&ob) || !ob.valid) {
        lua_pushnil(L);
        return 1;
    }
    lua_newtable(L);
    lua_pushinteger(L, ob.sig_adu); lua_setfield(L, -2, "sig_adu");
    lua_pushinteger(L, ob.ob_l[0]); lua_setfield(L, -2, "r_l");
    lua_pushinteger(L, ob.ob_m[0]); lua_setfield(L, -2, "r_m");
    lua_pushinteger(L, ob.ob_r[0]); lua_setfield(L, -2, "r_r");
    lua_pushinteger(L, ob.ob_m[1]); lua_setfield(L, -2, "g0_m");
    lua_pushinteger(L, ob.ob_m[2]); lua_setfield(L, -2, "g1_m");
    lua_pushinteger(L, ob.ob_l[3]); lua_setfield(L, -2, "b_l");
    lua_pushinteger(L, ob.ob_m[3]); lua_setfield(L, -2, "b_m");
    lua_pushinteger(L, ob.ob_r[3]); lua_setfield(L, -2, "b_r");
    return 1;
}

static int l_cam_lab_prepare_high_iso(lua_State *L) {
    uint8_t  mode    = (uint8_t)luaL_optinteger(L, 1, 0);
    uint16_t iso     = (uint16_t)luaL_optinteger(L, 2, 1600);
    uint8_t  wb_mode = (uint8_t)luaL_optinteger(L, 3, 0);
    int8_t   wb_ba   = (int8_t)luaL_optinteger(L, 4, 0);
    int8_t   wb_gm   = (int8_t)luaL_optinteger(L, 5, 0);
    uint8_t  is_bw   = lua_toboolean(L, 6) ? 1U : 0U;
    uint32_t raw_va  = 0U;
    int32_t  ped_y12 = 0;
    int ok = k10d_lab_prepare_high_iso_raw(mode, iso, wb_mode, wb_ba, wb_gm, is_bw, &raw_va, &ped_y12);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, (lua_Integer)raw_va);
    lua_pushinteger(L, (lua_Integer)ped_y12);
    return 3;
}

static int l_cam_lab_set_preview_loupe(lua_State *L) {
    int z = lua_isinteger(L, 1) ? (int)lua_tointeger(L, 1) : (lua_toboolean(L, 1) ? 3 : 0);
    int px = (int)luaL_optinteger(L, 2, 0);
    int py = (int)luaL_optinteger(L, 3, 0);
    uint8_t dq = (uint8_t)luaL_optinteger(L, 4, 0);
    k10d_lab_set_preview_loupe(z, px, py, dq);
    return 0;
}

static int l_cam_lab_hw_miss_count(lua_State *L) {
    lua_pushinteger(L, (lua_Integer)k10d_lab_get_hw_miss_count());
    lua_pushinteger(L, (lua_Integer)k10d_k10f_get_hw_miss_count());
    return 2;
}

static int l_cam_prime_has_cap_ycbcr(lua_State *L) {
    lua_pushboolean(L, k10d_prime_has_cap_ycbcr() ? 1 : 0);
    return 1;
}

static int l_cam_ui_aborted(lua_State *L) {
    lua_pushboolean(L, k10d_ui_abort_requested() ? 1 : 0);
    return 1;
}

static int l_cam_ui_preempt_mode(lua_State *L) {
    int on = lua_toboolean(L, 1);
    int was = (g_ui_preempted != 0U);
    if (on) {
        g_ui_preempted = 0U;
        g_ui_preempt_last_ms = 0U;
        g_ui_preempt_on_input = 1U;
    } else {
        g_ui_preempt_on_input = 0U;
        if (g_ui_preempted) {
            g_ui_preempted = 0U;
            g_ui_abort_req = 0U;
        }
    }
    lua_pushboolean(L, was ? 1 : 0);
    return 1;
}

static int l_cam_dct_focus_peak(lua_State *L) {
    int thr = (int)luaL_optinteger(L, 1, 24);
    int score = 0, blocks = 0, hw_dct = 0;
    int ok = k10d_lab_dct_focus_peak(thr, &score, &blocks, &hw_dct);
    if (!ok) { lua_pushboolean(L, 0); return 1; }
    lua_pushboolean(L, 1);
    lua_newtable(L);
    lua_pushinteger(L, score);       lua_setfield(L, -2, "score");
    lua_pushinteger(L, blocks);      lua_setfield(L, -2, "blocks");
    lua_pushboolean(L, hw_dct != 0); lua_setfield(L, -2, "hw_dct");
    return 2;
}

/* ---- Slice #22: On-Camera K10F v3 (.K10) Binary Film Recipe Interpreter ---- */
static void push_k10f_info_table(lua_State *L, const k10d_k10f_info_t *ki) {
    lua_newtable(L);
    lua_pushstring(L, ki->name);          lua_setfield(L, -2, "name");
    lua_pushstring(L, ki->summary);       lua_setfield(L, -2, "summary");
    lua_pushinteger(L, ki->op_count);     lua_setfield(L, -2, "ops");
    lua_pushinteger(L, ki->file_len);     lua_setfield(L, -2, "bytes");
    lua_pushinteger(L, ki->hdr_flags);    lua_setfield(L, -2, "flags");
    lua_pushinteger(L, ki->wb_r);         lua_setfield(L, -2, "wb_r");
    lua_pushinteger(L, ki->wb_b);         lua_setfield(L, -2, "wb_b");
    lua_pushinteger(L, ki->exposure_q8);  lua_setfield(L, -2, "exp_q8");
    lua_pushinteger(L, ki->ob_pedestal);  lua_setfield(L, -2, "ob_pedestal");
}

static int l_cam_k10f_load(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    if (strncmp(path, "ROM:", 4) == 0) {
        int idx = 0;
        const char *q = path + 4;
        if (*q < '0' || *q > '9') idx = -1;
        while (*q >= '0' && *q <= '9') { idx = idx * 10 + (*q - '0'); q++; }
        if (!k10d_k10f_load_rom_preset(idx)) {
            lua_pushboolean(L, 0); lua_pushstring(L, "Invalid ROM stock"); return 2;
        }
        const k10d_k10f_info_t *ki = k10d_k10f_get_info();
        lua_pushboolean(L, 1);
        if (ki) push_k10f_info_table(L, ki); else lua_pushnil(L);
        return 2;
    }
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushstring(L, "SD unavailable"); return 2; }
    ensure_sd_mounted(sd_fs);
    k10d_sd_info_t sinfo;
    memset(&sinfo, 0, sizeof(sinfo));
    sd_file_info_new(&sinfo);
    int st = sdfs_locked_stat(sd_fs, path, &sinfo);
    uint32_t fsz = sinfo.file_size;
    sd_file_info_delete(&sinfo, 2U);
    if (st == 0 || fsz < 64U || fsz > K10F_MAX_BYTES) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Invalid K10 size"); return 2;
    }
    uint32_t cap = 0U;
    uint8_t *tmp = k10d_prime_get_play_buf(&cap);
    if (!tmp || cap < fsz) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Media buffer unavailable"); return 2;
    }
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Cannot open K10"); return 2;
    }
    uint32_t off = 0U;
    int rok = 1;
    while (off < fsz) {
        uint32_t ch = fsz - off;
        if (ch > 32768U) ch = 32768U;
        if (k10d_sdfs_read(sd_fs, handle, tmp + off, ch) == 0) { rok = 0; break; }
        off += ch;
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!rok) { lua_pushboolean(L, 0); lua_pushstring(L, "K10 read failed"); return 2; }

    /* Fallback display name = basename without .K10 */
    const char *bn = path;
    for (const char *p = path; *p; p++) if (*p == '\\' || *p == '/') bn = p + 1;
    if (!k10d_k10f_load_buf(tmp, fsz, bn)) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Malformed K10F v3"); return 2;
    }
    const k10d_k10f_info_t *ki = k10d_k10f_get_info();
    lua_pushboolean(L, 1);
    if (ki) push_k10f_info_table(L, ki); else lua_pushnil(L);
    return 2;
}

static int l_cam_k10f_rom_list(lua_State *L) {
    int n = k10d_k10f_rom_count();
    lua_createtable(L, n, 0);
    for (int i = 0; i < n; i++) {
        const char *nm = NULL, *tg = NULL;
        uint8_t cat = 0U, is_bw = 0U;
        uint32_t col = 0xA855F7U;
        if (!k10d_k10f_rom_meta(i, &nm, &tg, &cat, &is_bw, &col)) continue;
        lua_createtable(L, 0, 6);
        lua_pushinteger(L, i);          lua_setfield(L, -2, "idx");
        lua_pushstring(L, nm ? nm : ""); lua_setfield(L, -2, "name");
        lua_pushstring(L, tg ? tg : "ROM"); lua_setfield(L, -2, "tag");
        lua_pushinteger(L, (int)cat);   lua_setfield(L, -2, "cat");
        lua_pushboolean(L, is_bw != 0U); lua_setfield(L, -2, "is_bw");
        lua_pushinteger(L, (lua_Integer)col); lua_setfield(L, -2, "c1");
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static int l_cam_k10f_clear(lua_State *L) {
    (void)L;
    k10d_k10f_clear();
    return 0;
}

static int l_cam_k10f_info(lua_State *L) {
    const k10d_k10f_info_t *ki = k10d_k10f_get_info();
    if (!ki) { lua_pushnil(L); return 1; }
    push_k10f_info_table(L, ki);
    return 1;
}

static int l_cam_k10f_apply_b2y(lua_State *L) {
    if (lua_istable(L, 1)) {
        k10d_lab_dev_t d;
        lab_parse_dev_opts(L, 1, &d);
        lua_pushboolean(L, k10d_k10f_apply_b2y_dev(&d) ? 1 : 0);
        return 1;
    }
    int ev_tenths = (int)luaL_optinteger(L, 1, 0);
    if (ev_tenths < -30) ev_tenths = -30; else if (ev_tenths > 30) ev_tenths = 30;
    lua_pushboolean(L, k10d_k10f_apply_b2y_ex((int8_t)ev_tenths) ? 1 : 0);
    return 1;
}

static int l_cam_k10f_run_post(lua_State *L) {
    uint32_t ymd = (uint32_t)luaL_optinteger(L, 1, 0);
    k10d_ui_op_begin("k10f_post", 60000U);
    int ok = k10d_k10f_run_post_ops(ymd);
    k10d_ui_op_end();
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_k10f_preview_raw(lua_State *L) {
    k10d_lab_dev_t d;
    lab_parse_dev_opts(L, 1, &d);
    uint32_t ymd = (uint32_t)luaL_optinteger(L, 2, 0);
    uint8_t hist16[16];
    memset(hist16, 0, sizeof(hist16));
    int ok = k10d_lab_preview_k10f_to_layer_a(&d, ymd, hist16);
    if (!ok) { lua_pushboolean(L, 0); return 1; }
    lua_pushboolean(L, 1);
    lua_newtable(L);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    return 2;
}

static int l_cam_k10f_preview_layer_a(lua_State *L) {
    uint32_t ymd = (uint32_t)luaL_optinteger(L, 1, 0);
    lua_pushboolean(L, k10d_k10f_apply_post_layer_a(ymd) ? 1 : 0);
    return 1;
}

static int l_cam_k10f_apply_fx_layer_a(lua_State *L) {
    uint16_t grain = (uint16_t)luaL_optinteger(L, 1, 0);
    uint16_t vig   = (uint16_t)luaL_optinteger(L, 2, 0);
    uint32_t ymd   = (uint32_t)luaL_optinteger(L, 3, 0);
    lua_pushboolean(L, k10d_k10f_apply_fx_layer_a(grain, vig, ymd) ? 1 : 0);
    return 1;
}

static int l_cam_k10f_apply_fx_capture(lua_State *L) {
    uint16_t grain = (uint16_t)luaL_optinteger(L, 1, 0);
    uint16_t vig   = (uint16_t)luaL_optinteger(L, 2, 0);
    uint32_t ymd   = (uint32_t)luaL_optinteger(L, 3, 0);
    k10d_ui_op_begin("fx_cap", 60000U);
    int ok = k10d_k10f_apply_fx_capture(grain, vig, ymd);
    k10d_ui_op_end();
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_k10f_apply_dehaze_layer_a(lua_State *L) {
    uint16_t str  = (uint16_t)luaL_optinteger(L, 1, 0);
    uint16_t dist = (uint16_t)luaL_optinteger(L, 2, 60);
    lua_pushboolean(L, k10d_k10f_apply_dehaze_layer_a(str, dist) ? 1 : 0);
    return 1;
}

static int l_cam_k10f_apply_dehaze_capture(lua_State *L) {
    uint16_t str  = (uint16_t)luaL_optinteger(L, 1, 0);
    uint16_t dist = (uint16_t)luaL_optinteger(L, 2, 60);
    k10d_ui_op_begin("dehaze", 60000U);
    int ok = k10d_k10f_apply_dehaze_capture(str, dist);
    k10d_ui_op_end();
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_k10f_save(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    const char *name = luaL_optstring(L, 2, "My Custom Look");
    uint16_t wb_r    = (uint16_t)luaL_optinteger(L, 3, 0);
    uint16_t wb_b    = (uint16_t)luaL_optinteger(L, 4, 0);
    int inherit_ops  = lua_toboolean(L, 5);
    int force_mono   = lua_toboolean(L, 6);
    uint16_t grain   = (uint16_t)luaL_optinteger(L, 7, 0);
    uint16_t vig     = (uint16_t)luaL_optinteger(L, 8, 0);
    int date_on      = lua_toboolean(L, 9);

    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushstring(L, "SD unavailable"); return 2; }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0); lua_pushstring(L, "SD card write-protected"); return 2;
    }

    uint32_t cap = 0U;
    uint8_t *tmp = k10d_prime_get_play_buf(&cap);
    if (!tmp || cap < K10F_MAX_BYTES) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Media buffer unavailable"); return 2;
    }

    uint32_t nbytes = k10d_k10f_serialize_hw(tmp, cap, name, wb_r, wb_b, inherit_ops, force_mono, grain, vig, date_on);
    if (nbytes < 64U) {
        lua_pushboolean(L, 0); lua_pushstring(L, "K10F serialize failed"); return 2;
    }

    static const char k_rec_dir[] = "C:\\RECIPES";
    sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)k_rec_dir);

    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Cannot create .K10"); return 2;
    }
    set_sd_activity_led(1);
    uint32_t ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)tmp, nbytes);
    k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
    if (!ok) {
        lua_pushboolean(L, 0); lua_pushstring(L, "SD write failed"); return 2;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)nbytes);
    return 2;
}

/* ---- Slice #23: Clipping Zebras, 1:1 10.2MP RAW Loupe & 50/50 Darktable Split Wipe ---- */
static int l_cam_lab_zebra_overlay(lua_State *L) {
    int hi_thr = (int)luaL_optinteger(L, 1, 248);
    int lo_thr = (int)luaL_optinteger(L, 2, 6);
    int hi_pct = 0, lo_pct = 0;
    int ok = k10d_lab_zebra_overlay(hi_thr, lo_thr, &hi_pct, &lo_pct);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, hi_pct);
    lua_pushinteger(L, lo_pct);
    return 3;
}

static int l_cam_lab_raw_loupe(lua_State *L) {
    int px = (int)luaL_optinteger(L, 1, 0);
    int py = (int)luaL_optinteger(L, 2, 0);
    int z2 = lua_toboolean(L, 3);
    uint8_t dq = (uint8_t)luaL_optinteger(L, 4, 0);
    lua_pushboolean(L, k10d_lab_raw_loupe(px, py, z2, dq) ? 1 : 0);
    return 1;
}

static int l_cam_lab_preview_begin_offscreen(lua_State *L) {
    lua_pushboolean(L, k10d_lab_preview_begin_offscreen() ? 1 : 0);
    return 1;
}

static int l_cam_lab_preview_end_offscreen(lua_State *L) {
    int commit = lua_isnone(L, 1) ? 1 : (lua_toboolean(L, 1) ? 1 : 0);
    lua_pushboolean(L, k10d_lab_preview_end_offscreen(commit) ? 1 : 0);
    return 1;
}

static int l_cam_lab_split_before(lua_State *L) {
    int sx = (int)luaL_optinteger(L, 1, 320);
    uint8_t desq = (uint8_t)luaL_optinteger(L, 2, 0);
    int already_desq = lua_toboolean(L, 3) ? 1 : 0;
    lua_pushboolean(L, k10d_lab_split_before_left(sx, desq, already_desq) ? 1 : 0);
    return 1;
}

static int l_cam_lab_split_wipe(lua_State *L) {
    int sx = (int)luaL_optinteger(L, 1, 320);
    lua_pushboolean(L, k10d_lab_split_wipe(sx) ? 1 : 0);
    return 1;
}

static int l_cam_lab_split_restore_after(lua_State *L) {
    lua_pushboolean(L, k10d_lab_split_restore_after() ? 1 : 0);
    return 1;
}

static int l_cam_lab_aspect_mask(lua_State *L) {
    uint8_t idx = (uint8_t)luaL_optinteger(L, 1, 0);
    lua_pushboolean(L, k10d_lab_aspect_mask_layer_a(idx) ? 1 : 0);
    return 1;
}

static int l_cam_lab_desqueeze_layer_a(lua_State *L) {
    uint8_t idx = (uint8_t)luaL_optinteger(L, 1, 0);
    lua_pushboolean(L, k10d_lab_desqueeze_layer_a(idx) ? 1 : 0);
    return 1;
}

static int l_cam_lab_set_preview_crop(lua_State *L) {
    uint16_t x0 = (uint16_t)luaL_optinteger(L, 1, 0);
    uint16_t y0 = (uint16_t)luaL_optinteger(L, 2, 0);
    uint16_t cw = (uint16_t)luaL_optinteger(L, 3, 0);
    uint16_t ch = (uint16_t)luaL_optinteger(L, 4, 0);
    k10d_lab_set_preview_crop(x0, y0, cw, ch);
    return 0;
}

static int l_cam_lab_fit_crop_layer_a(lua_State *L) {
    lua_pushboolean(L, k10d_lab_fit_crop_layer_a() ? 1 : 0);
    return 1;
}

static int l_cam_prime_crop(lua_State *L) {
    uint16_t cw = (uint16_t)luaL_checkinteger(L, 1);
    uint16_t ch = (uint16_t)luaL_checkinteger(L, 2);
    int32_t x0 = (int32_t)luaL_optinteger(L, 3, -1);
    int32_t y0 = (int32_t)luaL_optinteger(L, 4, -1);
    uint16_t ow = 0U, oh = 0U;
    const char *err = NULL;
    int ok = k10d_prime_stage_crop_ex(cw, ch, x0, y0, &ow, &oh, &err);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, ow);
    lua_pushinteger(L, oh);
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 4;
}

static int l_cam_contact_sheet_init(lua_State *L) {
    uint16_t ow = 0U, oh = 0U;
    int ok = k10d_prime_contact_sheet_init(&ow, &oh);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, ow);
    lua_pushinteger(L, oh);
    return 3;
}

static int l_cam_contact_sheet_tile(lua_State *L) {
    uint8_t slot = (uint8_t)luaL_checkinteger(L, 1);
    const char *cap = luaL_optstring(L, 2, "");
    lua_pushboolean(L, k10d_prime_contact_sheet_tile(slot, cap) ? 1 : 0);
    return 1;
}

static int l_cam_contact_sheet_commit(lua_State *L) {
    lua_pushboolean(L, k10d_prime_contact_sheet_commit() ? 1 : 0);
    return 1;
}

static int l_cam_gallery_frame(lua_State *L) {
    const char *title = luaL_optstring(L, 1, "PENTAX K10D");
    const char *meta  = luaL_optstring(L, 2, "");
    int style = (int)luaL_optinteger(L, 3, 0);
    uint16_t ow = 0U, oh = 0U;
    int ok = k10d_prime_gallery_frame(title, meta, style, &ow, &oh);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, ow);
    lua_pushinteger(L, oh);
    return 3;
}

static int l_cam_diptych_init(lua_State *L) {
    int style = (int)luaL_optinteger(L, 1, 0);
    uint16_t ow = 0U, oh = 0U;
    int ok = k10d_prime_diptych_init(style, &ow, &oh);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, ow);
    lua_pushinteger(L, oh);
    return 3;
}

static int l_cam_diptych_slot(lua_State *L) {
    uint8_t slot = (uint8_t)luaL_optinteger(L, 1, 0);
    int style = (int)luaL_optinteger(L, 2, 0);
    lua_pushboolean(L, k10d_prime_diptych_slot(slot, style) ? 1 : 0);
    return 1;
}

static int l_cam_diptych_finish(lua_State *L) {
    const char *title = luaL_optstring(L, 1, "PENTAX K10D  -  DIPTYCH");
    const char *meta  = luaL_optstring(L, 2, "");
    int style = (int)luaL_optinteger(L, 3, 0);
    lua_pushboolean(L, k10d_prime_diptych_finish(title, meta, style) ? 1 : 0);
    return 1;
}

static int l_cam_artist(lua_State *L) {
    if (lua_gettop(L) >= 1 && !lua_isnil(L, 1)) {
        k10d_prime_set_artist(luaL_checkstring(L, 1));
    }
    lua_pushstring(L, k10d_prime_get_artist());
    return 1;
}

/* Real Milbeaut M-4 Hardware Capture:
 * CCD Deinterlace -> B2Y (live WB + live Film Recipe CCM) -> Hardware JPEG Encode ->
 * EXIF 2.21 APP1 -> C:\DCIM\100PENTX\IMGPxxxx.JPG + hardware quick-review decode to Layer A! */
static int l_cam_capture_jpeg(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        lua_pushnil(L);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushstring(L, "SD subsystem unavailable");
        return 6;
    }
    ensure_sd_mounted(sd_fs);

    k10d_capture_params_t cp;
    char dt_buf[24], desc_buf[64], lens_buf[44];
    fill_capture_params_from_lua(L, 1, &cp, dt_buf, desc_buf, lens_buf);

    /* Turn on SD/capture activity LED during hardware pipeline + SD write */
    uint32_t reg = service_registry_get_instance();
    void *led = reg ? (void *)(uintptr_t)service_registry_lookup((void *)(uintptr_t)reg, 0xcdU) : NULL;
    if (led) sd_activity_led_driver_on(led);

    const uint8_t *jpg_buf = NULL;
    uint32_t jpg_len = 0;
    const char *err = NULL;
    if (!k10d_prime_capture_jpeg(&cp, &jpg_buf, &jpg_len, &err)) {
        if (led) sd_activity_led_driver_off(led);
        lua_pushboolean(L, 0);
        lua_pushnil(L);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "PRIME capture failed");
        return 6;
    }

    char path[48];
    ensure_dcim_dirs_and_next_path(sd_fs, path, sizeof(path));
    int wok = write_buf_to_sdfs(sd_fs, path, jpg_buf, jpg_len);
    if (led) sd_activity_led_driver_off(led);
    if (!wok) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, path);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        lua_pushstring(L, "SD write failed");
        return 6;
    }

    /* Hardware-decode freshly captured JPEG directly into Layer A for instant review */
    k10d_exif_info_t ex;
    uint8_t hist16[16];
    k10d_prime_decode_jpeg_to_layer_a(jpg_buf, jpg_len, &ex, hist16);

    lua_pushboolean(L, 1);
    lua_pushstring(L, path);
    lua_pushinteger(L, (lua_Integer)jpg_len);
    lua_pushinteger(L, (lua_Integer)cp.out_w);
    lua_pushinteger(L, (lua_Integer)cp.out_h);
    lua_pushnil(L);
    return 6;
}

/* Encode current Hardware Layer A (640x480 YCbCr420) via PRIME JPEG codec -> C:\DCIM\100PENTX\IMGPxxxx.JPG */
static int l_cam_save_layer_a_jpeg(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD unavailable");
        return 4;
    }
    ensure_sd_mounted(sd_fs);
    k10d_capture_params_t cp;
    char dt_buf[24], desc_buf[64], lens_buf[44];
    fill_capture_params_from_lua(L, 1, &cp, dt_buf, desc_buf, lens_buf);
    cp.out_w = 640U; cp.out_h = 480U;

    const uint8_t *jpg_buf = NULL;
    uint32_t jpg_len = 0;
    const char *err = NULL;
    if (!k10d_prime_encode_layer_a_jpeg(&cp, &jpg_buf, &jpg_len, &err)) {
        lua_pushboolean(L, 0); lua_pushnil(L); lua_pushinteger(L, 0);
        lua_pushstring(L, err ? err : "JPEG encode failed");
        return 4;
    }

    char path[48];
    ensure_dcim_dirs_and_next_path(sd_fs, path, sizeof(path));
    k10d_ui_op_begin("sd_jpg", 60000U);
    int w_ok = write_buf_to_sdfs(sd_fs, path, jpg_buf, jpg_len);
    k10d_ui_op_end();
    if (!w_ok) {
        lua_pushboolean(L, 0); lua_pushstring(L, path); lua_pushinteger(L, 0);
        lua_pushstring(L, "SD write failed");
        return 4;
    }
    lua_pushboolean(L, 1);
    lua_pushstring(L, path);
    lua_pushinteger(L, (lua_Integer)jpg_len);
    lua_pushnil(L);
    return 4;
}

/* Read any real .JPG (or embedded preview JPEG inside .DNG/.PEF) off the SD card into
 * SDRAM and hardware-decode via 0x40030000 -> Layer A!
 * Returns (ok, file_size, hist16, exif_table, err). */
static int l_cam_load_jpeg_layer_a(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushnil(L); lua_pushnil(L);
        lua_pushstring(L, "SD unavailable");
        return 5;
    }
    ensure_sd_mounted(sd_fs);

    uint32_t max_play = 0U;
    uint8_t *dst = k10d_prime_get_play_buf(&max_play);
    if (!dst || max_play == 0U) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushnil(L); lua_pushnil(L);
        lua_pushstring(L, "Media buffer unavailable");
        return 5;
    }
    uint32_t jlen = 0U, fsz = 0U;
    k10d_exif_info_t raw_ex;
    int is_raw = 0;
    if (!read_image_jpeg_from_sdfs(sd_fs, path, dst, max_play, &jlen, &fsz,
                                   &raw_ex, &is_raw, 0, NULL, NULL)) {
        lua_pushboolean(L, 0); lua_pushinteger(L, (lua_Integer)fsz); lua_pushnil(L);
        if (is_raw && raw_ex.has_exif) push_exif_table(L, &raw_ex);
        else lua_pushnil(L);
        lua_pushstring(L, is_raw ? "RAW has no embedded JPEG preview" : "JPEG not found or invalid");
        return 5;
    }

    k10d_exif_info_t ex;
    uint8_t hist16[16];
    memset(hist16, 0, sizeof(hist16));
    if (!k10d_prime_decode_jpeg_to_layer_a(dst, jlen, &ex, hist16)) {
        lua_pushboolean(L, 0); lua_pushinteger(L, (lua_Integer)fsz); lua_pushnil(L);
        if (is_raw && raw_ex.has_exif) push_exif_table(L, &raw_ex);
        else { k10d_exif_parse(dst, jlen, &ex); push_exif_table(L, &ex); }
        lua_pushstring(L, "JPEG decode inactive");
        return 5;
    }
    int preview_wide = (ex.width > 0U && ex.height > 0U &&
                        (uint32_t)ex.width * 10U > (uint32_t)ex.height * 17U);
    if (is_raw && raw_ex.has_exif) ex = raw_ex;

    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)fsz);
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    push_exif_table(L, &ex);
    if (preview_wide) {
        lua_pushboolean(L, 1);
        lua_setfield(L, -2, "wide_preview");
    }
    lua_pushnil(L);
    return 5;
}

/* Fast EXIF header reader (reads up to first 16 KB of a JPEG on SD). */
static int l_cam_jpeg_exif(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushnil(L); return 1; }
    ensure_sd_mounted(sd_fs);
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &handle) == 0) { lua_pushnil(L); return 1; }
    uint8_t *hdr = k10d_prime_get_hdr_scratch(); /* top 64 KB of Pool-1 play scratch */
    if (!hdr) { k10d_sdfs_close(sd_fs, handle); lua_pushnil(L); return 1; }
    uint32_t got = 0;
    for (int k = 0; k < 4; k++) {
        if (k10d_sdfs_read(sd_fs, handle, hdr + got, 4096U) == 0) break;
        got += 4096U;
    }
    k10d_sdfs_close(sd_fs, handle);
    if (got < 16U) { lua_pushnil(L); return 1; }
    k10d_exif_info_t ex;
    k10d_exif_parse(hdr, got, &ex);
    push_exif_table(L, &ex);
    return 1;
}

/* Scan C:\DCIM\100PENTX\*.JPG, C:\*.JPG, and legacy C:\*.BMP on the SD card.
 * Slice #77d: Raised cap 64 -> 2048 so cards with >64 shots never hide new captures! */
#define K10D_DCIM_MAX_FILES 2048
/* Classify a FAT 8.3 filename's media extension in a single pass (avoids 3x redundant
 * FAT32 directory table walks for *.JPG, *.DNG, *.PEF!). */
static const char *classify_dcim_ext(const char *nm, int is_root) {
    if (!nm || nm[0] == '\0' || nm[0] == '.') return NULL;
    if (strcmp(nm, "SPLASH.BMP") == 0) return NULL;
    const char *dot = NULL;
    for (const char *p = nm; *p; p++) {
        if (*p == '.') dot = p;
    }
    if (!dot || dot[1] == '\0' || dot[2] == '\0' || dot[3] == '\0' || dot[4] != '\0') return NULL;
    char c1 = (dot[1] >= 'a' && dot[1] <= 'z') ? (char)(dot[1] - 32) : dot[1];
    char c2 = (dot[2] >= 'a' && dot[2] <= 'z') ? (char)(dot[2] - 32) : dot[2];
    char c3 = (dot[3] >= 'a' && dot[3] <= 'z') ? (char)(dot[3] - 32) : dot[3];
    if (c1 == 'J' && c2 == 'P' && c3 == 'G') return "jpg";
    if (is_root) {
        if (c1 == 'B' && c2 == 'M' && c3 == 'P') return "bmp";
        return NULL;
    }
    if (c1 == 'D' && c2 == 'N' && c3 == 'G') return "dng";
    if (c1 == 'P' && c2 == 'E' && c3 == 'F') return "pef";
    return NULL;
}

static int scan_dcim_dir_into_lua(lua_State *L, void *sd_fs, const char *dir, const char *pfx,
                                  int is_root, int idx) {
    char dir_b[48], pat_b[8];
    snprintf(dir_b, sizeof(dir_b), "%s", dir);
    snprintf(pat_b, sizeof(pat_b), "*");
    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    if (sdfs_locked_find_first(sd_fs, dir_b, pat_b, 0U, (uint32_t)(uintptr_t)&ctx) == 1U) {
        uint32_t seen = 0U;
        do {
            if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            if ((ctx.info.attr & 0x10U) != 0U) continue;
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            const char *kind = classify_dcim_ext(nm, is_root);
            if (!kind) continue;
            char full[64];
            snprintf(full, sizeof(full), "%s%s", pfx, nm);
            lua_newtable(L);
            lua_pushstring(L, full);                             lua_setfield(L, -2, "path");
            lua_pushstring(L, nm);                               lua_setfield(L, -2, "name");
            lua_pushinteger(L, (lua_Integer)ctx.info.file_size); lua_setfield(L, -2, "size");
            lua_pushstring(L, kind);                             lua_setfield(L, -2, "kind");
            lua_pushboolean(L, (ctx.info.attr & 0x01U) != 0U);   lua_setfield(L, -2, "protected");
            lua_rawseti(L, -2, idx++);
        } while (idx <= K10D_DCIM_MAX_FILES && seen < 8192U && sdfs_locked_find_next(sd_fs, &ctx) == 1U);
        if (seen >= 8192U) g_sd_dir_truncs++;
        sdfs_locked_find_close(sd_fs, &ctx);
    }
    return idx;
}

static int count_media_in_dir(void *sd_fs, const char *dir, int is_root) {
    char dir_b[48], pat_b[8];
    snprintf(dir_b, sizeof(dir_b), "%s", dir);
    snprintf(pat_b, sizeof(pat_b), "*");
    int cnt = 0;
    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    if (sdfs_locked_find_first(sd_fs, dir_b, pat_b, 0U, (uint32_t)(uintptr_t)&ctx) == 1U) {
        uint32_t seen = 0U;
        do {
            if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            if ((ctx.info.attr & 0x10U) != 0U) continue;
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            if (classify_dcim_ext(nm, is_root) != NULL) cnt++;
        } while (seen < 8192U && sdfs_locked_find_next(sd_fs, &ctx) == 1U);
        if (seen >= 8192U) g_sd_dir_truncs++;
        sdfs_locked_find_close(sd_fs, &ctx);
    }
    return cnt;
}

static int l_cam_list_dcim_dirs(lua_State *L) {
    lua_newtable(L);
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 1;
    ensure_sd_mounted(sd_fs);
    if (g_sd_mount_tried != 2U) return 1;

    int idx = 1;
    char d_dcim[16] = "C:\\DCIM";
    char pat_all[8] = "*";
    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    if (sdfs_locked_find_first(sd_fs, d_dcim, pat_all, 1U, (uint32_t)(uintptr_t)&ctx) == 1U) {
        uint32_t seen = 0U;
        do {
            if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            if (nm[0] == '\0' || nm[0] == '.') continue;
            if ((ctx.info.attr & 0x10U) == 0U) continue;
            char full[48];
            snprintf(full, sizeof(full), "C:\\DCIM\\%s", nm);
            int cnt = count_media_in_dir(sd_fs, full, 0);
            char num[8];
            int ni = 0;
            while (ni < 3 && nm[ni] >= '0' && nm[ni] <= '9') { num[ni] = nm[ni]; ni++; }
            num[ni] = '\0';
            lua_newtable(L);
            lua_pushstring(L, nm);                  lua_setfield(L, -2, "name");
            lua_pushstring(L, ni ? num : nm);       lua_setfield(L, -2, "num");
            lua_pushstring(L, full);                lua_setfield(L, -2, "path");
            lua_pushinteger(L, cnt);                lua_setfield(L, -2, "count");
            lua_rawseti(L, -2, idx++);
        } while (idx <= 16 && seen < 512U && sdfs_locked_find_next(sd_fs, &ctx) == 1U);
        if (seen >= 512U) g_sd_dir_truncs++;
        sdfs_locked_find_close(sd_fs, &ctx);
    }
    int root_cnt = count_media_in_dir(sd_fs, "C:\\", 1);
    if (root_cnt > 0) {
        lua_newtable(L);
        lua_pushstring(L, "ROOT (C:\\)"); lua_setfield(L, -2, "name");
        lua_pushstring(L, "C:");           lua_setfield(L, -2, "num");
        lua_pushstring(L, "C:\\");         lua_setfield(L, -2, "path");
        lua_pushinteger(L, root_cnt);      lua_setfield(L, -2, "count");
        lua_rawseti(L, -2, idx++);
    }
    return 1;
}

static int l_cam_list_dcim(lua_State *L) {
    const char *dir_opt = luaL_optstring(L, 1, NULL);
    lua_newtable(L);
    void *sd_fs = get_sdfs();
    if (!sd_fs) return 1;
    ensure_sd_mounted(sd_fs);
    if (g_sd_mount_tried != 2U) return 1;

    int idx = 1;
    if (dir_opt && dir_opt[0] != '\0') {
        int is_root = (strcmp(dir_opt, "C:\\") == 0 || strcmp(dir_opt, "C:") == 0);
        char pfx[64];
        size_t dl = strlen(dir_opt);
        if (dl > 0 && dir_opt[dl - 1] == '\\') snprintf(pfx, sizeof(pfx), "%s", dir_opt);
        else snprintf(pfx, sizeof(pfx), "%s\\", dir_opt);
        scan_dcim_dir_into_lua(L, sd_fs, dir_opt, pfx, is_root, idx);
        return 1;
    }

    /* Scan all real DCF subdirectories under C:\DCIM (100PENTX, 101PENTX, 102PENTX, ...) */
    char d_dcim[16] = "C:\\DCIM";
    char pat_all[8] = "*";
    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    int found_any_dir = 0;
    if (sdfs_locked_find_first(sd_fs, d_dcim, pat_all, 1U, (uint32_t)(uintptr_t)&ctx) == 1U) {
        uint32_t seen = 0U;
        do {
            if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            if (nm[0] == '\0' || nm[0] == '.' || (ctx.info.attr & 0x10U) == 0U) continue;
            found_any_dir = 1;
            char dir_b[48], pfx_b[52];
            snprintf(dir_b, sizeof(dir_b), "C:\\DCIM\\%s", nm);
            snprintf(pfx_b, sizeof(pfx_b), "C:\\DCIM\\%s\\", nm);
            idx = scan_dcim_dir_into_lua(L, sd_fs, dir_b, pfx_b, 0, idx);
        } while (idx <= K10D_DCIM_MAX_FILES && seen < 512U && sdfs_locked_find_next(sd_fs, &ctx) == 1U);
        if (seen >= 512U) g_sd_dir_truncs++;
        sdfs_locked_find_close(sd_fs, &ctx);
    }
    if (!found_any_dir) {
        idx = scan_dcim_dir_into_lua(L, sd_fs, "C:\\DCIM\\100PENTX", "C:\\DCIM\\100PENTX\\", 0, idx);
    }
    scan_dcim_dir_into_lua(L, sd_fs, "C:\\", "C:\\", 1, idx);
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
    if (g_sd_mount_tried != 2U) return 1;

    char dir_buf[64];
    char pat_buf[24];
    snprintf(dir_buf, sizeof(dir_buf), "%s", dir);
    snprintf(pat_buf, sizeof(pat_buf), "%s", pat);

    k10d_sd_find_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    sd_file_info_new(&ctx.info);
    int idx = 1;
    if (sdfs_locked_find_first(sd_fs, dir_buf, pat_buf, dirs_only, (uint32_t)(uintptr_t)&ctx) == 1U) {
        uint32_t seen = 0U;
        do {
            if ((++seen & 63U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            char nm[14];
            memcpy(nm, ctx.info.name, 13);
            nm[13] = '\0';
            /* Skip '.' / '..' and macOS AppleDouble '._*' resource-fork junk files */
            if (nm[0] == '\0' || nm[0] == '.') continue;
            lua_newtable(L);
            lua_pushstring(L, nm);
            lua_setfield(L, -2, "name");
            lua_pushinteger(L, (lua_Integer)ctx.info.file_size);
            lua_setfield(L, -2, "size");
            lua_pushboolean(L, (ctx.info.attr & 0x10U) != 0U);
            lua_setfield(L, -2, "is_dir");
            lua_rawseti(L, -2, idx++);
        } while (idx <= 2048 && seen < 8192U && sdfs_locked_find_next(sd_fs, &ctx) != 0U);
        if (seen >= 8192U) g_sd_dir_truncs++;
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
    if (g_sd_mount_tried != 2U) {
        lua_pushinteger(L, 0);
        lua_pushinteger(L, 0);
        return 2;
    }
    uint32_t info[3] = {0, 0, 0}; /* [0]=cluster_bytes, [1]=total_clusters, [2]=free_clusters */
    char drv[2] = { 'C', '\0' };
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
    char label[16];
    label[0] = '\0';
    if (sd_fs) {
        ensure_sd_mounted(sd_fs);
        if (g_sd_mount_tried == 2U) {
            char drv[2] = { 'C', '\0' };
            mounted = sdfs_locked_is_mounted(sd_fs, drv) ? 1 : 0;
            lua_pushboolean(L, sd_is_write_protected(sd_fs)); lua_setfield(L, -2, "write_protected");
            uint32_t info[3] = {0, 0, 0};
            if (sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, info)) {
                cluster_b = info[0];
                uint32_t ckb = info[0] >> 10;
                free_kb  = (ckb > 0U) ? (info[2] * ckb) : ((info[2] * info[0]) >> 10);
                total_kb = (ckb > 0U) ? (info[1] * ckb) : ((info[1] * info[0]) >> 10);
            }
            if (mounted) {
                if (fatfs_format_drive(drv, label) < 0) label[0] = '\0';
            }
        } else {
            lua_pushboolean(L, 0); lua_setfield(L, -2, "write_protected");
        }
    }
    lua_pushboolean(L, mounted);                  lua_setfield(L, -2, "mounted");
    lua_pushinteger(L, (lua_Integer)free_kb);     lua_setfield(L, -2, "free_kb");
    lua_pushinteger(L, (lua_Integer)total_kb);    lua_setfield(L, -2, "total_kb");
    lua_pushinteger(L, (lua_Integer)cluster_b);   lua_setfield(L, -2, "cluster_bytes");
    lua_pushstring(L, label);                     lua_setfield(L, -2, "label");
    return 1;
}

/* Serialize NOR flash saves against read-only NOR backups so a backup can never
 * read memory-mapped NOR while an erase/program command sequence is in flight. */
static volatile uint32_t g_nor_op_busy = 0U;

static int k10d_nor_op_try_lock(void) {
    int locked = k10d_rtos_dispatch_legal();
    if (locked) __trap_call_kernel_service_at_0x1000d3ce(); /* loc_cpu */
    int got = 0;
    if (g_nor_op_busy == 0U) {
        g_nor_op_busy = 1U;
        got = 1;
    }
    if (locked) __trap_call_kernel_service_at_0x1000d3e8(); /* unl_cpu */
    return got;
}

static void k10d_nor_op_unlock(void) {
    int locked = k10d_rtos_dispatch_legal();
    if (locked) __trap_call_kernel_service_at_0x1000d3ce(); /* loc_cpu */
    g_nor_op_busy = 0U;
    if (locked) __trap_call_kernel_service_at_0x1000d3e8(); /* unl_cpu */
}

static int l_cam_settings_save(lua_State *L) {
    uint32_t sub = nv_settings_subsystem_get_instance();
    void *mgr = sub ? *(void **)(uintptr_t)(sub + 0x04U) : NULL;
    if (!mgr) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (!k10d_nor_op_try_lock()) {
        lua_pushboolean(L, 0);
        return 1;
    }
    uint32_t rc0 = nv_settings_mgr_save_block0(mgr);
    uint32_t rc1 = nv_settings_mgr_save_block1(mgr);
    k10d_nor_op_unlock();
    /* nor_flash_program_block returns 0 on success (3 = verify mismatch, 4 = bad range) */
    lua_pushboolean(L, (rc0 == 0U && rc1 == 0U) ? 1 : 0);
    return 1;
}

static int l_cam_sync_companion(lua_State *L) {
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    void *ctrl = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    void *store = get_settings_store();
    if (!ctrl || !store) {
        lua_pushboolean(L, 0);
        return 1;
    }
    /* Send BOTH cmd 0x05 (full 61B shooting/custom snapshot: 0x00, 0x60, 0x63, 0xb1..0xd7
     * including Preview Method 0xCC!) AND cmd 0x06 (5B EV/bracketing block 0x68..0x6c) so
     * live menu changes take effect immediately on Companion without requiring a reboot! */
    int rc5 = k10d_shooting_sync_settings();
    int rc6 = cpucom_cam_ctrl_disp06_settings(ctrl, (int)(uintptr_t)store);
    lua_pushboolean(L, (rc5 != 0) || (rc6 != 0));
    return 1;
}

/* Thin C driver: send ISO (0 = AUTO -> companion 0xFF, or 50..12800 unlocked!) and optional
 * Auto ISO lower/upper range (e.g. 100..6400) directly to the companion MCU via
 * stock CPUCOM 0x1F subcommands 0x02 / 0x10 / 0x11, plus arm g_k10d_ext_iso_target
 * for NuCORE 22-bit AFE PGA gain at ISO 50 / 3200 / 6400 / 12,800! */
static int l_cam_set_iso(lua_State *L) {
    uint32_t iso_val  = (uint32_t)luaL_optinteger(L, 1, 0);
    uint32_t auto_min = (uint32_t)luaL_optinteger(L, 2, 0);
    uint32_t auto_max = (uint32_t)luaL_optinteger(L, 3, 0);
    g_k10d_ext_iso_target = (iso_val == 50U || iso_val >= 3200U) ? iso_val : 0U;
    /* Slice #61: Wire requested ISO straight into Task 7 NuCORE 22-bit AFE PGA gain (k10d_shooting.c)!
     * Also clamp Companion MCU CPUCOM 0x1F 0x02 payload to [100..1600] (when manual) so unmodified
     * M16C Companion never rejects >1600/50 and falls back to ISO 100 metering! */
    k10d_shooting_set_iso_req(iso_val);
    uint32_t send_iso = iso_val;
    if (send_iso > 1600U) send_iso = 1600U;
    else if (send_iso == 50U) send_iso = 100U;
    uint32_t send_max = (auto_max > 1600U) ? 1600U : auto_max;
    uint32_t send_min = (auto_min == 50U) ? 100U : auto_min;
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    void *ctrl = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    int rc = 0;
    if (ctrl && k10d_rtos_dispatch_legal()) {
        rc = cpucom_cam_ctrl_disp1f_02_payload(ctrl, send_iso, 0);
        if (send_min >= 100U && send_max >= send_min && send_max <= 1600U) {
            (void)cpucom_cam_ctrl_disp1f_10_11(ctrl, (uint16_t)send_min, (uint16_t)send_max, 0);
        }
    }
    lua_pushboolean(L, rc != 0);
    return 1;
}

/* Set exact Companion shutter speed Tv = num / den (e.g. (6,1) = 6s, (1,250) = 1/250s)
 * via stock tethered CPUCOM 0x2F subcmd 0x02 (cpucom_cam_ctrl_disp2f_02_ae). */
static int l_cam_set_tv(lua_State *L) {
    uint32_t num = (uint32_t)luaL_checkinteger(L, 1);
    uint32_t den = (uint32_t)luaL_optinteger(L, 2, 1);
    if (num == 0U || den == 0U) { lua_pushboolean(L, 0); return 1; }
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    void *ctrl = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    int rc = 0;
    if (ctrl && k10d_rtos_dispatch_legal()) {
        rc = cpucom_cam_ctrl_disp2f_02_ae(ctrl, num, den);
    }
    lua_pushboolean(L, rc != 0);
    return 1;
}

/* Set exact Companion EV compensation in tenths of EV (e.g. -10 = -1.0 EV, +15 = +1.5 EV)
 * via stock tethered CPUCOM 0x2F subcmd 0x04 (cpucom_cam_ctrl_disp2f_04_body). */
static int l_cam_set_ev(lua_State *L) {
    int ev_tenths = (int)luaL_checkinteger(L, 1);
    if (ev_tenths < -30) ev_tenths = -30;
    if (ev_tenths > 30)  ev_tenths = 30;
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    void *ctrl = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    int rc = 0;
    if (ctrl && k10d_rtos_dispatch_legal()) {
        rc = cpucom_cam_ctrl_disp2f_04_body(ctrl, (int16_t)ev_tenths, 10);
    }
    lua_pushboolean(L, rc != 0);
    return 1;
}

/* Toggle Companion tethered/remote capture mode (CPUCOM 0x7C -> sets/clears 0x3c330.b4 + 0x3c038.b2)
 * with bounded timeout (never TMO_FEVR!). Keeps Companion ready for consecutive 0x79 shutter releases. */
static int l_cam_remote_mode(lua_State *L) {
    int en = lua_toboolean(L, 1) ? 1 : 0;
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    uint8_t *ctrl = mgr ? *(uint8_t **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!ctrl || !k10d_rtos_dispatch_legal()) { lua_pushboolean(L, 0); return 1; }
    void *ctrl_ch  = *(void **)(uintptr_t)(ctrl + 0x0cU);
    void *listener = (void *)(ctrl + 0x04U);
    void *evt_flg  = (void *)(ctrl + 0x24U);
    if (!ctrl_ch) { lua_pushboolean(L, 0); return 1; }
    rtos_event_flag_clear(evt_flg, 1U);
    uint32_t rc = cpucom_ctrl_cmd_0x7c(ctrl_ch, listener, en);
    if (rc != 0U) {
        (void)rtos_event_flag_wait_and(evt_flg, 1U, NULL, 500);
    }
    k10d_ui_op_keepalive(0U);
    lua_pushboolean(L, rc != 0U);
    return 1;
}

/* Trigger real mechanical shutter release over stock Companion CPUCOM control channel:
 *   mode = 0 (default): cmd 0x79 — immediate full shutter release (no AF wait; ideal for MF/astro!)
 *   mode = 1:           cmd 0x78 — half-press / AF drive
 *   mode = 2:           cmd 0x7a — full shutter release with AF
 *   wait_ms (opt):      max ms to wait for Companion completion/CCD seq (default 4000, max 40000).
 * Uses _Static_assert-verified CpucomCamCtrl (+0x04,+0x0c,+0x24,+0x2c) & CpucomCtrlChannel
 * (+0x1c lock_obj, +0x50 busy_flag, +0x51 flag). Always releases ctrl_ch->lock_obj if Companion
 * drops/ignores a command so subsequent calls can NEVER deadlock in twai_sem(TMO_FEVR)! */
static int l_cam_shutter_fire(lua_State *L) {
    int mode = (int)luaL_optinteger(L, 1, 0);
    int32_t wait_ms = (int32_t)luaL_optinteger(L, 2, 4000);
    if (wait_ms < 200) wait_ms = 200;
    if (wait_ms > 40000) wait_ms = 40000;
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    uint8_t *ctrl = mgr ? *(uint8_t **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!ctrl || !k10d_rtos_dispatch_legal()) {
        lua_pushboolean(L, 0);
        lua_pushboolean(L, 0);
        return 2;
    }
    void *ctrl_ch  = *(void **)(uintptr_t)(ctrl + 0x0cU);
    void *listener = (void *)(ctrl + 0x04U);
    void *evt_flg  = (void *)(ctrl + 0x24U);
    void *lock     = (void *)(ctrl + 0x2cU);
    if (!ctrl_ch) { lua_pushboolean(L, 0); lua_pushboolean(L, 0); return 2; }

    uint8_t *ch = (uint8_t *)ctrl_ch;
    /* Self-heal any stale unreleased ctrl_ch->lock_obj from an earlier aborted/dropped cmd */
    if (ch[0x50U] != 0U || ch[0x51U] != 0U) {
        ch[0x50U] = 0U;
        ch[0x51U] = 0U;
        async_listener_slot_detach((void *)(ch + 0x1cU));
    }

    uint32_t prev_seq = k10d_shooting_get_ccd_seq();
    int rc = 0;
    int acked = 0;
    k10d_ui_op_keepalive((uint32_t)wait_ms + 5000U);
    if (async_listener_slot_attach(lock, listener)) {
        rtos_event_flag_clear(evt_flg, 1U);
        if (mode == 1)      rc = (int)cpucom_ctrl_cmd_0x78_set_busy(ctrl_ch, listener);
        else if (mode == 2) rc = (int)cpucom_ctrl_cmd_0x7a_set_flag(ctrl_ch, listener);
        else                rc = (int)cpucom_ctrl_cmd_0x79_set_flag(ctrl_ch, listener);
        if (rc != 0) {
            int32_t rem = wait_ms;
            while (rem > 0) {
                int32_t step = (rem > 25) ? 25 : rem;
                if (rtos_event_flag_wait_and(evt_flg, 1U, NULL, step)) {
                    acked = 1;
                    break;
                }
                if (mode != 1 && k10d_shooting_get_ccd_seq() != prev_seq) {
                    /* CCD readout landed; give Companion up to 250ms to deliver the trailing 0x79 ACK */
                    if (ch[0x50U] != 0U || ch[0x51U] != 0U) {
                        (void)rtos_event_flag_wait_and(evt_flg, 1U, NULL, 250);
                    }
                    acked = 1;
                    break;
                }
                if (k10d_ui_abort_requested()) break;
                rem -= step;
            }
            /* If Companion never sent back the 0x78/0x79/0x7a completion packet, release ctrl_ch->lock_obj
             * so we NEVER leak the semaphore and deadlock UI_TID on the next shutter_fire call! */
            if (ch[0x50U] != 0U || ch[0x51U] != 0U) {
                ch[0x50U] = 0U;
                ch[0x51U] = 0U;
                async_listener_slot_detach((void *)(ch + 0x1cU));
            }
        }
        async_listener_slot_detach(lock);
    }
    k10d_ui_op_keepalive(0U);
    lua_pushboolean(L, rc != 0);
    lua_pushboolean(L, acked != 0);
    return 2;
}

static int l_cam_temp_c(lua_State *L) {
    int temp_c = 0;
    int valid = 0;
    void *ch = get_status_channel();
    if (ch) {
        struct { uint32_t vt; uint8_t d[4]; } tp;
        memset(&tp, 0, sizeof(tp));
        cpucom_temp_pkt_new(&tp);
        cpucom_status_get_pkt_s(ch, &tp);
        temp_c = (int)(int8_t)tp.d[0];
        valid = (temp_c > -50 && temp_c < 85);
    }
    lua_pushinteger(L, (lua_Integer)temp_c);
    lua_pushboolean(L, valid);
    return 2;
}

static int l_cam_abort_clear(lua_State *L) {
    (void)L;
    g_ui_abort_req = 0U;
    g_ui_preempted = 0U;
    k10d_ui_op_keepalive(60000U);
    return 0;
}

static int l_cam_stack_clear(lua_State *L) {
    k10d_ui_op_keepalive(60000U);
    lua_pushboolean(L, k10d_raw_stack_clear() ? 1 : 0);
    return 1;
}

static int l_cam_set_spinner(lua_State *L) {
    int en = lua_toboolean(L, 1);
    g_ui_spinner_en = en ? 1U : 0U;
    if (en) {
        g_ui_spinner_x = (int16_t)luaL_optinteger(L, 2, 584);
        g_ui_spinner_y = (int16_t)luaL_optinteger(L, 3, 134);
        g_ui_spinner_last_ms = 0U;
        k10d_lvgl_draw_spinner((int)g_ui_spinner_x, (int)g_ui_spinner_y, g_ui_spinner_phase);
    }
    return 0;
}

static int l_cam_set_menu_abort(lua_State *L) {
    g_ui_menu_abort_en = lua_toboolean(L, 1) ? 1U : 0U;
    return 0;
}

static int l_cam_stack_add(lua_State *L) {
    int mode = 0;
    if (lua_isstring(L, 1)) {
        const char *ms = lua_tostring(L, 1);
        if (ms && (ms[0] == 'm' && ms[1] == 'a')) mode = 1; /* "max" */
    } else if (lua_isnumber(L, 1)) {
        mode = ((int)lua_tointeger(L, 1) != 0) ? 1 : 0;
    }
    int align = (mode == 0) ? 1 : 0;
    if (!lua_isnoneornil(L, 2)) {
        align = lua_toboolean(L, 2) ? 1 : 0;
    }
    g_lua_slice_count = 0U;
    int dx = 0, dy = 0, votes = 0;
    int cnt = k10d_raw_stack_add_ex(mode, align, &dx, &dy, &votes);
    lua_pushboolean(L, cnt > 0);
    lua_pushinteger(L, (lua_Integer)(cnt > 0 ? cnt : 0));
    lua_pushinteger(L, (lua_Integer)dx);
    lua_pushinteger(L, (lua_Integer)dy);
    lua_pushinteger(L, (lua_Integer)votes);
    return 5;
}

static int l_cam_stack_finish(lua_State *L) {
    g_lua_slice_count = 0U;
    lua_pushboolean(L, k10d_raw_stack_finish() ? 1 : 0);
    return 1;
}

static int l_cam_stack_count(lua_State *L) {
    lua_pushinteger(L, (lua_Integer)k10d_raw_stack_count());
    return 1;
}

extern uint32_t ev_map_keycode_to_index(uint32_t unused_first_arg, uint32_t raw_keycode);
static int l_cam_ext_iso(lua_State *L) {
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)g_k10d_ext_iso_target); lua_setfield(L, -2, "target");
    lua_pushinteger(L, (lua_Integer)ev_map_keycode_to_index(0U, 50U));    lua_setfield(L, -2, "svd_50");
    lua_pushinteger(L, (lua_Integer)ev_map_keycode_to_index(0U, 1600U));  lua_setfield(L, -2, "svd_1600");
    lua_pushinteger(L, (lua_Integer)ev_map_keycode_to_index(0U, 3200U));  lua_setfield(L, -2, "svd_3200");
    lua_pushinteger(L, (lua_Integer)ev_map_keycode_to_index(0U, 6400U));  lua_setfield(L, -2, "svd_6400");
    lua_pushinteger(L, (lua_Integer)ev_map_keycode_to_index(0U, 12800U)); lua_setfield(L, -2, "svd_12800");
    return 1;
}

static int l_cam_format_sd(lua_State *L) {
    uint32_t st_sub = storage_subsystem_get_instance();
    void *fmt_svc = st_sub ? *(void **)(uintptr_t)(st_sub + 0x10U) : NULL;
    void *sd_fs = get_sdfs();
    if (!fmt_svc || !sd_fs) {
        lua_pushboolean(L, 0);
        return 1;
    }
    char drv[2] = { 'C', '\0' };
    set_sd_activity_led(1);
    (void)sdfs_locked_unmount(sd_fs, drv);
    uint32_t ok = format_service_format_drive(fmt_svc, (uint32_t)(uintptr_t)drv);
    g_sd_mount_tried = 0;
    ensure_sd_mounted(sd_fs);
    set_sd_activity_led(0);
    lua_pushboolean(L, ok != 0U);
    return 1;
}

typedef struct {
    uint32_t usable_bytes;
    uint32_t used_bytes;
    uint32_t free_bytes;
    uint32_t max_free;
    uint32_t free_blocks;
    uint32_t unit_bytes;
    int      valid;
    int      unlocked;
} k10d_mpl_usage_t;

static void k10d_probe_realos_mpl(uint32_t pool_id, uint32_t expected_start, k10d_mpl_usage_t *out) {
    memset(out, 0, sizeof(*out));
    uint32_t mpl_table = *(const volatile uint32_t *)0x10011cf8U; /* ROM ptr -> 0x6a000448 */
    uint16_t mpl_max   = *(const volatile uint16_t *)0x10011d3aU; /* ROM max pools = 10 */
    if (pool_id == 0U || pool_id > (uint32_t)mpl_max ||
        mpl_table < 0x6a000000U || mpl_table >= 0x6a010000U) {
        return;
    }
    uint32_t mpl_addr = mpl_table + 4U + (pool_id - 1U) * 0x20U;
    int locked = k10d_rtos_dispatch_legal();
    out->unlocked = locked ? 0 : 1;
    if (locked) {
        (void)__trap_call_kernel_service_at_0x1000d3ce();
    }
    const volatile uint32_t *m = (const volatile uint32_t *)(uintptr_t)mpl_addr;
    uint32_t magic  = *(const volatile uint32_t *)(uintptr_t)(mpl_addr - 4U); /* 0xffffffff = active MPLCB */
    uint32_t head   = m[0];
    uint32_t usable = m[3];
    uint32_t unit   = m[4];
    uint32_t start  = m[5];
    uint32_t end_u  = m[6];
    if (magic == 0xffffffffU && start == expected_start &&
        unit > 0U && usable > 0U && end_u > start) {
        uint32_t max_units = usable / unit;
        uint32_t free_units = 0U, largest_units = 0U, blks = 0U;
        uint32_t cur = head;
        int ok = 1;
        while (cur != mpl_addr) {
            if (blks >= 2048U || (cur & 3U) != 0U || cur < start || cur + 16U > end_u) {
                ok = 0;
                break;
            }
            const volatile uint32_t *node = (const volatile uint32_t *)(uintptr_t)cur;
            uint32_t nxt  = node[0];
            uint32_t ucnt = node[3];
            if (ucnt > max_units || free_units + ucnt > max_units) {
                ok = 0;
                break;
            }
            free_units += ucnt;
            if (ucnt > largest_units) largest_units = ucnt;
            blks++;
            cur = nxt;
        }
        if (ok && cur == mpl_addr) {
            uint32_t free_b = free_units * unit;
            out->usable_bytes = usable;
            out->free_bytes   = free_b;
            out->used_bytes   = (usable >= free_b) ? (usable - free_b) : 0U;
            out->max_free     = largest_units * unit;
            out->free_blocks  = blks;
            out->unit_bytes   = unit;
            out->valid        = 1;
        }
    }
    if (locked) {
        (void)__trap_call_kernel_service_at_0x1000d3e8();
    }
}

static int l_cam_mem_info(lua_State *L) {
    int lua_kb = lua_gc(L, LUA_GCCOUNT);
    int lua_rem = lua_gc(L, LUA_GCCOUNTB);
    uint32_t h_cur = 0U, h_peak = 0U, h_allocs = 0U, h_frees = 0U, bss_b = 0U;
    k10d_heap_get_stats(&h_cur, &h_peak, &h_allocs, &h_frees, &bss_b);

    k10d_rtos_heap_pool_t *hp = (k10d_rtos_heap_pool_t *)get_system_heap();
    int32_t active = hp ? hp->active_count : 0;
    uint32_t total_rtos = 0U;
    uint32_t total_usable = 0U, total_used = 0U, total_free = 0U;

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
                k10d_mpl_usage_t u;
                k10d_probe_realos_mpl(sl->pool_id, sl->start, &u);
                total_rtos += sl->size;
                if (u.valid) {
                    total_usable += u.usable_bytes;
                    total_used   += u.used_bytes;
                    total_free   += u.free_bytes;
                }
                lua_newtable(L);
                lua_pushinteger(L, (lua_Integer)sl->pool_id);      lua_setfield(L, -2, "id");
                lua_pushinteger(L, (lua_Integer)sl->start);        lua_setfield(L, -2, "start");
                lua_pushinteger(L, (lua_Integer)sl->end);          lua_setfield(L, -2, "end_addr");
                lua_pushinteger(L, (lua_Integer)sl->size);         lua_setfield(L, -2, "size");
                lua_pushboolean(L, 1);                             lua_setfield(L, -2, "in_use");
                lua_pushboolean(L, u.valid);                       lua_setfield(L, -2, "valid");
                lua_pushboolean(L, u.unlocked);                    lua_setfield(L, -2, "unlocked");
                lua_pushinteger(L, (lua_Integer)u.usable_bytes);   lua_setfield(L, -2, "usable_bytes");
                lua_pushinteger(L, (lua_Integer)u.used_bytes);     lua_setfield(L, -2, "used_bytes");
                lua_pushinteger(L, (lua_Integer)u.free_bytes);     lua_setfield(L, -2, "free_bytes");
                lua_pushinteger(L, (lua_Integer)u.max_free);       lua_setfield(L, -2, "max_free");
                lua_pushinteger(L, (lua_Integer)u.free_blocks);    lua_setfield(L, -2, "free_blocks");
                lua_rawseti(L, -2, idx++);
            }
        }
    }
    lua_setfield(L, -2, "pools");
    lua_pushinteger(L, (lua_Integer)total_rtos);   lua_setfield(L, -2, "rtos_total_bytes");
    lua_pushinteger(L, (lua_Integer)total_usable); lua_setfield(L, -2, "rtos_usable_bytes");
    lua_pushinteger(L, (lua_Integer)total_used);   lua_setfield(L, -2, "rtos_used_bytes");
    lua_pushinteger(L, (lua_Integer)total_free);   lua_setfield(L, -2, "rtos_free_bytes");
    lua_pushinteger(L, (lua_Integer)(hp && hp->slots[3].in_use ? hp->slots[3].size : 0U));
    lua_setfield(L, -2, "sys_heap_bytes");

/* Slice #77c: Move UI/Lua/LVGL/Photo-Lab stack OFF REALOS kernel SRAM (0x6a005400, 10 KB)
 * back to a roomy 48 KB SDRAM stack (heap_alloc). Film Lab Split + DCT NR + LVGL call chains
 * reached 6.4..10+ KB and could overflow into REALOS kernel SRAM (0x6a000000..0x6a00500f),
 * freezing both UI_TID and USB_TID simultaneously! */
#define K10D_UI_SRAM_STACK_SIZE 49152U

    /* UI task stack high-water mark (48 KB SDRAM stack painted with 0x5aa55aa5U) */
    uint32_t stk_total = K10D_UI_SRAM_STACK_SIZE;
    uint32_t stk_used = 0U;
    int stk_ok = 0;
    if (g_ui_stack_base) {
        const uint32_t words = stk_total >> 2;
        uint32_t first_used = words;
        for (uint32_t i = 0U; i < words; i++) {
            if (g_ui_stack_base[i] != 0x5aa55aa5U) {
                first_used = i;
                break;
            }
        }
        stk_used = (words - first_used) << 2;
        stk_ok = (g_ui_stack_base[0] == 0x5aa55aa5U) ? 1 : 0;
    }
    lua_pushinteger(L, (lua_Integer)stk_used);  lua_setfield(L, -2, "stack_used");
    lua_pushinteger(L, (lua_Integer)stk_total); lua_setfield(L, -2, "stack_total");
    lua_pushboolean(L, stk_ok);                 lua_setfield(L, -2, "stack_ok");
    return 1;
}

static const unsigned char K10D_STOCK_MENUS_LUA[];
static size_t k10d_rom_lua_len(void);

static int l_cam_reload_default_ui(lua_State *L) {
    int st = luaL_loadbuffer(L, (const char *)K10D_STOCK_MENUS_LUA, k10d_rom_lua_len(), "=rom_ui");
    if (st == LUA_OK) st = k10d_lua_pcall_guarded(L, 0, 0, 1500000);
    if (st != LUA_OK) {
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
    if (st == LUA_OK) st = k10d_lua_pcall_guarded(L, 0, 0, 2000000);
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
    int32_t ms = (int32_t)luaL_optinteger(L, 1, 20);
    if (ms < 1) ms = 1;
    else if (ms > 5000) ms = 5000; /* cap single sleep so scripts cannot freeze UI/USB */
    if (g_ui_spinner_en && ms > 100) {
        int32_t rem = ms;
        while (rem > 0) {
            int32_t ch = (rem > 100) ? 100 : rem;
            check_kernel_call_success_10459fea((uint32_t)ch);
            k10d_ui_op_keepalive(0U);
            if (k10d_ui_abort_requested()) break;
            rem -= ch;
        }
    } else {
        check_kernel_call_success_10459fea((uint32_t)ms);
        k10d_ui_op_keepalive(0U); /* sleeping yields cleanly to RTOS; refresh heartbeat & loop watchdog */
        k10d_ui_spinner_tick();
    }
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
static int l_cam_input_health(lua_State *L) {
    void *sd_fs = get_sdfs();
    char drv[2] = { 'C', '\0' };
    int sd_mnt = (sd_fs && sdfs_locked_is_mounted(sd_fs, drv)) ? 1 : 0;
    int stack_ok = (g_ui_stack_base && *g_ui_stack_base == 0x5aa55aa5U) ? 1 : 0;
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)g_input_glitches);     lua_setfield(L, -2, "glitches");
    lua_pushinteger(L, (lua_Integer)g_stuck_mask);         lua_setfield(L, -2, "stuck_mask");
    lua_pushboolean(L, g_safe_mode != 0U);                 lua_setfield(L, -2, "safe_mode");
    lua_pushinteger(L, (lua_Integer)g_lua_err_recoveries); lua_setfield(L, -2, "lua_err_recoveries");
    lua_pushinteger(L, (lua_Integer)g_wd_timeouts);        lua_setfield(L, -2, "wd_timeouts");
    lua_pushinteger(L, (lua_Integer)g_sd_dir_truncs);      lua_setfield(L, -2, "sd_dir_truncs");
    lua_pushinteger(L, (lua_Integer)g_lua_yields);         lua_setfield(L, -2, "rtos_yields");
    lua_pushinteger(L, (lua_Integer)g_ctx_violations);     lua_setfield(L, -2, "ctx_violations");
    uint32_t stub_callers[8];
    uint32_t stub_hits = k10d_stripped_stub_get_stats(stub_callers);
    lua_pushboolean(L, stack_ok);                          lua_setfield(L, -2, "stack_ok");
    lua_pushboolean(L, sd_mnt);                            lua_setfield(L, -2, "sd_mounted");
    lua_pushinteger(L, (lua_Integer)stub_hits);            lua_setfield(L, -2, "stub_hits");
    lua_newtable(L);
    uint32_t n_rec = (stub_hits < 8U) ? stub_hits : 8U;
    for (uint32_t i = 0U; i < n_rec; i++) {
        uint32_t slot = (stub_hits <= 8U) ? i : ((stub_hits - 8U + i) & 7U);
        lua_pushinteger(L, (lua_Integer)stub_callers[slot]);
        lua_rawseti(L, -2, (lua_Integer)(i + 1U));
    }
    lua_setfield(L, -2, "stub_callers");
    lua_pushstring(L, g_sd_override_status);               lua_setfield(L, -2, "override_status");
    return 1;
}

static uint32_t count_bits8(uint8_t v) {
    uint32_t c = 0U;
    while (v) { c += (v & 1U); v >>= 1; }
    return c;
}

static uint8_t  g_pwr_was_on = 0U;
static uint8_t  g_pwr_off_cnt = 0U;
static uint8_t  g_pwr_off_sent = 0U;
static uint8_t  g_pwr_off_attempts = 0U;
static uint16_t g_pwr_off_retry_ticks = 0U;

static int __attribute__((noinline)) k10d_boot_is_flash_dirty_slow(void) {
    k10d_boot_status_t bst;
    k10d_boot_get_status(&bst);
    return bst.flash_dirty ? 1 : 0;
}

static int l_cam_poll_input(lua_State *L) {
    void *st = get_status_channel();
    if (!st) {
        lua_pushnil(L);
        return 1;
    }
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    k10d_read_pkt_a_live(st, &pkt);

    /* Ignore all-zero uninitialized packets before first Companion CPU handshake */
    uint8_t any_nz = 0;
    for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
    if (any_nz == 0) {
        lua_pushnil(L);
        return 1;
    }

    if (!g_btn_inited) {
        memcpy(g_prev_btn, pkt.data, 9);
        if ((pkt.data[0] & 0x04U) == 0U) g_pwr_was_on = 1U;
        g_btn_inited = 1;
        lua_pushnil(L);
        return 1;
    }

    /* Detect K10D main power switch OFF (Packet A byte 0 bit 0x04: 0=ON, 1=OFF; debounced 5 ticks = 25 ms).
     * Never gate on g_pwr_was_on (a wake-while-OFF whose early probe timed out must still power off!),
     * auto-retry if Lua failed/bounced, and enforce a C-level hardware power-off failsafe after 2 failed
     * Lua attempts so no Lua error or broken SD override can ever strand the camera awake with switch OFF! */
    uint8_t pwr_off_fire = 0U;
    if ((pkt.data[0] & 0x04U) == 0U) {
        g_pwr_was_on = 1U;
        g_pwr_off_cnt = 0U;
        g_pwr_off_sent = 0U;
        g_pwr_off_attempts = 0U;
        g_pwr_off_retry_ticks = 0U;
    } else {
        if (!g_pwr_off_sent) {
            if (++g_pwr_off_cnt >= 5U) {
                pwr_off_fire = 1U;
                g_pwr_off_sent = 1U;
                g_pwr_off_retry_ticks = 0U;
                if (g_pwr_off_attempts < 10U) g_pwr_off_attempts++;
            }
        } else {
            if (++g_pwr_off_retry_ticks >= 200U) { /* ~1.0 s still OFF after ev.power_off */
                g_pwr_off_retry_ticks = 0U;
                if (!k10d_boot_is_flash_dirty_slow()) {
                    if (g_pwr_off_attempts >= 2U) {
                        /* Hard C-level power-off failsafe: Lua returned/errored twice while switch OFF */
                        k10d_hw_power_off_exec(0U, 0);
                    } else {
                        pwr_off_fire = 1U;
                        g_pwr_off_attempts++;
                    }
                }
            }
        }
        memcpy(g_prev_btn, pkt.data, 9);
        if (pwr_off_fire) {
            lua_newtable(L);
            lua_pushboolean(L, 1); lua_setfield(L, -2, "power_off");
            return 1;
        }
        lua_pushnil(L);
        return 1;
    }

    /* Decrement per-button & lever/mode-dial bounce lockout timers (5ms per poll tick) */
    for (int i = 0; i < 18; i++) {
        if (g_btn_cooldown[i] > 0U) g_btn_cooldown[i]--;
    }
    if (g_lever_cooldown > 0U) g_lever_cooldown--;

    /* Newly pressed (active-low: was 1, now 0) + lever/dial state changes */
    uint8_t press0 = (uint8_t)(g_prev_btn[0] & (uint8_t)~pkt.data[0]);
    uint8_t press2 = (uint8_t)(g_prev_btn[2] & (uint8_t)~pkt.data[2]);
    uint8_t press3 = (uint8_t)(g_prev_btn[3] & (uint8_t)~pkt.data[3]);
    uint8_t press4 = (uint8_t)(g_prev_btn[4] & (uint8_t)~pkt.data[4]);
    uint8_t press5 = (uint8_t)(g_prev_btn[5] & (uint8_t)~pkt.data[5]);

    /* Reject physically impossible chords (D-pad UP+DOWN or LEFT+RIGHT simultaneously)
     * or corrupted multi-button burst (>= 4 simultaneous new button presses in 5 ms).
     * Do NOT overwrite g_prev_btn so the next valid packet recovers seamlessly. */
    uint32_t new_cnt = count_bits8(press0 & 0x03U) + count_bits8(press2 & 0x37U) +
                       count_bits8(press3 & 0x9FU) + count_bits8(press4 & 0x80U) +
                       count_bits8(press5 & 0x4DU);
    if (((press3 & 0x0CU) == 0x0CU) || ((press3 & 0x03U) == 0x03U) || (new_cnt >= 4U)) {
        g_input_glitches++;
        lua_pushnil(L);
        return 1;
    }

    /* Track continuously held buttons (>= 1000 ticks = ~5s -> stuck_mask bit)
     * plus wall-clock 550 ms long-press hold detection for ERASE (bulk-delete dialog). */
    static uint32_t g_erase_down_ms;
    static uint8_t  g_erase_pressed;
    static uint8_t  g_erase_hold_sent;
    static const struct { uint8_t byte_i; uint8_t mask; const char *name; } k_btn_map[18] = {
        { 3, 0x08, "up" },     { 3, 0x04, "down" },   { 3, 0x02, "left" },
        { 3, 0x01, "right" },  { 3, 0x10, "ok" },     { 3, 0x80, "menu" },
        { 2, 0x10, "info" },   { 2, 0x20, "disp" },   { 2, 0x01, "ael" },
        { 2, 0x02, "green" },  { 2, 0x04, "prv" },    { 5, 0x08, "fn" },
        { 5, 0x01, "raw" },    { 5, 0x04, "sr" },     { 5, 0x40, "erase" },
        { 0, 0x01, "shutter_half" }, { 0, 0x02, "shutter_full" },
        { 4, 0x80, "aeb" },
    };
    uint32_t fired_mask = 0U;
    for (int i = 0; i < 18; i++) {
        uint8_t bi = k_btn_map[i].byte_i;
        uint8_t mk = k_btn_map[i].mask;
        if ((pkt.data[bi] & mk) == 0U) {
            if (g_btn_held_ticks[i] < 1000U) g_btn_held_ticks[i]++;
            if (g_btn_held_ticks[i] >= 1000U) g_stuck_mask |= (1U << i);
        } else {
            g_btn_held_ticks[i] = 0U;
            g_stuck_mask &= ~(1U << i);
        }
        if ((g_prev_btn[bi] & mk) != 0U && (pkt.data[bi] & mk) == 0U) {
            if (g_btn_cooldown[i] == 0U) {
                fired_mask |= (1U << i);
                g_btn_cooldown[i] = 4U; /* 20 ms per-bit mechanical switch debounce lockout */
            }
        }
    }
    int erase_hold_fired = 0;
    int erase_tap_fired = 0;
    if ((pkt.data[5] & 0x40U) == 0U) {
        uint32_t now_ms = k10d_uptime_ms_low();
        if (!g_erase_pressed) {
            g_erase_pressed = 1U;
            g_erase_down_ms = now_ms;
            g_erase_hold_sent = 0U;
        } else if (!g_erase_hold_sent && (uint32_t)(now_ms - g_erase_down_ms) >= 550U) {
            g_erase_hold_sent = 1U;
            erase_hold_fired = 1;
        }
    } else {
        if (g_erase_pressed && !g_erase_hold_sent) {
            erase_tap_fired = 1;
        }
        g_erase_pressed = 0U;
        g_erase_hold_sent = 0U;
    }

    uint8_t lever_raw = (uint8_t)(((g_prev_btn[4] ^ pkt.data[4]) & 0x7eU) |
                                  ((g_prev_btn[3] ^ pkt.data[3]) & 0x60U));
    /* Debounce oxidized K10D mode-dial & metering/AF lever contacts (50 ms lockout) */
    uint8_t lever_chg = 0U;
    if (lever_raw != 0U && g_lever_cooldown == 0U) {
        lever_chg = lever_raw;
        g_lever_cooldown = 10U;
    }
    /* Packet 'A' bytes 7/8 carry signed per-event dial deltas (returning to 0 after each tick).
     * Verified live on physical K10D Body #2 (DA465C14) + synchronized with qemu-frn (5ec44d4a7a):
     *   - pkt.data[7] (0x3c070 / 0x3c498, UDC0 0xB3) = physical FRONT e-dial (under index finger, native Tv)
     *   - pkt.data[8] (0x3c071 / 0x3c499, UDC1 0xB2) = physical REAR e-dial (under thumb, native Av; CW = +)
     * Companion cpucom_subcmd_misc.c:651-652 already normalizes their opposing encoder signs. */
    int32_t cur_f = (int32_t)(int8_t)pkt.data[7];
    int32_t cur_r = (int32_t)(int8_t)pkt.data[8];
    int32_t fdial = (cur_f != 0 && cur_f != (int32_t)(int8_t)g_prev_btn[7]) ? cur_f : 0;
    int32_t rdial = (cur_r != 0 && cur_r != (int32_t)(int8_t)g_prev_btn[8]) ? cur_r : 0;
    if (fdial > 16 || fdial < -16) { g_input_glitches++; fdial = 0; }
    else if (fdial > 4) fdial = 4; else if (fdial < -4) fdial = -4;
    if (rdial > 16 || rdial < -16) { g_input_glitches++; rdial = 0; }
    else if (rdial > 4) rdial = 4; else if (rdial < -4) rdial = -4;

    memcpy(g_prev_btn, pkt.data, 9);

    if (fired_mask == 0U && !erase_hold_fired && !erase_tap_fired && lever_chg == 0U && fdial == 0 && rdial == 0) {
        lua_pushnil(L);
        return 1;
    }

    lua_newtable(L);
    for (int i = 0; i < 18; i++) {
        if (fired_mask & (1U << i)) {
            lua_pushboolean(L, 1);
            lua_setfield(L, -2, k_btn_map[i].name);
        }
    }
    if (erase_tap_fired)  { lua_pushboolean(L, 1); lua_setfield(L, -2, "erase_tap"); }
    if (erase_hold_fired) { lua_pushboolean(L, 1); lua_setfield(L, -2, "erase_hold"); }
    if (lever_chg)     { lua_pushboolean(L, 1); lua_setfield(L, -2, "lever"); }
    if (fdial != 0)    { lua_pushinteger(L, fdial); lua_setfield(L, -2, "front_dial"); }
    if (rdial != 0)    { lua_pushinteger(L, rdial); lua_setfield(L, -2, "rear_dial"); }
    if ((pkt.data[2] & 0x80U) == 0U) { lua_pushboolean(L, 1); lua_setfield(L, -2, "xvav_held"); }
    return 1;
}

/* Hardware Ricoh R2025S I2C RTC boot-sync & telemetry state */
static uint8_t  g_rtc_hw_status = 0U; /* 0=none, 1=hw_ok, 2=hw_cleared(VLF/err), 3=emu_stub */
static uint8_t  g_rtc_cleared   = 0U;
static uint32_t g_rtc_hw_writes = 0U;
static uint8_t  g_rtc_rx_snap[10];
static int      g_rtc_last_hw_ok = 0;

static const char *k10d_rtc_hw_status_str(void) {
    if (g_rtc_hw_status == 1U) return "hw_ok";
    if (g_rtc_hw_status == 2U) return "hw_cleared";
    if (g_rtc_hw_status == 3U) return "emu_stub";
    return "none";
}

static int k10d_bcd_in_range(uint8_t bcd, uint8_t lo, uint8_t hi) {
    uint8_t hi_n = (uint8_t)(bcd >> 4);
    uint8_t lo_n = (uint8_t)(bcd & 0x0fU);
    if (hi_n > 9U || lo_n > 9U) return 0;
    uint8_t v = (uint8_t)(hi_n * 10U + lo_n);
    return (v >= lo && v <= hi) ? 1 : 0;
}

/* Read physical Ricoh R2025S over I2C at boot (matching stock check_and_update_state_flag) */
static void k10d_rtc_boot_sync(void) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!clk) {
        g_rtc_hw_status = 0U;
        g_rtc_cleared = 0U;
        return;
    }
    void *rtc_hw = *(void **)(uintptr_t)((uint8_t *)clk + 0x04U);
    if (!rtc_hw) {
        rtc_clock_set_epoch_default(clk);
        g_rtc_hw_status = 0U;
        g_rtc_cleared = 0U;
        return;
    }
    k10d_date_t d;
    int hw_ok = 0;
    int emu_echo = 0;
    int bcd_ok = 0;
    /* Retry up to 5x on transient I2C bus NAK/noise before declaring RTC cleared */
    for (int attempt = 0; attempt < 5; attempt++) {
        memset(&d, 0, sizeof(d));
        calendar_date_new(&d, 2006U, 1U, 1U, 0U, 0U, 0U, 0U);
        hw_ok = rtc_clock_hw_write_time(clk, (uint16_t *)&d);
        /* Inspect RtcI2cDriver.rx_buf[16] (+0x24, static-asserted in serial_baud_eeprom_drivers.h)
         * to reject unmodeled QEMU RAM echo (all 0x65 / 0x00 / 0xff) and malformed BCD bytes. */
        const uint8_t *rx = (const uint8_t *)rtc_hw + 0x24U;
        memcpy(g_rtc_rx_snap, rx, sizeof(g_rtc_rx_snap));
        g_rtc_last_hw_ok = hw_ok;
        int all_same = 1;
        for (int i = 1; i < 16; i++) {
            if (rx[i] != rx[0]) { all_same = 0; break; }
        }
        /* Only classify as unmodeled QEMU RAM echo when I2C transaction actually ACKed (hw_ok != 0);
         * on real silicon an I2C NACK leaves rx_buf zeroed (hw_ok == 0) and MUST retry / open wizard. */
        emu_echo = (hw_ok != 0) && all_same && (rx[0] == 0x65U || rx[0] == 0x00U || rx[0] == 0xffU);
        bcd_ok = k10d_bcd_in_range((uint8_t)(rx[2] & 0x7fU), 0U, 59U) &&
                 k10d_bcd_in_range((uint8_t)(rx[3] & 0x7fU), 0U, 59U) &&
                 k10d_bcd_in_range((uint8_t)(rx[4] & 0x3fU), 0U, 23U) &&
                 k10d_bcd_in_range((uint8_t)(rx[6] & 0x3fU), 1U, 31U) &&
                 k10d_bcd_in_range((uint8_t)(rx[7] & 0x1fU), 1U, 12U) &&
                 k10d_bcd_in_range(rx[8], 6U, 99U);
        if ((hw_ok != 0 && !emu_echo && bcd_ok && d.year >= 2006U && d.year <= 2099U) || emu_echo) {
            break;
        }
        if (attempt < 4) {
            check_kernel_call_success_10459fea(20U);
        }
    }

    if (hw_ok != 0 && !emu_echo && bcd_ok && d.year >= 2006U && d.year <= 2099U) {
        rtc_clock_set_local_time(clk, &d);
        g_rtc_hw_status = 1U;
        g_rtc_cleared = 0U;
    } else if (emu_echo) {
        /* Unmodeled QEMU I2C RAM (echoes last I2C addr 0x65 across rx_buf) -> stock 2006 epoch */
        rtc_clock_set_epoch_default(clk);
        g_rtc_hw_status = 3U;
        g_rtc_cleared = 0U;
    } else {
        /* Real silicon Ricoh R2025S VLF bit (0x10) set, I2C NAK, or invalid BCD -> cleared RTC */
        rtc_clock_set_epoch_default(clk);
        void *store = get_settings_store();
        if (store) camera_settings_store_set_init_magic_08(store, 0);
        g_rtc_hw_status = 2U;
        g_rtc_cleared = 1U;
    }
}

static void sanitize_rtc_date(k10d_date_t *d) {
    if (d->year < 2006U || d->year > 2099U) d->year = 2006U;
    if (d->month < 1U || d->month > 12U)    d->month = 1U;
    if (d->day < 1U || d->day > 31U)        d->day = 1U;
    if (d->hour > 23U)                      d->hour = 0U;
    if (d->minute > 59U)                    d->minute = 0U;
    if (d->second > 59U)                    d->second = 0U;
}

static int l_cam_rtc_now(lua_State *L) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    if (clk) {
        rtc_clock_get_local_time(clk, &d);
    }
    sanitize_rtc_date(&d);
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
    sanitize_rtc_date(&d);
    void *store = get_settings_store();
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)d.year);     lua_setfield(L, -2, "year");
    lua_pushinteger(L, (lua_Integer)d.month);    lua_setfield(L, -2, "month");
    lua_pushinteger(L, (lua_Integer)d.day);      lua_setfield(L, -2, "day");
    lua_pushinteger(L, (lua_Integer)d.weekday);  lua_setfield(L, -2, "weekday");
    lua_pushinteger(L, (lua_Integer)d.hour);     lua_setfield(L, -2, "hour");
    lua_pushinteger(L, (lua_Integer)d.minute);   lua_setfield(L, -2, "minute");
    lua_pushinteger(L, (lua_Integer)d.second);   lua_setfield(L, -2, "second");
    lua_pushinteger(L, (lua_Integer)unix_sec);   lua_setfield(L, -2, "unix_sec");
    lua_pushboolean(L, g_rtc_cleared ? 1 : 0);   lua_setfield(L, -2, "rtc_cleared");
    lua_pushstring(L, k10d_rtc_hw_status_str()); lua_setfield(L, -2, "hw_status");
    lua_pushinteger(L, (lua_Integer)g_rtc_hw_writes); lua_setfield(L, -2, "hw_writes");
    lua_pushboolean(L, (store && camera_settings_store_is_init_magic_08(store)) ? 1 : 0);
    lua_setfield(L, -2, "init_magic_08");
    lua_pushboolean(L, (store && first_run_flag_a_done(store)) ? 1 : 0);
    lua_setfield(L, -2, "first_run_a");
    lua_pushboolean(L, (store && first_run_flag_b_done(store)) ? 1 : 0);
    lua_setfield(L, -2, "first_run_b");
    lua_pushinteger(L, (lua_Integer)g_rtc_last_hw_ok);
    lua_setfield(L, -2, "hw_ok");
    char rxh[32];
    snprintf(rxh, sizeof(rxh), "%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
             g_rtc_rx_snap[0], g_rtc_rx_snap[1], g_rtc_rx_snap[2], g_rtc_rx_snap[3], g_rtc_rx_snap[4],
             g_rtc_rx_snap[5], g_rtc_rx_snap[6], g_rtc_rx_snap[7], g_rtc_rx_snap[8], g_rtc_rx_snap[9]);
    lua_pushstring(L, rxh);
    lua_setfield(L, -2, "rx_hex");
    return 1;
}

static int l_cam_rtc_set(lua_State *L) {
    uint32_t y  = (uint32_t)luaL_checkinteger(L, 1);
    int      mo = (int)luaL_checkinteger(L, 2);
    int      da = (int)luaL_checkinteger(L, 3);
    int      ho = (int)luaL_optinteger(L, 4, 0);
    int      mi = (int)luaL_optinteger(L, 5, 0);
    int      se = (int)luaL_optinteger(L, 6, 0);
    if (y < 2006U) y = 2006U; else if (y > 2099U) y = 2099U;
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
    /* Persist local time directly to physical Ricoh R2025S over I2C (clears VLF bit 0x10) */
    if (*(void **)(uintptr_t)((uint8_t *)clk + 0x04U) != NULL) {
        rtc_clock_hw_read_time(clk, &d);
        g_rtc_hw_writes++;
    }
    void *store = get_settings_store();
    if (store) {
        camera_settings_store_set_init_magic_08(store, 1);
        first_run_set_flag_a(store, 1);
        first_run_set_flag_b(store, 1);
    }
    g_rtc_cleared = 0U;
    g_rtc_hw_status = 1U;
    char buf[32];
    snprintf(buf, sizeof(buf), "%04u-%02d-%02d %02d:%02d:%02d", (unsigned)y, mo, da, ho, mi, se);
    lua_pushboolean(L, 1);
    lua_pushstring(L, buf);
    return 2;
}

/* Re-write active local time to physical Ricoh R2025S after any World Time / DST change
 * (matches stock read_setting_and_send_packet.c so reboot recovers the same UTC unix time).
 * Guard: while g_rtc_cleared != 0 (e.g. during Initial Setup Step 2 after a boot I2C failure),
 * suppress hardware writes so we never overwrite a valid chip with the 2006 fallback time! */
static int l_cam_rtc_hw_sync(lua_State *L) {
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!clk) {
        lua_pushboolean(L, 0);
        return 1;
    }
    if (g_rtc_cleared != 0U) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "rtc_cleared_deferred");
        return 2;
    }
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    rtc_clock_get_local_time(clk, &d);
    sanitize_rtc_date(&d);
    if (*(void **)(uintptr_t)((uint8_t *)clk + 0x04U) != NULL) {
        rtc_clock_hw_read_time(clk, &d);
        g_rtc_hw_writes++;
    }
    char buf[32];
    snprintf(buf, sizeof(buf), "%04u-%02u-%02u %02u:%02u:%02u",
             (unsigned)d.year, (unsigned)d.month, (unsigned)d.day,
             (unsigned)d.hour, (unsigned)d.minute, (unsigned)d.second);
    lua_pushboolean(L, 1);
    lua_pushstring(L, buf);
    return 2;
}

static int l_cam_rtc_time_for_city(lua_State *L) {
    int city = (int)luaL_checkinteger(L, 1);
    int dst  = lua_toboolean(L, 2) ? 1 : 0;
    if (city < 0) city = 0; else if (city > 70) city = 70;
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    k10d_date_t d;
    memset(&d, 0, sizeof(d));
    if (clk) {
        rtc_clock_get_home_time(clk, (uint16_t *)&d, (uint32_t)city, (uint8_t)dst);
    }
    sanitize_rtc_date(&d);
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)d.year);   lua_setfield(L, -2, "year");
    lua_pushinteger(L, (lua_Integer)d.month);  lua_setfield(L, -2, "month");
    lua_pushinteger(L, (lua_Integer)d.day);    lua_setfield(L, -2, "day");
    lua_pushinteger(L, (lua_Integer)d.hour);   lua_setfield(L, -2, "hour");
    lua_pushinteger(L, (lua_Integer)d.minute); lua_setfield(L, -2, "minute");
    lua_pushinteger(L, (lua_Integer)d.second); lua_setfield(L, -2, "second");
    return 1;
}

static int l_cam_world_city_info(lua_State *L) {
    int city = (int)luaL_checkinteger(L, 1);
    if (city < 0) city = 0; else if (city > 70) city = 70;
    /* Stock ROM 71-city English name pointer table @ 0x1001c2f4 (stride 56 B) */
    uint32_t name_addr = *(const uint32_t *)(uintptr_t)(0x1001c2f4U + (uint32_t)city * 56U);
    const char *name = (name_addr >= 0x10000000U && name_addr < 0x107ffff0U)
                       ? (const char *)(uintptr_t)name_addr
                       : "London";
    uint8_t *mgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = mgr ? *(void **)(uintptr_t)(mgr + 0x04U) : NULL;
    int utc_sec = rtc_clock_city_tz_offset_sec(clk, city, 0) - 39600;
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)city);    lua_setfield(L, -2, "idx");
    lua_pushstring(L, name);                  lua_setfield(L, -2, "name");
    lua_pushinteger(L, (lua_Integer)utc_sec); lua_setfield(L, -2, "utc_sec");
    lua_pushinteger(L, 71);                   lua_setfield(L, -2, "count");
    return 1;
}

static int l_cam_uptime_ms(lua_State *L) {
    uint32_t up = k10d_uptime_ms_low();
    lua_pushinteger(L, (lua_Integer)(up & 0x7fffffffU));
    lua_pushinteger(L, 0);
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

/* Real stock SR Dust Removal command: calls init_and_start_timer_object(CpucomCamCtrlMgr.aux_ctrl)
 * which sends CPUCOM control command 0x7f to the Companion MCU (exact path of stock ura4_menu.c:75
 * and Set-up -> Dust Removal). */
static int l_cam_dust_removal(lua_State *L) {
    uint32_t mgr = cpucom_cam_ctrl_mgr_instance();
    void *aux = mgr ? *(void **)(uintptr_t)(mgr + 8U) : NULL;
    if (!aux) {
        lua_pushboolean(L, 0);
        return 1;
    }
    int ok = init_and_start_timer_object((int)(uintptr_t)aux);
    lua_pushboolean(L, ok != 0);
    return 1;
}

static const char *k10d_mode_dial_name(int v) {
    switch (v) {
        case 0x06: return "Av";
        case 0x08: return "P";
        case 0x0a: return "Green";
        case 0x0c: return "Sv";
        case 0x0e: return "Tv";
        case 0x12: return "USER";
        case 0x16: return "TAv";
        case 0x18: return "X";
        case 0x1c: return "B";
        case 0x1e: return "M";
        default:   return "?";
    }
}

/* Safe read-only factory SWITCH TEST telemetry: decodes every physical K10D button, lever,
 * mode dial, tilt sensor, SD door, AC detect, lens mount pins (MPIN), and GPIO 0x50000107. */
static int l_cam_switch_state(lua_State *L) {
    lua_newtable(L);
    void *st = get_status_channel();
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    k10d_read_pkt_a_live(st, &pkt);

    char raw_hex[32];
    snprintf(raw_hex, sizeof(raw_hex), "%02X %02X %02X %02X %02X %02X %02X %02X %02X",
             pkt.data[0], pkt.data[1], pkt.data[2], pkt.data[3], pkt.data[4],
             pkt.data[5], pkt.data[6], pkt.data[7], pkt.data[8]);
    lua_pushstring(L, raw_hex); lua_setfield(L, -2, "raw");

    /* Active-low physical buttons / switches (exact stock Packet A table @ 0x105a686c / key_check_screen.c) */
    lua_pushboolean(L, (pkt.data[0] & 0x01U) == 0U); lua_setfield(L, -2, "sws");
    lua_pushboolean(L, (pkt.data[0] & 0x02U) == 0U); lua_setfield(L, -2, "swr");
    lua_pushboolean(L, (pkt.data[0] & 0x04U) != 0U); lua_setfield(L, -2, "pwr_off");
    lua_pushboolean(L, (pkt.data[0] & 0x08U) == 0U); lua_setfield(L, -2, "afstart");
    lua_pushboolean(L, (pkt.data[0] & 0x20U) == 0U); lua_setfield(L, -2, "carddet");
    lua_pushboolean(L, (pkt.data[2] & 0x01U) == 0U); lua_setfield(L, -2, "ael");
    lua_pushboolean(L, (pkt.data[2] & 0x02U) == 0U); lua_setfield(L, -2, "green");
    lua_pushboolean(L, (pkt.data[2] & 0x04U) == 0U); lua_setfield(L, -2, "prv");
    lua_pushboolean(L, (pkt.data[2] & 0x08U) == 0U); lua_setfield(L, -2, "door");
    lua_pushboolean(L, (pkt.data[2] & 0x10U) == 0U); lua_setfield(L, -2, "info");
    lua_pushboolean(L, (pkt.data[2] & 0x20U) == 0U); lua_setfield(L, -2, "disp");
    lua_pushboolean(L, (pkt.data[2] & 0x80U) == 0U); lua_setfield(L, -2, "xvav");
    lua_pushboolean(L, (pkt.data[3] & 0x01U) == 0U); lua_setfield(L, -2, "r");
    lua_pushboolean(L, (pkt.data[3] & 0x02U) == 0U); lua_setfield(L, -2, "l");
    lua_pushboolean(L, (pkt.data[3] & 0x04U) == 0U); lua_setfield(L, -2, "d");
    lua_pushboolean(L, (pkt.data[3] & 0x08U) == 0U); lua_setfield(L, -2, "u");
    lua_pushboolean(L, (pkt.data[3] & 0x10U) == 0U); lua_setfield(L, -2, "ok");
    lua_pushboolean(L, (pkt.data[3] & 0x80U) == 0U); lua_setfield(L, -2, "menu");
    lua_pushboolean(L, (pkt.data[4] & 0x01U) == 0U); lua_setfield(L, -2, "flpop");
    lua_pushboolean(L, (pkt.data[4] & 0x80U) == 0U); lua_setfield(L, -2, "aeb");
    lua_pushboolean(L, (pkt.data[5] & 0x01U) == 0U); lua_setfield(L, -2, "raw_btn");
    lua_pushboolean(L, (pkt.data[5] & 0x04U) == 0U); lua_setfield(L, -2, "sr");
    lua_pushboolean(L, (pkt.data[5] & 0x08U) == 0U); lua_setfield(L, -2, "fn");
    lua_pushboolean(L, (pkt.data[5] & 0x40U) == 0U); lua_setfield(L, -2, "erase");
    lua_pushboolean(L, (pkt.data[6] & 0x10U) != 0U); lua_setfield(L, -2, "ac");

    /* Multi-bit levers, mode dial, tilt, e-dials via stock cpucom_button_status_get_field() */
    int mode_val   = cpucom_button_status_get_field(&pkt, 25);
    int tilt_raw   = cpucom_button_status_get_field(&pkt, 7);
    int tilt_dir   = cpucom_button_status_get_field(&pkt, 8);
    int aemd       = cpucom_button_status_get_field(&pkt, 26);
    int afmd       = cpucom_button_status_get_field(&pkt, 32);
    int afarea     = cpucom_button_status_get_field(&pkt, 22);
    static const char *const k_tilt_dirs[4] = { "U", "D", "R", "L" };
    lua_pushinteger(L, mode_val);                                         lua_setfield(L, -2, "mode");
    lua_pushstring(L, k10d_mode_dial_name(mode_val));                     lua_setfield(L, -2, "mode_name");
    lua_pushinteger(L, tilt_raw);                                         lua_setfield(L, -2, "tilt");
    lua_pushstring(L, (tilt_dir >= 0 && tilt_dir < 4) ? k_tilt_dirs[tilt_dir] : "?");
    lua_setfield(L, -2, "tilt_dir");
    lua_pushinteger(L, aemd);                                             lua_setfield(L, -2, "aemd");
    lua_pushinteger(L, afmd);                                             lua_setfield(L, -2, "afmd");
    lua_pushinteger(L, afarea);                                           lua_setfield(L, -2, "afarea");
    lua_pushinteger(L, (int)(int8_t)pkt.data[7]);                         lua_setfield(L, -2, "fdl");
    lua_pushinteger(L, (int)(int8_t)pkt.data[8]);                         lua_setfield(L, -2, "rdl");

    /* Lens mount pins (MPIN 8-bit contact mask from CpucomLensInfo field 9) */
    int mpin = 0;
    if (st) {
        struct { uint32_t vt; uint8_t d[72]; } ln;
        memset(&ln, 0, sizeof(ln));
        cpucom_lens_info_new(&ln);
        cpucom_status_get_pkt_fh(st, &ln);
        mpin = cpucom_lens_info_get_field(&ln, 9) & 0xff;
    }
    lua_pushinteger(L, mpin); lua_setfield(L, -2, "mpin");

    /* Read-only Main-CPU GPIO port 0x50000107 (bit 0x20 = video-out cable detect, active-low) */
    uint8_t gpio107 = *(const volatile uint8_t *)(uintptr_t)0x50000107U;
    lua_pushinteger(L, (int)gpio107);             lua_setfield(L, -2, "gpio107");
    lua_pushboolean(L, (gpio107 & 0x20U) == 0U);  lua_setfield(L, -2, "video_cable");
    return 1;
}

static uint32_t k10d_crc32_update(uint32_t crc, const uint8_t *buf, uint32_t len) {
    crc = ~crc;
    for (uint32_t i = 0U; i < len; i++) {
        crc ^= (uint32_t)buf[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 1U) ? ((crc >> 1) ^ 0xEDB88320U) : (crc >> 1);
        }
    }
    return ~crc;
}

/* Safe 100% READ-ONLY NOR flash backup to SD: copies unique camera calibration (PER_UNIT #1/#2),
 * NV settings block, and boot block through a 4 KB SDRAM bounce buffer, then reads each written
 * SD file back through the bounce buffer and verifies its IEEE CRC32 against the NOR copy.
 * Performs ZERO NOR flash or EEPROM writes! */
static int k10d_backup_nor_region(void *sd_fs, const char *path, uint32_t nor_addr,
                                  uint32_t total_len, uint8_t *bounce, uint32_t *crc_out) {
    uint32_t handle = 0;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) return 0;
    uint32_t crc_nor = 0U;
    uint32_t off = 0U;
    int ok = 1;
    while (off < total_len) {
        uint32_t chunk = total_len - off;
        if (chunk > 4096U) chunk = 4096U;
        const volatile uint8_t *src = (const volatile uint8_t *)(uintptr_t)(nor_addr + off);
        for (uint32_t i = 0U; i < chunk; i++) bounce[i] = src[i];
        crc_nor = k10d_crc32_update(crc_nor, bounce, chunk);
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)bounce, chunk) == 0U) {
            ok = 0;
            break;
        }
        off += chunk;
    }
    k10d_sdfs_close(sd_fs, handle);
    if (!ok) return 0;

    /* Pass 2: Read back the written SD file and verify CRC32 matches NOR copy */
    uint32_t rhandle = 0;
    if (k10d_sdfs_open(sd_fs, path, 1, &rhandle) == 0) return 0;
    uint32_t crc_sd = 0U;
    off = 0U;
    while (off < total_len) {
        uint32_t chunk = total_len - off;
        if (chunk > 4096U) chunk = 4096U;
        if (k10d_sdfs_read(sd_fs, rhandle, bounce, chunk) == 0) {
            ok = 0;
            break;
        }
        crc_sd = k10d_crc32_update(crc_sd, bounce, chunk);
        off += chunk;
    }
    k10d_sdfs_close(sd_fs, rhandle);
    if (!ok || crc_sd != crc_nor) return 0;

    if (crc_out) *crc_out = crc_nor;
    return 1;
}

static int l_cam_backup_per_unit(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SDFS unavailable");
        return 2;
    }
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, "C")) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "No SD card mounted");
        return 2;
    }
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SD card is write-protected");
        return 2;
    }
    if (!k10d_nor_op_try_lock()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "NOR busy (save in progress)");
        return 2;
    }
    uint8_t *bounce = (uint8_t *)malloc(4096U);
    if (!bounce) {
        k10d_nor_op_unlock();
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Out of memory");
        return 2;
    }
    set_sd_activity_led(1);
    /* Wave 4 W4-5: Back up ALL THREE per-unit factory calibration blocks (cal0 @ 0x10006000,
     * cal1 @ 0x100e0000, cal2 @ 0x107e0000) + NV settings + boot block with CRC32 readback. */
    uint32_t c_pu1 = 0U, c_cal1 = 0U, c_pu2 = 0U, c_nv = 0U, c_boot = 0U;
    int ok = k10d_backup_nor_region(sd_fs, "C:\\PER_UNIT.BIN", 0x10006000U, 0x2000U, bounce, &c_pu1) &&
             k10d_backup_nor_region(sd_fs, "C:\\PER_UNI1.BIN", 0x100e0000U, 0x10000U, bounce, &c_cal1) &&
             k10d_backup_nor_region(sd_fs, "C:\\PER_UNI2.BIN", 0x107e0000U, 0x10000U, bounce, &c_pu2) &&
             k10d_backup_nor_region(sd_fs, "C:\\NV_SAVE.BIN",  0x10004000U, 0x2000U, bounce, &c_nv) &&
             k10d_backup_nor_region(sd_fs, "C:\\BOOTBLK.BIN",  0x100f0000U, 0x10000U, bounce, &c_boot);
    set_sd_activity_led(0);
    free(bounce);
    k10d_nor_op_unlock();
    if (!ok) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SD write or readback CRC verify failed");
        return 2;
    }
    lua_pushboolean(L, 1);
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)(0x2000U + 0x10000U + 0x10000U + 0x2000U + 0x10000U)); lua_setfield(L, -2, "total_bytes");
    lua_pushboolean(L, 1);                   lua_setfield(L, -2, "verified");
    lua_pushinteger(L, (lua_Integer)c_pu1);  lua_setfield(L, -2, "crc_pu1");
    lua_pushinteger(L, (lua_Integer)c_cal1); lua_setfield(L, -2, "crc_cal1");
    lua_pushinteger(L, (lua_Integer)c_pu2);  lua_setfield(L, -2, "crc_pu2");
    lua_pushinteger(L, (lua_Integer)c_nv);   lua_setfield(L, -2, "crc_nv");
    lua_pushinteger(L, (lua_Integer)c_boot); lua_setfield(L, -2, "crc_boot");
    return 2;
}

static void diag_appendf(char *buf, size_t *pos, size_t cap, const char *fmt, ...) {
    if (!buf || !pos || *pos + 1U >= cap) return;
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(buf + *pos, cap - *pos, fmt, ap);
    va_end(ap);
    if (n > 0) {
        size_t avail = cap - 1U - *pos;
        *pos += ((size_t)n < avail) ? (size_t)n : avail;
    }
}

/* Lock-free, read-only Day-1 hardware & task diagnostic snapshot callable from the
 * independent USB task (!diag) even if the UI task hung in display/RTC/Lua init.
 * Uses ZERO Lua, ZERO Companion/RTC mutexes, and avoids all FIFO data ports. */
static uint32_t k10d_read_gpio_word8(uint32_t base) {
    /* Stock accesses 0x50000100..0x5000010F strictly as 8-bit bytes (ldub); never 32-bit! */
    uint32_t b0 = *(const volatile uint8_t *)(uintptr_t)(base + 0U);
    uint32_t b1 = *(const volatile uint8_t *)(uintptr_t)(base + 1U);
    uint32_t b2 = *(const volatile uint8_t *)(uintptr_t)(base + 2U);
    uint32_t b3 = *(const volatile uint8_t *)(uintptr_t)(base + 3U);
    return (b0 << 24) | (b1 << 16) | (b2 << 8) | b3;
}

size_t k10d_format_lockfree_diag(char *buf, size_t cap) {
    if (!buf || cap == 0U) return 0U;
    size_t pos = 0U;
    buf[0] = '\0';

    uint32_t stub_callers[8];
    uint32_t stub_hits = k10d_stripped_stub_get_stats(stub_callers);
    int ui_stk_ok = (g_ui_stack_base && *g_ui_stack_base == 0x5aa55aa5U) ? 1 : 0;
    uint32_t ui_stk_used = 0U;
    if (g_ui_stack_base) {
        const uint32_t words = K10D_UI_SRAM_STACK_SIZE >> 2;
        uint32_t first_used = words;
        for (uint32_t i = 0U; i < words; i++) {
            if (g_ui_stack_base[i] != 0x5aa55aa5U) { first_used = i; break; }
        }
        ui_stk_used = (words - first_used) << 2;
    }
    int usb_stk_ok = 0;
    uint32_t usb_stk_used = k10d_usb_get_stack_used(&usb_stk_ok);

    uint32_t now_ms = k10d_uptime_ms_low();
    uint32_t hb_age = g_ui_heartbeat_ms ? (uint32_t)(now_ms - g_ui_heartbeat_ms) : 0U;
    diag_appendf(buf, &pos, cap,
        "=== PENTAX K10D PentH4X LOCK-FREE DIAG ===\n"
        "TASKS: USB_TID=%d USB_STACK=%u/16384 OK=%d | UI_TID=%d STAGE=%s UI_STACK=%u/%u OK=%d | OP=%s HB_AGE=%ums ABORTS=%u AUTO_WD=%u HEALS=ui:%u,usb:%u\n"
        "UPTIME_MS=%u SAFE_MODE=%u WD_TIMEOUTS=%u LUA_ERR=%u CTX_VIOL=%u STUB_HITS=%u CALLERS=",
        k10d_usb_get_tid(), (unsigned)usb_stk_used, usb_stk_ok,
        (int)g_lua_owner_tid, k10d_ui_stage_name(), (unsigned)ui_stk_used, (unsigned)K10D_UI_SRAM_STACK_SIZE, ui_stk_ok,
        g_ui_op_name ? g_ui_op_name : "idle", (unsigned)hb_age,
        (unsigned)g_ui_abort_count, (unsigned)g_ui_wd_auto_aborts,
        (unsigned)g_ui_bm_heals, (unsigned)g_usb_bm_heals,
        (unsigned)now_ms, (unsigned)g_safe_mode, (unsigned)g_wd_timeouts,
        (unsigned)g_lua_err_recoveries, (unsigned)g_ctx_violations, (unsigned)stub_hits);
    uint32_t n_rec = (stub_hits < 8U) ? stub_hits : 8U;
    for (uint32_t i = 0U; i < n_rec; i++) {
        uint32_t slot = (stub_hits <= 8U) ? i : ((stub_hits - 8U + i) & 7U);
        diag_appendf(buf, &pos, cap, "%s0x%08X", (i ? "," : ""), (unsigned)stub_callers[slot]);
    }
    diag_appendf(buf, &pos, cap, "\nOVERRIDE=%s\n", g_sd_override_status);

    uint32_t h_cur = 0U, h_peak = 0U, h_allocs = 0U, h_frees = 0U, bss_b = 0U;
    k10d_heap_get_stats(&h_cur, &h_peak, &h_allocs, &h_frees, &bss_b);
    diag_appendf(buf, &pos, cap,
        "HEAP: CUR=%uB PEAK=%uB ALLOCS=%u FREES=%u BSS=%uB\n",
        (unsigned)h_cur, (unsigned)h_peak, (unsigned)h_allocs, (unsigned)h_frees, (unsigned)bss_b);

    uint8_t gpio107 = *(const volatile uint8_t *)(uintptr_t)0x50000107U;
    diag_appendf(buf, &pos, cap,
        "GPIO: 100=%08X 104=%08X 108=%08X 10C=%08X GPIO107=0x%02X(TV=%d,USB=%d)\n",
        (unsigned)k10d_read_gpio_word8(0x50000100U),
        (unsigned)k10d_read_gpio_word8(0x50000104U),
        (unsigned)k10d_read_gpio_word8(0x50000108U),
        (unsigned)k10d_read_gpio_word8(0x5000010CU),
        (unsigned)gpio107, ((gpio107 & 0x20U) == 0U) ? 1 : 0, ((gpio107 & 0x80U) == 0U) ? 1 : 0);

    uint32_t urx = 0U, utx = 0U, umr = 0U, umw = 0U, ucd = 0U;
    k10d_usb_get_stats(&urx, &utx, &umr, &umw, &ucd);
    k10d_usb_mode_t um = k10d_usb_get_mode();
    diag_appendf(buf, &pos, cap,
        "F_USB20HDC: sw_mode=%s cfg=%d rx=%u tx=%u cdc=%u msc_r=%u msc_w=%u\n"
        "  CONF=%08X MODE=%08X INTS=%08X EPINTEN=%08X EPINTS=%08X DMA400=%08X\n"
        "  EP0=%08X/%08X EP1=%08X/%08X EP2=%08X/%08X EP3=%08X/%08X\n",
        (um == K10D_USB_MODE_CDC) ? "cdc" : ((um == K10D_USB_MODE_MSC) ? "msc" : "off"),
        k10d_usb_is_configured(), (unsigned)urx, (unsigned)utx, (unsigned)ucd, (unsigned)umr, (unsigned)umw,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000000U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000004U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000008U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800000CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000010U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000400U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000100U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000104U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000108U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800010CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000110U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000114U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000118U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800011CU);

    diag_appendf(buf, &pos, cap,
        "SDHCI: PRES=%08X HOST=%02X CLK=%04X INTST=%04X INTEN=%04X SIGEN=%04X\n"
        "LCD_PRIME: TIM04=%04X D00=%04X D02=%04X D04=%04X D06=%04X\n"
        "FR30_ICR:",
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x67000024U,
        (unsigned)*(const volatile uint8_t  *)(uintptr_t)0x67000028U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x6700002CU,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000030U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000034U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000038U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40040004U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080000U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080002U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080004U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080006U);
    for (uint32_t a = 0x00000440U; a < 0x00000470U; a += 16U) {
        diag_appendf(buf, &pos, cap, "\n  %03X:", (unsigned)a);
        for (uint32_t j = 0U; j < 16U; j++) {
            diag_appendf(buf, &pos, cap, " %02X", (unsigned)*(const volatile uint8_t *)(uintptr_t)(a + j));
        }
    }
    diag_appendf(buf, &pos, cap, "\n=== END DIAG ===\n");
    return pos;
}

/* Strictly read-only Day-1 hardware & runtime diagnostic snapshot -> SD file (default C:\DIAG.TXT).
 * Avoids all FIFO data ports (SDHCI +0x20, F_USB20HDC +0x180..+0x1fc) so reading has zero HW side effects. */
static int l_cam_dump_diag(lua_State *L) {
    const char *path = luaL_optstring(L, 1, "C:\\DIAG.TXT");
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SDFS unavailable");
        return 2;
    }
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, "C")) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "No SD card mounted");
        return 2;
    }
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SD card is write-protected");
        return 2;
    }

    const size_t cap = 4096U;
    char *buf = (char *)malloc(cap);
    if (!buf) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Out of memory");
        return 2;
    }
    size_t pos = 0U;
    buf[0] = '\0';

    uint32_t stub_callers[8];
    uint32_t stub_hits = k10d_stripped_stub_get_stats(stub_callers);
    int stk_ok = (g_ui_stack_base && *g_ui_stack_base == 0x5aa55aa5U) ? 1 : 0;
    uint32_t stk_used = 0U;
    if (g_ui_stack_base) {
        const uint32_t words = 32768U >> 2;
        uint32_t first_used = words;
        for (uint32_t i = 0U; i < words; i++) {
            if (g_ui_stack_base[i] != 0x5aa55aa5U) { first_used = i; break; }
        }
        stk_used = (words - first_used) << 2;
    }

    int usb_stk_ok = 0;
    uint32_t usb_stk_used = k10d_usb_get_stack_used(&usb_stk_ok);
    diag_appendf(buf, &pos, cap,
        "=== PENTAX K10D PentH4X DAY-1 DIAGNOSTIC SNAPSHOT ===\n"
        "TASKS: USB_TID=%d USB_STACK=%u/16384 OK=%d | UI_TID=%d STAGE=%s\n"
        "UPTIME_MS=%u SAFE_MODE=%u WD_TIMEOUTS=%u LUA_ERR=%u GLITCHES=%u STUCK_MASK=0x%08X CTX_VIOL=%u\n"
        "STUB_HITS=%u CALLERS=",
        k10d_usb_get_tid(), (unsigned)usb_stk_used, usb_stk_ok,
        (int)g_lua_owner_tid, k10d_ui_stage_name(),
        (unsigned)k10d_uptime_ms_low(), (unsigned)g_safe_mode, (unsigned)g_wd_timeouts,
        (unsigned)g_lua_err_recoveries, (unsigned)g_input_glitches, (unsigned)g_stuck_mask,
        (unsigned)g_ctx_violations, (unsigned)stub_hits);
    uint32_t n_rec = (stub_hits < 8U) ? stub_hits : 8U;
    for (uint32_t i = 0U; i < n_rec; i++) {
        uint32_t slot = (stub_hits <= 8U) ? i : ((stub_hits - 8U + i) & 7U);
        diag_appendf(buf, &pos, cap, "%s0x%08X", (i ? "," : ""), (unsigned)stub_callers[slot]);
    }
    diag_appendf(buf, &pos, cap, "\nOVERRIDE=%s\n", g_sd_override_status);

    /* Memory + REALOS pools */
    int lua_kb = lua_gc(L, LUA_GCCOUNT);
    int lua_rem = lua_gc(L, LUA_GCCOUNTB);
    uint32_t h_cur = 0U, h_peak = 0U, h_allocs = 0U, h_frees = 0U, bss_b = 0U;
    k10d_heap_get_stats(&h_cur, &h_peak, &h_allocs, &h_frees, &bss_b);
    diag_appendf(buf, &pos, cap,
        "MEM: LUA=%uB HEAP=%uB PEAK=%uB ALLOCS=%u FREES=%u BSS=%uB STACK=%u/32768 OK=%d\n",
        (unsigned)(lua_kb * 1024 + lua_rem), (unsigned)h_cur, (unsigned)h_peak,
        (unsigned)h_allocs, (unsigned)h_frees, (unsigned)bss_b, (unsigned)stk_used, stk_ok);
    k10d_rtos_heap_pool_t *hp = (k10d_rtos_heap_pool_t *)get_system_heap();
    if (hp) {
        diag_appendf(buf, &pos, cap, "REALOS_POOLS: active=%d\n", (int)hp->active_count);
        for (int i = 0; i < 7; i++) {
            const k10d_rtos_pool_slot_t *sl = &hp->slots[i];
            if (!sl->in_use) continue;
            k10d_mpl_usage_t u;
            k10d_probe_realos_mpl(sl->pool_id, sl->start, &u);
            diag_appendf(buf, &pos, cap,
                "  P%u: 0x%08X..0x%08X sz=%u valid=%d usable=%u used=%u free=%u max=%u frags=%u\n",
                (unsigned)sl->pool_id, (unsigned)sl->start, (unsigned)sl->end, (unsigned)sl->size,
                u.valid, (unsigned)u.usable_bytes, (unsigned)u.used_bytes,
                (unsigned)u.free_bytes, (unsigned)u.max_free, (unsigned)u.free_blocks);
        }
    }

    /* RTC */
    uint8_t *rmgr = (uint8_t *)rtc_clock_mgr_get_instance();
    void *clk = rmgr ? *(void **)(uintptr_t)(rmgr + 0x04U) : NULL;
    k10d_date_t dt;
    memset(&dt, 0, sizeof(dt));
    int32_t unix_sec = 0;
    if (clk) {
        rtc_clock_get_local_time(clk, &dt);
        rtc_clock_get_unix_sec(clk, &unix_sec);
    }
    sanitize_rtc_date(&dt);
    void *store = get_settings_store();
    diag_appendf(buf, &pos, cap,
        "RTC: %04u-%02u-%02u %02u:%02u:%02u unix=%d hw=%s cleared=%u writes=%u init08=%d\n",
        (unsigned)dt.year, (unsigned)dt.month, (unsigned)dt.day,
        (unsigned)dt.hour, (unsigned)dt.minute, (unsigned)dt.second,
        (int)unix_sec, k10d_rtc_hw_status_str(), (unsigned)g_rtc_cleared,
        (unsigned)g_rtc_hw_writes, (store && camera_settings_store_is_init_magic_08(store)) ? 1 : 0);

    /* Companion CPU packets + Battery */
    void *st = get_status_channel();
    k10d_btn_pkt_t btn;
    memset(&btn, 0, sizeof(btn));
    cpucom_button_status_new(&btn);
    if (st) cpucom_status_get_pkt_a(st, &btn);
    int mode_val = cpucom_button_status_get_field(&btn, 25);
    uint32_t blvl = 0U, bnoload = 0U, bload = 0U, bkind = 0U;
    uint32_t cmgr = cpucom_channel_mgr_get_instance();
    void *bch = cmgr ? *(void **)(uintptr_t)(cmgr + 0x24U) : NULL;
    if (bch) {
        k10d_batt_pkt_t bp;
        memset(&bp, 0, sizeof(bp));
        cpucom_batt_info_new(&bp);
        cpucom_batt_get_info(bch, &bp);
        blvl = cpucom_batt_get_active_level(&bp);
        bnoload = cpucom_batt_get_active_noload_ad(&bp);
        bload = cpucom_batt_get_active_load_ad(&bp);
        bkind = cpucom_batt_get_kind(&bp);
    }
    int temp_c = -128, lens_id = 0, mpin = 0, sr_st = 0;
    uint32_t rc_val = 0U;
    if (st) {
        struct { uint32_t vt; uint8_t d[4]; } tp, rc;
        struct { uint32_t vt; uint8_t d[72]; } ln;
        k10d_sr_pkt_t sr;
        memset(&tp, 0, sizeof(tp)); cpucom_temp_pkt_new(&tp); cpucom_status_get_pkt_s(st, &tp);
        memset(&rc, 0, sizeof(rc)); cpucom_release_count_new(&rc); cpucom_status_get_pkt_r(st, &rc);
        memset(&ln, 0, sizeof(ln)); cpucom_lens_info_new(&ln); cpucom_status_get_pkt_fh(st, &ln);
        memset(&sr, 0, sizeof(sr)); cpucom_sr_status_new(&sr); cpucom_status_get_pkt_y(st, &sr);
        temp_c = (int)(int8_t)tp.d[0];
        rc_val = cpucom_release_count_get_value(&rc);
        lens_id = (int)ln.d[0];
        mpin = cpucom_lens_info_get_field(&ln, 9) & 0xff;
        sr_st = (int)sr.data[0];
    }
    diag_appendf(buf, &pos, cap,
        "COMPANION: PKT_A=%02X %02X %02X %02X %02X %02X %02X %02X %02X MODE=%s(0x%02X)\n"
        "  BATT: lvl=%u noload=%u load=%u kind=%u | TEMP=%dC ACT=%u LENS=0x%02X MPIN=0x%02X SR=0x%02X\n",
        btn.data[0], btn.data[1], btn.data[2], btn.data[3], btn.data[4],
        btn.data[5], btn.data[6], btn.data[7], btn.data[8],
        k10d_mode_dial_name(mode_val), (unsigned)mode_val,
        (unsigned)blvl, (unsigned)bnoload, (unsigned)bload, (unsigned)bkind,
        temp_c, (unsigned)rc_val, (unsigned)lens_id, (unsigned)mpin, (unsigned)sr_st);

    /* Main-CPU GPIO (0x50000100..0x5000010F — strictly 8-bit ldub reads per stock!) */
    uint8_t gpio107 = *(const volatile uint8_t *)(uintptr_t)0x50000107U;
    diag_appendf(buf, &pos, cap,
        "GPIO: 100=%08X 104=%08X 108=%08X 10C=%08X GPIO107=0x%02X(TV=%d,USB=%d)\n",
        (unsigned)k10d_read_gpio_word8(0x50000100U),
        (unsigned)k10d_read_gpio_word8(0x50000104U),
        (unsigned)k10d_read_gpio_word8(0x50000108U),
        (unsigned)k10d_read_gpio_word8(0x5000010CU),
        (unsigned)gpio107, ((gpio107 & 0x20U) == 0U) ? 1 : 0, ((gpio107 & 0x80U) == 0U) ? 1 : 0);

    /* Fujitsu F_USB20HDC (0x68000000) — control/status/EPBUF only, NO FIFO or +0xF0 reads! */
    uint32_t urx = 0U, utx = 0U, umr = 0U, umw = 0U, ucd = 0U;
    k10d_usb_get_stats(&urx, &utx, &umr, &umw, &ucd);
    k10d_usb_mode_t um = k10d_usb_get_mode();
    diag_appendf(buf, &pos, cap,
        "F_USB20HDC: sw_mode=%s cfg=%d rx=%u tx=%u cdc=%u msc_r=%u msc_w=%u\n"
        "  CONF=%08X MODE=%08X INTS=%08X EPINTEN=%08X EPINTS=%08X DMA400=%08X\n"
        "  EP0=%08X/%08X EP1=%08X/%08X EP2=%08X/%08X EP3=%08X/%08X\n"
        "  EPBUF=%08X,%08X,%08X,%08X,%08X\n",
        (um == K10D_USB_MODE_CDC) ? "cdc" : ((um == K10D_USB_MODE_MSC) ? "msc" : "off"),
        k10d_usb_is_configured(), (unsigned)urx, (unsigned)utx, (unsigned)ucd, (unsigned)umr, (unsigned)umw,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000000U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000004U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000008U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800000CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000010U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000400U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000100U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000104U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000108U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800010CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000110U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000114U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000118U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800011CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000200U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000204U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000208U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x6800020CU,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x68000210U);

    /* SDHCI (0x67000000) — exact stock-verified registers & access widths (sdhc_regs.c),
     * skipping +0x20 data port and unproved +0xFE (Wave 4 W4-2). */
    diag_appendf(buf, &pos, cap,
        "SDHCI: PRES=%08X HOST=%02X CLK=%04X INTST=%04X INTEN=%04X SIGEN=%04X CAP=%08X\n",
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x67000024U,
        (unsigned)*(const volatile uint8_t  *)(uintptr_t)0x67000028U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x6700002CU,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000030U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000034U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x67000038U,
        (unsigned)*(const volatile uint32_t *)(uintptr_t)0x67000040U);

    /* LCD Timing / Display / PRIME CCM */
    diag_appendf(buf, &pos, cap,
        "LCD_PRIME: TIM04=%04X D00=%04X D02=%04X D04=%04X D06=%04X CCM=%03X/%03X/%03X\n",
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40040004U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080000U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080002U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080004U,
        (unsigned)*(const volatile uint16_t *)(uintptr_t)0x40080006U,
        (unsigned)(*(const volatile uint16_t *)(uintptr_t)0x40100402U & 0xfffU),
        (unsigned)(*(const volatile uint16_t *)(uintptr_t)0x4010040AU & 0xfffU),
        (unsigned)(*(const volatile uint16_t *)(uintptr_t)0x40100412U & 0xfffU));

    /* FR30 INTC ICR00..ICR47 (0x00000440..0x0000046F) */
    diag_appendf(buf, &pos, cap, "FR30_ICR:");
    for (uint32_t a = 0x00000440U; a < 0x00000470U; a += 16U) {
        diag_appendf(buf, &pos, cap, "\n  %03X:", (unsigned)a);
        for (uint32_t j = 0U; j < 16U; j++) {
            diag_appendf(buf, &pos, cap, " %02X", (unsigned)*(const volatile uint8_t *)(uintptr_t)(a + j));
        }
    }
    diag_appendf(buf, &pos, cap, "\n=== END DIAG ===\n");

    set_sd_activity_led(1);
    uint32_t handle = 0U;
    int ok = 0;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) != 0) {
        ok = (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)buf, (uint32_t)pos) != 0U) ? 1 : 0;
        k10d_sdfs_close(sd_fs, handle);
    }
    set_sd_activity_led(0);
    free(buf);
    if (!ok) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "SD write failed");
        return 2;
    }
    lua_pushboolean(L, 1);
    lua_pushinteger(L, (lua_Integer)pos);
    return 2;
}

static int l_cam_battery(lua_State *L) {
    int poll_now = lua_toboolean(L, 1);
    if (poll_now && k10d_rtos_dispatch_legal()) {
        /* Fresh synchronous companion 'P' battery poll (1 s max timeout, matching
         * stock dispatch_mode_change_event_103d2ad8) before destructive ops. */
        void *sub = top_lcd_subsystem_get_instance();
        void *batt_mon = sub ? *(void **)((uint8_t *)sub + 8U) : NULL;
        if (batt_mon) {
            (void)battery_monitor_poll_sync(batt_mon);
        }
    }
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
    /* Safe Top LCD remaining shots update via cmd 0x03 (NEVER cmd 0x70 'p' power-off!) */
    int rem = (int)luaL_optinteger(L, 1, 200);
    int buf = (int)luaL_optinteger(L, 2, 13);
    if (rem < 0) rem = 0;
    if (rem > 999) rem = 999;
    if (buf < 1) buf = 13;
    int ok = k10d_shooting_update_rem((uint16_t)rem, (uint8_t)buf);
    lua_pushboolean(L, ok);
    return 1;
}

static int l_cam_enter_shooting(lua_State *L) {
    int rem = (int)luaL_optinteger(L, 1, 200);
    int buf = (int)luaL_optinteger(L, 2, 13);
    int ok = k10d_shooting_enter((uint16_t)rem, (uint8_t)buf);
    lua_pushboolean(L, ok);
    return 1;
}

static int l_cam_leave_shooting(lua_State *L) {
    int mode = (int)luaL_optinteger(L, 1, 3);
    int ok = k10d_shooting_leave((uint8_t)mode);
    lua_pushboolean(L, ok);
    return 1;
}

static int l_cam_sync_shooting_settings(lua_State *L) {
    lua_pushboolean(L, k10d_shooting_sync_settings());
    return 1;
}

static int l_cam_arm_ccd(lua_State *L) {
    int en = lua_isnone(L, 1) ? 1 : lua_toboolean(L, 1);
    lua_pushboolean(L, k10d_shooting_arm_ccd(en));
    return 1;
}

static int l_cam_ccd_seq(lua_State *L) {
    lua_pushinteger(L, (lua_Integer)k10d_shooting_get_ccd_seq());
    return 1;
}

static int l_cam_wait_ccd(lua_State *L) {
    uint32_t prev = (uint32_t)luaL_optinteger(L, 1, (lua_Integer)k10d_shooting_get_ccd_seq());
    uint32_t to_ms = (uint32_t)luaL_optinteger(L, 2, 2500);
    k10d_ui_op_keepalive(to_ms + 5000U);
    int ok = k10d_shooting_wait_ccd(prev, to_ms);
    k10d_ui_op_keepalive(0U);
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)k10d_shooting_get_ccd_seq());
    return 2;
}

/* Slice #64: Silent closed-shutter dark-frame capture (Task 7 flag 0x80 -> 0xd0000a).
 * Zero Companion traffic, zero mirror flip, zero mechanical shutter actuation!
 * Immediately deinterlaces the 2-field CCD readout into the 3936x2624 12-bit linear RAW buffer. */
static int l_cam_capture_dark(lua_State *L) {
    uint32_t iso_val = (uint32_t)luaL_optinteger(L, 1, 1600);
    uint32_t exp_ms  = (uint32_t)luaL_optinteger(L, 2, 30);
    int ok = k10d_shooting_capture_dark(iso_val, exp_ms);
    const char *err = ok ? NULL : "Dark readout failed or aborted";
    if (ok) {
        uint32_t raw_addr = 0U;
        uint16_t rw = 0U, rh = 0U;
        if (!k10d_prime_stage_deint(&raw_addr, &rw, &rh, &err)) {
            ok = 0;
        }
    }
    k10d_shooting_status_t st;
    k10d_shooting_get_status(&st);
    int temp_c = 0;
    void *ch = get_status_channel();
    if (ch) {
        struct { uint32_t vt; uint8_t d[4]; } tp;
        memset(&tp, 0, sizeof(tp));
        cpucom_temp_pkt_new(&tp);
        cpucom_status_get_pkt_s(ch, &tp);
        temp_c = (int)(int8_t)tp.d[0];
    }
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)st.dark_frame_seq);
    lua_pushinteger(L, (lua_Integer)st.last_afe_gain);
    lua_pushinteger(L, (lua_Integer)st.last_dig_gain);
    lua_pushinteger(L, temp_c);
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 6;
}

/* Slice #64: Fast integer 3x3 spatial dark-frame color-skew, OB, read-noise & hot-pixel analyzer
 * directly on the deinterlaced 3936x2624 12-bit packed linear Bayer buffer (~15 ms on FR60). */
static int l_cam_dark_stats(lua_State *L) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < 3936U * 2624U * 3U / 2U) {
        lua_pushnil(L);
        return 1;
    }
    /* 3x3 zones (zy=0..2, zx=0..2) x 4 Bayer phases (0=R,1=G0,2=G1,3=B) */
    uint32_t z_sum[9][4];
    uint32_t z_cnt[9][4];
    uint32_t ob_sum[4] = {0, 0, 0, 0};
    uint32_t ob_cnt[4] = {0, 0, 0, 0};
    memset(z_sum, 0, sizeof(z_sum));
    memset(z_cnt, 0, sizeof(z_cnt));

    /* Stride-8 Bayer-pair sampling across active area (x=16..3872, y=16..2608) */
    const uint32_t stride = 5904U; /* 3936 * 3 / 2 */
    uint64_t tot_sum = 0ULL, tot_sq = 0ULL;
    uint32_t tot_n = 0U;
    for (uint32_t y = 16U; y < 2608U; y += 8U) {
        uint32_t zy = (y < 880U) ? 0U : ((y < 1744U) ? 1U : 2U);
        const uint8_t *r0 = raw + y * stride;
        const uint8_t *r1 = raw + (y + 1U) * stride;
        for (uint32_t x = 16U; x < 3872U; x += 8U) {
            uint32_t zx = (x < 1300U) ? 0U : ((x < 2584U) ? 1U : 2U);
            uint32_t zi = zy * 3U + zx;
            uint32_t bo = (x >> 1) * 3U;
            uint32_t p_r  = ((uint32_t)r0[bo] << 4) | (r0[bo + 1U] >> 4);
            uint32_t p_g0 = (((uint32_t)r0[bo + 1U] & 0x0fU) << 8) | r0[bo + 2U];
            uint32_t p_g1 = ((uint32_t)r1[bo] << 4) | (r1[bo + 1U] >> 4);
            uint32_t p_b  = (((uint32_t)r1[bo + 1U] & 0x0fU) << 8) | r1[bo + 2U];
            z_sum[zi][0] += p_r;  z_cnt[zi][0]++;
            z_sum[zi][1] += p_g0; z_cnt[zi][1]++;
            z_sum[zi][2] += p_g1; z_cnt[zi][2]++;
            z_sum[zi][3] += p_b;  z_cnt[zi][3]++;
            tot_sum += p_r + p_g0 + p_g1 + p_b;
            tot_sq  += (uint64_t)p_r * p_r + (uint64_t)p_g0 * p_g0 +
                       (uint64_t)p_g1 * p_g1 + (uint64_t)p_b * p_b;
            tot_n += 4U;
        }
    }
    /* Bottom optical-black rows 2616..2623 (cols 16..3872, stride 4) */
    for (uint32_t y = 2616U; y < 2624U; y += 2U) {
        const uint8_t *r0 = raw + y * stride;
        const uint8_t *r1 = raw + (y + 1U) * stride;
        for (uint32_t x = 16U; x < 3872U; x += 4U) {
            uint32_t bo = (x >> 1) * 3U;
            ob_sum[0] += ((uint32_t)r0[bo] << 4) | (r0[bo + 1U] >> 4);
            ob_sum[1] += (((uint32_t)r0[bo + 1U] & 0x0fU) << 8) | r0[bo + 2U];
            ob_sum[2] += ((uint32_t)r1[bo] << 4) | (r1[bo + 1U] >> 4);
            ob_sum[3] += (((uint32_t)r1[bo + 1U] & 0x0fU) << 8) | r1[bo + 2U];
            ob_cnt[0]++; ob_cnt[1]++; ob_cnt[2]++; ob_cnt[3]++;
        }
    }

    uint32_t mean_x10 = tot_n ? (uint32_t)((tot_sum * 10ULL) / tot_n) : 0U;
    uint32_t mean_adu = tot_n ? (uint32_t)(tot_sum / tot_n) : 0U;
    uint64_t var_num  = (tot_n && (tot_sq / tot_n) > (uint64_t)mean_adu * mean_adu)
                        ? ((tot_sq / tot_n) - (uint64_t)mean_adu * mean_adu) : 0ULL;
    /* Integer sqrt(var * 100) -> sigma_x10 */
    uint32_t v100 = (var_num > 40000000ULL) ? 40000000U : (uint32_t)(var_num * 100ULL);
    uint32_t sig_x10 = 0U, bit = 1U << 24;
    while (bit > v100) bit >>= 2;
    while (bit != 0U) {
        if (v100 >= sig_x10 + bit) { v100 -= sig_x10 + bit; sig_x10 = (sig_x10 >> 1) + bit; }
        else { sig_x10 >>= 1; }
        bit >>= 2;
    }
    /* Count sampled hot pixels (> mean + max(120, 6*sigma)) */
    uint32_t hot_th = mean_adu + ((sig_x10 * 6U / 10U > 120U) ? (sig_x10 * 6U / 10U) : 120U);
    uint32_t hot_cnt = 0U;
    for (uint32_t y = 16U; y < 2608U; y += 8U) {
        const uint8_t *r0 = raw + y * stride;
        for (uint32_t x = 16U; x < 3872U; x += 8U) {
            uint32_t bo = (x >> 1) * 3U;
            uint32_t p0 = ((uint32_t)r0[bo] << 4) | (r0[bo + 1U] >> 4);
            uint32_t p1 = (((uint32_t)r0[bo + 1U] & 0x0fU) << 8) | r0[bo + 2U];
            if (p0 > hot_th) hot_cnt++;
            if (p1 > hot_th) hot_cnt++;
        }
    }

    int temp_c = 0;
    void *ch = get_status_channel();
    if (ch) {
        struct { uint32_t vt; uint8_t d[4]; } tp;
        memset(&tp, 0, sizeof(tp));
        cpucom_temp_pkt_new(&tp);
        cpucom_status_get_pkt_s(ch, &tp);
        temp_c = (int)(int8_t)tp.d[0];
    }

    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)mean_x10); lua_setfield(L, -2, "mean_x10");
    lua_pushinteger(L, (lua_Integer)sig_x10);  lua_setfield(L, -2, "sigma_x10");
    lua_pushinteger(L, (lua_Integer)hot_cnt);  lua_setfield(L, -2, "hot_sampled");
    lua_pushinteger(L, temp_c);                lua_setfield(L, -2, "temp_c");
    lua_createtable(L, 4, 0);
    for (int c = 0; c < 4; c++) {
        uint32_t v = ob_cnt[c] ? (ob_sum[c] * 10U / ob_cnt[c]) : 0U;
        lua_pushinteger(L, (lua_Integer)v);
        lua_rawseti(L, -2, c + 1);
    }
    lua_setfield(L, -2, "bot_ob_x10");
    lua_createtable(L, 9, 0);
    for (int zi = 0; zi < 9; zi++) {
        lua_createtable(L, 4, 0);
        for (int c = 0; c < 4; c++) {
            uint32_t v = z_cnt[zi][c] ? (z_sum[zi][c] * 10U / z_cnt[zi][c]) : 0U;
            lua_pushinteger(L, (lua_Integer)v);
            lua_rawseti(L, -2, c + 1);
        }
        lua_rawseti(L, -2, zi + 1);
    }
    lua_setfield(L, -2, "zones_x10");
    return 1;
}

static int l_cam_body_id(lua_State *L) {
    char hex[9];
    k10d_body_id_hex(hex);
    lua_pushstring(L, hex);
    return 1;
}

static void push_dark_cal_info(lua_State *L) {
    k10d_dark_cal_info_t ci;
    k10d_lab_dark_cal_get_info(&ci);
    lua_newtable(L);
    lua_pushboolean(L, ci.valid != 0U);      lua_setfield(L, -2, "valid");
    lua_pushinteger(L, ci.version);          lua_setfield(L, -2, "version");
    lua_pushinteger(L, ci.iso_mask & 0x0fU); lua_setfield(L, -2, "iso_mask");
    lua_pushboolean(L, ci.valid != 0U);      lua_setfield(L, -2, "ob_anchored");
    lua_pushstring(L, ci.body_hex);          lua_setfield(L, -2, "body_id");
    lua_pushstring(L, ci.path);              lua_setfield(L, -2, "path");
    lua_pushinteger(L, ci.cal_iso);          lua_setfield(L, -2, "cal_iso");
    lua_pushinteger(L, ci.cal_temp_c);       lua_setfield(L, -2, "cal_temp_c");
    lua_pushinteger(L, ci.exp_ms);           lua_setfield(L, -2, "exp_ms");
    lua_pushinteger(L, ci.n_frames);         lua_setfield(L, -2, "n_frames");
    lua_pushinteger(L, ci.n_hot);            lua_setfield(L, -2, "n_hot");
    lua_pushinteger(L, ci.max_skew_x10);     lua_setfield(L, -2, "max_skew_x10");
}

static int l_cam_lab_apply_hw_ob(lua_State *L) {
    int en        = lua_toboolean(L, 1);
    uint8_t wb    = (uint8_t)luaL_optinteger(L, 2, 0);
    int8_t  ba    = (int8_t)luaL_optinteger(L, 3, 0);
    int8_t  gm    = (int8_t)luaL_optinteger(L, 4, 0);
    int32_t ped   = (int32_t)luaL_optinteger(L, 5, -1);
    int32_t tau   = (int32_t)luaL_optinteger(L, 6, -1);
    lua_pushboolean(L, k10d_lab_apply_hw_ob_b2y(en, wb, ba, gm, ped, tau) != 0);
    return 1;
}

static int l_cam_lab_run_ys_garrote(lua_State *L) {
    uint16_t iso    = (uint16_t)luaL_optinteger(L, 1, 1600);
    uint32_t shifts = (uint32_t)luaL_optinteger(L, 2, 2);
    int32_t  tau_ov = (int32_t)luaL_optinteger(L, 3, -1);
    lua_pushboolean(L, k10d_lab_run_ys_garrote_full(iso, shifts, tau_ov) != 0);
    return 1;
}

static int l_cam_lab_hw_hot_pixel_count(lua_State *L) {
    uint16_t thr = (uint16_t)luaL_optinteger(L, 1, 512);
    uint16_t cnt = 0U;
    int ok = k10d_lab_hw_hot_pixel_count(NULL, thr, &cnt);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, (lua_Integer)cnt);
    return 2;
}

static int l_cam_lab_hw_hot_pixel_scrub(lua_State *L) {
    uint32_t raw_len = 0U, scr_len = 0U;
    uint8_t *raw = k10d_prime_get_raw_buf_mut(&raw_len);
    uint8_t *scr = k10d_prime_get_ycbcr_scratch_buf(&scr_len);
    if (!raw || raw_len < 15492096U || !scr || scr_len < 15492096U) {
        lua_pushboolean(L, 0);
        return 1;
    }
    int ok = k10d_lab_hw_hot_pixel_scrub(raw, scr);
    if (ok) k10d_lab_fast_memcpy_u32(raw, scr, 15492096U);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_lab_hw_dark_sub(lua_State *L) {
    /* Hardware IMGP Engine C dark-frame subtraction: subtracts staged dark RAW (in USB stage buf)
     * from Pool 1 active RAW with optional Q7 scale (default 128 = 1.0x) in ~25 ms! */
    int16_t scale_q7 = (int16_t)luaL_optinteger(L, 1, 128);
    uint32_t stage_cap = 0U, scr_len = 0U, raw_len = 0U;
    const uint8_t *dark = k10d_prime_get_usb_stage_buf(&stage_cap);
    uint8_t *scr = k10d_prime_get_ycbcr_scratch_buf(&scr_len);
    uint8_t *raw = k10d_prime_get_raw_buf_mut(&raw_len);
    if (!dark || stage_cap < 15492096U || !scr || scr_len < 15492096U || !raw || raw_len < 15492096U) {
        lua_pushboolean(L, 0);
        return 1;
    }
    int ok = k10d_lab_hw_dark_subtract(dark, scale_q7, scr);
    if (ok) k10d_lab_fast_memcpy_u32(raw, scr, 15492096U);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static int l_cam_lab_hw_raw_blend(lua_State *L) {
    /* Hardware IMGP Engine C weighted RAW stack: (wa_q7 * active_raw + wb_q7 * staged_raw) >> 7 */
    int16_t wa_q7 = (int16_t)luaL_optinteger(L, 1, 64);
    int16_t wb_q7 = (int16_t)luaL_optinteger(L, 2, 64);
    uint32_t stage_cap = 0U, scr_len = 0U, raw_len = 0U;
    const uint8_t *raw_b = k10d_prime_get_usb_stage_buf(&stage_cap);
    uint8_t *scr = k10d_prime_get_ycbcr_scratch_buf(&scr_len);
    uint8_t *raw_a = k10d_prime_get_raw_buf_mut(&raw_len);
    if (!raw_b || stage_cap < 15492096U || !scr || scr_len < 15492096U || !raw_a || raw_len < 15492096U) {
        lua_pushboolean(L, 0);
        return 1;
    }
    int ok = k10d_lab_hw_raw_blend(raw_a, raw_b, wa_q7, wb_q7, scr);
    if (ok) k10d_lab_fast_memcpy_u32(raw_a, scr, 15492096U);
    lua_pushboolean(L, ok ? 1 : 0);
    return 1;
}

static void raw_put16(uint8_t *p, uint16_t v, int le) {
    if (le) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
    else    { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
}
static void raw_put32(uint8_t *p, uint32_t v, int le) {
    if (le) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24); }
    else    { p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v; }
}
static uint16_t raw_get16(const uint8_t *p, int le) {
    return le ? (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8))
              : (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}
static uint32_t raw_get32(const uint8_t *p, int le) {
    return le ? ((uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24))
              : (((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3]);
}
static void raw_ifd_ent(uint8_t *e, uint16_t tag, uint16_t typ, uint32_t cnt, uint32_t val, int le) {
    raw_put16(e, tag, le);
    raw_put16(e + 2U, typ, le);
    raw_put32(e + 4U, cnt, le);
    if (typ == 3U && cnt == 1U) { raw_put16(e + 8U, (uint16_t)val, le); raw_put16(e + 10U, 0U, le); }
    else raw_put32(e + 8U, val, le);
}

/* Lazy in-place TIFF/DNG/PEF IFD1 thumbnail embedder (power-loss safe, ZERO 15.5 MB rewrite!):
 * Appends the 640x480 hardware JPEG (~30 KB) at EOF first, then writes the 144-byte IFD1 into
 * the unused zero tail of the 1536-byte header (or at EOF) and atomically links IFD0->next_ifd. */
static int l_cam_lab_embed_raw_thumb(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    if (strlen(path) >= 48U) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2; }
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2; }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2; }

    k10d_sd_info_t sinfo;
    memset(&sinfo, 0, sizeof(sinfo));
    sd_file_info_new(&sinfo);
    int st = sdfs_locked_stat(sd_fs, path, &sinfo);
    uint32_t fsz = sinfo.file_size;
    sd_file_info_delete(&sinfo, 2U);
    if (st == 0 || fsz < 1536U) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2; }

    uint8_t *hdr = k10d_prime_get_hdr_scratch();
    if (!hdr) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2; }

    /* Open existing RAW in-place with mode 2 (O_RDWR, NO unlink, NO truncate!) */
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 2, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }
    if (k10d_sdfs_read(sd_fs, handle, hdr, 1536U) == 0) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }
    int le = -1;
    if (hdr[0] == 'M' && hdr[1] == 'M' && hdr[2] == 0x00U && hdr[3] == 0x2aU) le = 0;
    else if (hdr[0] == 'I' && hdr[1] == 'I' && hdr[2] == 0x2aU && hdr[3] == 0x00U) le = 1;
    if (le < 0) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }
    uint32_t ifd0_off = raw_get32(hdr + 4U, le);
    if (ifd0_off < 8U || ifd0_off + 2U >= 1536U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }
    uint16_t n_ifd0 = raw_get16(hdr + ifd0_off, le);
    uint32_t next_pos = ifd0_off + 2U + (uint32_t)n_ifd0 * 12U;
    if (next_pos + 4U > 1536U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }
    if (raw_get32(hdr + next_pos, le) != 0U) {
        /* Already has an IFD1 embedded preview — idempotent no-op! */
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 1); lua_pushinteger(L, 0); return 2;
    }

    const uint8_t *jpg = NULL;
    uint32_t jlen = 0U;
    if (!k10d_lab_build_raw_thumb_jpeg(&jpg, &jlen) || !jpg || jlen < 512U) {
        k10d_sdfs_close(sd_fs, handle);
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
    }

    /* Require >= jlen + 128 KB free on SD before touching original RAW (never hit card-full mid-append!) */
    {
        char drv[2] = { 'C', '\0' };
        uint32_t info[3] = { 0U, 0U, 0U }; /* [0]=cluster_bytes, [1]=total_clusters, [2]=free_clusters */
        if (!sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, info)) {
            k10d_sdfs_close(sd_fs, handle);
            lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
        }
        uint32_t ckb = info[0] >> 10;
        uint32_t free_kb = (ckb > 0U) ? (info[2] * ckb) : ((info[2] * info[0]) >> 10);
        uint32_t need_kb = ((jlen + 131072U + 1023U) >> 10);
        if (free_kb < need_kb || k10d_ui_abort_requested()) {
            k10d_sdfs_close(sd_fs, handle);
            lua_pushboolean(L, 0); lua_pushinteger(L, 0); return 2;
        }
    }

    /* Check if hdr[1376..1519] (144 B) is free zero space (always true for PentH4X 1536-B headers!) */
    int hdr_free = 1;
    if (next_pos + 4U > 1376U) {
        hdr_free = 0;
    } else {
        for (uint32_t i = 1376U; i < 1520U; i++) {
            if (hdr[i] != 0U) { hdr_free = 0; break; }
        }
    }

    uint32_t pad = fsz & 1U;
    uint32_t eof_aligned = fsz + pad;
    uint32_t ifd1_off = hdr_free ? 1376U : eof_aligned;
    uint32_t bps_off  = ifd1_off + 138U;
    uint32_t jpg_off  = hdr_free ? eof_aligned : (eof_aligned + 144U);
    uint32_t post_fsz = jpg_off + jlen;

    /* Save untouched original 1,536-B TIFF header into WAL journal buffer (hdr + 2048) before mutating hdr!
     * Layout (1,600 B): [0..3]="K10K", [4..7]=FNV1a(8..1599), [8..11]=orig_fsz, [12..15]=post_fsz,
     * [16..63]=path (<=47 chars + NUL), [64..1599]=original 1,536-B TIFF header. */
    uint8_t *wal = hdr + 2048U;
    memset(wal, 0, 64U);
    wal[0] = 'K'; wal[1] = '1'; wal[2] = '0'; wal[3] = 'K';
    raw_put32(wal + 8U, fsz, 0);
    raw_put32(wal + 12U, post_fsz, 0);
    snprintf((char *)(wal + 16U), 48U, "%s", path);
    memcpy(wal + 64U, hdr, 1536U);
    /* Simple FNV-1a 32-bit integrity check over sizes + path + original 1536-B header */
    uint32_t hchk = 2166136261U;
    for (uint32_t i = 8U; i < 1600U; i++) hchk = (hchk ^ wal[i]) * 16777619U;
    raw_put32(wal + 4U, hchk, 0);

    uint8_t *ifd_dst = hdr_free ? (hdr + 1376U) : (hdr + 1536U);
    memset(ifd_dst, 0, 144U);
    raw_put16(ifd_dst, 11U, le);
    uint8_t *e = ifd_dst + 2U;
    raw_ifd_ent(e, 0x00feU, 4U, 1U, 1U, le);       e += 12U; /* NewSubfileType = reduced-res preview */
    raw_ifd_ent(e, 0x0100U, 4U, 1U, 640U, le);     e += 12U; /* ImageWidth */
    raw_ifd_ent(e, 0x0101U, 4U, 1U, 480U, le);     e += 12U; /* ImageLength */
    raw_ifd_ent(e, 0x0102U, 3U, 3U, bps_off, le);  e += 12U; /* BitsPerSample = 8,8,8 */
    raw_ifd_ent(e, 0x0103U, 3U, 1U, 6U, le);       e += 12U; /* Compression = JPEG (EXIF/PEF) */
    raw_ifd_ent(e, 0x0106U, 3U, 1U, 6U, le);       e += 12U; /* Photometric = YCbCr */
    raw_ifd_ent(e, 0x0115U, 3U, 1U, 3U, le);       e += 12U; /* SamplesPerPixel = 3 */
    raw_ifd_ent(e, 0x011cU, 3U, 1U, 1U, le);       e += 12U; /* PlanarConfiguration = Chunky */
    raw_ifd_ent(e, 0x0201U, 4U, 1U, jpg_off, le);  e += 12U; /* JPEGInterchangeFormat */
    raw_ifd_ent(e, 0x0202U, 4U, 1U, jlen, le);     e += 12U; /* JPEGInterchangeFormatLength */
    /* YCbCrSubSampling = 2,2 (4:2:0) packed as two 16-bit values in the 4-byte value field */
    raw_put16(e, 0x0212U, le); raw_put16(e + 2U, 3U, le); raw_put32(e + 4U, 2U, le);
    raw_put16(e + 8U, 2U, le); raw_put16(e + 10U, 2U, le); e += 12U;
    raw_put32(e, 0U, le); /* next IFD = 0 */
    raw_put16(ifd_dst + 138U, 8U, le);
    raw_put16(ifd_dst + 140U, 8U, le);
    raw_put16(ifd_dst + 142U, 8U, le);

    /* Power-loss-safe two-phase FAT commit + WAL header journal:
     * Phase 1: append [pad + optional IFD1 + JPEG] at EOF and CLOSE handle so FAT chain &
     *          directory size are flushed to SD while IFD0->next_ifd is still 0 (original valid!).
     * Phase 1.5: commit 1,600-B WAL backup of original header -> C:\PENTH4X\THMJRN.BIN!
     * Phase 2: reopen mode=2 (O_RDWR, zero cluster allocation), link IFD0->next_ifd, close,
     *          then unlink THMJRN.BIN! */
    set_sd_activity_led(1);
    int ok = 1;
    if (sdfs_locked_seek(sd_fs, handle, fsz, 0U) == 0U) ok = 0;
    if (ok && pad) {
        uint8_t zero = 0U;
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)&zero, 1U) == 0U) ok = 0;
    }
    if (ok && !hdr_free) {
        if (sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)ifd_dst, 144U) == 0U) ok = 0;
    }
    if (ok && sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)jpg, jlen) == 0U) ok = 0;
    k10d_sdfs_close(sd_fs, handle); /* FAT commit barrier! */

    static const char k_wal_dir[]  = "C:\\PENTH4X";
    static const char k_wal_path[] = "C:\\PENTH4X\\THMJRN.BIN";
    if (ok && !k10d_ui_abort_requested()) {
        char wdir[16], wpath[32];
        snprintf(wdir, sizeof(wdir), "%s", k_wal_dir);
        snprintf(wpath, sizeof(wpath), "%s", k_wal_path);
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)wdir);
        if (!k10d_sdfs_write_buf(wpath, wal, 1600U)) {
            ok = 0;
        } else {
            uint32_t h2 = 0U;
            if (k10d_sdfs_open(sd_fs, path, 2, &h2) == 0) {
                ok = 0;
            } else {
                raw_put32(hdr + next_pos, ifd1_off, le);
                if (hdr_free) {
                    if (sdfs_locked_seek(sd_fs, h2, 0U, 0U) == 0U ||
                        sdfs_locked_write(sd_fs, h2, (uint32_t)(uintptr_t)hdr, 1536U) == 0U) ok = 0;
                } else {
                    if (sdfs_locked_seek(sd_fs, h2, next_pos, 0U) == 0U ||
                        sdfs_locked_write(sd_fs, h2, (uint32_t)(uintptr_t)(hdr + next_pos), 4U) == 0U) ok = 0;
                }
                k10d_sdfs_close(sd_fs, h2);
            }
            if (ok) (void)sdfs_locked_remove(sd_fs, wpath);
        }
    } else {
        ok = 0;
    }
    set_sd_activity_led(0);
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushinteger(L, ok ? (lua_Integer)jlen : 0);
    return 2;
}

/* Boot-time recovery for C:\PENTH4X\THMJRN.BIN ('K10K'): if a power cut ever tore sector 0 during
 * Phase 2 of lab_embed_raw_thumb(), restores the untouched original 1,536-byte TIFF header ONLY if
 * magic+FNV1a match AND target file's current size equals the journal's post_fsz! */
static int l_cam_lab_recover_raw_journal(lua_State *L) {
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); return 1; }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) { lua_pushboolean(L, 0); return 1; }
    uint8_t *hdr = k10d_prime_get_hdr_scratch();
    if (!hdr) { lua_pushboolean(L, 0); return 1; }
    char wpath[32];
    snprintf(wpath, sizeof(wpath), "C:\\PENTH4X\\THMJRN.BIN");
    uint32_t wh = 0U;
    if (k10d_sdfs_open(sd_fs, wpath, 1, &wh) == 0) { lua_pushboolean(L, 0); return 1; }
    uint8_t *wal = hdr + 2048U;
    int rok = k10d_sdfs_read(sd_fs, wh, wal, 1600U);
    k10d_sdfs_close(sd_fs, wh);
    if (!rok || wal[0] != 'K' || wal[1] != '1' || wal[2] != '0' || wal[3] != 'K') {
        (void)sdfs_locked_remove(sd_fs, wpath);
        lua_pushboolean(L, 0); return 1;
    }
    uint32_t expect   = raw_get32(wal + 4U, 0);
    uint32_t post_fsz = raw_get32(wal + 12U, 0);
    uint32_t hchk = 2166136261U;
    for (uint32_t i = 8U; i < 1600U; i++) hchk = (hchk ^ wal[i]) * 16777619U;
    wal[63] = '\0';
    const char *tpath = (const char *)(wal + 16U);
    int restored = 0;
    if (hchk == expect && tpath[0] != '\0' && post_fsz > 1536U) {
        k10d_sd_info_t sinfo;
        memset(&sinfo, 0, sizeof(sinfo));
        sd_file_info_new(&sinfo);
        int st = sdfs_locked_stat(sd_fs, tpath, &sinfo);
        uint32_t cur_sz = sinfo.file_size;
        sd_file_info_delete(&sinfo, 2U);
        if (st != 0 && cur_sz == post_fsz) {
            uint32_t th = 0U;
            if (k10d_sdfs_open(sd_fs, tpath, 2, &th) != 0) {
                if (sdfs_locked_seek(sd_fs, th, 0U, 0U) != 0U &&
                    sdfs_locked_write(sd_fs, th, (uint32_t)(uintptr_t)(wal + 64U), 1536U) != 0U) {
                    restored = 1;
                }
                k10d_sdfs_close(sd_fs, th);
            }
        }
    }
    (void)sdfs_locked_remove(sd_fs, wpath);
    lua_pushboolean(L, restored);
    return 1;
}

static int l_cam_lab_save_raw_thumb(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        return 2;
    }
    ensure_sd_mounted(sd_fs);
    if (sd_is_write_protected(sd_fs)) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        return 2;
    }
    const uint8_t *jpg = NULL;
    uint32_t jlen = 0U;
    if (!k10d_lab_build_raw_thumb_jpeg(&jpg, &jlen) || !jpg || jlen < 512U) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        return 2;
    }
    char pdir[64];
    size_t plen = strlen(path);
    if (plen < sizeof(pdir)) {
        memcpy(pdir, path, plen + 1U);
        for (size_t i = 3U; i < plen; i++) {
            if (pdir[i] == '\\' || pdir[i] == '/') {
                char sv = pdir[i];
                pdir[i] = '\0';
                sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)pdir);
                pdir[i] = sv;
            }
        }
        (void)sdfs_locked_remove(sd_fs, pdir);
    }
    uint32_t handle = 0U;
    if (k10d_sdfs_open(sd_fs, path, 0, &handle) == 0) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0);
        return 2;
    }
    set_sd_activity_led(1);
    uint32_t ok = sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)jpg, jlen);
    k10d_sdfs_close(sd_fs, handle);
    set_sd_activity_led(0);
    lua_pushboolean(L, ok != 0U);
    lua_pushinteger(L, ok ? (lua_Integer)jlen : 0);
    return 2;
}

static int l_cam_dark_cal_info(lua_State *L) {
    push_dark_cal_info(L);
    return 1;
}

static int rk_hex_nibble(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
}

static int l_cam_ram_kernel_load(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "SDFS unavailable"); return 4; }
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, "C")) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "No SD card"); return 4; }
    k10d_sd_info_t info;
    memset(&info, 0, sizeof(info));
    sd_file_info_new(&info);
    int st = sdfs_locked_stat(sd_fs, path, &info);
    uint32_t fsz = info.file_size;
    sd_file_info_delete(&info, 2U);
    if (st == 0 || fsz < 2U || fsz > K10D_RAM_KERNEL_MAX_BYTES) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, (lua_Integer)fsz);
        lua_pushstring(L, "Kernel file missing or size out of 2..65536 range");
        return 4;
    }
    uint32_t fh = 0U;
    if (k10d_sdfs_open(sd_fs, path, 1, &fh) == 0U) {
        lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "Open failed"); return 4;
    }
    uint8_t *buf = (uint8_t *)malloc(fsz);
    if (!buf) { k10d_sdfs_close(sd_fs, fh); lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "OOM"); return 4; }
    int rok = k10d_sdfs_read(sd_fs, fh, buf, fsz);
    k10d_sdfs_close(sd_fs, fh);
    if (!rok) { free(buf); lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "Read failed"); return 4; }
    const char *err = NULL;
    int ok = k10d_ram_kernel_load_buf(buf, fsz, &err);
    free(buf);
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_addr());
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_size());
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 4;
}

static int l_cam_ram_kernel_load_hex(lua_State *L) {
    size_t slen = 0;
    const char *s = luaL_checklstring(L, 1, &slen);
    uint8_t *buf = (uint8_t *)malloc((slen / 2U) + 4U);
    if (!buf) { lua_pushboolean(L, 0); lua_pushinteger(L, 0); lua_pushinteger(L, 0); lua_pushstring(L, "OOM"); return 4; }
    uint32_t n = 0U;
    int hi = -1;
    for (size_t i = 0; i < slen; i++) {
        int v = rk_hex_nibble(s[i]);
        if (v < 0) continue;
        if (hi < 0) {
            hi = v;
        } else {
            if (n < K10D_RAM_KERNEL_MAX_BYTES) buf[n++] = (uint8_t)((hi << 4) | v);
            hi = -1;
        }
    }
    const char *err = NULL;
    int ok = k10d_ram_kernel_load_buf(buf, n, &err);
    free(buf);
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_addr());
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_size());
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 4;
}

static int l_cam_ram_kernel_call(lua_State *L) {
    int32_t a0 = (int32_t)luaL_optinteger(L, 1, 0);
    int32_t a1 = (int32_t)luaL_optinteger(L, 2, 0);
    int32_t a2 = (int32_t)luaL_optinteger(L, 3, 0);
    int32_t a3 = (int32_t)luaL_optinteger(L, 4, 0);
    int32_t ret = 0;
    uint32_t ms = 0U;
    const char *err = NULL;
    int ok = k10d_ram_kernel_call(a0, a1, a2, a3, &ret, &ms, &err);
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)ret);
    lua_pushinteger(L, (lua_Integer)ms);
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 4;
}

static int l_cam_ram_kernel_regs(lua_State *L) {
    const int32_t *regs = k10d_ram_kernel_regs();
    lua_newtable(L);
    for (uint32_t i = 0U; i < K10D_RAM_KERNEL_OUT_REGS; i++) {
        lua_pushinteger(L, (lua_Integer)regs[i]);
        lua_rawseti(L, -2, (lua_Integer)(i + 1U));
    }
    return 1;
}

static int l_cam_ram_kernel_info(lua_State *L) {
    lua_newtable(L);
    lua_pushboolean(L, k10d_ram_kernel_is_loaded()); lua_setfield(L, -2, "loaded");
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_addr()); lua_setfield(L, -2, "addr");
    lua_pushinteger(L, (lua_Integer)k10d_ram_kernel_size()); lua_setfield(L, -2, "size");
    lua_pushinteger(L, (lua_Integer)K10D_RAM_KERNEL_API_VER); lua_setfield(L, -2, "api_ver");
    return 1;
}

static int l_cam_dark_cal_load(lua_State *L) {
    char path[40];
    k10d_lab_dark_cal_get_path(path);
    void *sd_fs = get_sdfs();
    if (!sd_fs) { lua_pushboolean(L, 0); lua_pushstring(L, "SDFS unavailable"); return 2; }
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, "C")) { lua_pushboolean(L, 0); lua_pushstring(L, "No SD card"); return 2; }
    k10d_sd_info_t info;
    memset(&info, 0, sizeof(info));
    sd_file_info_new(&info);
    int st = sdfs_locked_stat(sd_fs, path, &info);
    uint32_t fsz = info.file_size;
    sd_file_info_delete(&info, 2U);
    if (st == 0 || fsz < sizeof(k10d_dark_cal_v2_hdr_t) || fsz > 32768U) {
        lua_pushboolean(L, 0); lua_pushstring(L, "No calibration file for this body"); return 2;
    }
    uint32_t fh = 0U;
    if (k10d_sdfs_open(sd_fs, path, 1, &fh) == 0U) {
        lua_pushboolean(L, 0); lua_pushstring(L, "Open failed"); return 2;
    }
    uint8_t *buf = (uint8_t *)malloc(fsz);
    if (!buf) { k10d_sdfs_close(sd_fs, fh); lua_pushboolean(L, 0); lua_pushstring(L, "OOM"); return 2; }
    int rok = k10d_sdfs_read(sd_fs, fh, buf, fsz);
    k10d_sdfs_close(sd_fs, fh);
    if (!rok) { free(buf); lua_pushboolean(L, 0); lua_pushstring(L, "Read failed"); return 2; }
    const char *err = NULL;
    int ok = k10d_lab_dark_cal_set_blob(buf, (size_t)fsz, &err);
    free(buf);
    lua_pushboolean(L, ok);
    if (ok) { push_dark_cal_info(L); return 2; }
    lua_pushstring(L, err ? err : "Invalid calibration");
    return 2;
}

static int l_cam_calibrate_dark(lua_State *L) {
    uint16_t iso     = (uint16_t)luaL_optinteger(L, 1, 0); /* 0 = full 4-ISO KDC2 sweep (1600/3200/6400/12800) */
    uint8_t  frames  = (uint8_t)luaL_optinteger(L, 2, 4);
    uint16_t exp_ms  = (uint16_t)luaL_optinteger(L, 3, 50);
    int16_t temp_c = 0;
    void *ch = get_status_channel();
    if (ch) {
        struct { uint32_t vt; uint8_t d[4]; } tp;
        memset(&tp, 0, sizeof(tp));
        cpucom_temp_pkt_new(&tp);
        cpucom_status_get_pkt_s(ch, &tp);
        temp_c = (int16_t)(int8_t)tp.d[0];
    }
    const char *err = NULL;
    k10d_ui_op_keepalive(90000U);
    if (!k10d_lab_calibrate_dark_stack(iso, frames, exp_ms, temp_c, &err)) {
        k10d_ui_op_keepalive(0U);
        lua_pushboolean(L, 0);
        lua_pushstring(L, err ? err : "Calibration failed");
        return 2;
    }
    k10d_ui_op_keepalive(60000U);
    /* Save C:\PENTH4X\CAL\<8HEX>.BIN to SD if mounted & writable */
    size_t blob_cap = sizeof(k10d_dark_cal_v2_hdr_t) + K10D_DARK_CAL_MAX_HOT * sizeof(uint32_t);
    uint8_t *blob = (uint8_t *)malloc(blob_cap);
    size_t blob_len = 0U;
    int saved = 0;
    if (blob && k10d_lab_dark_cal_export_blob(blob, blob_cap, &blob_len)) {
        void *sd_fs = get_sdfs();
        if (sd_fs) {
            ensure_sd_mounted(sd_fs);
            if (sdfs_locked_is_mounted(sd_fs, "C") && !sd_is_write_protected(sd_fs)) {
                char path[40];
                k10d_lab_dark_cal_get_path(path);
                char d1[16] = "C:\\PENTH4X";
                char d2[24] = "C:\\PENTH4X\\CAL";
                sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d1);
                sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d2);
                (void)sdfs_locked_remove(sd_fs, path);
                uint32_t fh = 0U;
                if (k10d_sdfs_open(sd_fs, path, 0, &fh) != 0U) {
                    set_sd_activity_led(1);
                    saved = (sdfs_locked_write(sd_fs, fh, (uint32_t)(uintptr_t)blob, (uint32_t)blob_len) != 0U);
                    k10d_sdfs_close(sd_fs, fh);
                    set_sd_activity_led(0);
                }
            }
        }
    }
    if (blob) free(blob);
    lua_pushboolean(L, 1);
    push_dark_cal_info(L);
    lua_pushboolean(L, saved);
    return 3;
}

static int l_cam_shooting_status(lua_State *L) {
    k10d_shooting_status_t st;
    k10d_shooting_get_status(&st);
    char hist[96];
    int pos = 0;
    uint32_t cnt = st.ccd_ev_count;
    uint32_t n = (cnt < 8U) ? cnt : 8U;
    uint32_t start = (cnt >= 8U) ? (cnt - 8U) : 0U;
    hist[0] = '\0';
    for (uint32_t i = 0U; i < n; i++) {
        uint32_t ev = st.ccd_ev_hist[(start + i) & 7U];
        pos += snprintf(hist + pos, sizeof(hist) - (size_t)pos, "%s%lX",
                        i ? "," : "", (unsigned long)ev);
        if ((size_t)pos >= sizeof(hist) - 1U) break;
    }
    lua_newtable(L);
    lua_pushboolean(L, st.shooting_active); lua_setfield(L, -2, "shooting");
    lua_pushboolean(L, st.ccd_inited);      lua_setfield(L, -2, "ccd_inited");
    lua_pushboolean(L, st.ccd_armed);       lua_setfield(L, -2, "ccd_armed");
    lua_pushboolean(L, st.ccd_busy);        lua_setfield(L, -2, "ccd_busy");
    lua_pushboolean(L, ((*(volatile uint8_t *)(uintptr_t)0x50000106U) & 0x80U) != 0U);
    lua_setfield(L, -2, "busy_pin");
    lua_pushinteger(L, st.ccd_frame_seq);   lua_setfield(L, -2, "ccd_seq");
    lua_pushinteger(L, st.dark_frame_seq);  lua_setfield(L, -2, "dark_seq");
    lua_pushinteger(L, st.ccd_aborts);      lua_setfield(L, -2, "ccd_aborts");
    lua_pushinteger(L, st.ccd_suspends);    lua_setfield(L, -2, "ccd_suspends");
    lua_pushinteger(L, st.ccd_last_ev);     lua_setfield(L, -2, "ccd_last_ev");
    lua_pushinteger(L, st.ccd_ev_count);    lua_setfield(L, -2, "ccd_ev_count");
    lua_pushstring(L, hist);                lua_setfield(L, -2, "ccd_ev_hist");
    lua_pushinteger(L, st.ccd_buf_addr);    lua_setfield(L, -2, "ccd_buf");
    lua_pushinteger(L, st.last_afe_gain);   lua_setfield(L, -2, "afe_gain");
    lua_pushinteger(L, st.last_dig_gain);   lua_setfield(L, -2, "dig_gain");
    lua_pushinteger(L, st.last_iso_req);    lua_setfield(L, -2, "iso_req");
    lua_pushinteger(L, st.rem_shots);       lua_setfield(L, -2, "rem_shots");
    lua_pushinteger(L, st.mode_code);       lua_setfield(L, -2, "mode_code");
    return 1;
}

static int l_cam_shooting_set_field14(lua_State *L) {
    int on = lua_toboolean(L, 1);
    lua_pushboolean(L, k10d_shooting_set_field14(on));
    return 1;
}

/* ---- Opt-in NuCORE NDX-2240 AFE & PRIME CCD-IF Lab Lua Bindings ---- */
static int l_cam_afe_gains(lua_State *L) {
    if (lua_gettop(L) == 0 || lua_isnil(L, 1)) {
        k10d_afe_lab_set_gains(0, 0U, 0U, 0U, 0U, 0, 0U);
        lua_pushboolean(L, 1);
        return 1;
    }
    uint32_t r  = (uint32_t)luaL_checkinteger(L, 1);
    uint32_t gr = (uint32_t)luaL_optinteger(L, 2, (lua_Integer)r);
    uint32_t gb = (uint32_t)luaL_optinteger(L, 3, (lua_Integer)gr);
    uint32_t b  = (uint32_t)luaL_optinteger(L, 4, (lua_Integer)r);
    int tier_en = !lua_isnoneornil(L, 5);
    uint8_t tier = tier_en ? (uint8_t)luaL_checkinteger(L, 5) : 0U;
    k10d_afe_lab_set_gains(1, r, gr, gb, b, tier_en, tier);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_afe_dig_gains(lua_State *L) {
    if (lua_gettop(L) == 0 || lua_isnil(L, 1)) {
        k10d_afe_lab_set_dig_gains(0, 0U, 0U, 0U, 0U);
        lua_pushboolean(L, 1);
        return 1;
    }
    uint32_t r  = (uint32_t)luaL_checkinteger(L, 1);
    uint32_t gr = (uint32_t)luaL_optinteger(L, 2, (lua_Integer)r);
    uint32_t gb = (uint32_t)luaL_optinteger(L, 3, (lua_Integer)gr);
    uint32_t b  = (uint32_t)luaL_optinteger(L, 4, (lua_Integer)r);
    k10d_afe_lab_set_dig_gains(1, r, gr, gb, b);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_ccd_pack(lua_State *L) {
    if (lua_gettop(L) == 0 || lua_isnil(L, 1)) {
        k10d_afe_lab_set_ccd_pack(0, 0U, 0, 0U);
        lua_pushboolean(L, 1);
        return 1;
    }
    uint8_t b32 = (uint8_t)luaL_checkinteger(L, 1);
    int en98    = !lua_isnoneornil(L, 2);
    uint8_t b98 = en98 ? (uint8_t)luaL_checkinteger(L, 2) : 0U;
    k10d_afe_lab_set_ccd_pack(1, b32, en98, b98);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_afe_spi_read(lua_State *L) {
    uint16_t reg = (uint16_t)luaL_checkinteger(L, 1);
    int ch = (int)luaL_optinteger(L, 2, 1);
    uint16_t val = 0U;
    if (!k10d_afe_lab_spi_read(reg, ch, &val)) {
        lua_pushnil(L);
        lua_pushstring(L, "AFE not initialized yet");
        return 2;
    }
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_afe_spi_write(lua_State *L) {
    uint16_t reg = (uint16_t)luaL_checkinteger(L, 1);
    uint16_t v0  = (uint16_t)luaL_checkinteger(L, 2);
    uint16_t v1  = (uint16_t)luaL_optinteger(L, 3, (lua_Integer)v0);
    if (!k10d_afe_lab_spi_write(reg, v0, v1)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "AFE not initialized yet");
        return 2;
    }
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_afe_spi_patch(lua_State *L) {
    if (lua_gettop(L) == 0 || lua_isnil(L, 1)) {
        k10d_afe_lab_clear_spi_patches();
        lua_pushboolean(L, 1);
        return 1;
    }
    int idx      = (int)luaL_checkinteger(L, 1) - 1;
    uint16_t reg = (uint16_t)luaL_checkinteger(L, 2);
    uint16_t v0  = (uint16_t)luaL_checkinteger(L, 3);
    uint16_t v1  = (uint16_t)luaL_optinteger(L, 4, (lua_Integer)v0);
    uint8_t mask = (uint8_t)luaL_optinteger(L, 5, 3);
    k10d_afe_lab_set_spi_patch(idx, mask, reg, v0, v1);
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_afe_spi_log(lua_State *L) {
    if (!lua_isnoneornil(L, 1)) {
        k10d_afe_lab_set_spi_log(lua_toboolean(L, 1));
    }
    const k10d_afe_lab_t *lab = k10d_afe_lab_get();
    lua_createtable(L, (int)lab->spi_log_count, 0);
    for (uint16_t i = 0; i < lab->spi_log_count; i++) {
        lua_createtable(L, 3, 0);
        lua_pushinteger(L, lab->spi_log[i].reg); lua_rawseti(L, -2, 1);
        lua_pushinteger(L, lab->spi_log[i].v0);  lua_rawseti(L, -2, 2);
        lua_pushinteger(L, lab->spi_log[i].v1);  lua_rawseti(L, -2, 3);
        lua_rawseti(L, -2, (lua_Integer)(i + 1U));
    }
    return 1;
}

static int l_cam_afe_info(lua_State *L) {
    const k10d_afe_lab_t *lab = k10d_afe_lab_get();
    const uint8_t *afe = (const uint8_t *)lab->afe_ctrl_ptr;
    lua_createtable(L, 0, 16);
    lua_pushinteger(L, (lua_Integer)(uintptr_t)lab->afe_ctrl_ptr); lua_setfield(L, -2, "ptr");
    lua_pushinteger(L, afe ? (lua_Integer)afe[0xbc] : -1);         lua_setfield(L, -2, "rev");
    lua_pushinteger(L, afe ? (lua_Integer)afe[0xbd] : -1);         lua_setfield(L, -2, "rev2");
    lua_pushinteger(L, (lua_Integer)lab->last_tier);               lua_setfield(L, -2, "tier");
    lua_pushinteger(L, (lua_Integer)lab->last_pga_f0[0]);          lua_setfield(L, -2, "pga_f0_0");
    lua_pushinteger(L, (lua_Integer)lab->last_pga_f0[1]);          lua_setfield(L, -2, "pga_f0_1");
    lua_pushinteger(L, (lua_Integer)lab->last_pga_f1[0]);          lua_setfield(L, -2, "pga_f1_0");
    lua_pushinteger(L, (lua_Integer)lab->last_pga_f1[1]);          lua_setfield(L, -2, "pga_f1_1");
    lua_pushinteger(L, (lua_Integer)lab->last_cap_gains[0]);       lua_setfield(L, -2, "g_r");
    lua_pushinteger(L, (lua_Integer)lab->last_cap_gains[1]);       lua_setfield(L, -2, "g_gr");
    lua_pushinteger(L, (lua_Integer)lab->last_cap_gains[2]);       lua_setfield(L, -2, "g_gb");
    lua_pushinteger(L, (lua_Integer)lab->last_cap_gains[3]);       lua_setfield(L, -2, "g_b");
    lua_pushinteger(L, (lua_Integer)lab->last_c240);               lua_setfield(L, -2, "c240");
    lua_pushinteger(L, (lua_Integer)lab->last_c340);               lua_setfield(L, -2, "c340");
    lua_pushinteger(L, (lua_Integer)lab->last_fe04);               lua_setfield(L, -2, "fe04");
    lua_pushinteger(L, (lua_Integer)lab->last_fe318a);             lua_setfield(L, -2, "fe318a");
    lua_pushboolean(L, lab->afe_gain_ov_en != 0U);                 lua_setfield(L, -2, "ov_gain");
    lua_pushboolean(L, lab->ccd_pack_ov_en != 0U);                 lua_setfield(L, -2, "ov_pack");
    lua_pushinteger(L, (lua_Integer)lab->ccd_pack_bits32);         lua_setfield(L, -2, "pack32");
    lua_pushinteger(L, (lua_Integer)lab->spi_log_count);           lua_setfield(L, -2, "spi_log_n");
    return 1;
}

/* ---- Electronic-Shutter Live View Lua API (reversible 0x80/0x8a/0x8c/0x81 + Layer A) ---- */
static int l_cam_lv_open(lua_State *L) {
    const char *err = NULL;
    int ok = k10d_liveview_open(&err);
    lua_pushboolean(L, ok);
    if (err) lua_pushstring(L, err); else lua_pushnil(L);
    return 2;
}

static int l_cam_lv_close(lua_State *L) {
    int ok = k10d_liveview_close();
    lua_pushboolean(L, ok);
    return 1;
}

static int l_cam_lv_status(lua_State *L) {
    lua_createtable(L, 0, 4);
    lua_pushboolean(L, k10d_liveview_is_open());
    lua_setfield(L, -2, "open");
    lua_pushinteger(L, (lua_Integer)k10d_liveview_open_sec());
    lua_setfield(L, -2, "open_sec");
    lua_pushinteger(L, (lua_Integer)k10d_liveview_idle_sec());
    lua_setfield(L, -2, "idle_sec");
    return 1;
}

static int l_cam_lv_touch(lua_State *L) {
    (void)L;
    k10d_liveview_touch();
    return 0;
}

static int l_cam_prime_norm_f1(lua_State *L) {
    uint32_t ratio_x100 = 100U;
    k10d_ui_op_begin("norm_f1", 3000U);
    int applied = k10d_prime_normalize_field1_raw(&ratio_x100);
    k10d_ui_op_end();
    lua_pushboolean(L, applied);
    lua_pushinteger(L, (lua_Integer)ratio_x100);
    return 2;
}

static int l_cam_lv_frame(lua_State *L) {
    uint32_t iso     = (uint32_t)luaL_optinteger(L, 1, 200);
    uint32_t exp_ms  = (uint32_t)luaL_optinteger(L, 2, 15);
    int      mode    = (int)luaL_optinteger(L, 3, 2);   /* 0=COLOR, 1=MONO+PEAK, 2=COLOR+PEAK */
    int      zoom    = (int)luaL_optinteger(L, 4, 0);   /* 0=Fit, 1=1:1 Focus Loupe */
    int      pan_x   = (int)luaL_optinteger(L, 5, 0);
    int      pan_y   = (int)luaL_optinteger(L, 6, 0);
    int      gain_ev = (int)luaL_optinteger(L, 7, 0);

    if (k10d_liveview_check_watchdog(120U, 45U)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "timeout");
        return 2;
    }
    int temp_c = 0, temp_dc = 0, temp_ok = 0;
    if (k10d_liveview_poll_temp(&temp_c, &temp_dc, &temp_ok)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "overheat");
        return 2;
    }
    if (!k10d_liveview_is_open()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "closed");
        return 2;
    }
    /* MONO+PEAK Fit view uses silicon-verified 2-word 2x-binned 480-line TG + PRIME fast mode
     * (~208ms cap + 22ms Pass-0 deint + 320x214 crisp mono render); Color modes and 1:1 Focus Loupe
     * automatically switch back to native 976-line full resolution (<0.2ms)! */
    (void)k10d_lv_fast_tg_set((!zoom && mode == 1) ? 480U : 976U);
    uint32_t t0 = k10d_uptime_ms_low();
    if (!k10d_shooting_capture_dark(iso, exp_ms)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "capture_failed");
        return 2;
    }
    uint32_t cap_ms = k10d_uptime_ms_low() - t0;
    /* Instant button responsiveness: if user is pressing BKT/MENU/OK/INFO/PLAY/Power-Off
     * right as CCD readout finishes, skip rendering this frame so input dispatches immediately! */
    {
        void *st_ch = get_status_channel();
        k10d_btn_pkt_t bp;
        memset(&bp, 0, sizeof(bp));
        cpucom_button_status_new(&bp);
        k10d_read_pkt_a_live(st_ch, &bp);
        int any_key = ((bp.data[0] & 0x04U) != 0U) ||      /* Power-Off */
                      ((bp.data[0] & 0x02U) == 0U) ||      /* Shutter Full-Press */
                      ((bp.data[4] & 0x80U) == 0U) ||      /* BKT */
                      ((bp.data[5] & 0x01U) == 0U) ||      /* RAW */
                      ((bp.data[3] & 0x90U) != 0x90U) ||   /* MENU or OK */
                      ((bp.data[2] & 0x30U) != 0x30U);     /* INFO or PLAY */
        if (any_key) {
            lua_pushboolean(L, 1);
            lua_createtable(L, 0, 2);
            lua_pushboolean(L, 1); lua_setfield(L, -2, "skipped");
            lua_pushinteger(L, (lua_Integer)cap_ms); lua_setfield(L, -2, "cap_ms");
            return 2;
        }
    }
    k10d_lv_stats_t st;
    memset(&st, 0, sizeof(st));
    if (!k10d_liveview_render_raw(mode, zoom, pan_x, pan_y, gain_ev, &st)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "render_failed");
        return 2;
    }
    uint32_t total_ms = k10d_uptime_ms_low() - t0;
    lua_pushboolean(L, 1);
    lua_createtable(L, 0, 12);
    lua_pushinteger(L, (lua_Integer)st.f1_ratio_x100); lua_setfield(L, -2, "f1_x100");
    lua_pushinteger(L, (lua_Integer)st.gain_x100);     lua_setfield(L, -2, "gain_x100");
    lua_pushinteger(L, (lua_Integer)st.mean_gr);       lua_setfield(L, -2, "mean_gr");
    lua_pushinteger(L, (lua_Integer)st.sharp_score);   lua_setfield(L, -2, "sharp");
    lua_pushinteger(L, (lua_Integer)cap_ms);           lua_setfield(L, -2, "cap_ms");
    lua_pushinteger(L, (lua_Integer)st.render_ms);     lua_setfield(L, -2, "render_ms");
    lua_pushinteger(L, (lua_Integer)total_ms);         lua_setfield(L, -2, "total_ms");
    lua_pushinteger(L, (lua_Integer)temp_c);           lua_setfield(L, -2, "temp_c");
    lua_pushinteger(L, (lua_Integer)temp_dc);          lua_setfield(L, -2, "temp_dc");
    lua_pushboolean(L, temp_ok);                       lua_setfield(L, -2, "temp_ok");
    lua_pushinteger(L, (lua_Integer)k10d_liveview_open_sec()); lua_setfield(L, -2, "open_sec");
    lua_createtable(L, 16, 0);
    for (int i = 0; i < 16; i++) {
        lua_pushinteger(L, (lua_Integer)st.hist16[i]);
        lua_rawseti(L, -2, i + 1);
    }
    lua_setfield(L, -2, "hist");
    return 2;
}

static int l_cam_lv_fast_tg(lua_State *L) {
    if (lua_isnoneornil(L, 1)) {
        lua_pushinteger(L, (lua_Integer)k10d_lv_fast_lines());
        return 1;
    }
    uint16_t lines = (uint16_t)luaL_checkinteger(L, 1);
    int ok = k10d_lv_fast_tg_set(lines);
    lua_pushboolean(L, ok);
    lua_pushinteger(L, (lua_Integer)k10d_lv_fast_lines());
    return 2;
}

static int l_cam_cap_diag(lua_State *L) {
    char buf[256];
    k10d_prime_format_cap_diag(buf, sizeof(buf));
    lua_pushstring(L, buf);
    return 1;
}

static int l_cam_probe_400a(lua_State *L) {
    char buf[768];
    int ok = k10d_probe_400a(buf, sizeof(buf));
    lua_pushboolean(L, ok);
    lua_pushstring(L, buf);
    return 2;
}

static int l_cam_boot_status(lua_State *L) {
    k10d_boot_status_t st;
    k10d_boot_get_status(&st);
    lua_newtable(L);
    lua_pushstring(L, st.state ? st.state : "unknown"); lua_setfield(L, -2, "state");
    lua_pushstring(L, st.sha256);                       lua_setfield(L, -2, "sha256");
    lua_pushlstring(L, st.sha256, 16);                  lua_setfield(L, -2, "sha_short");
    lua_pushinteger(L, (lua_Integer)st.wordsum);        lua_setfield(L, -2, "wordsum");
    lua_pushboolean(L, st.can_unlock);                  lua_setfield(L, -2, "can_unlock");
    lua_pushboolean(L, st.can_relock);                  lua_setfield(L, -2, "can_relock");
    lua_pushboolean(L, st.flash_dirty);                 lua_setfield(L, -2, "flash_dirty");
    return 1;
}

static uint8_t *k10d_read_sd_64k_file(const char *path) {
    void *sd_fs = get_sdfs();
    if (!sd_fs || !path) return NULL;
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, "C")) return NULL;
    k10d_sd_info_t info;
    memset(&info, 0, sizeof(info));
    sd_file_info_new(&info);
    int st = sdfs_locked_stat(sd_fs, path, &info);
    uint32_t fsz = info.file_size;
    sd_file_info_delete(&info, 2U);
    if (st == 0 || fsz != 0x10000U) return NULL;
    uint32_t fh = 0U;
    if (k10d_sdfs_open(sd_fs, path, 1, &fh) == 0U) return NULL;
    uint8_t *buf = (uint8_t *)malloc(0x10000U);
    if (!buf) { k10d_sdfs_close(sd_fs, fh); return NULL; }
    int ok = 1;
    for (uint32_t off = 0U; off < 0x10000U; off += 4096U) {
        if (k10d_sdfs_read(sd_fs, fh, buf + off, 4096U) == 0) { ok = 0; break; }
    }
    k10d_sdfs_close(sd_fs, fh);
    if (!ok) { free(buf); return NULL; }
    return buf;
}

static int l_cam_boot_flash_common(lua_State *L, int target_rev10) {
    if (k10d_usb_get_mode() == K10D_USB_MODE_MSC) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Refused: USB OTG (MSC) active -- return to camera first");
        return 2;
    }
    if (!k10d_nor_op_try_lock()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "NOR flash busy -- try again");
        return 2;
    }
    k10d_boot_status_t live_st;
    k10d_boot_get_status(&live_st);

    /* Mandatory CRC32-verified SD backup of factory 0x100F0000 -> C:\BOOTBLK.BIN before unlocking!
     * NEVER overwrite an existing C:\BOOTBLK.BIN with an unrecognized/corrupted live boot block! */
    if (target_rev10 && live_st.can_unlock) {
        void *sd_fs = get_sdfs();
        if (!sd_fs) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "SDFS unavailable for C:\\BOOTBLK.BIN backup");
            return 2;
        }
        ensure_sd_mounted(sd_fs);
        if (!sdfs_locked_is_mounted(sd_fs, "C")) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "Insert writable SD card for C:\\BOOTBLK.BIN backup first");
            return 2;
        }
        if (sd_is_write_protected(sd_fs)) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "SD card write-protected (cannot save C:\\BOOTBLK.BIN)");
            return 2;
        }
        uint8_t *bounce = (uint8_t *)malloc(4096U);
        if (!bounce) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "Out of memory for backup buffer");
            return 2;
        }
        set_sd_activity_led(1);
        uint32_t c_boot = 0U;
        char bhex[9];
        char body_bak[44];
        k10d_body_id_hex(bhex);
        char d1[16] = "C:\\PENTH4X";
        char d2[24] = "C:\\PENTH4X\\BOOT";
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d1);
        sdfs_locked_mkdir(sd_fs, (uint32_t)(uintptr_t)d2);
        snprintf(body_bak, sizeof(body_bak), "C:\\PENTH4X\\BOOT\\%s.BIN", bhex);
        int bak_ok = k10d_backup_nor_region(sd_fs, "C:\\BOOTBLK.BIN", 0x100f0000U, 0x10000U, bounce, &c_boot) &&
                     k10d_backup_nor_region(sd_fs, body_bak, 0x100f0000U, 0x10000U, bounce, &c_boot);
        set_sd_activity_led(0);
        free(bounce);
        if (!bak_ok) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "Failed to verify C:\\BOOTBLK.BIN backup on SD");
            return 2;
        }
    }
    set_sd_activity_led(1);
    char msg[112];
    msg[0] = '\0';
    uint8_t *fallback_base = NULL;
    if (strcmp(live_st.state, "unknown") == 0) {
        /* Live 0x100F0000 is unrecognized/corrupted: recover from intact C:\BOOTBLK.BIN on SD! */
        fallback_base = k10d_read_sd_64k_file("C:\\BOOTBLK.BIN");
    }
    int ok = k10d_boot_flash_from_base(fallback_base, target_rev10, msg, sizeof(msg));
    if (fallback_base) free(fallback_base);
    set_sd_activity_led(0);
    k10d_nor_op_unlock();
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushstring(L, msg);
    return 2;
}

static int l_cam_boot_unlock(lua_State *L) { return l_cam_boot_flash_common(L, 1); }
static int l_cam_boot_relock(lua_State *L) { return l_cam_boot_flash_common(L, 0); }

/* Live USB-serial emergency recovery: flash a verified 64 KB boot block directly into 0x100F0000
 * from an SD path (default "C:\BOOTBLK.BIN") or a raw 65536-byte Lua string, regardless of
 * whether live 0x100F0000 is erased or half-written. */
static int l_cam_boot_restore_sd(lua_State *L) {
    size_t arg_len = 0;
    const char *arg = luaL_optlstring(L, 1, "C:\\BOOTBLK.BIN", &arg_len);
    int force_any = lua_toboolean(L, 2);
    if (k10d_usb_get_mode() == K10D_USB_MODE_MSC) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "Refused: USB OTG (MSC) active -- return to camera first");
        return 2;
    }
    if (!k10d_nor_op_try_lock()) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "NOR flash busy -- try again");
        return 2;
    }
    uint8_t *sd_buf = NULL;
    const uint8_t *img = NULL;
    if (arg_len == 0x10000U) {
        img = (const uint8_t *)arg;
    } else {
        sd_buf = k10d_read_sd_64k_file(arg);
        if (!sd_buf) {
            k10d_nor_op_unlock();
            lua_pushboolean(L, 0);
            lua_pushstring(L, "Failed to read exact 65536-byte boot block from SD");
            return 2;
        }
        img = sd_buf;
    }
    set_sd_activity_led(1);
    char msg[112];
    msg[0] = '\0';
    int ok = k10d_boot_restore_buf(img, 0x10000U, force_any, msg, sizeof(msg));
    set_sd_activity_led(0);
    if (sd_buf) free(sd_buf);
    k10d_nor_op_unlock();
    lua_pushboolean(L, ok ? 1 : 0);
    lua_pushstring(L, msg);
    return 2;
}

static int l_cam_probe_rescon(lua_State *L) {
    char buf[512];
    int ok = k10d_probe_rescon(buf, sizeof(buf));
    lua_pushboolean(L, ok);
    lua_pushstring(L, buf);
    return 2;
}

static int l_cam_probe_b2y(lua_State *L) {
    char buf[512];
    int ok = k10d_probe_b2y(buf, sizeof(buf));
    lua_pushboolean(L, ok);
    lua_pushstring(L, buf);
    return 2;
}

static int l_cam_bench_prime(lua_State *L) {
    char buf[512];
    int ok = k10d_bench_prime(buf, sizeof(buf));
    lua_pushboolean(L, ok);
    lua_pushstring(L, buf);
    return 2;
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

    int mode_val = cpucom_button_status_get_field(&btn, 25);
    int mode_code = (btn.data[4] >> 1) & 0x0f;
    int meter_raw = btn.data[4] & 0x60;
    const char *meter_str = (meter_raw == 0x20) ? "Spot" :
                            (meter_raw == 0x40) ? "Center-Weighted" : "Multi-Segment";
    int af_raw = btn.data[3] & 0x60;
    const char *af_str = (af_raw == 0x60) ? "Center" :
                         (af_raw == 0x20) ? "Select" : "Auto (11-pt)";
    int sr_switch = ((btn.data[5] & 0x04) == 0) ? 1 : 0;
    int ev_step = cpucom_body_status_get_field(&body, 3) & 1;

    lua_pushinteger(L, mode_code);                          lua_setfield(L, -2, "mode_code");
    lua_pushinteger(L, mode_val);                           lua_setfield(L, -2, "mode");
    lua_pushstring(L, k10d_mode_dial_name(mode_val));       lua_setfield(L, -2, "mode_name");
    lua_pushstring(L, meter_str);                           lua_setfield(L, -2, "metering");
    lua_pushstring(L, af_str);                              lua_setfield(L, -2, "af_point");
    lua_pushboolean(L, sr_switch);                          lua_setfield(L, -2, "sr_switch");
    lua_pushinteger(L, ev_step);                            lua_setfield(L, -2, "ev_step");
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

    k10d_body_pkt_t body;
    memset(&body, 0, sizeof(body));
    cpucom_body_status_new(&body);
    cpucom_status_get_pkt_b(st, &body);

    k10d_btn_pkt_t btn;
    memset(&btn, 0, sizeof(btn));
    cpucom_button_status_new(&btn);
    cpucom_status_get_pkt_a(st, &btn);

    struct { uint32_t vt; uint8_t d[72]; } ln;
    memset(&ln, 0, sizeof(ln));
    cpucom_lens_info_new(&ln);
    cpucom_status_get_pkt_fh(st, &ln);

    uint8_t ae_tvd   = cpucom_ae_get_tvd(&ae);
    uint8_t ae_avd   = cpucom_ae_get_avd(&ae);
    uint8_t ae_svd   = cpucom_ae_get_svd(&ae);
    uint8_t ae_xvd   = cpucom_ae_get_xvd(&ae);
    uint8_t aeb_xvd  = cpucom_ae_get_aeb_xvd(&ae);

    /* Companion PKT_B bytes 18..21 (fields 0x2e..0x31) hold persistent dial-selected
     * TvD/AvD/SvD/XvD even when metering is asleep (PKT_C == 0). */
    uint8_t body_tvd = (uint8_t)(cpucom_body_status_get_field(&body, 0x2e) & 0xff);
    uint8_t body_avd = (uint8_t)(cpucom_body_status_get_field(&body, 0x2f) & 0xff);
    uint8_t body_svd = (uint8_t)(cpucom_body_status_get_field(&body, 0x30) & 0xff);
    uint8_t body_xvd = (uint8_t)(cpucom_body_status_get_field(&body, 0x31) & 0xff);
    uint32_t ev_step = (uint32_t)(cpucom_body_status_get_field(&body, 3) & 1);
    int mode_val     = cpucom_button_status_get_field(&btn, 25);

    int ln_f1  = cpucom_lens_info_get_field(&ln, 1);
    int ln_f8  = cpucom_lens_info_get_field(&ln, 8);
    int ln_f14 = cpucom_lens_info_get_field(&ln, 0x14);
    int ln_f29 = cpucom_lens_info_get_field(&ln, 0x29);
    int ln_f36 = cpucom_lens_info_get_field(&ln, 0x36);
    int smart_lens = (ln_f1 >= 3) ? 1 : 0;

    /* In user-aperture modes (M/Av/TAv/B/X), PKT_B body_avd (0x3c480) updates immediately on
     * dial turns even when the meter is asleep; in auto-aperture modes (P/Tv/Sv/Green),
     * PKT_C ae_avd (0x3c565) holds the live metered aperture. */
    int user_av_mode = (mode_val == 0x1e || mode_val == 0x06 || mode_val == 0x16 ||
                        mode_val == 0x1c || mode_val == 0x18);
    uint8_t eff_avd = 0U;
    if (user_av_mode && body_avd >= 0x43U && body_avd <= 0xaeU) {
        eff_avd = body_avd;
    } else if (ae_avd >= 0x43U && ae_avd <= 0xaeU) {
        eff_avd = ae_avd;
    } else if (body_avd >= 0x43U && body_avd <= 0xaeU) {
        eff_avd = body_avd;
    }

    int user_tv_mode = (mode_val == 0x1e || mode_val == 0x0e || mode_val == 0x16);
    uint8_t eff_tvd = 0U;
    if (user_tv_mode && body_tvd >= 0x1bU && body_tvd <= 0xa4U) {
        eff_tvd = body_tvd;
    } else if (ae_tvd >= 0x1bU && ae_tvd <= 0xa4U) {
        eff_tvd = ae_tvd;
    } else if (body_tvd >= 0x1bU && body_tvd <= 0xa4U) {
        eff_tvd = body_tvd;
    }

    uint8_t eff_xvd = (body_xvd > 0U && body_xvd <= 0x80U) ? body_xvd :
                      ((ae_xvd > 0U && ae_xvd <= 0x80U) ? ae_xvd : 0U);

    uint32_t fnum_x10 = 0U;
    if (smart_lens && eff_avd >= 0x43U && eff_avd <= 0xaeU) {
        int ae_f10 = cpucom_ae_info_get_field(&ae, 0x10);
        uint8_t ae_f12 = (uint8_t)(cpucom_ae_info_get_field(&ae, 0x12) & 0xff);
        uint8_t ae_f13 = (uint8_t)(cpucom_ae_info_get_field(&ae, 0x13) & 0xff);
        fnum_x10 = dispatch_rtos_call_with_conditional_args(
            0U, (uint32_t)eff_avd, ev_step, ae_f10, ae_f12,
            (uint8_t)(ln_f29 & 0xff), (uint8_t)(ln_f1 & 0xff), (uint16_t)ln_f8, ae_f13);
    }

    uint16_t tv_num = 0U, tv_den = 0U;
    if (eff_tvd >= 0x1bU && eff_tvd <= 0xa4U) {
        uint32_t tbl_off = ((uint32_t)(eff_tvd - 0x1bU) * 4U) + (ev_step * 0x228U);
        tv_num = *(const uint16_t *)(uintptr_t)(0x105a39ecU + tbl_off);
        tv_den = *(const uint16_t *)(uintptr_t)(0x105a39eeU + tbl_off);
    }

    int ev_x10 = 0;
    if (eff_xvd > 0U && eff_xvd <= 0x80U) {
        ev_x10 = lookup_two_byte_table_entry_1045a89c(0U, ev_step, (int)eff_xvd);
    }

    int focal_mm = 0;
    if (smart_lens && ln_f14 >= 0x40) {
        int fl_x100 = compute_exposure_value_from_table(
            0U, ln_f14 & 0xff, (uint32_t)(ln_f36 & 0xff), ln_f1 & 0xff, (short)ln_f8);
        if (fl_x100 > 0) focal_mm = (fl_x100 + 50) / 100;
    }

    lua_pushinteger(L, (int)ae_tvd);      lua_setfield(L, -2, "tvd");
    lua_pushinteger(L, (int)ae_avd);      lua_setfield(L, -2, "avd");
    lua_pushinteger(L, (int)ae_svd);      lua_setfield(L, -2, "svd");
    lua_pushinteger(L, (int)ae_xvd);      lua_setfield(L, -2, "xvd");
    lua_pushinteger(L, (int)aeb_xvd);     lua_setfield(L, -2, "aeb_xvd");
    lua_pushinteger(L, (int)body_tvd);    lua_setfield(L, -2, "body_tvd");
    lua_pushinteger(L, (int)body_avd);    lua_setfield(L, -2, "body_avd");
    lua_pushinteger(L, (int)body_svd);    lua_setfield(L, -2, "body_svd");
    lua_pushinteger(L, (int)body_xvd);    lua_setfield(L, -2, "body_xvd");
    lua_pushinteger(L, (int)eff_tvd);     lua_setfield(L, -2, "eff_tvd");
    lua_pushinteger(L, (int)eff_avd);     lua_setfield(L, -2, "eff_avd");
    lua_pushinteger(L, (int)eff_xvd);     lua_setfield(L, -2, "eff_xvd");
    lua_pushinteger(L, (int)fnum_x10);    lua_setfield(L, -2, "fnum_x10");
    lua_pushinteger(L, (int)tv_num);      lua_setfield(L, -2, "tv_num");
    lua_pushinteger(L, (int)tv_den);      lua_setfield(L, -2, "tv_den");
    lua_pushinteger(L, ev_x10);           lua_setfield(L, -2, "ev_x10");
    lua_pushboolean(L, smart_lens);       lua_setfield(L, -2, "smart_lens");
    lua_pushinteger(L, focal_mm);         lua_setfield(L, -2, "lens_focal_mm");
    lua_pushinteger(L, ln_f1);            lua_setfield(L, -2, "lens_mount_type");
    lua_pushinteger(L, (int)ln.d[0]);     lua_setfield(L, -2, "lens_id");
    lua_pushinteger(L, (int)ev_step);     lua_setfield(L, -2, "ev_step");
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

static int comp_read_noop_cb(void *self, uint32_t event, uint32_t sub) {
    (void)self; (void)event; (void)sub;
    return 0;
}

static const k10d_vtbl_entry k_comp_read_vtbl[4] = {
    { 0, 0, (int (*)())comp_read_noop_cb },
    { 0, 0, (int (*)())comp_read_noop_cb },
    { 0, 0, (int (*)())comp_read_noop_cb },
    { 0, 0, (int (*)())comp_read_noop_cb },
};

static const struct { const k10d_vtbl_entry *vt; } k_comp_read_listener = { k_comp_read_vtbl };

static inline uint8_t k10d_cpucom_resp_get_byte(void *self, int idx, uint8_t defval) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)self;
    return (uint8_t)vt[7].fn((uint8_t *)self + vt[7].adj, idx, (int)defval);
}

static inline void k10d_cpucom_msg_set_bytes(void *self, void *buf, int len) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)self;
    vt[10].fn((uint8_t *)self + vt[10].adj, buf, len);
}

static inline void *k10d_cpucom_get_tx_buf(void *self) {
    const k10d_vtbl_entry *vt = *(const k10d_vtbl_entry *const *)self;
    return (void *)(uintptr_t)vt[13].fn((uint8_t *)self + vt[13].adj);
}

static int k10d_comp_read_chunks_locked(uint8_t *svc, uint32_t addr, uint8_t *dst,
                                        uint32_t len, int32_t timeout_ms) {
    void *event_flg = (void *)(svc + 0x34U);
    void *reply_ctx = (void *)(svc + 0x04U);
    void *tx_msg    = *(void **)(svc + 0x18U);
    uint32_t rem = len;
    uint32_t cur = addr;
    uint8_t *out = dst;
    while (rem > 0U) {
        uint16_t n = (rem > 64U) ? 64U : (uint16_t)rem;
        uint8_t hdr[6];
        hdr[0] = (uint8_t)(cur >> 24);
        hdr[1] = (uint8_t)(cur >> 16);
        hdr[2] = (uint8_t)(cur >> 8);
        hdr[3] = (uint8_t)(cur);
        hdr[4] = (uint8_t)(n >> 8);
        hdr[5] = (uint8_t)(n);

        k10d_cpucom_msg_set_bytes(svc, hdr, 6);
        cpucom_msg_set_cmd(tx_msg, 0x60U);
        cpucom_msg_set_data_len(tx_msg, 6U);
        cpucom_msg_set_data_ptr(tx_msg, k10d_cpucom_get_tx_buf(svc));
        cpucom_msg_set_reply_ctx(tx_msg, reply_ctx);
        cpucom_msg_set_event_id(tx_msg, 0x01050001U);

        rtos_event_flag_clear(event_flg, 3U);
        if (!cpucom_ch_base_submit_msg(svc, tx_msg)) return -2;
        if (!rtos_event_flag_wait_and(event_flg, 3U, NULL, timeout_ms)) return -2;
        for (uint16_t j = 0U; j < n; j++) {
            out[j] = k10d_cpucom_resp_get_byte(svc, 6 + (int)j, 0xffU);
        }
        out += n;
        cur += (uint32_t)n;
        rem -= (uint32_t)n;
    }
    return 0;
}

static int k10d_comp_read_buf(uint32_t addr, uint8_t *dst, uint32_t len) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    uint8_t *svc = mgr ? *(uint8_t **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!svc) return -1;

    /* Timed 64-byte chunked CPUCOM cmd 0x60 read (matches CpucomSvcChannel ABI:
     * +0x04 reply_ctx, +0x18 tx_msg, +0x1c lock_obj, +0x34 event_flg) with a bounded
     * wait timeout instead of stock TMO_FEVR (-1) so live polling can never deadlock
     * the UI task if the companion defers 0x60 during an active AF burst. */
    void *lock_obj = (void *)(svc + 0x1cU);
    if (!*(void **)(svc + 0x18U)) return -1;

    if (!async_listener_slot_attach(lock_obj, (void *)&k_comp_read_listener)) {
        return -3;
    }
    int rc = k10d_comp_read_chunks_locked(svc, addr, dst, len, 200);
    async_listener_slot_dispatch_and_release(lock_obj, 0x01050001U, rc == 0);
    return rc;
}

static int k10d_comp_read_safox(uint32_t pair_addr, uint32_t pair_bytes,
                                uint8_t *st4, uint8_t *raw_dst) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    uint8_t *svc = mgr ? *(uint8_t **)(uintptr_t)(mgr + 0x04U) : NULL;
    if (!svc || !*(void **)(svc + 0x18U)) return -1;
    void *lock_obj = (void *)(svc + 0x1cU);
    if (!async_listener_slot_attach(lock_obj, (void *)&k_comp_read_listener)) {
        return -3;
    }
    /* Single lock acquisition for status (4 B) + active pair waveform, 120ms/chunk cap. */
    int rc = k10d_comp_read_chunks_locked(svc, 0x3cf00U, st4, 4U, 120);
    if (rc == 0) {
        rc = k10d_comp_read_chunks_locked(svc, pair_addr, raw_dst, pair_bytes, 120);
    }
    async_listener_slot_dispatch_and_release(lock_obj, 0x01050001U, rc == 0);
    return rc;
}

static uint32_t k10d_isqrt64(uint64_t n) {
    uint64_t res = 0ULL;
    uint64_t bit = 1ULL << 62;
    while (bit > n) bit >>= 2;
    while (bit != 0ULL) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return (uint32_t)res;
}

/* Read arbitrary companion MCU address range (I/O 0x00..0xff, RAM 0x3c000..0x3ffff,
 * EEPROM mirror 0x3ec00..0x3f5ff, ROM 0xc0000..0xfffff) via CPUCOM cmd 0x60.
 *   cam.comp_read(addr, len [, as_hex]) -> string | (nil, err) */
static int l_cam_comp_read(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    lua_Integer req_len = luaL_checkinteger(L, 2);
    int as_hex = lua_toboolean(L, 3);
    if (req_len <= 0 || req_len > 16384) {
        lua_pushnil(L);
        lua_pushliteral(L, "len must be 1..16384");
        return 2;
    }

    static uint8_t s_chunk[256];
    static const char k_hex[16] = "0123456789abcdef";
    luaL_Buffer B;
    luaL_buffinit(L, &B);

    uint32_t rem = (uint32_t)req_len;
    uint32_t cur = addr;
    while (rem > 0U) {
        uint16_t n = (rem > (uint32_t)sizeof(s_chunk)) ? (uint16_t)sizeof(s_chunk) : (uint16_t)rem;
        int rc = k10d_comp_read_buf(cur, s_chunk, (uint32_t)n);
        if (rc != 0) {
            lua_pushnil(L);
            lua_pushstring(L, (rc == -1) ? "no_cpucom_svc" : "cpucom_read_failed");
            return 2;
        }
        if (as_hex) {
            static char s_hbuf[sizeof(s_chunk) * 2U];
            for (uint16_t i = 0U; i < n; i++) {
                s_hbuf[i * 2U]      = k_hex[s_chunk[i] >> 4];
                s_hbuf[i * 2U + 1U] = k_hex[s_chunk[i] & 0x0FU];
            }
            luaL_addlstring(&B, s_hbuf, (size_t)n * 2U);
        } else {
            luaL_addlstring(&B, (const char *)s_chunk, (size_t)n);
        }
        cur += (uint32_t)n;
        rem -= (uint32_t)n;
    }
    luaL_pushresult(&B);
    return 1;
}

/* Live SAFOX VIII Phase-Detection Scope reader via CPUCOM cmd 0x60.
 *   cam.safox_read([pair_idx=1]) -> table { ok, idx, count, name, n, status, low_light,
 *     dark_avg, contrast, min_v, max_v, lag_x100, r_pct, a={48 ints 0..100}, b={48 ints 0..100} } */
static int l_cam_safox_read(lua_State *L) {
    typedef struct {
        const char *name;
        uint32_t    addr;
        uint16_t    len;
        int8_t      sign; /* +1: P0..P2 (A then B), -1: P3..P9 (inverted A/B per Body #1 silicon) */
    } k10d_safox_pair_t;

    static const k10d_safox_pair_t k_pairs[7] = {
        { "P0 Center-H", 0x3d1d0U, 116U,  1 },
        { "P3 Center-V", 0x3db30U,  88U, -1 },
        { "P2 Upper-H",  0x3d000U, 116U,  1 },
        { "P1 Lower-H",  0x3d3a0U, 116U,  1 },
        { "P4 Outer-L",  0x3d570U,  88U, -1 },
        { "P5 Outer-C",  0x3d6d0U,  88U, -1 },
        { "P6 Outer-R",  0x3d830U,  88U, -1 },
    };

    lua_Integer p_arg = luaL_optinteger(L, 1, 1);
    if (p_arg < 1 || p_arg > 7) p_arg = 1;
    const k10d_safox_pair_t *pr = &k_pairs[p_arg - 1];
    const uint32_t n = (uint32_t)pr->len;

    static uint8_t  s_st[4];
    static uint8_t  s_raw[464];
    static int32_t  s_a[116];
    static int32_t  s_b[116];
    static int32_t  s_fa[116];
    static int32_t  s_fb[116];
    static int32_t  s_scores[57]; /* lag -28..+28 in Q14 (-16384..+16384) */

    lua_newtable(L);
    lua_pushinteger(L, p_arg);               lua_setfield(L, -2, "idx");
    lua_pushinteger(L, 7);                   lua_setfield(L, -2, "count");
    lua_pushstring(L, pr->name);             lua_setfield(L, -2, "name");
    lua_pushinteger(L, (lua_Integer)n);      lua_setfield(L, -2, "n");

    if (k10d_comp_read_safox(pr->addr, n * 4U, s_st, s_raw) != 0) {
        lua_pushboolean(L, 0);               lua_setfield(L, -2, "ok");
        return 1;
    }

    uint32_t status = ((uint32_t)s_st[0] << 24) | ((uint32_t)s_st[1] << 16) |
                      ((uint32_t)s_st[2] << 8)  |  (uint32_t)s_st[3];
    /* Fast 32-bit FNV-1a signature over status + raw pair samples so Lua skips LVGL redraws when static. */
    uint32_t sig = 2166136261U ^ status;
    sig *= 16777619U;
    for (uint32_t i = 0U; i < n * 4U; i++) {
        sig ^= (uint32_t)s_raw[i];
        sig *= 16777619U;
    }
    /* Body #1 silicon status: 0x11130380 (light) vs 0x15136380 (dark/timeout, bit 26 set).
     * Gate on high nibble 0x1x so QEMU's UART2 raw status 0xEEE4FC40 is not misflagged dark. */
    int low_light = (((status & 0xF0000000U) == 0x10000000U) && ((status & 0x04000000U) != 0U)) ? 1 : 0;

    int32_t min_v = 1023, max_v = 0;
    for (uint32_t i = 0U; i < n; i++) {
        int32_t va = (int32_t)(((uint32_t)s_raw[i * 2U] << 8) | (uint32_t)s_raw[i * 2U + 1U]);
        int32_t vb = (int32_t)(((uint32_t)s_raw[(n + i) * 2U] << 8) | (uint32_t)s_raw[(n + i) * 2U + 1U]);
        if (va > 1023) va = 1023;
        if (vb > 1023) vb = 1023;
        s_a[i] = va;
        s_b[i] = vb;
        if (va < min_v) min_v = va;
        if (vb < min_v) min_v = vb;
        if (va > max_v) max_v = va;
        if (vb > max_v) max_v = vb;
    }
    int32_t contrast = max_v - min_v;

    /* 4-tap symmetric edge/bandpass filter: f[i] = (p[i+2]+p[i+1]) - (p[i-1]+p[i-2]).
     * Rejects DC, slow lens-vignetting ramps (which falsely correlate at lag=0 when heavily
     * defocused), and single-pixel PRNU noise. */
    const uint32_t m = (n > 4U) ? (n - 4U) : 0U;
    int32_t edge_pk = 0;
    for (uint32_t i = 0U; i < m; i++) {
        int32_t fa = (s_a[i + 4U] + s_a[i + 3U]) - (s_a[i + 1U] + s_a[i]);
        int32_t fb = (s_b[i + 4U] + s_b[i + 3U]) - (s_b[i + 1U] + s_b[i]);
        s_fa[i] = fa;
        s_fb[i] = fb;
        int32_t aa = (fa < 0) ? -fa : fa;
        int32_t ab = (fb < 0) ? -fb : fb;
        if (aa > edge_pk) edge_pk = aa;
        if (ab > edge_pk) edge_pk = ab;
    }

    int32_t max_lag = (int32_t)(m / 3U);
    if (max_lag > 28) max_lag = 28;
    int32_t n_lags = max_lag * 2 + 1;
    int32_t best_k = max_lag;
    int32_t best_q14 = -16384;
    if (edge_pk >= 24 && m >= 16U) {
        for (int32_t k = 0; k < n_lags; k++) {
            int32_t lag = k - max_lag;
            uint32_t i0 = (lag >= 0) ? 0U : (uint32_t)(-lag);
            uint32_t cnt = m - (uint32_t)((lag >= 0) ? lag : -lag);
            int64_t dot = 0, ea = 0, eb = 0;
            for (uint32_t j = 0U; j < cnt; j++) {
                int64_t xa = (int64_t)s_fa[i0 + j];
                int64_t xb = (int64_t)s_fb[(lag >= 0) ? (j + (uint32_t)lag) : j];
                dot += xa * xb;
                ea  += xa * xa;
                eb  += xb * xb;
            }
            uint32_t na = k10d_isqrt64((uint64_t)ea);
            uint32_t nb = k10d_isqrt64((uint64_t)eb);
            uint64_t den = (uint64_t)na * (uint64_t)nb;
            int32_t sc = (den > 0ULL) ? (int32_t)((dot * 16384LL) / (int64_t)den) : 0;
            s_scores[k] = sc;
            if (sc > best_q14) {
                best_q14 = sc;
                best_k = k;
            }
        }
    } else {
        for (int32_t k = 0; k < n_lags; k++) s_scores[k] = 0;
        best_q14 = 0;
    }

    int32_t lag_x100 = (best_k - max_lag) * 100;
    if (edge_pk >= 24 && best_k > 0 && best_k < n_lags - 1) {
        int32_t y0 = s_scores[best_k - 1];
        int32_t y1 = s_scores[best_k];
        int32_t y2 = s_scores[best_k + 1];
        int32_t denom = 2 * (y0 - 2 * y1 + y2);
        if (denom < -4 || denom > 4) {
            int32_t frac = ((y0 - y2) * 100) / denom;
            if (frac < -50) frac = -50;
            if (frac >  50) frac =  50;
            lag_x100 += frac;
        }
    }
    lag_x100 *= (int32_t)pr->sign;
    int32_t r_pct = (best_q14 > 0) ? ((best_q14 * 100 + 8192) / 16384) : 0;
    if (r_pct > 100) r_pct = 100;

    /* 5-tap box-smoothed 48-point display traces + minimum 160 ADU vertical span so PRNU noise
     * on low-contrast blurry scenes stays calm instead of blowing up into full-height spikes. */
    static int32_t s_ta[48];
    static int32_t s_tb[48];
    int32_t s_min = 1023, s_max = 0;
    for (int col = 0; col < 48; col++) {
        int32_t ctr = (int32_t)(((uint32_t)col * (n - 1U) + 23U) / 47U);
        int32_t i0 = (ctr > 2) ? (ctr - 2) : 0;
        int32_t i1 = (ctr + 2 < (int32_t)n) ? (ctr + 2) : ((int32_t)n - 1);
        int32_t sa = 0, sb = 0, cnt = i1 - i0 + 1;
        for (int32_t k = i0; k <= i1; k++) { sa += s_a[k]; sb += s_b[k]; }
        int32_t ma = (sa + cnt / 2) / cnt;
        int32_t mb = (sb + cnt / 2) / cnt;
        s_ta[col] = ma;
        s_tb[col] = mb;
        if (ma < s_min) s_min = ma;
        if (mb < s_min) s_min = mb;
        if (ma > s_max) s_max = ma;
        if (mb > s_max) s_max = mb;
    }
    int32_t s_span = s_max - s_min;
    int32_t lo = s_min;
    int32_t span = (s_span >= 160) ? s_span : 160;
    if (s_span < 160) {
        /* Center narrow low-contrast waveforms vertically instead of stretching noise to 0..100%. */
        lo = (s_min + s_max - span) / 2;
        if (lo < 0) lo = 0;
    }

    lua_pushboolean(L, 1);                    lua_setfield(L, -2, "ok");
    lua_pushinteger(L, (lua_Integer)status);  lua_setfield(L, -2, "status");
    lua_pushinteger(L, (lua_Integer)(sig & 0x7fffffffU)); lua_setfield(L, -2, "sig");
    lua_pushboolean(L, low_light);            lua_setfield(L, -2, "low_light");
    lua_pushinteger(L, (lua_Integer)min_v);   lua_setfield(L, -2, "dark_avg");
    lua_pushinteger(L, (lua_Integer)contrast);lua_setfield(L, -2, "contrast");
    lua_pushinteger(L, (lua_Integer)edge_pk); lua_setfield(L, -2, "edge_pk");
    lua_pushinteger(L, (lua_Integer)min_v);   lua_setfield(L, -2, "min_v");
    lua_pushinteger(L, (lua_Integer)max_v);   lua_setfield(L, -2, "max_v");
    lua_pushinteger(L, (lua_Integer)lag_x100);lua_setfield(L, -2, "lag_x100");
    lua_pushinteger(L, (lua_Integer)r_pct);   lua_setfield(L, -2, "r_pct");

    lua_createtable(L, 48, 0);
    for (int col = 0; col < 48; col++) {
        int32_t p = ((s_ta[col] - lo) * 100 + span / 2) / span;
        if (p < 0) p = 0;
        if (p > 100) p = 100;
        lua_pushinteger(L, (lua_Integer)p);
        lua_rawseti(L, -2, col + 1);
    }
    lua_setfield(L, -2, "a");

    lua_createtable(L, 48, 0);
    for (int col = 0; col < 48; col++) {
        int32_t p = ((s_tb[col] - lo) * 100 + span / 2) / span;
        if (p < 0) p = 0;
        if (p > 100) p = 100;
        lua_pushinteger(L, (lua_Integer)p);
        lua_rawseti(L, -2, col + 1);
    }
    lua_setfield(L, -2, "b");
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

/* Narrow read-only allow-list for PRIME registers that stock firmware polls in
 * status/config loops (uncharacterised PRIME data/control ranges are denied):
 *   0x40030000..0x4003001F : JPEG codec status/ctrl (edsp_poll_three_irq_status_words)
 *   0x40030400..0x4003040F : JPEG IF status/ctrl (0x1045312e)
 *   0x40030FF0..0x40030FFF : JPEG DMA IRQ mask/status (0x40030ff4/ff6)
 *   0x40040000..0x4004000F : LCD timing status (lcd_timing_driver.c)
 *   0x40040300..0x400403FF : LCD/OSD frame & IRQ status (asic_irq_handle_4004)
 *   0x40080000..0x4008001F : OSD display config (osd_display_driver.c)
 *   0x40100400..0x4010041F : PRIME B2Y CCM matrix (prime_b2y_lut.c)
 *   0x40100B00..0x40100B1F : PRIME B2Y chroma matrix (prime_b2y_lut.c)
 *   0x401C0100..0x401C012F : PRIME sys/RTC IRQ status/mask (prime_sys_irq_driver.c) */
static int k10d_mmio_prime_write_allowed(uint32_t addr, uint32_t width) {
    uint32_t end = addr + width;
    if (end < addr) return 0;
    /* Strictly PRIME imaging/ISP/FE/B2Y/DCT/RESCON/JPEG/DEINT/OSD & B2Y SRAM LUTs.
     * NEVER NOR flash (0x10xxxxxx), power/Companion/GPIO (0x50/0x5C), ICRs, or kernel RAM! */
    return
        (addr >= 0x40030000U && end <= 0x40031000U) ||
        (addr >= 0x40040000U && end <= 0x40040400U) ||
        (addr >= 0x40060000U && end <= 0x40060500U) ||
        (addr >= 0x40080000U && end <= 0x40080100U) ||
        (addr >= 0x40090000U && end <= 0x40090100U) ||
        (addr >= 0x400A0000U && end <= 0x400A0400U) ||
        (addr >= 0x400D0000U && end <= 0x400D0100U) ||
        (addr >= 0x400E0000U && end <= 0x400E0100U) ||
        (addr >= 0x40100000U && end <= 0x40110000U) ||
        (addr >= 0x40128000U && end <= 0x40128400U) ||
        (addr >= 0x40140000U && end <= 0x40141000U) ||
        (addr >= 0x40160000U && end <= 0x40161000U) ||
        (addr >= 0x40180000U && end <= 0x40181000U);
}

static int k10d_mmio_prime_allowed(uint32_t addr, uint32_t width) {
    uint32_t end = addr + width;
    if (end < addr) return 0;
    return
        k10d_mmio_prime_write_allowed(addr, width) ||
        (addr >= 0x401C0100U && end <= 0x401C0130U);
}

static int l_cam_mmio_read8(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    int allowed =
        (addr >= 0x00000440U && addr <= 0x0000046FU) ||
        (addr >= 0x50000100U && addr <= 0x5000010FU) ||
        (addr == 0x5C005000U) ||
        k10d_mmio_prime_allowed(addr, 1U);
    if (!allowed) {
        lua_pushnil(L);
        return 1;
    }
    uint8_t val = *(volatile uint8_t *)(uintptr_t)addr;
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_mmio_read16(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    if ((addr & 1U) != 0U) {
        lua_pushnil(L);
        return 1;
    }
    int allowed =
        k10d_mmio_prime_allowed(addr, 2U) ||
        (addr >= 0x6700002CU && addr <= 0x6700003EU) ||
        (addr == 0x670000FCU || addr == 0x670000FEU);
    if (!allowed) {
        lua_pushnil(L);
        return 1;
    }
    uint16_t val = *(volatile uint16_t *)(uintptr_t)addr;
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_mmio_read32(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    if ((addr & 3U) != 0U) {
        lua_pushnil(L);
        return 1;
    }
    int allowed =
        k10d_mmio_prime_allowed(addr, 4U) ||
        (addr == 0x67000024U || (addr >= 0x67000040U && addr <= 0x67000048U)) ||
        (addr >= 0x68000000U && addr <= 0x68000404U &&
         addr != 0x680000F0U && (addr < 0x68000180U || addr >= 0x68000200U));
    if (!allowed) {
        lua_pushnil(L);
        return 1;
    }
    uint32_t val = *(volatile uint32_t *)(uintptr_t)addr;
    lua_pushinteger(L, (lua_Integer)val);
    return 1;
}

static int l_cam_mmio_write8(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    uint8_t  val  = (uint8_t)(luaL_checkinteger(L, 2) & 0xff);
    if (!k10d_mmio_prime_write_allowed(addr, 1U)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "mmio_write8 blocked");
        return 2;
    }
    *(volatile uint8_t *)(uintptr_t)addr = val;
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_mmio_write16(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    uint16_t val  = (uint16_t)(luaL_checkinteger(L, 2) & 0xffff);
    if ((addr & 1U) != 0U || !k10d_mmio_prime_write_allowed(addr, 2U)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "mmio_write16 blocked or unaligned");
        return 2;
    }
    *(volatile uint16_t *)(uintptr_t)addr = val;
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_mmio_write32(lua_State *L) {
    uint32_t addr = (uint32_t)luaL_checkinteger(L, 1);
    uint32_t val  = (uint32_t)luaL_checkinteger(L, 2);
    if ((addr & 3U) != 0U || !k10d_mmio_prime_write_allowed(addr, 4U)) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "mmio_write32 blocked or unaligned");
        return 2;
    }
    *(volatile uint32_t *)(uintptr_t)addr = val;
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_arena_info(lua_State *L) {
    uint32_t base = k10d_prime_get_arena_base();
    uint32_t size = k10d_prime_get_arena_size();
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)base);       lua_setfield(L, -2, "base");
    lua_pushinteger(L, (lua_Integer)size);       lua_setfield(L, -2, "size");
    lua_pushinteger(L, (lua_Integer)0x0000000U); lua_setfield(L, -2, "raw_off");
    lua_pushinteger(L, (lua_Integer)0x1000000U); lua_setfield(L, -2, "y_off");
    lua_pushinteger(L, (lua_Integer)0x1a00000U); lua_setfield(L, -2, "cb_off");
    lua_pushinteger(L, (lua_Integer)0x1f00000U); lua_setfield(L, -2, "cr_off");
    lua_pushinteger(L, (lua_Integer)0x2400000U); lua_setfield(L, -2, "jpg_raw_off");
    lua_pushinteger(L, (lua_Integer)0x2c00000U); lua_setfield(L, -2, "jpg_final_off");
    lua_pushinteger(L, (lua_Integer)0x3400000U); lua_setfield(L, -2, "play_jpg_off");
    lua_pushinteger(L, (lua_Integer)k10d_lvgl_get_layer_a_fb()); lua_setfield(L, -2, "layer_a");
    return 1;
}

static int l_cam_arena_peek(lua_State *L) {
    uint32_t base = k10d_prime_get_arena_base();
    uint32_t size = k10d_prime_get_arena_size();
    lua_Integer off = luaL_checkinteger(L, 1);
    lua_Integer len = luaL_checkinteger(L, 2);
    if (!base || off < 0 || len <= 0 || len > 4096 || (uint32_t)off + (uint32_t)len > size) {
        lua_pushnil(L);
        lua_pushstring(L, "arena_peek out of bounds (max 4096 B)");
        return 2;
    }
    lua_pushlstring(L, (const char *)(uintptr_t)(base + (uint32_t)off), (size_t)len);
    return 1;
}

static int l_cam_arena_poke(lua_State *L) {
    uint32_t base = k10d_prime_get_arena_base();
    uint32_t size = k10d_prime_get_arena_size();
    lua_Integer off = luaL_checkinteger(L, 1);
    size_t len = 0;
    const char *data = luaL_checklstring(L, 2, &len);
    if (!base || off < 0 || len == 0 || len > 4096U || (uint32_t)off + (uint32_t)len > size) {
        lua_pushboolean(L, 0);
        lua_pushstring(L, "arena_poke out of bounds (max 4096 B)");
        return 2;
    }
    memcpy((void *)(uintptr_t)(base + (uint32_t)off), data, len);
    k10d_sdram_dma_barrier();
    lua_pushboolean(L, 1);
    return 1;
}

static int l_cam_prime_set_awb(lua_State *L) {
    uint16_t r = (uint16_t)luaL_checkinteger(L, 1);
    uint16_t b = (uint16_t)luaL_checkinteger(L, 2);
    k10d_prime_set_awb_gains(r, b);
    return 0;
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
    int32_t ro = (m[0] * r + m[1] * g + m[2] * b) >> 8;
    int32_t go = (m[3] * r + m[4] * g + m[5] * b) >> 8;
    int32_t bo = (m[6] * r + m[7] * g + m[8] * b) >> 8;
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

static int l_cam_set_lcd_power(lua_State *L) {
    int on = lua_toboolean(L, 1) ? 1 : 0;
    if (!on && k10d_liveview_is_open()) {
        (void)k10d_liveview_close();
    }
    k10d_lvgl_display_set_power(on);
    lua_pushboolean(L, k10d_lvgl_display_is_on() ? 1 : 0);
    return 1;
}

static int l_cam_lcd_is_on(lua_State *L) {
    lua_pushboolean(L, k10d_lvgl_display_is_on() ? 1 : 0);
    return 1;
}

static int l_cam_set_lcd_brightness(lua_State *L) {
    int32_t lvl = (int32_t)luaL_checkinteger(L, 1);
    if (lvl < 0) lvl = 0; else if (lvl > 14) lvl = 14;
    /* Stock osd_display_driver_init_lcd_panel maps setting 0x98 (0..14) to signed -7..+7! */
    int32_t signed_lvl = lvl - 7;
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    if (drv) {
        osd_display_driver_set_brightness(drv, (uint32_t)signed_lvl);
    }
    return 0;
}

/* Real-hardware clean power-off / Auto-Power-Off handshake (verified against Stock 1.31
 * ecm_execute_power_off_sequence_10432a9c and Companion power_asic_ops_2.c / power_asic_ops_4.c):
 *   - mode_flag == 0: Physical Power Switch OFF -> Companion enters STBC=0x91 STOP mode until switch ON / SD insert.
 *   - mode_flag == 1: Auto-Power-Off Standby (Power Switch ON) -> Companion latches BITS8(0x3c066).b4=1
 *     (power_asic_ops_4.c:205 requires (IO8(0x3c075)&0xf) != 0 && != 4!) and enters STBC=0x91 STOP mode
 *     without rebooting the Main CPU, waking on shutter half-press / button / switch toggle.
 *   - Always zeros top_lcd header bytes 0..2 (Companion wakeup alarm 0x3c072..0x3c074 = 0). */
static void __attribute__((noinline)) k10d_hw_power_off_exec(uint8_t mode_flag, int allow_wake_resume) {
    g_ui_boot_stage = K10D_UI_STAGE_POWER_OFF;
    /* Unmount SDFS cleanly before cutting power so FAT cache is flushed. */
    {
        void *sd_fs = get_sdfs();
        if (sd_fs && g_sd_mount_tried == 2U) {
            (void)sdfs_locked_unmount(sd_fs, "C");
            g_sd_mount_tried = 0U;
        }
    }
    /* Exit active shooting/metering mode + disarm Task 7 CCD + assert Companion power-off
     * pending flag (status_ctx field 10 = 1) + mode_flag (0=switch OFF, 1=Auto-Power-Off standby)
     * BEFORE issuing cmd 0x70 via top_lcd_ctrl_flush. */
    (void)k10d_shooting_arm_ccd(0);
    (void)k10d_shooting_leave(4U); /* mode 4 (!=2, !=3 per Companion power_asic_ops_4.c:210) */

    uint8_t *sub = (uint8_t *)top_lcd_subsystem_get_instance();
    void *top_lcd = sub ? *(void **)(uintptr_t)(sub + 4U) : NULL;
    if (top_lcd) {
        top_lcd_ctrl_set_header_fields(top_lcd, 0U, 0U, 0U); /* 0x3c072..0x3c074 = 0 (no wake alarm) */
        top_lcd_ctrl_set_backlight(top_lcd, mode_flag, 1);   /* 0x3c075 low nibble + status_ctx field 10 = 1 */
        (void)k10d_shooting_set_field14(1);                  /* resubmit cmd 0x01 with field 10=1, mode=4 */
        check_kernel_call_success_10459fea(25U);
    }

    k10d_usb_set_mode(K10D_USB_MODE_OFF);
    k10d_lvgl_display_shutdown();

    if (top_lcd) {
        top_lcd_ctrl_flush(top_lcd);
    }
    void *st = allow_wake_resume ? get_status_channel() : NULL;
    for (;;) {
        check_kernel_call_success_10459fea(allow_wake_resume ? 250U : 500U);
        if (allow_wake_resume && st) {
            k10d_btn_pkt_t pkt;
            memset(&pkt, 0, sizeof(pkt));
            cpucom_button_status_new(&pkt);
            cpucom_status_get_pkt_a(st, &pkt);
            uint8_t any_nz = 0U;
            for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
            if (any_nz != 0U && (pkt.data[0] & 0x04U) == 0U) {
                /* User flipped power switch ON before rail dropped -> resume normal boot */
                memcpy(g_prev_btn, pkt.data, 9);
                g_pwr_was_on = 1U;
                g_pwr_off_cnt = 0U;
                g_pwr_off_sent = 0U;
                k10d_usb_set_mode(K10D_USB_MODE_CDC);
                return;
            }
        }
        if (top_lcd) {
            top_lcd_ctrl_flush(top_lcd);
        }
    }
}

static int l_cam_power_off(lua_State *L) {
    void *st = get_status_channel();
    if (!st) { lua_pushboolean(L, 0); return 1; }
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    cpucom_status_get_pkt_a(st, &pkt);
    int force_sleep = lua_toboolean(L, 1);
    int switch_is_on = ((pkt.data[0] & 0x04U) == 0U);
    if (!force_sleep && switch_is_on) {
        /* Physical switch is ON — refuse to cut power unless explicit force=true (Auto Power Off / remote sleep) */
        lua_pushboolean(L, 0);
        return 1;
    }
    /* Never allow software Auto-Power-Off while USB VBUS is physically connected (GPIO107 bit 7 == 0):
     * a USB Bus Reset clearing g_u.configured would otherwise trap UI_TID in the power-off loop! */
    if (force_sleep && switch_is_on &&
        ((*(const volatile uint8_t *)(uintptr_t)0x50000107U) & 0x80U) == 0U) {
        lua_pushboolean(L, 0);
        return 1;
    }

    /* CRITICAL (Companion power_asic_ops_4.c:205): when Power Switch is ON (Auto-Power-Off sleep),
     * mode_flag MUST be 1 (not 0!), otherwise Companion fails to latch BITS8(0x3c066).b4 and
     * immediately powers the Main CPU right back on in an infinite battery-killing reboot loop! */
    uint8_t mode_flag = (force_sleep && switch_is_on) ? 1U : 0U;
    k10d_hw_power_off_exec(mode_flag, 0);
    lua_pushboolean(L, 1);
    return 1;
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
    uint32_t rc_val = cpucom_release_count_get_value(&rc);
    lua_pushinteger(L, (lua_Integer)rc_val); lua_setfield(L, -2, "shutter_cnt");
    lua_pushinteger(L, (lua_Integer)rc_val); lua_setfield(L, -2, "shutter_count");
    lua_pushinteger(L, (int)ln.d[0]); lua_setfield(L, -2, "lens_id");
    int ln_f1  = cpucom_lens_info_get_field(&ln, 1);
    int ln_f8  = cpucom_lens_info_get_field(&ln, 8);
    int ln_f14 = cpucom_lens_info_get_field(&ln, 0x14);
    int ln_f36 = cpucom_lens_info_get_field(&ln, 0x36);
    int smart_lens = (ln_f1 >= 3) ? 1 : 0;
    int focal_mm = 0;
    if (smart_lens && ln_f14 >= 0x40) {
        int fl_x100 = compute_exposure_value_from_table(
            0U, ln_f14 & 0xff, (uint32_t)(ln_f36 & 0xff), ln_f1 & 0xff, (short)ln_f8);
        if (fl_x100 > 0) focal_mm = (fl_x100 + 50) / 100;
    }
    lua_pushboolean(L, smart_lens); lua_setfield(L, -2, "smart_lens");
    lua_pushinteger(L, ln_f1);      lua_setfield(L, -2, "lens_mount_type");
    lua_pushinteger(L, focal_mm);   lua_setfield(L, -2, "lens_focal_mm");
    return 1;
}

/* ---- `ui` Lua module (thin LVGL 9.2 bindings) ---- */
/* ---- Immediate-Mode LVGL Frame Reconciler + 6-Screen LRU Cache ----
 * Screens call ui.frame(key) instead of ui.clear(). Up to 6 distinct screen keys
 * stay alive in SDRAM as separate lv_obj_t screens (LRU-evicted on the 7th):
 *   - Same-screen redraw: walks slots[] in draw order, diffs all props in C,
 *     and mutates ONLY changed widgets (0 allocs, minimal dirty rects).
 *   - Cached screen switch (e.g. info <-> fn <-> menu <-> lut): calls
 *     lv_screen_load() on the cached screen and diffs in place (0 lv_obj_clean,
 *     0 lv_obj_create, 0 style reallocations!).
 *   - Hand-rolled retained setters (ui.set_box/color/bar/rect/vis) sync back
 *     into slots[] so both paths stay 100% cache-coherent. */
#define K10D_UI_MAX_SLOTS          192U
#define K10D_UI_MAX_CACHED_SCREENS   6U

enum {
    K10D_SLOT_NONE         = 0,
    K10D_SLOT_BOX          = 1,
    K10D_SLOT_LABEL        = 2,
    K10D_SLOT_LABEL_CENTER = 3,
    K10D_SLOT_BAR          = 4
};

typedef struct {
    lv_obj_t *obj;
    uint8_t   kind;
    uint8_t   hidden;
    int16_t   x;
    int16_t   y;
    int16_t   w;
    int16_t   h;
    uint32_t  bg;
    uint32_t  border;
    int16_t   rad;
    int16_t   bw;
} k10d_ui_slot_t;

typedef struct {
    lv_obj_t      *scr;
    k10d_ui_slot_t slots[K10D_UI_MAX_SLOTS];
    uint32_t       slot_count;
    uint32_t       last_used;
    uint32_t       bg;
    uint8_t        bg_set;
    uint8_t        overflow;
    char           key[48];
} k10d_ui_scr_cache_t;

static k10d_ui_scr_cache_t g_ui_cache[K10D_UI_MAX_CACHED_SCREENS];
static uint8_t  g_ui_cache_inited;
static uint32_t g_ui_cur_cache;
static uint32_t g_ui_lru_clock;
static uint32_t g_ui_frame_cursor;
static uint8_t  g_ui_frame_active;
static uint32_t g_ui_perf_renders;
static uint32_t g_ui_perf_slot_hits;
static uint32_t g_ui_perf_slot_rebuilds;
static uint32_t g_ui_perf_last_ms;
static uint32_t g_ui_perf_total_ms;

static k10d_ui_scr_cache_t *k10d_ui_ensure_cache(void) {
    if (!g_ui_cache_inited) {
        g_ui_cache[0].scr = lv_screen_active();
        g_ui_cur_cache    = 0U;
        g_ui_cache_inited = 1U;
    }
    return &g_ui_cache[g_ui_cur_cache];
}

static k10d_ui_slot_t *k10d_ui_find_slot(lv_obj_t *obj) {
    if (!g_ui_cache_inited || !obj) return NULL;
    k10d_ui_scr_cache_t *c = &g_ui_cache[g_ui_cur_cache];
    for (uint32_t i = 0U; i < c->slot_count; i++) {
        if (c->slots[i].obj == obj) return &c->slots[i];
    }
    return NULL;
}

static void k10d_ui_reset_cache_entry(k10d_ui_scr_cache_t *c) {
    c->slot_count = 0U;
    c->bg_set     = 0U;
    c->bg         = 0U;
    c->overflow   = 0U;
    c->key[0]     = '\0';
    if (c->scr) {
        lv_obj_clean(c->scr);
    }
}

static void k10d_ui_reset_screen(void) {
    k10d_ui_scr_cache_t *c = k10d_ui_ensure_cache();
    g_ui_frame_cursor = 0U;
    g_ui_frame_active = 0U;
    k10d_ui_reset_cache_entry(c);
    if (c->scr) lv_obj_invalidate(c->scr);
    k10d_lvgl_mark_full_redraw();
}

static void k10d_ui_truncate_slots(k10d_ui_scr_cache_t *c, uint32_t from_idx) {
    for (uint32_t i = c->slot_count; i > from_idx; i--) {
        lv_obj_t *o = c->slots[i - 1U].obj;
        if (o) lv_obj_delete(o);
        c->slots[i - 1U].obj    = NULL;
        c->slots[i - 1U].kind   = K10D_SLOT_NONE;
        c->slots[i - 1U].hidden = 0U;
    }
    c->slot_count = from_idx;
}

static int l_ui_clear(lua_State *L) {
    (void)L;
    k10d_ui_reset_screen();
    return 0;
}

static int l_ui_frame(lua_State *L) {
    const char *key = luaL_optstring(L, 1, "");
    k10d_ui_scr_cache_t *cur = k10d_ui_ensure_cache();

    if (key[0] == '\0') {
        k10d_ui_reset_screen();
        lua_pushboolean(L, 0);
        return 1;
    }

    /* 1. Fast check: already in cache (active OR one of the other cached screens)? */
    for (uint32_t i = 0U; i < K10D_UI_MAX_CACHED_SCREENS; i++) {
        k10d_ui_scr_cache_t *c = &g_ui_cache[i];
        if (c->scr && !c->overflow && c->slot_count > 0U && strcmp(c->key, key) == 0) {
            if (i != g_ui_cur_cache) {
                g_ui_cur_cache = i;
                lv_screen_load(c->scr);
                k10d_lvgl_mark_full_redraw();
            }
            c->last_used      = ++g_ui_lru_clock;
            g_ui_frame_active = 1U;
            g_ui_frame_cursor = 0U;
            lua_pushboolean(L, 1); /* true = retained screen cache hit! */
            return 1;
        }
    }

    /* 2. Cache miss: reuse active slot if empty/cleared, else allocate free slot, else evict LRU */
    uint32_t target = g_ui_cur_cache;
    if (cur->key[0] != '\0') {
        int found = -1;
        for (uint32_t i = 0U; i < K10D_UI_MAX_CACHED_SCREENS; i++) {
            if (!g_ui_cache[i].scr || g_ui_cache[i].key[0] == '\0') {
                found = (int)i;
                break;
            }
        }
        if (found >= 0) {
            target = (uint32_t)found;
        } else {
            uint32_t best_lru = 0xffffffffU;
            for (uint32_t i = 0U; i < K10D_UI_MAX_CACHED_SCREENS; i++) {
                if (i == g_ui_cur_cache) continue;
                if (g_ui_cache[i].last_used < best_lru) {
                    best_lru = g_ui_cache[i].last_used;
                    target = i;
                }
            }
        }
    }

    k10d_ui_scr_cache_t *dst = &g_ui_cache[target];
    if (!dst->scr) {
        dst->scr = lv_obj_create(NULL);
        lv_obj_remove_flag(dst->scr, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_border_width(dst->scr, 0, 0);
        lv_obj_set_style_radius(dst->scr, 0, 0);
        lv_obj_set_style_pad_all(dst->scr, 0, 0);
    }
    k10d_ui_reset_cache_entry(dst);
    if (target != g_ui_cur_cache) {
        g_ui_cur_cache = target;
        lv_screen_load(dst->scr);
    }
    lv_obj_invalidate(dst->scr);
    k10d_lvgl_mark_full_redraw();

    size_t n = strlen(key);
    if (n >= sizeof(dst->key)) n = sizeof(dst->key) - 1U;
    memcpy(dst->key, key, n);
    dst->key[n]       = '\0';
    dst->last_used    = ++g_ui_lru_clock;
    g_ui_frame_active = 1U;
    g_ui_frame_cursor = 0U;
    lua_pushboolean(L, 0); /* false = fresh screen build */
    return 1;
}

static int l_ui_set_bg(lua_State *L) {
    uint32_t rgb = (uint32_t)luaL_checkinteger(L, 1);
    k10d_ui_scr_cache_t *c = k10d_ui_ensure_cache();
    if (c->bg_set && c->bg == rgb) {
        return 0;
    }
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(rgb), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(scr, 0, 0);
    c->bg = rgb;
    c->bg_set = 1U;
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
    uint8_t want_hide = (w <= 0 || h <= 0) ? 1U : 0U;
    k10d_ui_scr_cache_t *c = g_ui_frame_active ? k10d_ui_ensure_cache() : NULL;

    if (c) {
        uint32_t idx = g_ui_frame_cursor++;
        if (idx < K10D_UI_MAX_SLOTS) {
            if (idx < c->slot_count && c->slots[idx].kind == K10D_SLOT_BOX && c->slots[idx].obj) {
                k10d_ui_slot_t *s = &c->slots[idx];
                lv_obj_t *obj = s->obj;
                if (want_hide) {
                    if (!s->hidden) {
                        lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
                        s->hidden = 1U;
                    }
                } else {
                    if (s->x != (int16_t)x || s->y != (int16_t)y) {
                        lv_obj_set_pos(obj, x, y);
                        s->x = (int16_t)x; s->y = (int16_t)y;
                    }
                    if (s->w != (int16_t)w || s->h != (int16_t)h) {
                        lv_obj_set_size(obj, w, h);
                        s->w = (int16_t)w; s->h = (int16_t)h;
                    }
                    if (s->bg != bg) {
                        lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
                        s->bg = bg;
                    }
                    if (s->border != border) {
                        lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
                        s->border = border;
                    }
                    if (s->bw != (int16_t)bw) {
                        lv_obj_set_style_border_width(obj, bw, 0);
                        s->bw = (int16_t)bw;
                    }
                    if (s->rad != (int16_t)rad) {
                        lv_obj_set_style_radius(obj, rad, 0);
                        s->rad = (int16_t)rad;
                    }
                    if (s->hidden) {
                        lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
                        s->hidden = 0U;
                    }
                }
                g_ui_perf_slot_hits++;
                lua_pushlightuserdata(L, obj);
                return 1;
            }
            if (idx < c->slot_count) {
                k10d_ui_truncate_slots(c, idx);
            }
        } else {
            c->overflow = 1U;
        }
    }

    lv_obj_t *obj = lv_obj_create(lv_screen_active());
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, want_hide ? 1 : w, want_hide ? 1 : h);
    lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
    lv_obj_set_style_border_width(obj, bw, 0);
    lv_obj_set_style_radius(obj, rad, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);
    if (want_hide) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);

    if (c && g_ui_frame_cursor <= K10D_UI_MAX_SLOTS) {
        uint32_t idx = g_ui_frame_cursor - 1U;
        k10d_ui_slot_t *s = &c->slots[idx];
        s->obj    = obj;
        s->kind   = K10D_SLOT_BOX;
        s->hidden = want_hide;
        s->x      = (int16_t)x;
        s->y      = (int16_t)y;
        s->w      = (int16_t)(want_hide ? 1 : w);
        s->h      = (int16_t)(want_hide ? 1 : h);
        s->bg     = bg;
        s->border = border;
        s->rad    = (int16_t)rad;
        s->bw     = (int16_t)bw;
        if (idx + 1U > c->slot_count) c->slot_count = idx + 1U;
        g_ui_perf_slot_rebuilds++;
    }
    lua_pushlightuserdata(L, obj);
    return 1;
}

static const lv_font_t *k10d_pick_font(int32_t fsz) {
    if (fsz >= 36) return &lv_font_montserrat_36;
    if (fsz >= 28) return &lv_font_montserrat_28;
    if (fsz >= 24) return &lv_font_montserrat_24;
    if (fsz >= 20) return &lv_font_montserrat_20;
    if (fsz >= 18) return &lv_font_montserrat_18;
    return &lv_font_montserrat_16;
}

static int l_ui_label(lua_State *L) {
    const char *txt = luaL_checkstring(L, 1);
    int32_t x = (int32_t)luaL_checkinteger(L, 2);
    int32_t y = (int32_t)luaL_checkinteger(L, 3);
    uint32_t color = (uint32_t)luaL_optinteger(L, 4, 0xF0F0F0);
    int32_t fsz = (int32_t)luaL_optinteger(L, 5, 20);
    const lv_font_t *font = k10d_pick_font(fsz);
    k10d_ui_scr_cache_t *c = g_ui_frame_active ? k10d_ui_ensure_cache() : NULL;

    if (c) {
        uint32_t idx = g_ui_frame_cursor++;
        if (idx < K10D_UI_MAX_SLOTS) {
            if (idx < c->slot_count && c->slots[idx].kind == K10D_SLOT_LABEL && c->slots[idx].obj) {
                k10d_ui_slot_t *s = &c->slots[idx];
                lv_obj_t *lbl = s->obj;
                const char *cur = lv_label_get_text(lbl);
                if (!cur || strcmp(cur, txt) != 0) {
                    lv_label_set_text(lbl, txt);
                }
                if (s->x != (int16_t)x || s->y != (int16_t)y) {
                    lv_obj_set_pos(lbl, x, y);
                    s->x = (int16_t)x; s->y = (int16_t)y;
                }
                if (s->bg != color) {
                    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
                    s->bg = color;
                }
                if (k10d_pick_font(s->rad) != font) {
                    lv_obj_set_style_text_font(lbl, font, 0);
                    s->rad = (int16_t)fsz;
                }
                if (s->hidden) {
                    lv_obj_remove_flag(lbl, LV_OBJ_FLAG_HIDDEN);
                    s->hidden = 0U;
                }
                g_ui_perf_slot_hits++;
                lua_pushlightuserdata(L, lbl);
                return 1;
            }
            if (idx < c->slot_count) {
                k10d_ui_truncate_slots(c, idx);
            }
        } else {
            c->overflow = 1U;
        }
    }

    lv_obj_t *lbl = lv_label_create(lv_screen_active());
    lv_label_set_text(lbl, txt);
    lv_obj_set_pos(lbl, x, y);
    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
    lv_obj_set_style_text_font(lbl, font, 0);

    if (c && g_ui_frame_cursor <= K10D_UI_MAX_SLOTS) {
        uint32_t idx = g_ui_frame_cursor - 1U;
        k10d_ui_slot_t *s = &c->slots[idx];
        s->obj    = lbl;
        s->kind   = K10D_SLOT_LABEL;
        s->hidden = 0U;
        s->x      = (int16_t)x;
        s->y      = (int16_t)y;
        s->w      = 0;
        s->h      = 0;
        s->bg     = color;
        s->border = 0U;
        s->rad    = (int16_t)fsz;
        s->bw     = 0;
        if (idx + 1U > c->slot_count) c->slot_count = idx + 1U;
        g_ui_perf_slot_rebuilds++;
    }
    lua_pushlightuserdata(L, lbl);
    return 1;
}

static int l_ui_label_center(lua_State *L) {
    const char *txt = luaL_checkstring(L, 1);
    int32_t y = (int32_t)luaL_checkinteger(L, 2);
    uint32_t color = (uint32_t)luaL_optinteger(L, 3, 0xF0F0F0);
    int32_t fsz = (int32_t)luaL_optinteger(L, 4, 20);
    const lv_font_t *font = k10d_pick_font(fsz);
    k10d_ui_scr_cache_t *c = g_ui_frame_active ? k10d_ui_ensure_cache() : NULL;

    if (c) {
        uint32_t idx = g_ui_frame_cursor++;
        if (idx < K10D_UI_MAX_SLOTS) {
            if (idx < c->slot_count && c->slots[idx].kind == K10D_SLOT_LABEL_CENTER && c->slots[idx].obj) {
                k10d_ui_slot_t *s = &c->slots[idx];
                lv_obj_t *lbl = s->obj;
                const char *cur = lv_label_get_text(lbl);
                if (!cur || strcmp(cur, txt) != 0) {
                    lv_label_set_text(lbl, txt);
                }
                if (s->bg != color) {
                    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
                    s->bg = color;
                }
                if (k10d_pick_font(s->rad) != font) {
                    lv_obj_set_style_text_font(lbl, font, 0);
                    s->rad = (int16_t)fsz;
                }
                if (s->y != (int16_t)y) {
                    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, y);
                    s->y = (int16_t)y;
                }
                if (s->hidden) {
                    lv_obj_remove_flag(lbl, LV_OBJ_FLAG_HIDDEN);
                    s->hidden = 0U;
                }
                g_ui_perf_slot_hits++;
                lua_pushlightuserdata(L, lbl);
                return 1;
            }
            if (idx < c->slot_count) {
                k10d_ui_truncate_slots(c, idx);
            }
        } else {
            c->overflow = 1U;
        }
    }

    lv_obj_t *lbl = lv_label_create(lv_screen_active());
    lv_label_set_text(lbl, txt);
    lv_obj_set_style_text_color(lbl, lv_color_hex(color), 0);
    lv_obj_set_style_text_font(lbl, font, 0);
    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, y);

    if (c && g_ui_frame_cursor <= K10D_UI_MAX_SLOTS) {
        uint32_t idx = g_ui_frame_cursor - 1U;
        k10d_ui_slot_t *s = &c->slots[idx];
        s->obj    = lbl;
        s->kind   = K10D_SLOT_LABEL_CENTER;
        s->hidden = 0U;
        s->x      = 0;
        s->y      = (int16_t)y;
        s->w      = 0;
        s->h      = 0;
        s->bg     = color;
        s->border = 0U;
        s->rad    = (int16_t)fsz;
        s->bw     = 0;
        if (idx + 1U > c->slot_count) c->slot_count = idx + 1U;
        g_ui_perf_slot_rebuilds++;
    }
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
    k10d_ui_scr_cache_t *c = g_ui_frame_active ? k10d_ui_ensure_cache() : NULL;

    if (c) {
        uint32_t idx = g_ui_frame_cursor++;
        if (idx < K10D_UI_MAX_SLOTS) {
            if (idx < c->slot_count && c->slots[idx].kind == K10D_SLOT_BAR && c->slots[idx].obj) {
                k10d_ui_slot_t *s = &c->slots[idx];
                lv_obj_t *bar = s->obj;
                if (s->x != (int16_t)x || s->y != (int16_t)y) {
                    lv_obj_set_pos(bar, x, y);
                    s->x = (int16_t)x; s->y = (int16_t)y;
                }
                if (s->w != (int16_t)w || s->h != (int16_t)h) {
                    lv_obj_set_size(bar, w, h);
                    s->w = (int16_t)w; s->h = (int16_t)h;
                }
                if (s->rad != (int16_t)val) {
                    lv_bar_set_value(bar, val, LV_ANIM_OFF);
                    s->rad = (int16_t)val;
                }
                if (s->bg != col) {
                    lv_obj_set_style_bg_color(bar, lv_color_hex(col), LV_PART_INDICATOR);
                    s->bg = col;
                }
                if (s->hidden) {
                    lv_obj_remove_flag(bar, LV_OBJ_FLAG_HIDDEN);
                    s->hidden = 0U;
                }
                g_ui_perf_slot_hits++;
                lua_pushlightuserdata(L, bar);
                return 1;
            }
            if (idx < c->slot_count) {
                k10d_ui_truncate_slots(c, idx);
            }
        } else {
            c->overflow = 1U;
        }
    }

    lv_obj_t *bar = lv_bar_create(lv_screen_active());
    lv_obj_set_pos(bar, x, y);
    lv_obj_set_size(bar, w, h);
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, val, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(bar, lv_color_hex(0x2A2D34), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bar, lv_color_hex(col), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 4, LV_PART_INDICATOR);

    if (c && g_ui_frame_cursor <= K10D_UI_MAX_SLOTS) {
        uint32_t idx = g_ui_frame_cursor - 1U;
        k10d_ui_slot_t *s = &c->slots[idx];
        s->obj    = bar;
        s->kind   = K10D_SLOT_BAR;
        s->hidden = 0U;
        s->x      = (int16_t)x;
        s->y      = (int16_t)y;
        s->w      = (int16_t)w;
        s->h      = (int16_t)h;
        s->bg     = col;
        s->border = 0U;
        s->rad    = (int16_t)val;
        s->bw     = 0;
        if (idx + 1U > c->slot_count) c->slot_count = idx + 1U;
        g_ui_perf_slot_rebuilds++;
    }
    lua_pushlightuserdata(L, bar);
    return 1;
}

static int l_ui_set_box(lua_State *L) {
    lv_obj_t *obj = (lv_obj_t *)lua_touserdata(L, 1);
    uint32_t bg = (uint32_t)luaL_checkinteger(L, 2);
    uint32_t border = (uint32_t)luaL_checkinteger(L, 3);
    int32_t bw = (int32_t)luaL_optinteger(L, 4, 1);
    if (obj) {
        lv_color_t c_bg = lv_color_hex(bg);
        lv_color_t c_bd = lv_color_hex(border);
        if (!lv_color_eq(lv_obj_get_style_bg_color(obj, LV_PART_MAIN), c_bg)) {
            lv_obj_set_style_bg_color(obj, c_bg, 0);
        }
        if (!lv_color_eq(lv_obj_get_style_border_color(obj, LV_PART_MAIN), c_bd)) {
            lv_obj_set_style_border_color(obj, c_bd, 0);
        }
        if (lv_obj_get_style_border_width(obj, LV_PART_MAIN) != bw) {
            lv_obj_set_style_border_width(obj, bw, 0);
        }
        k10d_ui_slot_t *s = k10d_ui_find_slot(obj);
        if (s) { s->bg = bg; s->border = border; s->bw = (int16_t)bw; }
    }
    return 0;
}

static int l_ui_set_text(lua_State *L) {
    lv_obj_t *lbl = (lv_obj_t *)lua_touserdata(L, 1);
    const char *txt = luaL_checkstring(L, 2);
    if (lbl) {
        const char *cur = lv_label_get_text(lbl);
        if (!cur || strcmp(cur, txt) != 0) {
            lv_label_set_text(lbl, txt);
        }
    }
    return 0;
}

static int l_ui_set_color(lua_State *L) {
    lv_obj_t *lbl = (lv_obj_t *)lua_touserdata(L, 1);
    uint32_t col = (uint32_t)luaL_checkinteger(L, 2);
    if (lbl) {
        lv_color_t c = lv_color_hex(col);
        if (!lv_color_eq(lv_obj_get_style_text_color(lbl, LV_PART_MAIN), c)) {
            lv_obj_set_style_text_color(lbl, c, 0);
        }
        k10d_ui_slot_t *s = k10d_ui_find_slot(lbl);
        if (s) s->bg = col;
    }
    return 0;
}

static int l_ui_set_bar(lua_State *L) {
    lv_obj_t *bar = (lv_obj_t *)lua_touserdata(L, 1);
    int32_t val = (int32_t)luaL_checkinteger(L, 2);
    if (bar && lv_bar_get_value(bar) != val) {
        lv_bar_set_value(bar, val, LV_ANIM_OFF);
        k10d_ui_slot_t *s = k10d_ui_find_slot(bar);
        if (s) s->rad = (int16_t)val;
    }
    return 0;
}

static int l_ui_set_rect(lua_State *L) {
    lv_obj_t *obj = (lv_obj_t *)lua_touserdata(L, 1);
    int32_t x = (int32_t)luaL_checkinteger(L, 2);
    int32_t y = (int32_t)luaL_checkinteger(L, 3);
    int32_t w = (int32_t)luaL_checkinteger(L, 4);
    int32_t h = (int32_t)luaL_checkinteger(L, 5);
    if (obj) {
        if (lv_obj_get_style_x(obj, LV_PART_MAIN) != x ||
            lv_obj_get_style_y(obj, LV_PART_MAIN) != y) {
            lv_obj_set_pos(obj, x, y);
        }
        if (lv_obj_get_style_width(obj, LV_PART_MAIN) != w ||
            lv_obj_get_style_height(obj, LV_PART_MAIN) != h) {
            lv_obj_set_size(obj, w, h);
        }
        k10d_ui_slot_t *s = k10d_ui_find_slot(obj);
        if (s) { s->x = (int16_t)x; s->y = (int16_t)y; s->w = (int16_t)w; s->h = (int16_t)h; }
    }
    return 0;
}

static int l_ui_set_vis(lua_State *L) {
    lv_obj_t *obj = (lv_obj_t *)lua_touserdata(L, 1);
    int vis = lua_toboolean(L, 2);
    if (obj) {
        int is_hid = lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN) ? 1 : 0;
        if (vis && is_hid) {
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
        } else if (!vis && !is_hid) {
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
        }
        k10d_ui_slot_t *s = k10d_ui_find_slot(obj);
        if (s) s->hidden = vis ? 0U : 1U;
    }
    return 0;
}

static int l_ui_render(lua_State *L) {
    (void)L;
    if (g_ui_frame_active) {
        k10d_ui_scr_cache_t *c = k10d_ui_ensure_cache();
        for (uint32_t i = g_ui_frame_cursor; i < c->slot_count; i++) {
            k10d_ui_slot_t *s = &c->slots[i];
            if (s->obj && !s->hidden) {
                lv_obj_add_flag(s->obj, LV_OBJ_FLAG_HIDDEN);
                s->hidden = 1U;
            }
        }
        g_ui_frame_active = 0U;
    }
    /* Let LVGL's native dirty-rect tracker flush ONLY invalidated regions! */
    uint32_t t0 = k10d_uptime_ms_low();
    lv_tick_inc(33);
    lv_timer_handler();
    uint32_t dt = k10d_uptime_ms_low() - t0;
    g_ui_perf_renders++;
    g_ui_perf_last_ms = dt;
    g_ui_perf_total_ms += dt;
    return 0;
}

static int l_ui_perf(lua_State *L) {
    int reset = lua_toboolean(L, 1);
    uint32_t fcalls = 0U, fpx = 0U, bskips = 0U, fulls = 0U, fms = 0U;
    k10d_lvgl_get_perf(&fcalls, &fpx, &bskips, &fulls, &fms, reset);
    k10d_ui_scr_cache_t *c = g_ui_cache_inited ? &g_ui_cache[g_ui_cur_cache] : NULL;
    lua_newtable(L);
    lua_pushinteger(L, (lua_Integer)g_ui_perf_renders);      lua_setfield(L, -2, "renders");
    lua_pushinteger(L, (lua_Integer)g_ui_perf_last_ms);      lua_setfield(L, -2, "last_ms");
    lua_pushinteger(L, (lua_Integer)g_ui_perf_total_ms);     lua_setfield(L, -2, "total_ms");
    lua_pushinteger(L, (lua_Integer)fms);                    lua_setfield(L, -2, "flush_ms");
    lua_pushinteger(L, (lua_Integer)g_ui_perf_slot_hits);    lua_setfield(L, -2, "slot_hits");
    lua_pushinteger(L, (lua_Integer)g_ui_perf_slot_rebuilds);lua_setfield(L, -2, "slot_rebuilds");
    lua_pushinteger(L, (lua_Integer)(c ? c->slot_count : 0U)); lua_setfield(L, -2, "slots");
    lua_pushinteger(L, (lua_Integer)fcalls);                 lua_setfield(L, -2, "flush_calls");
    lua_pushinteger(L, (lua_Integer)fpx);                    lua_setfield(L, -2, "flush_px");
    lua_pushinteger(L, (lua_Integer)bskips);                 lua_setfield(L, -2, "band_skips");
    lua_pushinteger(L, (lua_Integer)fulls);                  lua_setfield(L, -2, "full_redraws");
    lua_pushstring(L, c ? c->key : "");                      lua_setfield(L, -2, "frame_key");
    if (reset) {
        g_ui_perf_renders       = 0U;
        g_ui_perf_slot_hits     = 0U;
        g_ui_perf_slot_rebuilds = 0U;
        g_ui_perf_last_ms       = 0U;
        g_ui_perf_total_ms      = 0U;
    }
    return 1;
}

static int l_cam_usb_mode(lua_State *L) {
    if (lua_gettop(L) >= 1 && lua_isstring(L, 1)) {
        const char *m = lua_tostring(L, 1);
        if (strcmp(m, "msc") == 0) {
            if (k10d_liveview_is_open()) (void)k10d_liveview_close();
            /* Wave 4 W4-3: Unmount SDFS BEFORE handing raw SD block I/O to USB MSC. */
            void *sd_fs = get_sdfs();
            if (sd_fs && g_sd_mount_tried == 2U) {
                (void)sdfs_locked_unmount(sd_fs, "C");
                g_sd_mount_tried = 0U;
            }
            k10d_usb_set_mode(K10D_USB_MODE_MSC);
        } else if (strcmp(m, "cdc") == 0) {
            k10d_usb_set_mode(K10D_USB_MODE_CDC);
            g_sd_mount_tried = 0U; /* force fresh FAT remount after any host MSC writes */
        } else if (strcmp(m, "off") == 0) {
            if (k10d_liveview_is_open()) (void)k10d_liveview_close();
            k10d_usb_set_mode(K10D_USB_MODE_OFF);
            g_sd_mount_tried = 0U;
        }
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
    lua_pushboolean(L, ((*(const volatile uint8_t *)(uintptr_t)0x50000107U) & 0x80U) == 0U);
    lua_setfield(L, -2, "vbus");
    lua_pushinteger(L, (lua_Integer)rx);   lua_setfield(L, -2, "rx");
    lua_pushinteger(L, (lua_Integer)tx);   lua_setfield(L, -2, "tx");
    lua_pushinteger(L, (lua_Integer)rd);   lua_setfield(L, -2, "msc_reads");
    lua_pushinteger(L, (lua_Integer)wr);                 lua_setfield(L, -2, "msc_writes");
    lua_pushinteger(L, (lua_Integer)cmds);               lua_setfield(L, -2, "cdc_cmds");
    lua_pushinteger(L, (lua_Integer)k10d_usb_get_tid()); lua_setfield(L, -2, "usb_tid");
    lua_pushinteger(L, (lua_Integer)g_lua_owner_tid);    lua_setfield(L, -2, "ui_tid");
    lua_pushstring(L, k10d_ui_stage_name());             lua_setfield(L, -2, "ui_stage");
    return 1;
}

void k10d_sdfs_unmount_from_ui(void) {
    void *sd_fs = get_sdfs();
    if (sd_fs && g_sd_mount_tried == 2U) {
        (void)sdfs_locked_unmount(sd_fs, "C");
        g_sd_mount_tried = 0U;
    }
}

static int l_cam_sd_unmount(lua_State *L) {
    int was = (g_sd_mount_tried == 2U) ? 1 : 0;
    k10d_sdfs_unmount_from_ui();
    lua_pushboolean(L, was);
    return 1;
}

static int l_cam_usb_cdc_write(lua_State *L) {
    size_t len = 0;
    const char *s = luaL_checklstring(L, 1, &len);
    k10d_usb_cdc_write(s, len);
    return 0;
}

#ifdef K10D_CORE_BENCH
static int l_cam_core_bench_run(lua_State *L) {
    const char *filter = luaL_optstring(L, 1, "all");
    const char *sd_path = luaL_optstring(L, 2, "C:\\BENCH.CSV");
    uint32_t scale_div = (uint32_t)luaL_optinteger(L, 3, 1);
    int rows = k10d_core_bench_run(filter, sd_path, scale_div);
    uint32_t csv_len = 0U;
    (void)k10d_core_bench_get_csv(&csv_len);
    lua_pushinteger(L, rows);
    lua_pushinteger(L, (lua_Integer)csv_len);
    return 2;
}

static int l_cam_core_bench_csv(lua_State *L) {
    uint32_t len = 0U;
    const char *csv = k10d_core_bench_get_csv(&len);
    lua_pushlstring(L, csv ? csv : "", len);
    return 1;
}
#endif

static int l_cam_boot_root_mask(lua_State *L);

static const luaL_Reg k10d_cam_lib[] = {
    {"model",             l_cam_model},
    {"fw_version",        l_cam_fw_version},
    {"override_status",   l_cam_override_status},
    {"setting_get",       l_cam_setting_get},
    {"setting_set",       l_cam_setting_set},
    {"settings_save",     l_cam_settings_save},
    {"reset_settings",    l_cam_reset_settings},
    {"sync_companion",    l_cam_sync_companion},
    {"set_iso",           l_cam_set_iso},
    {"set_tv",            l_cam_set_tv},
    {"set_ev",            l_cam_set_ev},
    {"shutter_fire",      l_cam_shutter_fire},
    {"remote_mode",       l_cam_remote_mode},
    {"temp_c",            l_cam_temp_c},
    {"abort_clear",       l_cam_abort_clear},
    {"set_spinner",       l_cam_set_spinner},
    {"set_menu_abort",    l_cam_set_menu_abort},
    {"stack_clear",       l_cam_stack_clear},
    {"stack_add",         l_cam_stack_add},
    {"stack_finish",      l_cam_stack_finish},
    {"stack_count",       l_cam_stack_count},
    {"format_sd",         l_cam_format_sd},
    {"sd_unmount",        l_cam_sd_unmount},
    {"delete_file",       l_cam_delete_file},
    {"set_file_protect",  l_cam_set_file_protect},
    {"get_file_attr",     l_cam_get_file_attr},
    {"read_sd_file",      l_cam_read_sd_file},
    {"write_sd_file",     l_cam_write_sd_file},
    {"write_file",        l_cam_write_sd_file},
    {"append_sd_file",    l_cam_append_sd_file},
    {"list_dir",          l_cam_list_dir},
    {"boot_root_mask",    l_cam_boot_root_mask},
    {"sd_free_kb",        l_cam_sd_free_kb},
    {"sd_info",           l_cam_sd_info},
    {"mem_info",          l_cam_mem_info},
    {"run_sd_script",     l_cam_run_sd_script},
    {"reload_default_ui", l_cam_reload_default_ui},
    {"poll_input",        l_cam_poll_input},
    {"input_health",      l_cam_input_health},
    {"telemetry",         l_cam_telemetry},
    {"ae_info",           l_cam_ae_info},
    {"af_info",           l_cam_af_info},
    {"lens_info",         l_cam_lens_info},
    {"comp_read",         l_cam_comp_read},
    {"safox_read",        l_cam_safox_read},
    {"strobe_info",       l_cam_strobe_info},
    {"sr_info",           l_cam_sr_info},
    {"ev_code_to_tenths", l_cam_ev_code_to_tenths},
    {"ev_index_to_code",  l_cam_ev_index_to_code},
    {"mmio_read8",        l_cam_mmio_read8},
    {"mmio_read16",       l_cam_mmio_read16},
    {"mmio_read32",       l_cam_mmio_read32},
    {"mmio_write8",       l_cam_mmio_write8},
    {"mmio_write16",      l_cam_mmio_write16},
    {"mmio_write32",      l_cam_mmio_write32},
    {"arena_info",        l_cam_arena_info},
    {"arena_peek",        l_cam_arena_peek},
    {"arena_poke",        l_cam_arena_poke},
    {"prime_set_awb",     l_cam_prime_set_awb},
    {"prime_set_ccm",     l_cam_prime_set_ccm},
    {"prime_set_chroma",  l_cam_prime_set_chroma},
    {"prime_eval_ccm",    l_cam_prime_eval_ccm},
    {"prime_deint",       l_cam_prime_deint},
    {"prime_b2y",         l_cam_prime_b2y},
    {"prime_desqueeze",   l_cam_prime_desqueeze},
    {"prime_jpeg_encode", l_cam_prime_jpeg_encode},
    {"prime_write_dcim_jpeg", l_cam_prime_write_dcim_jpeg},
    {"prime_write_dcim_desqueeze_jpeg", l_cam_prime_write_dcim_desqueeze_jpeg},
    {"prime_write_dcim_raw",  l_cam_prime_write_dcim_raw},
    {"prime_load_raw",        l_cam_prime_load_raw},
    {"prime_decode_last_layer_a", l_cam_prime_decode_last_layer_a},
    {"prime_blit_cap_layer_a",    l_cam_prime_blit_cap_layer_a},
    {"prime_has_cap_ycbcr",       l_cam_prime_has_cap_ycbcr},
    {"ui_aborted",                l_cam_ui_aborted},
    {"ui_preempt_mode",           l_cam_ui_preempt_mode},
    {"raw_ring_push",     l_cam_raw_ring_push},
    {"raw_ring_has",      l_cam_raw_ring_has},
    {"raw_ring_load",     l_cam_raw_ring_load},
    {"raw_ring_info",     l_cam_raw_ring_info},
    {"raw_hist",          l_cam_raw_hist},
    {"lab_analyze_raw",   l_cam_lab_analyze_raw},
    {"lab_apply_dev",     l_cam_lab_apply_dev},
    {"lab_preview_raw",   l_cam_lab_preview_raw},
    {"lab_run_dct",       l_cam_lab_run_dct},
    {"lab_run_nr_layer_a",l_cam_lab_run_nr_layer_a},
    {"lab_measure_bot_ob",l_cam_lab_measure_bot_ob},
    {"lab_apply_hw_ob",   l_cam_lab_apply_hw_ob},
    {"lab_run_ys_garrote",l_cam_lab_run_ys_garrote},
    {"lab_prepare_high_iso", l_cam_lab_prepare_high_iso},
    {"lab_set_preview_loupe", l_cam_lab_set_preview_loupe},
    {"lab_hw_miss_count", l_cam_lab_hw_miss_count},
    {"ext_iso",           l_cam_ext_iso},
    {"dct_focus_peak",    l_cam_dct_focus_peak},
    {"k10f_load",         l_cam_k10f_load},
    {"k10f_rom_list",     l_cam_k10f_rom_list},
    {"k10f_clear",        l_cam_k10f_clear},
    {"k10f_info",         l_cam_k10f_info},
    {"k10f_apply_b2y",    l_cam_k10f_apply_b2y},
    {"k10f_run_post",     l_cam_k10f_run_post},
    {"k10f_preview_raw",  l_cam_k10f_preview_raw},
    {"k10f_preview_layer_a", l_cam_k10f_preview_layer_a},
    {"k10f_apply_fx_layer_a", l_cam_k10f_apply_fx_layer_a},
    {"k10f_apply_fx_capture", l_cam_k10f_apply_fx_capture},
    {"k10f_apply_dehaze_layer_a", l_cam_k10f_apply_dehaze_layer_a},
    {"k10f_apply_dehaze_capture", l_cam_k10f_apply_dehaze_capture},
    {"k10f_save",         l_cam_k10f_save},
    {"lab_zebra_overlay", l_cam_lab_zebra_overlay},
    {"lab_raw_loupe",     l_cam_lab_raw_loupe},
    {"lab_preview_begin_offscreen", l_cam_lab_preview_begin_offscreen},
    {"lab_preview_end_offscreen",   l_cam_lab_preview_end_offscreen},
    {"lab_split_before",  l_cam_lab_split_before},
    {"lab_split_wipe",    l_cam_lab_split_wipe},
    {"lab_split_restore_after", l_cam_lab_split_restore_after},
    {"lab_aspect_mask",   l_cam_lab_aspect_mask},
    {"lab_desqueeze_layer_a", l_cam_lab_desqueeze_layer_a},
    {"lab_set_preview_crop",  l_cam_lab_set_preview_crop},
    {"lab_fit_crop_layer_a",  l_cam_lab_fit_crop_layer_a},
    {"prime_crop",        l_cam_prime_crop},
    {"contact_sheet_init",l_cam_contact_sheet_init},
    {"contact_sheet_tile",l_cam_contact_sheet_tile},
    {"contact_sheet_commit",l_cam_contact_sheet_commit},
    {"gallery_frame",     l_cam_gallery_frame},
    {"diptych_init",      l_cam_diptych_init},
    {"diptych_slot",      l_cam_diptych_slot},
    {"diptych_finish",    l_cam_diptych_finish},
    {"artist",            l_cam_artist},
    {"raw_exif",          l_cam_raw_exif},
    {"display_info",      l_cam_display_info},
    {"set_lcd_brightness",l_cam_set_lcd_brightness},
    {"set_lcd_power",     l_cam_set_lcd_power},
    {"lcd_is_on",         l_cam_lcd_is_on},
    {"power_off",         l_cam_power_off},
    {"hw_sensors",        l_cam_hw_sensors},
    {"sd_led",            l_cam_sd_led},
    {"layer_a_preview",      l_cam_layer_a_preview},
    {"layer_a_preview_real", l_cam_layer_a_preview_real},
    {"capture_bmp",       l_cam_capture_bmp},
    {"load_bmp_layer_a",  l_cam_load_bmp_layer_a},
    {"capture_jpeg",      l_cam_capture_jpeg},
    {"save_layer_a_jpeg", l_cam_save_layer_a_jpeg},
    {"load_jpeg_layer_a", l_cam_load_jpeg_layer_a},
    {"jpeg_exif",         l_cam_jpeg_exif},
    {"list_dcim",         l_cam_list_dcim},
    {"list_dcim_dirs",    l_cam_list_dcim_dirs},
    {"layer_a_rgb_stats", l_cam_layer_a_rgb_stats},
    {"layer_a_redevelop", l_cam_layer_a_redevelop},
    {"layer_a_zoom",      l_cam_layer_a_zoom},
    {"layer_a_clear",     l_cam_layer_a_clear},
    {"layer_a_draw_thumb",l_cam_layer_a_draw_thumb},
    {"layer_a_thumb_save",l_cam_layer_a_thumb_save},
    {"layer_a_thumb_commit",l_cam_layer_a_thumb_commit},
    {"rtc_now",           l_cam_rtc_now},
    {"rtc_table",         l_cam_rtc_table},
    {"rtc_set",           l_cam_rtc_set},
    {"rtc_hw_sync",       l_cam_rtc_hw_sync},
    {"rtc_time_for_city", l_cam_rtc_time_for_city},
    {"world_city_info",   l_cam_world_city_info},
    {"dust_removal",      l_cam_dust_removal},
    {"switch_state",      l_cam_switch_state},
    {"backup_per_unit",   l_cam_backup_per_unit},
    {"dump_diag",         l_cam_dump_diag},
    {"uptime_ms",         l_cam_uptime_ms},
    {"calendar_days_in_month", l_cam_calendar_days_in_month},
    {"calendar_is_leap",  l_cam_calendar_is_leap},
    {"battery",           l_cam_battery},
    {"top_lcd",           l_cam_top_lcd},
    {"enter_shooting",    l_cam_enter_shooting},
    {"leave_shooting",    l_cam_leave_shooting},
    {"sync_shooting_settings", l_cam_sync_shooting_settings},
    {"arm_ccd",           l_cam_arm_ccd},
    {"ccd_seq",           l_cam_ccd_seq},
    {"wait_ccd",          l_cam_wait_ccd},
    {"capture_dark",      l_cam_capture_dark},
    {"dark_stats",        l_cam_dark_stats},
    {"body_id",           l_cam_body_id},
    {"dark_cal_info",     l_cam_dark_cal_info},
    {"dark_cal_load",     l_cam_dark_cal_load},
    {"calibrate_dark",    l_cam_calibrate_dark},
    {"lab_hw_hot_pixel_count", l_cam_lab_hw_hot_pixel_count},
    {"lab_hw_hot_pixel_scrub", l_cam_lab_hw_hot_pixel_scrub},
    {"lab_hw_dark_sub",   l_cam_lab_hw_dark_sub},
    {"lab_hw_raw_blend",  l_cam_lab_hw_raw_blend},
    {"lab_embed_raw_thumb", l_cam_lab_embed_raw_thumb},
    {"lab_recover_raw_journal", l_cam_lab_recover_raw_journal},
    {"lab_save_raw_thumb", l_cam_lab_save_raw_thumb},
    {"shooting_status",   l_cam_shooting_status},
    {"shooting_set_field14", l_cam_shooting_set_field14},
    {"afe_gains",         l_cam_afe_gains},
    {"afe_dig_gains",     l_cam_afe_dig_gains},
    {"ccd_pack",          l_cam_ccd_pack},
    {"afe_info",          l_cam_afe_info},
    {"afe_spi_read",      l_cam_afe_spi_read},
    {"afe_spi_write",     l_cam_afe_spi_write},
    {"afe_spi_patch",     l_cam_afe_spi_patch},
    {"afe_spi_log",       l_cam_afe_spi_log},
    {"lv_open",           l_cam_lv_open},
    {"lv_close",          l_cam_lv_close},
    {"lv_status",         l_cam_lv_status},
    {"lv_touch",          l_cam_lv_touch},
    {"lv_frame",          l_cam_lv_frame},
    {"lv_fast_tg",        l_cam_lv_fast_tg},
    {"prime_norm_f1",     l_cam_prime_norm_f1},
    {"cap_diag",          l_cam_cap_diag},
    {"probe_400a",        l_cam_probe_400a},
    {"probe_rescon",      l_cam_probe_rescon},
    {"probe_b2y",         l_cam_probe_b2y},
    {"bench_prime",       l_cam_bench_prime},
    {"boot_status",       l_cam_boot_status},
    {"boot_unlock",       l_cam_boot_unlock},
    {"boot_relock",       l_cam_boot_relock},
    {"boot_restore_sd",   l_cam_boot_restore_sd},
    {"ram_kernel_load",   l_cam_ram_kernel_load},
    {"ram_kernel_load_hex", l_cam_ram_kernel_load_hex},
    {"ram_kernel_call",   l_cam_ram_kernel_call},
    {"ram_kernel_regs",   l_cam_ram_kernel_regs},
    {"ram_kernel_info",   l_cam_ram_kernel_info},
#ifdef K10D_CORE_BENCH
    {"core_bench_run",    l_cam_core_bench_run},
    {"core_bench_csv",    l_cam_core_bench_csv},
#endif
    {"usb_mode",          l_cam_usb_mode},
    {"usb_stats",         l_cam_usb_stats},
    {"usb_cdc_write",     l_cam_usb_cdc_write},
    {"sleep",             l_cam_sleep},
    {NULL, NULL}
};

static const luaL_Reg k10d_ui_lib[] = {
    {"clear",        l_ui_clear},
    {"frame",        l_ui_frame},
    {"set_bg",       l_ui_set_bg},
    {"box",          l_ui_box},
    {"label",        l_ui_label},
    {"label_center", l_ui_label_center},
    {"bar",          l_ui_bar},
    {"set_box",      l_ui_set_box},
    {"set_text",     l_ui_set_text},
    {"set_color",    l_ui_set_color},
    {"set_bar",      l_ui_set_bar},
    {"set_rect",     l_ui_set_rect},
    {"set_vis",      l_ui_set_vis},
    {"render",       l_ui_render},
    {"perf",         l_ui_perf},
    {NULL, NULL}
};

/*
 * Built-in ROM Lua UI replicating the authentic Pentax K10D stock menus:
 *   - 4-tab Main Menu: Rec Mode | Playback | Set-up | Custom Setting
 *   - Shooting Info screen (toggle with MENU / INFO)
 *   - Wired to live CameraSettingsStore + live K10D keypad & e-dials!
 */
/* Built-in Lua UI auto-generated from custom/lua/*.lua by custom/build_custom.py */
#include "builtin_lua.inc"

static size_t k10d_rom_lua_len(void) {
    return (size_t)K10D_STOCK_MENUS_LUA_LEN;
}

static int str_eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        char ca = (*a >= 'a' && *a <= 'z') ? (char)(*a - 32) : *a;
        char cb = (*b >= 'a' && *b <= 'z') ? (char)(*b - 32) : *b;
        if (ca != cb) return 0;
        a++; b++;
    }
    return (*a == '\0' && *b == '\0');
}

static int str_ends_ci(const char *s, const char *sfx) {
    size_t ls = strlen(s), lf = strlen(sfx);
    if (ls < lf) return 0;
    return str_eq_ci(s + ls - lf, sfx);
}

/* Single-pass C:\ root-directory manifest at boot: 1 root-dir read lets all 17+ optional
 * boot probes skip uncached SDFS misses on blank or sparsely-populated cards. */
static void k10d_scan_boot_root_manifest(void) {
    g_boot_root_scanned = 0U;
    g_boot_root_mask = 0U;
    void *sd_fs = get_sdfs();
    if (!sd_fs) return;
    ensure_sd_mounted(sd_fs);
    if (g_sd_mount_tried != 2U) return;

    uint32_t mask = 0U;
    /* Stock sdfs_locked_match_dir_entry filters strictly: dirs_only=0 -> files only,
     * dirs_only=1 -> directories only; two passes read C:\ once for each and replace 17+ probes. */
    for (uint32_t dirs_only = 0U; dirs_only <= 1U; dirs_only++) {
        char dir_b[8] = "C:\\";
        char pat_b[4] = "*";
        k10d_sd_find_ctx_t ctx;
        memset(&ctx, 0, sizeof(ctx));
        sd_file_info_new(&ctx.info);
        if (sdfs_locked_find_first(sd_fs, dir_b, pat_b, dirs_only, (uint32_t)(uintptr_t)&ctx) == 1U) {
            uint32_t seen = 0U;
            do {
                char nm[14];
                memcpy(nm, ctx.info.name, 13);
                nm[13] = '\0';
                if (nm[0] == '\0' || nm[0] == '.') continue;
                if (dirs_only != 0U) {
                    if      (str_eq_ci(nm, "LUA"))     mask |= K10D_ROOT_DIR_LUA;
                    else if (str_eq_ci(nm, "RECIPES")) mask |= K10D_ROOT_DIR_RECIPES;
                    else if (str_eq_ci(nm, "PENTH4X")) mask |= K10D_ROOT_DIR_PENTH4X;
                    else if (str_eq_ci(nm, "DCIM"))    mask |= K10D_ROOT_DIR_DCIM;
                } else {
                    if      (str_eq_ci(nm, "MENU.LUA"))   mask |= K10D_ROOT_FILE_MENULUA;
                    else if (str_eq_ci(nm, "SPLASH.BMP")) mask |= K10D_ROOT_FILE_SPLASH;
                    else if (str_eq_ci(nm, "LENSES.TXT")) mask |= K10D_ROOT_FILE_LENSES;
                    else if (str_eq_ci(nm, "M42.TXT"))    mask |= K10D_ROOT_FILE_M42;
                    else if (str_eq_ci(nm, "AFADJ.TXT"))  mask |= K10D_ROOT_FILE_AFADJ;
                    else if (str_eq_ci(nm, "MEMORY.TXT")) mask |= K10D_ROOT_FILE_MEMORY;
                    else if (str_eq_ci(nm, "KEYMAP.TXT")) mask |= K10D_ROOT_FILE_KEYMAP;
                    else if (str_eq_ci(nm, "CUSTOM.LUT")) mask |= K10D_ROOT_FILE_CUSTOMLUT;
                    else if (str_eq_ci(nm, "RECIPE.TXT")) mask |= K10D_ROOT_FILE_RECIPE;
                    if (str_ends_ci(nm, ".K10")) mask |= K10D_ROOT_EXT_K10;
                    if (str_ends_ci(nm, ".JPG") || str_ends_ci(nm, ".BMP")) mask |= K10D_ROOT_EXT_MEDIA;
                }
            } while (++seen < 512U && sdfs_locked_find_next(sd_fs, &ctx) != 0U);
            sdfs_locked_find_close(sd_fs, &ctx);
        }
        sd_file_info_delete(&ctx.info, 2U);
    }
    g_boot_root_mask = mask;
    g_boot_root_scanned = 1U;
}

static int l_cam_boot_root_mask(lua_State *L) {
    if (!g_boot_root_scanned) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushinteger(L, (lua_Integer)g_boot_root_mask);
    return 1;
}

static char *read_sd_override_script(size_t *out_len, const char **used_path) {
    static const char *const paths[2] = { "C:\\LUA\\MENU.LUA", "C:\\MENU.LUA" };
    static const uint32_t    bits[2]  = { K10D_ROOT_DIR_LUA, K10D_ROOT_FILE_MENULUA };
    for (int i = 0; i < 2; i++) {
        if (g_boot_root_scanned && (g_boot_root_mask & bits[i]) == 0U) continue;
        char *src = read_sd_text_file(paths[i], out_len);
        if (src && *out_len > 0) {
            if (used_path) *used_path = paths[i];
            return src;
        }
        if (src) free(src);
    }
    return NULL;
}

static void k10d_load_rom_ui_safe(lua_State *L) {
    int st = luaL_loadbuffer(L, (const char *)K10D_STOCK_MENUS_LUA, K10D_STOCK_MENUS_LUA_LEN, "=rom_ui");
    if (st == LUA_OK) st = k10d_lua_pcall_guarded(L, 0, 0, 1500000);
    if (st != LUA_OK) {
        const char *err = lua_tostring(L, -1);
        lv_obj_clean(lv_screen_active());
        lv_obj_t *lbl = lv_label_create(lv_screen_active());
        lv_label_set_text(lbl, err ? err : "Lua ROM error");
        lv_obj_set_pos(lbl, 20, 20);
        lv_obj_invalidate(lv_screen_active());
        lv_tick_inc(33);
        lv_timer_handler();
        lua_pop(L, 1);
    }
}

static uint8_t g_boot_lua_done = 0U;
static char   *g_boot_log_buf  = NULL;
static size_t  g_boot_log_len  = 0U;
static size_t  g_boot_log_cap  = 0U;

static void boot_log_write(const char *s, size_t n) {
    if (!g_boot_log_buf || !s || n == 0U || g_boot_log_len + 1U >= g_boot_log_cap) return;
    size_t avail = g_boot_log_cap - 1U - g_boot_log_len;
    if (n > avail) n = avail;
    memcpy(g_boot_log_buf + g_boot_log_len, s, n);
    g_boot_log_len += n;
    g_boot_log_buf[g_boot_log_len] = '\0';
}

static int l_boot_lua_print(lua_State *L) {
    int n = lua_gettop(L);
    for (int i = 1; i <= n; i++) {
        size_t slen = 0;
        const char *s = luaL_tolstring(L, i, &slen);
        if (i > 1) boot_log_write("\t", 1U);
        if (s && slen > 0U) boot_log_write(s, slen);
        lua_pop(L, 1);
    }
    boot_log_write("\n", 1U);
    return 0;
}

/* Guarded Day-1 SD-only lifeline: if C:\PENTH4X\BOOT.LUA exists (and not in GREEN Safe Mode),
 * execute it ONCE after SD mounts under a 200k-instruction watchdog, capturing print() +
 * STATUS: OK/ERR to C:\PENTH4X\BOOT.LOG. Completely silent no-op if absent. */
static void k10d_try_run_sd_boot_lua(lua_State *L) {
    if (g_boot_lua_done || g_safe_mode || !L) return;
    if (g_boot_root_scanned && (g_boot_root_mask & K10D_ROOT_DIR_PENTH4X) == 0U) {
        g_boot_lua_done = 1U;
        return;
    }
    void *sd_fs = get_sdfs();
    if (!sd_fs) return;
    char drv[2] = { 'C', '\0' };
    ensure_sd_mounted(sd_fs);
    if (!sdfs_locked_is_mounted(sd_fs, drv)) return;
    uint32_t sp_info[3] = {0, 0, 0};
    if (!sdfs_locked_get_free_space(sd_fs, (uint32_t)(uintptr_t)drv, sp_info) || sp_info[1] == 0U) return;

    g_boot_lua_done = 1U;
    size_t len = 0U;
    char *src = read_sd_text_file("C:\\PENTH4X\\BOOT.LUA", &len);
    if (!src || len == 0U || len > 32768U) {
        if (src) free(src);
        return;
    }

    g_boot_log_cap = 4096U;
    g_boot_log_buf = (char *)malloc(g_boot_log_cap);
    g_boot_log_len = 0U;
    if (g_boot_log_buf) g_boot_log_buf[0] = '\0';

    lua_getglobal(L, "print");
    int saved_print_idx = lua_gettop(L);
    lua_pushcfunction(L, l_boot_lua_print);
    lua_setglobal(L, "print");

    int st = luaL_loadbuffer(L, src, len, "C:\\PENTH4X\\BOOT.LUA");
    free(src);
    if (st == LUA_OK) {
        st = k10d_lua_pcall_guarded(L, 0, 0, 200000);
    }
    if (st == LUA_OK) {
        boot_log_write("STATUS: OK\n", 11U);
    } else {
        const char *err = lua_tostring(L, -1);
        boot_log_write("STATUS: ERR ", 12U);
        if (err) boot_log_write(err, strlen(err));
        boot_log_write("\n", 1U);
        lua_pop(L, 1);
        g_lua_err_recoveries++;
    }

    lua_pushvalue(L, saved_print_idx);
    lua_setglobal(L, "print");
    lua_settop(L, saved_print_idx - 1);

    if (g_boot_log_buf && g_boot_log_len > 0U && !sd_is_write_protected(sd_fs)) {
        set_sd_activity_led(1);
        uint32_t handle = 0U;
        if (k10d_sdfs_open(sd_fs, "C:\\PENTH4X\\BOOT.LOG", 0, &handle) != 0) {
            (void)sdfs_locked_write(sd_fs, handle, (uint32_t)(uintptr_t)g_boot_log_buf, (uint32_t)g_boot_log_len);
            k10d_sdfs_close(sd_fs, handle);
        }
        set_sd_activity_led(0);
    }
    if (g_boot_log_buf) free(g_boot_log_buf);
    g_boot_log_buf = NULL;
    g_boot_log_len = 0U;
    g_boot_log_cap = 0U;
}

static void k10d_probe_boot_safe_mode(void) {
    /* Wait up to 800 ms for first Companion Packet 'A' BEFORE turning on the rear LCD
     * (returns immediately on the first non-zero packet, ~50 ms on normal boot):
     * snapshots boot button state, checks GREEN Safe Mode, and detects Power-Switch-OFF wakeups. */
    void *st = get_status_channel();
    if (!st) return;
    for (int tries = 0; tries < 160; tries++) {
        k10d_btn_pkt_t pkt;
        memset(&pkt, 0, sizeof(pkt));
        cpucom_button_status_new(&pkt);
        cpucom_status_get_pkt_a(st, &pkt);
        uint8_t any_nz = 0;
        for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
        if (any_nz != 0U) {
            memcpy(g_prev_btn, pkt.data, 9);
            if ((pkt.data[0] & 0x04U) == 0U) g_pwr_was_on = 1U;
            g_btn_inited = 1U;
            if ((pkt.data[2] & 0x02U) == 0U) {
                g_safe_mode = 1U;
                snprintf(g_sd_override_status, sizeof(g_sd_override_status),
                         "SAFE MODE (GREEN held) -> ROM UI");
            }
            return;
        }
        check_kernel_call_success_10459fea(5U);
    }
}

/* Real-silicon silent sleep on Power-Switch-OFF wake (companion power_asic_ops_2.c:758):
 * Reinserting an SD card while the camera is OFF triggers Companion Port 1 bit 5 wake
 * (wake reason 0x3c081=1) with Packet 'A' byte 0 bit 0x04 == 1 (power switch OFF).
 * Stock 1.31 (event_ctx_mgr_ops.c:732 -> ecm_execute_power_off_sequence_1043274e)
 * NEVER lights the rear LCD on this wake; it immediately sends cmd 0x70 ('p') so
 * Companion cuts the Main-CPU rail and drops back into STBC=0x91 STOP mode. */
static int k10d_sleep_if_booted_power_off(void) {
    void *st = get_status_channel();
    if (!st) return 0;
    k10d_btn_pkt_t pkt;
    memset(&pkt, 0, sizeof(pkt));
    cpucom_button_status_new(&pkt);
    k10d_read_pkt_a_live(st, &pkt);
    uint8_t any_nz = 0U;
    for (int i = 0; i < 7; i++) any_nz |= pkt.data[i];
    if (any_nz == 0U || (pkt.data[0] & 0x04U) == 0U) return 0;

    /* Confirm power switch is steadily OFF over 3 consecutive polls (15 ms) */
    for (int k = 0; k < 3; k++) {
        check_kernel_call_success_10459fea(5U);
        memset(&pkt, 0, sizeof(pkt));
        cpucom_button_status_new(&pkt);
        k10d_read_pkt_a_live(st, &pkt);
        if ((pkt.data[0] & 0x04U) == 0U) {
            memcpy(g_prev_btn, pkt.data, 9);
            g_pwr_was_on = 1U;
            return 0;
        }
    }
    if (k10d_liveview_is_open()) {
        (void)k10d_liveview_close();
    }

    k10d_hw_power_off_exec(0U, 1);
    return 1;
}

static lv_obj_t *g_boot_splash_lbl = NULL;
static lv_obj_t *g_boot_splash_bar = NULL;

static void k10d_boot_splash_box(lv_obj_t *scr, int32_t x, int32_t y, int32_t w, int32_t h,
                                 uint32_t bg, uint32_t border, int32_t rad, int32_t bw) {
    lv_obj_t *obj = lv_obj_create(scr);
    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_bg_color(obj, lv_color_hex(bg), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(obj, lv_color_hex(border), 0);
    lv_obj_set_style_border_width(obj, bw, 0);
    lv_obj_set_style_radius(obj, rad, 0);
    lv_obj_set_style_pad_all(obj, 0, 0);
}

static void k10d_boot_splash_show(const char *stage_txt, int32_t pct) {
    lv_obj_t *scr = lv_screen_active();
    if (!scr) return;
    lv_obj_clean(scr);
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x0E1014U), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(scr, 0, 0);

    /* Outer studio frame + gold corner ticks */
    k10d_boot_splash_box(scr, 16, 16, 608, 448, 0x161920U, 0x3A3F4BU, 10, 2);
    k10d_boot_splash_box(scr, 16, 16, 28, 3, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 16, 16, 3, 28, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 596, 16, 28, 3, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 621, 16, 3, 28, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 16, 461, 28, 3, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 16, 436, 3, 28, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 596, 461, 28, 3, 0xF5A623U, 0xF5A623U, 0, 0);
    k10d_boot_splash_box(scr, 621, 436, 3, 28, 0xF5A623U, 0xF5A623U, 0, 0);

    /* Pentax K10D Pentaprism + K-mount emblem */
    k10d_boot_splash_box(scr, 276, 56, 88, 22, 0x262B36U, 0xF5A623U, 4, 2);
    k10d_boot_splash_box(scr, 242, 74, 156, 88, 0x1E222AU, 0xF5A623U, 10, 2);
    k10d_boot_splash_box(scr, 254, 84, 20, 8, 0x3D5A80U, 0x3D5A80U, 2, 0);
    k10d_boot_splash_box(scr, 366, 84, 18, 10, 0x2ECC71U, 0x2ECC71U, 2, 1);
    k10d_boot_splash_box(scr, 286, 84, 68, 68, 0x0E1014U, 0xF5C249U, 34, 3);
    k10d_boot_splash_box(scr, 298, 96, 44, 44, 0x161920U, 0x4FC3F7U, 22, 2);
    k10d_boot_splash_box(scr, 310, 108, 20, 20, 0x0E1014U, 0x2ECC71U, 10, 2);
    k10d_boot_splash_box(scr, 316, 114, 8, 8, 0xF5C249U, 0xF5C249U, 4, 0);

    /* Large bold 2.5-inch LCD branding */
    lv_obj_t *t1 = lv_label_create(scr);
    lv_label_set_text(t1, "P E N T H 4 X");
    lv_obj_set_style_text_color(t1, lv_color_hex(0xFFFFFFU), 0);
    lv_obj_set_style_text_font(t1, &lv_font_montserrat_36, 0);
    lv_obj_align(t1, LV_ALIGN_TOP_MID, 0, 182);

    lv_obj_t *t2 = lv_label_create(scr);
    lv_label_set_text(t2, "FREE YOUR PERSPECTIVES");
    lv_obj_set_style_text_color(t2, lv_color_hex(0xF5C249U), 0);
    lv_obj_set_style_text_font(t2, &lv_font_montserrat_20, 0);
    lv_obj_align(t2, LV_ALIGN_TOP_MID, 0, 232);

    k10d_boot_splash_box(scr, 140, 268, 360, 2, 0xF5A623U, 0xF5A623U, 0, 0);

    lv_obj_t *t3 = lv_label_create(scr);
    lv_label_set_text(t3, "PENTAX K10D  |  PRIME / FR60  |  LVGL 9 + Lua 5.4");
    lv_obj_set_style_text_color(t3, lv_color_hex(0xAEB7C4U), 0);
    lv_obj_set_style_text_font(t3, &lv_font_montserrat_16, 0);
    lv_obj_align(t3, LV_ALIGN_TOP_MID, 0, 286);

    g_boot_splash_lbl = lv_label_create(scr);
    lv_label_set_text(g_boot_splash_lbl, stage_txt ? stage_txt : "Starting...");
    lv_obj_set_style_text_color(g_boot_splash_lbl, lv_color_hex(0xE8ECF2U), 0);
    lv_obj_set_style_text_font(g_boot_splash_lbl, &lv_font_montserrat_18, 0);
    lv_obj_set_pos(g_boot_splash_lbl, 64, 344);

    g_boot_splash_bar = lv_bar_create(scr);
    lv_obj_set_pos(g_boot_splash_bar, 64, 378);
    lv_obj_set_size(g_boot_splash_bar, 512, 16);
    lv_bar_set_range(g_boot_splash_bar, 0, 100);
    lv_bar_set_value(g_boot_splash_bar, pct, LV_ANIM_OFF);
    lv_obj_set_style_bg_color(g_boot_splash_bar, lv_color_hex(0x2A2D34U), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(g_boot_splash_bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(g_boot_splash_bar, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(g_boot_splash_bar, lv_color_hex(0xF5A623U), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(g_boot_splash_bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(g_boot_splash_bar, 4, LV_PART_INDICATOR);

    lv_obj_t *t4 = lv_label_create(scr);
    lv_label_set_text(t4, "Hold GREEN at boot for Safe Mode");
    lv_obj_set_style_text_color(t4, lv_color_hex(0x7C8594U), 0);
    lv_obj_set_style_text_font(t4, &lv_font_montserrat_16, 0);
    lv_obj_align(t4, LV_ALIGN_TOP_MID, 0, 418);

    k10d_lvgl_mark_full_redraw();
    lv_tick_inc(33);
    lv_timer_handler();
}

static void k10d_boot_splash_update(const char *stage_txt, int32_t pct) {
    if (g_boot_splash_lbl && stage_txt) {
        lv_label_set_text(g_boot_splash_lbl, stage_txt);
    }
    if (g_boot_splash_bar) {
        lv_bar_set_value(g_boot_splash_bar, pct, LV_ANIM_OFF);
    }
    lv_tick_inc(33);
    lv_timer_handler();
}

static void k10d_lua_ui_task_entry(uint32_t exinf) {
    (void)exinf;

    /* Probe Companion Packet 'A' BEFORE turning on the rear LCD backlight!
     * If Companion woke us on SD-card insert while the power switch is OFF,
     * immediately return to Companion STOP mode with the rear LCD completely dark. */
    g_ui_boot_stage = K10D_UI_STAGE_SAFE_PROBE;
    k10d_probe_boot_safe_mode();
    (void)k10d_sleep_if_booted_power_off();

    /* Silent dark wake from Auto-Power-Off (Companion Packet 'X' field0 == 1) or
     * shutter half-press held at boot (Packet 'A' byte 0 bit 0 == 0): boot straight
     * into ready-to-shoot mode with the rear 2.5" TFT kept OFF (matching Stock K10D OVF UX). */
    int boot_dark = 0;
    {
        uint8_t *sub = (uint8_t *)top_lcd_subsystem_get_instance();
        void *top_lcd = sub ? *(void **)(uintptr_t)(sub + 4U) : NULL;
        uint32_t pkt_x_mode = top_lcd ? top_lcd_ctrl_get_pkt_x_field0(top_lcd) : 0U;
        if (pkt_x_mode == 1U || (g_btn_inited && (g_prev_btn[0] & 0x01U) == 0U)) {
            boot_dark = 1;
        }
    }

    g_ui_boot_stage = K10D_UI_STAGE_DISPLAY_INIT;
    k10d_lvgl_display_init_ex(boot_dark ? 0 : 1);
    if (!boot_dark) {
        /* Render instant C-level LVGL splash BEFORE RTC sync, 57 MiB PRIME alloc,
         * Companion handshake, SD mount, and Lua compile so the user sees immediate
         * boot feedback on cold power-switch ON. */
        k10d_boot_splash_show("Starting Hardware & RTC...", 20);
    }
    g_ui_boot_stage = K10D_UI_STAGE_RTC_SYNC;
    k10d_rtc_boot_sync();
    g_ui_boot_stage = K10D_UI_STAGE_PRIME_BUFS;
    (void)k10d_prime_ensure_buffers();
    if (!boot_dark) {
        k10d_boot_splash_update("Initializing Lua VM & Companion...", 45);
    }

    g_ui_boot_stage = K10D_UI_STAGE_LUA_INIT;
    lua_State *L = lua_newstate(k10d_lua_alloc, NULL);
    if (!L) {
        g_ui_boot_stage = K10D_UI_STAGE_PANIC;
        snprintf(g_sd_override_status, sizeof(g_sd_override_status), "LUA OOM");
        for (;;) { check_kernel_call_success_10459fea(100); }
    }
    lua_atpanic(L, k10d_lua_panic);

    luaL_requiref(L, "_G", luaopen_base, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_TABLIBNAME, luaopen_table, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_STRLIBNAME, luaopen_string, 1); lua_pop(L, 1);
    luaL_requiref(L, LUA_MATHLIBNAME, luaopen_math, 1); lua_pop(L, 1);

    luaL_newlib(L, k10d_cam_lib);
    lua_setglobal(L, "cam");
    luaL_newlib(L, k10d_ui_lib);
    lua_setglobal(L, "ui");

    /* If Companion had not yet delivered Packet 'A' at pre-LCD probe time, retry once now;
     * also catch power switch flipped OFF mid-boot before entering shooting/UI! */
    if (!g_btn_inited) {
        k10d_probe_boot_safe_mode();
    }
    if (k10d_sleep_if_booted_power_off() && !boot_dark) {
        k10d_lvgl_display_set_power(1);
    }

    /* Phase 3 (Option B): when Companion MCU is live, initialize Stock Task 7 real Sony CCD
     * readout, enter Active Shooting Mode (Top LCD + Viewfinder + Metering + AF + Shutter),
     * and arm Task 7 for hardware INT0 (vec 30) shutter-release sync. */
    if (g_btn_inited) {
        (void)k10d_shooting_ccd_init();
        (void)k10d_shooting_enter(200U, 13U);
        (void)k10d_shooting_arm_ccd(1);
    }
    if (!boot_dark) {
        k10d_boot_splash_update(g_safe_mode ? "Safe Mode: Loading ROM UI..." : "Loading UI & Film Profiles...", 75);
    }

    /* Lua will own the active screen (and call ui.clear() -> lv_obj_clean) from here. */
    g_boot_splash_lbl = NULL;
    g_boot_splash_bar = NULL;

    /* Try SD:/LUA/MENU.LUA or SD:/MENU.LUA override (with automatic lua_pcall fallback to built-in UI) */
    g_ui_boot_stage = K10D_UI_STAGE_SD_OVERRIDE;
    int loaded_sd = 0;
    int sd_probe_tries = g_safe_mode ? 100 : 0;
    if (!g_safe_mode) {
        k10d_scan_boot_root_manifest();
        if (g_boot_root_scanned && (g_boot_root_mask & (K10D_ROOT_DIR_LUA | K10D_ROOT_FILE_MENULUA)) == 0U) {
            sd_probe_tries = 100; /* mounted SD has neither LUA/ nor MENU.LUA; skip 15x post-boot retries */
        }
        size_t sd_len = 0;
        const char *sd_path = NULL;
        char *sd_src = read_sd_override_script(&sd_len, &sd_path);
        if (sd_src && sd_len > 0) {
            if (luaL_loadbuffer(L, sd_src, sd_len, sd_path) == LUA_OK &&
                k10d_lua_pcall_guarded(L, 0, 0, 200000) == LUA_OK) {
                snprintf(g_sd_override_status, sizeof(g_sd_override_status), "ACTIVE (%s, %u B)", sd_path, (unsigned)sd_len);
                loaded_sd = 1;
            } else {
                const char *err = lua_tostring(L, -1);
                snprintf(g_sd_override_status, sizeof(g_sd_override_status), "SD ERR -> ROM fallback: %.30s", err ? err : "lua");
                lua_pop(L, 1);
                g_lua_err_recoveries++;
                sd_probe_tries = 100; /* don't retry a broken script */
            }
            free(sd_src);
        }
    }

    /* USB runs in its own independent REALOS task (started in k10d_lua_lvgl_boot_ui);
     * UI task exclusively owns LVGL, display, Companion buttons, and lua_State *L. */
    g_ui_boot_stage = K10D_UI_STAGE_ROM_UI;
    if (!loaded_sd) {
        k10d_load_rom_ui_safe(L);
    }
    k10d_try_run_sd_boot_lua(L);
    g_ui_boot_stage = K10D_UI_STAGE_RUNNING;

    /* Live interactive RTOS event loop: service Companion CPU Packet 'A' + USB->UI Lua RPC mailbox at ~200 Hz (5 ms) */
    uint32_t ui_tick_div = 0;
    uint32_t sd_hot_div = 0;
    uint32_t boot_lua_checks = 0;
    uint32_t gc_div = 0;
    uint32_t runtime_err_streak = 0;
    for (;;) {
        check_kernel_call_success_10459fea(5);
        k10d_ui_heartbeat();
        k10d_usb_service_ui_rpc(L);
        /* Poll SD card-detect every ~100 ms so quick card eject/hot-swap cleanly unmounts stale FAT cache,
         * and give slow real-silicon SD cards up to ~5 s after boot to mount for one-shot BOOT.LUA. */
        if (++sd_hot_div >= 20U) {
            sd_hot_div = 0;
            void *sd_fs = get_sdfs();
            if (sd_fs && g_sd_mount_tried == 2U && !sdfs_locked_is_mounted(sd_fs, "C")) {
                (void)sdfs_locked_unmount(sd_fs, "C");
                g_sd_mount_tried = 0U;
            }
            if (!g_boot_lua_done && !g_safe_mode && boot_lua_checks < 50U) {
                boot_lua_checks++;
                k10d_try_run_sd_boot_lua(L);
            }
        }
        /* Periodic light incremental GC (~2 s) keeps SDRAM heap flat over hours of shooting */
        if (++gc_div >= 400U) {
            gc_div = 0;
            lua_gc(L, LUA_GCSTEP, 4);
        }
        ui_tick_div++;
        if (ui_tick_div >= (k10d_liveview_is_open() ? 8U : 24U)) {
            ui_tick_div = 0;
            /* Slice #75: Idle hardware watchdog — never let Companion P5.2 BUSY (0x50000106 b7)
             * stay stuck high and lock out the physical mechanical shutter! */
            k10d_shooting_ensure_armed();
            lua_getglobal(L, "on_tick");
            if (lua_isfunction(L, -1)) {
                uint32_t wd_before = g_wd_timeouts;
                if (k10d_lua_pcall_guarded(L, 0, 0, 150000) != LUA_OK) {
                    const char *err = lua_tostring(L, -1);
                    snprintf(g_sd_override_status, sizeof(g_sd_override_status), "TICK ERR: %.44s", err ? err : "lua");
                    lua_pop(L, 1);
                    runtime_err_streak++;
                    if (loaded_sd && (runtime_err_streak >= 3U || g_wd_timeouts != wd_before)) {
                        loaded_sd = 0;
                        sd_probe_tries = 100;
                        runtime_err_streak = 0;
                        g_lua_err_recoveries++;
                        k10d_load_rom_ui_safe(L);
                    }
                } else {
                    runtime_err_streak = 0;
                }
            } else {
                lua_pop(L, 1);
            }
        }
        /* Hot-load C:\LUA\MENU.LUA / C:\MENU.LUA and one-shot C:\PENTH4X\BOOT.LUA once SD mounts */
        if ((!loaded_sd || !g_boot_lua_done) && !g_safe_mode && sd_probe_tries < 60) {
            sd_probe_tries++;
            if ((sd_probe_tries & 3) == 0) {
                if (!g_boot_lua_done) {
                    k10d_try_run_sd_boot_lua(L);
                }
                if (!loaded_sd) {
                    size_t sd_len = 0;
                    const char *sd_path = NULL;
                    char *sd_src = read_sd_override_script(&sd_len, &sd_path);
                    if (sd_src && sd_len > 0) {
                        if (luaL_loadbuffer(L, sd_src, sd_len, sd_path) == LUA_OK &&
                            k10d_lua_pcall_guarded(L, 0, 0, 200000) == LUA_OK) {
                            snprintf(g_sd_override_status, sizeof(g_sd_override_status), "ACTIVE (%s, %u B)", sd_path, (unsigned)sd_len);
                            loaded_sd = 1;
                        } else {
                            const char *err = lua_tostring(L, -1);
                            snprintf(g_sd_override_status, sizeof(g_sd_override_status), "SD ERR -> ROM fallback: %.30s", err ? err : "lua");
                            lua_pop(L, 1);
                            g_lua_err_recoveries++;
                            sd_probe_tries = 100;
                        }
                        free(sd_src);
                    }
                }
            }
        }
        lua_getglobal(L, "on_input");
        if (lua_isfunction(L, -1)) {
            l_cam_poll_input(L);
            if (lua_istable(L, -1)) {
                uint32_t wd_before = g_wd_timeouts;
                k10d_ui_op_begin("on_input", 20000U);
                int call_rc = k10d_lua_pcall_guarded(L, 1, 0, 150000);
                int was_aborted = k10d_ui_abort_requested();
                k10d_ui_op_end();
                if (call_rc != LUA_OK || was_aborted) {
                    if (call_rc != LUA_OK) {
                        const char *err = lua_tostring(L, -1);
                        snprintf(g_sd_override_status, sizeof(g_sd_override_status), "INPUT ERR: %.40s", err ? err : "lua");
                        lua_pop(L, 1);
                    } else {
                        snprintf(g_sd_override_status, sizeof(g_sd_override_status), "INPUT ABORTED (anti-wedge)");
                    }
                    /* Slice #60/#61 failsafe: never leave SD LED locked solid ON or Task 7 CCD disarmed on error/abort */
                    set_sd_activity_led(0);
                    k10d_shooting_arm_ccd(1);
                    runtime_err_streak++;
                    if (loaded_sd && (runtime_err_streak >= 3U || g_wd_timeouts != wd_before)) {
                        loaded_sd = 0;
                        sd_probe_tries = 100;
                        runtime_err_streak = 0;
                        g_lua_err_recoveries++;
                        k10d_load_rom_ui_safe(L);
                    }
                } else {
                    runtime_err_streak = 0;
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

    /* Launch USB transport/CDC/MSC in its own independent REALOS task FIRST so
     * enumeration, !info, !diag, and !mode msc stay live even if the GUI task
     * never starts or hangs in display/RTC/Lua initialization. */
    k10d_usb_start_task(K10D_USB_MODE_CDC);

    /* Slice #77c: Allocate roomy 48 KB UI task stack in SDRAM (completely isolated from
     * REALOS kernel SRAM 0x6a000000..0x6a00500f so deep Lua+LVGL+NR stacks can never wedge RTOS). */
    const uint32_t stk_size = K10D_UI_SRAM_STACK_SIZE;
    uint32_t *stk = (uint32_t *)heap_alloc((void *)(uintptr_t)stk_size);
    if (!stk) return;
    for (uint32_t i = 0U; i < (stk_size >> 2); i++) {
        stk[i] = 0x5aa55aa5U;
    }
    g_ui_stack_base = stk;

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
    tcb.prio_hi16 = 21U << 16; /* Slice #64d: exclusive prio 21 (zero collision with stock prio 20 tasks tid=2/3!) */
    tcb.stksz     = stk_size;
    tcb.stk       = (uint32_t)(uintptr_t)stk;

    int tid = __trap_allocate_kernel_task_slot_1000dac0(&tcb.attr);
    if (tid > 0) {
        g_lua_owner_tid = tid;
        __trap_check_task_state_transition((int)(short)tid, 0U);
    }
}
