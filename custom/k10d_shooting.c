/*
 * Pentax K10D Phase 3 (Option B): Direct Companion Shooting Mode + Real Sony ICX493AQA
 * 10 MP 2-Field CCD Readout without re-enabling stock GUI / event_ctx_subsys_mgr.
 *
 * Stage 3A (Companion Active Shooting Mode):
 *   Drives the exact Stock 1.31 5-command CPUCOM handshake verified via qemu-frn capture trace:
 *     1. cmd 0x04 (cpucom_fwinfo_channel_send)           -> ROM FW info
 *     2. cmd 0x05 (build_snapshot + disp05_rx)           -> 61-byte shooting settings snapshot
 *     3. cmd 0x01 (02 00 00 10 00)                       -> Byte 0 = 0x02 ACTIVE SHOOTING MODE
 *     4. cmd 0x2f (10 01)                                -> Shooting mode display/AE flag
 *     5. cmd 0x03 (00 00 00 <rem_hi> <rem_lo> a9 <buf>)  -> Top LCD remaining shots & burst slots
 *   Never calls top_lcd_ctrl_flush() / cmd 0x70 ('p') which powers down the Companion link.
 *
 * Stage 3B (Real Physical Mirror + Shutter + Sony ICX493AQA 10 MP CCD Readout):
 *   Attaches a minimal C event_observer to Stock Task 7 (CaptureSequenceCtrl, already launched
 *   by img_proc_subsys_mgr at boot) and arms it via playback_disp_state_ctrl_set_run_request().
 *   When the Companion MCU fires the mechanical mirror + shutter and pulses INT0 (vec 30),
 *   Task 7 executes the 100% stock capture_seq_ctrl_exec_capture() (TG/AFE serial CH2 with
 *   per-unit factory calibration + 19-tick CH2 sequencer + 4-ch PRIME CCD DMA 0x4000c240..c540
 *   + vec 32 wait) into our 16 MiB 16-byte-aligned Pool 0 SDRAM buffer and signals completion.
 */
#include "k10d_shooting.h"
#include "k10d_rtos_bridge.h"
#include <stddef.h>
#include <string.h>

/* Stock C++ vtable entry (FR30 GCC 2.95 ABI: 2B adj, 2B pad, 4B fn ptr) */
typedef struct {
    int16_t  adj;
    uint16_t pad;
    uint32_t (*fn)(void *self, uint32_t arg1, uint32_t arg2);
} k10d_vtbl_entry_t;

/* Stock singletons & CPUCOM channel APIs (already initialized in app_main_boot_mgr.c) */
extern uint32_t cpucom_channel_mgr_get_instance(void);
extern uint32_t cpucom_cam_ctrl_mgr_instance(void);
extern uint32_t camera_settings_mgr_get_instance(void);
extern uint32_t img_proc_subsys_mgr_get_instance(void);
extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);

extern void     settings_refresh_working_copy(void *store);
extern uint32_t setting_get(void *store, int id);
extern void     setting_set(void *store, int id, uint32_t val);
extern void     cpucom_cam_ctrl_build_snapshot(void *cam_ctrl, void *store);
extern uint32_t cpucom_cam_ctrl_disp05_rx(void *cam_ctrl, uint32_t is_mode12, uint32_t flag);
extern int      cpucom_cam_ctrl_disp2f_var_b(void *cam_ctrl, uint32_t p2, uint32_t p3, int p4);
extern int      cpucom_cam_ctrl_config_cmd03(void *cam_ctrl, uint32_t buf_slots, void *param3, int param4);
extern uint32_t cpucom_fwinfo_channel_send(void *fwinfo_ch, void *reply_ctx);
extern void     cpucom_status_ctx_set_field(void *status_ctx, int field_idx, uint32_t val);
extern int      cpucom_ctx_resubmit(void *status_ctx, void *reply_ctx);

extern void     cpucom_cmd03_param_new(void *self);
extern void     cpucom_cmd03_param_set_val00(void *self, uint16_t val);
extern void     cpucom_cmd03_param_set_bits_0_1(void *self, uint8_t val);
extern void     cpucom_cmd03_param_set_bit_2(void *self, uint8_t val);
extern void     cpucom_cmd03_param_set_bits_3_4(void *self, uint8_t val);
extern void     cpucom_cmd03_param_set_bit_5(void *self, uint8_t val);
extern void     cpucom_cmd03_param_set_bits_6_7(void *self, uint8_t val);

/* Stock Task 7 (CaptureSequenceCtrl / PlaybackDispStateCtrl) APIs */
extern void     playback_disp_state_ctrl_set_observer(void *self, uint32_t observer);
extern uint32_t playback_disp_state_ctrl_set_run_request(void *self, uint8_t run);
extern void     playback_disp_state_ctrl_signal_reset(void *self);
extern int      playback_disp_state_ctrl_wait_sync(void *self);
extern uint32_t ev_map_keycode_to_index(uint32_t unused_first_arg, uint32_t raw_keycode);
extern void    *cpucom_ae_info_new(void *self);
extern void    *cpucom_body_status_new(void *self);
extern void     cpucom_status_get_pkt_b(void *status_ch, void *dst_pkt);
extern void     cpucom_status_get_pkt_c(void *status_ch, void *dst_pkt);
extern uint8_t  cpucom_ae_get_svd(void *self);
extern int      cpucom_body_status_get_field(void *self, int field_idx);

/* 16 MiB raw 2-field CCD buffer (Field 0 @ +0..+0x753c00, Field 1 @ +0x753c00..+0xea7800) */
#define K10D_CCD_RAW_BYTES   (16U * 1024U * 1024U)

/* All mutable state lives in .bss (zero-initialized SDRAM; NEVER initialized .data in NOR ROM!) */
static k10d_shooting_status_t g_shoot;
static uint8_t                g_fwinfo_sent;
static uint8_t                g_prv_boot_inited;
static uint32_t               g_ccd_buf_raw;     /* 16-byte aligned SDRAM address (0x8xxxxxxx) */
static uint8_t                g_cap_seq_ctx[512];/* Capture sequence descriptor returned on 0xd00002 */
static uint8_t                g_cap_telem[128];  /* Zeroed debug ring struct at seq_ctx + 0xf4 */
static volatile uint8_t       g_ccd_init_seen;
static volatile uint8_t       g_ccd_allow_cap;
static volatile uint32_t      g_ccd_iso_req; /* 0=AUTO (use live Companion SvD), or 50..12800 */
static volatile uint8_t       g_dark_pending;
static volatile uint8_t       g_dark_readout_seen;
static volatile uint8_t       g_dark_done;
static volatile uint32_t      g_dark_iso_req;
static volatile uint32_t      g_dark_exp_ticks;
static k10d_afe_lab_t         g_afe_lab;

extern uint32_t apex_send_two_byte_pairs_over_ch2(int param_1, uint32_t param_2, int param_3, int param_4);
extern uint32_t apex_write_two_byte_pair_to_ch2(int param_1, uint32_t param_2, int param_3);

/* ---- Minimal no-op reply listener for cpucom_fwinfo_channel_send ---- */
static uint32_t noop_reply_fn(void *self, uint32_t a1, uint32_t a2) {
    (void)self; (void)a1; (void)a2;
    return 0U;
}

static const k10d_vtbl_entry_t k_noop_vtbl[4] = {
    { 0, 0, noop_reply_fn },
    { 0, 0, noop_reply_fn },
    { 0, 0, noop_reply_fn },
    { 0, 0, noop_reply_fn },
};

typedef struct {
    const k10d_vtbl_entry_t *vtable;
} k10d_listener_obj_t;

static const k10d_listener_obj_t k_noop_listener = { k_noop_vtbl };

/* ---- Helpers to access stock singletons ---- */
static void *get_status_ctx(void) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    return mgr ? *(void **)(uintptr_t)(mgr + 0x08U) : NULL;
}

static void *get_fwinfo_ch(void) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    return mgr ? *(void **)(uintptr_t)(mgr + 0x10U) : NULL;
}

static void *get_cam_ctrl(void) {
    uint32_t cmgr = cpucom_cam_ctrl_mgr_instance();
    return cmgr ? *(void **)(uintptr_t)(cmgr + 0x04U) : NULL;
}

static void *get_settings_store(void) {
    uint32_t smgr = camera_settings_mgr_get_instance();
    return smgr ? *(void **)(uintptr_t)(smgr + 0x08U) : NULL;
}

static void *get_capture_seq_ctrl(void) {
    uint32_t ip = img_proc_subsys_mgr_get_instance();
    return ip ? *(void **)(uintptr_t)(ip + 0x6cU) : NULL;
}

static void resubmit_status_ctx(void *status_ctx) {
    if (!status_ctx) return;
    /* CpucomStatusCtx->reply_ctx sits at offset +0x04 inside the object (see cpucom_status_ctx.h) */
    void *reply_ctx = (void *)((uint8_t *)status_ctx + 0x04U);
    (void)cpucom_ctx_resubmit(status_ctx, reply_ctx);
}

int k10d_shooting_update_rem(uint16_t rem_shots, uint8_t buf_slots) {
    void *cam_ctrl = get_cam_ctrl();
    if (!cam_ctrl) return 0;
    if (rem_shots > 999U) rem_shots = 999U;
    if (buf_slots == 0U) buf_slots = 13U;
    if (buf_slots > 31U) buf_slots = 31U;

    /* CpucomCmd03Param is 8 bytes; zero-init & match Stock 1.31 flags byte 0xa9:
     * bits_0_1=1 (0x01), bit_2=0, bits_3_4=1 (0x08), bit_5=1 (0x20), bits_6_7=2 (0x80) -> 0xa9 */
    uint8_t p03[16];
    memset(p03, 0, sizeof(p03));
    cpucom_cmd03_param_new(p03);
    cpucom_cmd03_param_set_val00(p03, rem_shots);
    cpucom_cmd03_param_set_bits_0_1(p03, 1U);
    cpucom_cmd03_param_set_bit_2(p03, 0U);
    cpucom_cmd03_param_set_bits_3_4(p03, 1U);
    cpucom_cmd03_param_set_bit_5(p03, 1U);
    cpucom_cmd03_param_set_bits_6_7(p03, 2U);

    int rc = cpucom_cam_ctrl_config_cmd03(cam_ctrl, (uint32_t)buf_slots, p03, 0);
    g_shoot.rem_shots = rem_shots;
    g_shoot.buf_slots = buf_slots;
    return rc ? 1 : 0;
}

int k10d_shooting_sync_settings(void) {
    void *cam_ctrl = get_cam_ctrl();
    void *store    = get_settings_store();
    if (!cam_ctrl || !store) return 0;
    settings_refresh_working_copy(store);
    cpucom_cam_ctrl_build_snapshot(cam_ctrl, store);
    uint32_t rc = cpucom_cam_ctrl_disp05_rx(cam_ctrl, 0U, 1U);
    return rc ? 1 : 0;
}

int k10d_shooting_enter(uint16_t rem_shots, uint8_t buf_slots) {
    if (!k10d_rtos_dispatch_legal()) return 0;
    void *status_ctx = get_status_ctx();
    void *fwinfo_ch  = get_fwinfo_ch();
    void *cam_ctrl   = get_cam_ctrl();
    void *store      = get_settings_store();
    if (!status_ctx || !cam_ctrl || !store) return 0;

    /* 1. Send ROM FW info once (cmd 0x04: 04 05 01 1f 00 13 04) */
    if (!g_fwinfo_sent && fwinfo_ch) {
        (void)cpucom_fwinfo_channel_send(fwinfo_ch, (void *)&k_noop_listener);
        g_fwinfo_sent = 1U;
        check_kernel_call_success_10459fea(20U);
    }

    /* 2. Default Preview Method (stock setting 0xCC -> cmd 0x05 byte 0x1e -> Companion
     * 0x3c3bb/0x3c4a4) to 1 (Digital Preview) on cold boot so turning the physical PRV
     * lever triggers a real Companion mirror + shutter + INT0 -> Task 7 CCD readout with
     * zero SD card writes (user can still toggle Optical/Digital live in Custom Setting).
     * Also clear stock setting 0x60 (Multiple Exposure count -> cmd 0x05 byte 0x30 ->
     * Companion 0x3c45c): non-zero 0x60 makes Companion settings_ops_2.c:toggle_flag_bit_3()
     * force 0x3c4a4=0 (Optical Preview aperture stop-down, no shutter!) and disable AEB.
     * Clearing it heals any NOR NV flash polluted by the old 0x60 SR focal-length bug. */
    if (!g_prv_boot_inited) {
        g_prv_boot_inited = 1U;
        setting_set(store, 0x60, 0U);
        setting_set(store, 0xb0, 1U);
        setting_set(store, 0xcc, 1U);
    }

    /* Send 61-byte shooting settings snapshot (cmd 0x05) */
    settings_refresh_working_copy(store);
    cpucom_cam_ctrl_build_snapshot(cam_ctrl, store);
    (void)cpucom_cam_ctrl_disp05_rx(cam_ctrl, 0U, 1U);
    check_kernel_call_success_10459fea(20U);

    /* 3. Transition Companion into ACTIVE SHOOTING MODE (cmd 0x01: 02 01 00 00 00 -> 02 00 00 00 00) */
    cpucom_status_ctx_set_field(status_ctx, 0, 2U);   /* byte 0 = 0x02 (Shooting Mode) */
    cpucom_status_ctx_set_field(status_ctx, 2, 1U);   /* byte 1 bit 0 = transitioning */
    cpucom_status_ctx_set_field(status_ctx, 14, 0U);  /* byte 3 bit 4 = 0 during transition */
    cpucom_status_ctx_set_field(status_ctx, 20, 0U);  /* byte 4 bit 4 = 0 */
    resubmit_status_ctx(status_ctx);
    check_kernel_call_success_10459fea(15U);

    cpucom_status_ctx_set_field(status_ctx, 2, 0U);   /* byte 1 bit 0 = READY */
    resubmit_status_ctx(status_ctx);
    check_kernel_call_success_10459fea(15U);

    /* 4. Send cmd 0x2f sub-cmd 0x10 = 0x01 (2f 02 10 01: shooting mode ready flag) */
    (void)cpucom_cam_ctrl_disp2f_var_b(cam_ctrl, 0U, 0U, 0);

    /* 5. Send cmd 0x03 remaining shots + burst buffer count (03 07 00 00 00 <rem> a9 <buf>) */
    if (rem_shots == 0U) rem_shots = 200U;
    if (buf_slots == 0U) buf_slots = 13U;
    (void)k10d_shooting_update_rem(rem_shots, buf_slots);

    /* 6. Keep field 14 = 0 (01 05 02 00 00 00 00) in active shooting mode!
     * Verified from Companion firmware (shutter_mirror_ops_1.c:153, ae_metering_ops_7.c:1031-1110,
     * settings_ops_3.c:310-1265): 0x3c393 bit 4 (cmd 0x01 field 14) is the rear-LCD-overlay
     * shutter-release inhibit flag. Clearing it keeps Top LCD + viewfinder + AF LIVE AND
     * unlocks physical mechanical mirror/shutter release across P/Tv/Av/M/Sv/TAv/X/B modes! */
    cpucom_status_ctx_set_field(status_ctx, 14, 0U);
    resubmit_status_ctx(status_ctx);

    g_shoot.shooting_active = 1U;
    g_shoot.mode_code = 2U;
    return 1;
}

int k10d_shooting_leave(uint8_t mode_code) {
    if (!k10d_rtos_dispatch_legal()) return 0;
    void *status_ctx = get_status_ctx();
    if (!status_ctx) return 0;
    if (mode_code == 0U || mode_code == 2U) mode_code = 3U; /* 3=Playback, 4=Menu/Setup */

    cpucom_status_ctx_set_field(status_ctx, 0, (uint32_t)mode_code);
    cpucom_status_ctx_set_field(status_ctx, 2, 0U);
    cpucom_status_ctx_set_field(status_ctx, 14, 1U);
    resubmit_status_ctx(status_ctx);

    g_shoot.shooting_active = 0U;
    g_shoot.mode_code = mode_code;
    return 1;
}

int k10d_shooting_set_field14(int enable) {
    if (!k10d_rtos_dispatch_legal()) return 0;
    void *status_ctx = get_status_ctx();
    if (!status_ctx) return 0;
    cpucom_status_ctx_set_field(status_ctx, 14, enable ? 1U : 0U);
    resubmit_status_ctx(status_ctx);
    return 1;
}

void k10d_shooting_set_iso_req(uint32_t iso_val) {
    g_ccd_iso_req = iso_val;
    g_shoot.last_iso_req = (uint16_t)((iso_val > 65535U) ? 65535U : iso_val);
}

uint32_t k10d_shooting_get_iso_req(void) {
    return g_ccd_iso_req;
}

/* Slice #61: Exact stock compute_exposure_apex_values() NuCORE 22-bit AFE PGA gain mapping!
 * Uses Stock 1.31 ROM table 0x105d5698 (SvD 0x18..0x50 -> 0x1000..0x80000) plus 0x100000 for ISO 12800
 * (still under NuCORE analog PGA ceiling 0x1bc000 = +46.8 dB!). */
void k10d_shooting_compute_afe_gain(uint32_t iso_val, uint8_t live_svd,
                                    uint32_t *afe_gain_out, uint32_t *dig_gain_out) {
    uint32_t target_gain = 0x00004000U; /* nominal ISO 200 fallback */
    if (iso_val == 0U) {
        if (live_svd >= 0x18U && live_svd <= 0x50U) {
            target_gain = *(const uint32_t *)(uintptr_t)(0x105d5698U + (uint32_t)live_svd * 4U);
        }
    } else if (iso_val == 50U) {
        target_gain = 0x00001000U;
    } else if (iso_val >= 12800U) {
        target_gain = 0x00100000U;
    } else {
        uint32_t svd = ev_map_keycode_to_index(0U, iso_val);
        if (svd >= 0x18U && svd <= 0x50U) {
            target_gain = *(const uint32_t *)(uintptr_t)(0x105d5698U + svd * 4U);
        } else {
            target_gain = (iso_val * 0x2000U) / 100U;
        }
    }
    uint32_t afe_gain = target_gain;
    uint32_t dig_gain = 0x00002000U; /* 1.0x unity CCD front-end digital gain */
    if (afe_gain < 0x00002000U) {
        dig_gain = (afe_gain >= 0x00000400U) ? afe_gain : 0x00001000U;
        afe_gain = 0x00002000U; /* 0 dB analog base for ISO 50 */
    } else if (afe_gain > 0x001bc000U) {
        dig_gain = (uint32_t)(((uint64_t)afe_gain << 13) / 0x001bc000U);
        afe_gain = 0x001bc000U;
    }
    if (afe_gain_out) *afe_gain_out = afe_gain;
    if (dig_gain_out) *dig_gain_out = dig_gain;
}

static uint8_t read_live_companion_svd(void) {
    uint32_t ch_mgr = cpucom_channel_mgr_get_instance();
    void *st = ch_mgr ? *(void **)(uintptr_t)(ch_mgr + 0x1cU) : NULL;
    if (!st) return 0U;
    uint8_t ae[40];
    memset(ae, 0, sizeof(ae));
    cpucom_ae_info_new(ae);
    cpucom_status_get_pkt_c(st, ae);
    uint8_t svd = cpucom_ae_get_svd(ae);
    if (svd == 0U) {
        uint8_t body[32];
        memset(body, 0, sizeof(body));
        cpucom_body_status_new(body);
        cpucom_status_get_pkt_b(st, body);
        svd = (uint8_t)(cpucom_body_status_get_field(body, 0x30) & 0xff);
    }
    return svd;
}

/* ---- Stage 3B: Stock Task 7 (CaptureSequenceCtrl) Event Observer ---- */
static uint32_t ccd_prepare_seq_ctx_ex(uint32_t req_iso, uint32_t dark_exp_ticks) {
    memset(g_cap_seq_ctx, 0, sizeof(g_cap_seq_ctx));
    memset(g_cap_telem, 0, sizeof(g_cap_telem));

    uint8_t live_svd = (req_iso == 0U) ? read_live_companion_svd() : 0U;
    uint32_t afe_gain = 0x00004000U;
    uint32_t dig_gain = 0x00002000U;
    k10d_shooting_compute_afe_gain(req_iso, live_svd, &afe_gain, &dig_gain);
    g_shoot.last_afe_gain = afe_gain;
    g_shoot.last_dig_gain = dig_gain;
    g_shoot.last_iso_req  = (uint16_t)((req_iso > 65535U) ? 65535U : req_iso);

    /* Stock CaptureSequenceCtrl seq_ctx layout (verified from capture_sequence_ctrl.c,
     * capture_seq_ops.c, and live stock 1.31 FRN_CAP_LOG capture trace):
     *   +0x00: Field-0/1 2-field CCD DMA base address (16-byte aligned SDRAM 0x8xxxxxxx)
     *   +0x04: Secondary CCD DMA base address
     *   +0x08: CCD DMA ch0..3 ring/guard base 0 (0x4000c268..c568; MUST be g_ccd_buf_raw, NOT 0!)
     *   +0x0c: CCD DMA ch0..3 ring/guard base 1 (0x4000c26c..c56c; MUST be g_ccd_buf_raw, NOT 0!)
     *   +0x10: u16 exposure/OB threshold (0x0055 = standard single-frame readout)
     *   +0x18..+0x24: 4 NuCORE 22-bit AFE PGA gain words (0x2000=ISO100 .. 0x100000=ISO12800)
     *   +0x28..+0x34: 4 CCD front-end digital gain words (0x2000 >> 5 = 0x0100 = 1.0x unity gain)
     *   +0x38..+0x3e: 4 u16 OB pedestal offsets (0)
     *   +0x48: u32 dark-frame electronic integration duration (ms = (val * 8) / 10) for 0xd0000a
     *   +0x4c..+0x58: 4 OB clamp offsets (0)
     *   +0x5d: cancel flag = 0
     *   +0x5e: multi/dark flag = 0 (standard single-frame readout)
     *   +0x60..+0xf0: populated by vslot[28] populate_config_struct_from_object()
     *   +0xf4: telemetry ring pointer (must be valid; byte at +0x40 == 0 disables logging) */
    uint32_t *w = (uint32_t *)(void *)g_cap_seq_ctx;
    w[0x00U >> 2] = g_ccd_buf_raw;
    w[0x04U >> 2] = g_ccd_buf_raw;
    w[0x08U >> 2] = g_ccd_buf_raw;
    w[0x0cU >> 2] = g_ccd_buf_raw;
    *(uint16_t *)(void *)(g_cap_seq_ctx + 0x10U) = 0x0055U;
    w[0x18U >> 2] = g_afe_lab.afe_gain_ov_en ? g_afe_lab.afe_gain_ov[0] : afe_gain;
    w[0x1cU >> 2] = g_afe_lab.afe_gain_ov_en ? g_afe_lab.afe_gain_ov[1] : afe_gain;
    w[0x20U >> 2] = g_afe_lab.afe_gain_ov_en ? g_afe_lab.afe_gain_ov[2] : afe_gain;
    w[0x24U >> 2] = g_afe_lab.afe_gain_ov_en ? g_afe_lab.afe_gain_ov[3] : afe_gain;
    w[0x28U >> 2] = g_afe_lab.dig_gain_ov_en ? g_afe_lab.dig_gain_ov[0] : dig_gain;
    w[0x2cU >> 2] = g_afe_lab.dig_gain_ov_en ? g_afe_lab.dig_gain_ov[1] : dig_gain;
    w[0x30U >> 2] = g_afe_lab.dig_gain_ov_en ? g_afe_lab.dig_gain_ov[2] : dig_gain;
    w[0x34U >> 2] = g_afe_lab.dig_gain_ov_en ? g_afe_lab.dig_gain_ov[3] : dig_gain;
    g_afe_lab.last_cap_gains[0] = w[0x18U >> 2];
    g_afe_lab.last_cap_gains[1] = w[0x1cU >> 2];
    g_afe_lab.last_cap_gains[2] = w[0x20U >> 2];
    g_afe_lab.last_cap_gains[3] = w[0x24U >> 2];
    g_afe_lab.spi_log_count = 0U;
    w[0x48U >> 2] = dark_exp_ticks;
    w[0xf4U >> 2] = (uint32_t)(uintptr_t)g_cap_telem;
    return (uint32_t)(uintptr_t)g_cap_seq_ctx;
}

static uint32_t ccd_prepare_seq_ctx(void) {
    return ccd_prepare_seq_ctx_ex(g_ccd_iso_req, 0U);
}

static uint32_t ccd_observer_on_event(void *self, uint32_t event_id, uint32_t arg) {
    (void)self; (void)arg;
    g_shoot.ccd_last_ev = event_id;
    g_shoot.ccd_ev_hist[g_shoot.ccd_ev_count & 7U] = event_id;
    g_shoot.ccd_ev_count++;

    switch (event_id) {
    case 0xd00001U: /* Startup complete / post-capture idle */
        g_ccd_init_seen = 1U;
        if (g_dark_pending && g_dark_readout_seen) {
            g_shoot.dark_frame_seq++;
            g_dark_pending = 0U;
            g_dark_done = 1U;
        }
        g_shoot.ccd_busy = 0U;
        return 0U;
    case 0xd0000eU: /* Armed (INT0 vec30 + SPI ready) */
        g_shoot.ccd_armed = 1U;
        return 0U;
    case 0xd0000dU: /* Disarmed / aborted */
        g_shoot.ccd_armed = 0U;
        g_shoot.ccd_busy = 0U;
        g_shoot.ccd_aborts++;
        return 0U;
    case 0xd0000fU: /* INT0 vec30 release sync fired — ask permission to run capture */
        if (g_ccd_allow_cap && g_ccd_buf_raw != 0U) {
            g_shoot.ccd_busy = 1U;
            return 1U;
        }
        return 0U;
    case 0xd00002U: /* Request capture seq_ctx descriptor with CCD SDRAM destination */
        if (g_ccd_buf_raw == 0U) return 0U;
        return ccd_prepare_seq_ctx();
    case 0xd0000aU: /* Slice #64: Silent closed-shutter dark-frame seq_ctx (Task 7 flag 0x80!) */
        if (g_ccd_buf_raw == 0U) return 0U;
        g_shoot.ccd_busy = 1U;
        return ccd_prepare_seq_ctx_ex(g_dark_iso_req, g_dark_exp_ticks);
    case 0xd00008U: /* Silent dark-frame readout phase started (Field 0/1 DMA arming) */
        g_dark_readout_seen = 1U;
        return 0U;
    case 0xd00009U: /* Dark-frame 4-channel CCD DMA complete (field_0xa0 == 1) */
        if (g_dark_pending) {
            g_shoot.dark_frame_seq++;
            g_dark_pending = 0U;
            g_dark_done = 1U;
        }
        g_shoot.ccd_busy = 0U;
        return 0U;
    case 0xd00005U: /* ALL 4 CCD DMA ch0..3 (Field 0 a6=1 + Field 1 a7=1) COMPLETE in SDRAM! */
        g_shoot.ccd_frame_seq++;
        g_shoot.ccd_busy = 0U;
        return 0U;
    case 0xd00006U: /* Field-1 VSYNC / release_capture_resources (Field-1 DMA still in flight!) */
        return 0U;
    case 0xd0000cU: /* Post-readout CPUCOM cleanup complete (Field-1 DMA may still be finishing) */
        return 0U;
    case 0xd0000bU: /* Suspended / aborted mid-capture */
        g_shoot.ccd_busy = 0U;
        g_shoot.ccd_suspends++;
        return 0U;
    default:
        return 0U;
    }
}

static const k10d_vtbl_entry_t k_ccd_observer_vtbl[4] = {
    { 0, 0, noop_reply_fn },
    { 0, 0, noop_reply_fn },
    { 0, 0, ccd_observer_on_event }, /* vtable[2]: event callback */
    { 0, 0, noop_reply_fn },
};

static const k10d_listener_obj_t k_ccd_observer = { k_ccd_observer_vtbl };

int k10d_shooting_ccd_init(void) {
    if (g_shoot.ccd_inited) return 1;
    if (!k10d_rtos_dispatch_legal()) return 0;

    void *cap_ctrl = get_capture_seq_ctrl();
    if (!cap_ctrl) return 0;

    if (g_ccd_buf_raw == 0U) {
        void *hp = get_system_heap();
        if (!hp) return 0;
        uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(K10D_CCD_RAW_BYTES + 256U), 0);
        if (blk < 0x80100000U || blk > 0x8e000000U) return 0;
        g_ccd_buf_raw = (blk + 255U) & ~255U;
        g_shoot.ccd_buf_addr = g_ccd_buf_raw;
    }

    g_ccd_init_seen = 0U;
    g_ccd_allow_cap = 1U;
    /* Wake Stock Task 7 (CaptureSequenceCtrl) with our observer */
    playback_disp_state_ctrl_set_observer(cap_ctrl, (uint32_t)(uintptr_t)&k_ccd_observer);

    /* Wait up to 1.5 s for Task 7's 1-time TG/AFE startup sequence (event 0xd00001) */
    for (int i = 0; i < 300; i++) {
        if (g_ccd_init_seen) break;
        check_kernel_call_success_10459fea(5U);
    }

    g_shoot.ccd_inited = g_ccd_init_seen ? 1U : 0U;
    return g_shoot.ccd_inited ? 1 : 0;
}

int k10d_shooting_arm_ccd(int enable) {
    if (!g_shoot.ccd_inited || !k10d_rtos_dispatch_legal()) return 0;
    void *cap_ctrl = get_capture_seq_ctrl();
    if (!cap_ctrl) return 0;
    g_ccd_allow_cap = enable ? 1U : 0U;
    if (!enable) {
        (void)playback_disp_state_ctrl_set_run_request(cap_ctrl, 0U);
        return 1;
    }
    /* Slice #75: Verify Main-CPU BUSY pin (GPIO 0x50000106 bit 7 -> Companion P5.2) actually
     * drops to 0 (READY). Stock playback_disp_state_ctrl.c:321 clears main_flag 0x10 on exit
     * from vslot[18], which can wipe an early arm_ccd(1) and leave 0x50000106=0x84 (shutter
     * hard-locked out in Companion power_asic_ops_5.c:127 & motor_eeprom_misc.c:96). */
    volatile uint8_t *gpio106 = (volatile uint8_t *)(uintptr_t)0x50000106U;
    for (int attempt = 0; attempt < 5; attempt++) {
        (void)playback_disp_state_ctrl_set_run_request(cap_ctrl, 1U);
        for (int w = 0; w < 4; w++) {
            if ((*gpio106 & 0x80U) == 0U) {
                g_shoot.ccd_armed = 1U;
                return 1;
            }
            check_kernel_call_success_10459fea(5U);
        }
    }
    /* Fallback toggle 0 -> 1 if Task 7 stayed stuck with bit 7 high */
    (void)playback_disp_state_ctrl_set_run_request(cap_ctrl, 0U);
    check_kernel_call_success_10459fea(10U);
    (void)playback_disp_state_ctrl_set_run_request(cap_ctrl, 1U);
    for (int w = 0; w < 6; w++) {
        if ((*gpio106 & 0x80U) == 0U) {
            g_shoot.ccd_armed = 1U;
            return 1;
        }
        check_kernel_call_success_10459fea(5U);
    }
    return 1;
}

void k10d_shooting_ensure_armed(void) {
    if (!g_shoot.ccd_inited || !g_ccd_allow_cap || g_shoot.ccd_busy || g_dark_pending) return;
    if (!k10d_rtos_dispatch_legal()) return;
    if ((*(volatile uint8_t *)(uintptr_t)0x50000106U & 0x80U) != 0U) {
        (void)k10d_shooting_arm_ccd(1);
    }
}

int k10d_shooting_wait_ccd(uint32_t prev_seq, uint32_t timeout_ms) {
    if (!g_shoot.ccd_inited || !k10d_rtos_dispatch_legal()) return 0;
    uint32_t ticks = (timeout_ms + 4U) / 5U;
    if (ticks == 0U) ticks = 1U;
    k10d_ui_op_begin("wait_ccd", timeout_ms + 1500U);
    for (uint32_t i = 0U; i < ticks; i++) {
        if (g_shoot.ccd_frame_seq != prev_seq) {
            k10d_ui_op_end();
            return 1;
        }
        if (k10d_ui_abort_requested()) {
            k10d_ui_op_end();
            return 0;
        }
        check_kernel_call_success_10459fea(5U);
    }
    k10d_ui_op_end();
    return (g_shoot.ccd_frame_seq != prev_seq) ? 1 : 0;
}

/* Slice #64: Silent closed-shutter dark-frame capture via Stock Task 7 flag 0x80
 * (playback_disp_state_ctrl_signal_reset -> capture_seq_ctrl_exec_two_phase -> 0xd0000a).
 * Zero Companion MCU traffic, zero mirror flap, zero mechanical shutter clicks! */
int k10d_shooting_capture_dark(uint32_t iso_val, uint32_t exp_ms) {
    if (!g_shoot.ccd_inited || g_ccd_buf_raw == 0U || !k10d_rtos_dispatch_legal()) return 0;
    void *cap_ctrl = get_capture_seq_ctrl();
    if (!cap_ctrl) return 0;

    if (exp_ms > 30000U) exp_ms = 30000U;
    uint32_t ticks = (exp_ms * 10U + 4U) / 8U;
    if (ticks < 4U) ticks = 4U;

    uint32_t prev_seq = g_shoot.dark_frame_seq;
    g_dark_iso_req      = iso_val;
    g_dark_exp_ticks    = ticks;
    g_dark_readout_seen = 0U;
    g_dark_done         = 0U;
    g_dark_pending      = 1U;

    uint32_t timeout_ms = exp_ms + 3500U;
    k10d_ui_op_begin("dark_cap", timeout_ms + 1500U);

    /* Trigger Stock Task 7 main_flag bit 0x80 (vslot[19] closed-shutter dark capture) */
    playback_disp_state_ctrl_signal_reset(cap_ctrl);

    uint32_t polls = (timeout_ms + 4U) / 5U;
    for (uint32_t i = 0U; i < polls; i++) {
        if (g_dark_done || g_shoot.dark_frame_seq != prev_seq) break;
        if (k10d_ui_abort_requested()) break;
        check_kernel_call_success_10459fea(5U);
    }

    int ok = (g_dark_done || g_shoot.dark_frame_seq != prev_seq) ? 1 : 0;
    if (ok) {
        /* Drain any in-flight Field-1 DMA cleanly before deinterlace reads g_ccd_buf_raw */
        (void)playback_disp_state_ctrl_wait_sync(cap_ctrl);
    }
    g_dark_pending = 0U;
    k10d_ui_op_end();

    /* Re-arm Task 7 for normal shutter shooting (vslot[19] clears main_flag bit 0x10!).
     * While Electronic-Shutter Live View is open, defer re-arm until k10d_liveview_close()! */
    if (g_ccd_allow_cap && !k10d_liveview_is_open()) {
        (void)playback_disp_state_ctrl_set_run_request(cap_ctrl, 1U);
    }
    return ok;
}

uint32_t k10d_shooting_get_dark_seq(void) {
    return g_shoot.dark_frame_seq;
}

uint32_t k10d_shooting_get_ccd_seq(void) {
    return g_shoot.ccd_frame_seq;
}

uint32_t k10d_shooting_get_ccd_buf(void) {
    return g_ccd_buf_raw;
}

void k10d_shooting_get_status(k10d_shooting_status_t *out) {
    if (out) *out = g_shoot;
}

/* ---- Opt-in NuCORE NDX-2240 AFE & PRIME CCD-IF Lab Hooks ---- */
void k10d_afe_lab_set_gains(int enable, uint32_t r, uint32_t gr, uint32_t gb, uint32_t b,
                            int tier_en, uint8_t tier) {
    if (!enable) {
        g_afe_lab.afe_gain_ov_en = 0U;
        g_afe_lab.pregain_ov_en  = 0U;
        return;
    }
    g_afe_lab.afe_gain_ov[0] = r;
    g_afe_lab.afe_gain_ov[1] = gr;
    g_afe_lab.afe_gain_ov[2] = gb;
    g_afe_lab.afe_gain_ov[3] = b;
    g_afe_lab.afe_gain_ov_en = 1U;
    g_afe_lab.pregain_ov_en  = tier_en ? 1U : 0U;
    g_afe_lab.pregain_tier   = (tier > 2U) ? 2U : tier;
}

void k10d_afe_lab_set_dig_gains(int enable, uint32_t r, uint32_t gr, uint32_t gb, uint32_t b) {
    if (!enable) {
        g_afe_lab.dig_gain_ov_en = 0U;
        return;
    }
    g_afe_lab.dig_gain_ov[0] = r;
    g_afe_lab.dig_gain_ov[1] = gr;
    g_afe_lab.dig_gain_ov[2] = gb;
    g_afe_lab.dig_gain_ov[3] = b;
    g_afe_lab.dig_gain_ov_en = 1U;
}

void k10d_afe_lab_set_ccd_pack(int en32, uint8_t bits32, int en98, uint8_t bits98) {
    g_afe_lab.ccd_pack_ov_en     = en32 ? 1U : 0U;
    g_afe_lab.ccd_pack_bits32    = (uint8_t)(bits32 & 0x0eU);
    g_afe_lab.ccd_pack_bits98_en = en98 ? 1U : 0U;
    g_afe_lab.ccd_pack_bits98    = (uint8_t)(bits98 & 0x03U);
}

void k10d_afe_lab_set_spi_patch(int idx, uint8_t field_mask, uint16_t reg, uint16_t v0, uint16_t v1) {
    if (idx < 0 || idx >= 4) return;
    g_afe_lab.spi_patch[idx].field_mask = field_mask;
    g_afe_lab.spi_patch[idx].reg = reg;
    g_afe_lab.spi_patch[idx].v0  = v0;
    g_afe_lab.spi_patch[idx].v1  = v1;
}

void k10d_afe_lab_clear_spi_patches(void) {
    memset(g_afe_lab.spi_patch, 0, sizeof(g_afe_lab.spi_patch));
}

void k10d_afe_lab_set_spi_log(int enable) {
    g_afe_lab.spi_log_en = enable ? 1U : 0U;
    if (enable) g_afe_lab.spi_log_count = 0U;
}

int k10d_afe_lab_spi_read(uint16_t reg, int ch, uint16_t *val_out) {
    if (!g_afe_lab.afe_ctrl_ptr || !val_out) return 0;
    uint8_t *afe = (uint8_t *)g_afe_lab.afe_ctrl_ptr;
    (void)apex_write_two_byte_pair_to_ch2((int)(uintptr_t)afe, (uint32_t)reg, ch ? 1 : 0);
    /* field_0x1e holds the 2-byte big-endian response clocked back from the NuCORE chip */
    *val_out = (uint16_t)(((uint16_t)afe[0x1e] << 8) | (uint16_t)afe[0x1f]);
    return 1;
}

int k10d_afe_lab_spi_write(uint16_t reg, uint16_t v0, uint16_t v1) {
    if (!g_afe_lab.afe_ctrl_ptr) return 0;
    (void)apex_send_two_byte_pairs_over_ch2((int)(uintptr_t)g_afe_lab.afe_ctrl_ptr,
                                            (uint32_t)reg, (int)v0, (int)v1);
    return 1;
}

const k10d_afe_lab_t *k10d_afe_lab_get(void) {
    return &g_afe_lab;
}

void k10d_afe_lab_on_tier(uint16_t *tier_inout) {
    if (g_afe_lab.pregain_ov_en && tier_inout) {
        *tier_inout = (uint16_t)g_afe_lab.pregain_tier;
    }
    if (tier_inout) g_afe_lab.last_tier = *tier_inout;
}

void k10d_afe_lab_on_afe_init(void *afe_ptr) {
    if (afe_ptr) g_afe_lab.afe_ctrl_ptr = afe_ptr;
}

void k10d_afe_lab_on_afe_apply(void *afe_ptr, int field_idx, uint16_t pga0, uint16_t pga1) {
    if (afe_ptr) g_afe_lab.afe_ctrl_ptr = afe_ptr;
    if (field_idx == 0) {
        g_afe_lab.last_pga_f0[0] = pga0;
        g_afe_lab.last_pga_f0[1] = pga1;
    } else if (field_idx == 1) {
        g_afe_lab.last_pga_f1[0] = pga0;
        g_afe_lab.last_pga_f1[1] = pga1;
    }
    uint8_t mask = (field_idx == 0) ? 1U : ((field_idx == 1) ? 2U : 0U);
    if (mask && afe_ptr) {
        for (int i = 0; i < 4; i++) {
            if (g_afe_lab.spi_patch[i].field_mask & mask) {
                (void)apex_send_two_byte_pairs_over_ch2(
                    (int)(uintptr_t)afe_ptr,
                    (uint32_t)g_afe_lab.spi_patch[i].reg,
                    (int)g_afe_lab.spi_patch[i].v0,
                    (int)g_afe_lab.spi_patch[i].v1);
            }
        }
    }
}

void k10d_afe_lab_on_spi_write(uint16_t reg, uint16_t v0, uint16_t v1) {
    if (g_afe_lab.spi_log_en && g_afe_lab.spi_log_count < 64U) {
        uint16_t n = g_afe_lab.spi_log_count++;
        g_afe_lab.spi_log[n].reg = reg;
        g_afe_lab.spi_log[n].v0  = v0;
        g_afe_lab.spi_log[n].v1  = v1;
    }
}

void k10d_afe_lab_on_ccd_pack(uint32_t *bits32_inout, uint32_t *bits98_inout) {
    if (g_afe_lab.ccd_pack_ov_en && bits32_inout) {
        *bits32_inout = (uint32_t)g_afe_lab.ccd_pack_bits32;
    }
    if (g_afe_lab.ccd_pack_bits98_en && bits98_inout) {
        *bits98_inout = (uint32_t)g_afe_lab.ccd_pack_bits98;
    }
}

void k10d_afe_lab_on_ccd_done(void) {
    g_afe_lab.last_c240   = *(volatile uint16_t *)0x4000c240U;
    g_afe_lab.last_c340   = *(volatile uint16_t *)0x4000c340U;
    g_afe_lab.last_fe04   = *(volatile uint16_t *)0x40000004U;
    g_afe_lab.last_fe318a = *(volatile uint16_t *)0x4000318aU;
}

/* ---- Electronic-Shutter Live View (reversible Companion 0x80/0x8a/0x8c/0x81) ---- */
extern void     cpucom_cam_cmd_0x80(void *cam_ch);
extern void     cpucom_cam_cmd_0x81(void *cam_ch);
extern int      cpucom_cam_cmd_0x8a(void *cam_ch, uint8_t a1, uint8_t a2);
extern int      cpucom_cam_cmd_0x8c(void *cam_ch, uint32_t a1);
extern void    *cpucom_batt_info_new(void *self);
extern void     cpucom_batt_get_info(void *batt_ch, void *dst_pkt);
extern uint32_t cpucom_batt_get_active_level(void *self);
extern uint32_t cpucom_batt_get_active_noload_ad(void *self);
extern void    *cpucom_temp_pkt_new(void *self);
extern void     cpucom_status_get_pkt_s(void *st, void *dst_pkt);
extern int      cpucom_cam_cmd_0xc7(void *cam_ch, int dst_buf);
extern uint32_t k10d_uptime_ms_low(void);

static uint8_t  g_lv_open;
static uint8_t  g_fe_warm;
static uint32_t g_lv_open_ms;
static uint32_t g_lv_last_ms;
static int16_t  g_lv_temp_start_c;
static int16_t  g_lv_temp_c;
static int16_t  g_lv_temp_delta_c;
static uint8_t  g_lv_temp_valid;
static uint8_t  g_lv_temp_adc0;
static uint8_t  g_lv_temp_adc_ok;
static uint32_t g_lv_temp_last_ms;

int k10d_shooting_fe_is_warm(void) {
    return g_fe_warm ? 1 : 0;
}

void k10d_shooting_mark_fe_warm(void) {
    g_fe_warm = 1U;
}

static void *lv_get_cam_ch(void) {
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    return mgr ? *(void **)(uintptr_t)(mgr + 0x28U) : NULL;
}

int k10d_liveview_is_open(void) {
    return g_lv_open ? 1 : 0;
}

void k10d_liveview_touch(void) {
    if (g_lv_open) {
        g_lv_last_ms = k10d_uptime_ms_low();
    }
}

uint32_t k10d_liveview_open_sec(void) {
    if (!g_lv_open) return 0U;
    return (k10d_uptime_ms_low() - g_lv_open_ms) / 1000U;
}

uint32_t k10d_liveview_idle_sec(void) {
    if (!g_lv_open) return 0U;
    return (k10d_uptime_ms_low() - g_lv_last_ms) / 1000U;
}

int k10d_liveview_open(const char **err_out) {
    if (err_out) *err_out = NULL;
    if (g_lv_open) {
        g_lv_last_ms = k10d_uptime_ms_low();
        return 1;
    }
    if (!k10d_rtos_dispatch_legal()) {
        if (err_out) *err_out = "RTOS busy";
        return 0;
    }
    uint32_t mgr = cpucom_channel_mgr_get_instance();
    void *cam_ch = mgr ? *(void **)(uintptr_t)(mgr + 0x28U) : NULL;
    if (!cam_ch) {
        if (err_out) *err_out = "CPUCOM unavailable";
        return 0;
    }
    /* Battery safety guard: refuse Mirror-Up if Companion reports critical empty battery
     * (noload_ad > 0 distinguishes real hardware from uninitialized QEMU defaults). */
    void *batt_ch = *(void **)(uintptr_t)(mgr + 0x24U);
    if (batt_ch) {
        uint8_t pkt[48];
        memset(pkt, 0, sizeof(pkt));
        cpucom_batt_info_new(pkt);
        cpucom_batt_get_info(batt_ch, pkt);
        uint32_t noload = cpucom_batt_get_active_noload_ad(pkt);
        uint32_t lvl    = cpucom_batt_get_active_level(pkt);
        if (noload > 0U && lvl == 0U) {
            if (err_out) *err_out = "Battery too low for Live View";
            return 0;
        }
    }
    /* Snapshot Companion's calibrated body/sensor-bay temperature BEFORE entering Factory Mode 0x80 */
    g_lv_temp_valid   = 0U;
    g_lv_temp_start_c = 0;
    g_lv_temp_c       = 0;
    g_lv_temp_delta_c = 0;
    g_lv_temp_adc0    = 0U;
    g_lv_temp_adc_ok  = 0U;
    void *st_ch = *(void **)(uintptr_t)(mgr + 0x1cU);
    if (st_ch) {
        struct { uint32_t vt; uint8_t d[4]; } tp;
        memset(&tp, 0, sizeof(tp));
        cpucom_temp_pkt_new(&tp);
        cpucom_status_get_pkt_s(st_ch, &tp);
        int tc = (int)(int8_t)tp.d[0];
        if (tc > -40 && tc < 85) {
            g_lv_temp_start_c = (int16_t)tc;
            g_lv_temp_c       = (int16_t)tc;
            g_lv_temp_valid   = 1U;
            if (tc >= 53) {
                if (err_out) *err_out = "Sensor too warm for Live View";
                return 0;
            }
        }
    }
    /* Ensure CCD readout buffer & Task 7 observer are armed before opening shutter */
    if (!g_shoot.ccd_inited) {
        (void)k10d_shooting_enter(999U, 9U);
    }
    /* Reversible Companion factory actuator sequence (verified on Body #1):
     * 0x80 enter factory mode -> 0x8a(0,0) energize curtain mags, lift mirror, release Curtain 1 */
    cpucom_cam_cmd_0x80(cam_ch);
    int ok = cpucom_cam_cmd_0x8a(cam_ch, 0U, 0U);
    if (!ok) {
        (void)cpucom_cam_cmd_0x8c(cam_ch, 0U);
        (void)cpucom_cam_cmd_0x8a(cam_ch, 1U, 0U);
        cpucom_cam_cmd_0x81(cam_ch);
        if (err_out) *err_out = "Mirror-up cmd 0x8a(0) failed";
        return 0;
    }
    g_lv_open         = 1U;
    g_lv_open_ms      = k10d_uptime_ms_low();
    g_lv_last_ms      = g_lv_open_ms;
    g_lv_temp_last_ms = g_lv_open_ms;
    /* Anchor live Factory Mode thermistor ADC (cmd 0xc7 -> byte 32 = IO16(0x3c056) >> 2) */
    {
        uint8_t adc_buf[40];
        memset(adc_buf, 0, sizeof(adc_buf));
        if (cpucom_cam_cmd_0xc7(cam_ch, (int)(uintptr_t)adc_buf) && adc_buf[32] > 0U && adc_buf[32] < 255U) {
            g_lv_temp_adc0   = adc_buf[32];
            g_lv_temp_adc_ok = 1U;
        }
    }
    return 1;
}

/* Poll Companion live thermistor ADC (cmd 0xc7) every ~2s during Live View.
 * Returns 1 (and closes mirror/shutter cleanly) if thermal safety limit (55C or +18C rise) trips! */
int k10d_liveview_poll_temp(int *temp_c_out, int *delta_c_out, int *valid_out) {
    if (g_lv_open && g_lv_temp_adc_ok && k10d_rtos_dispatch_legal()) {
        uint32_t now = k10d_uptime_ms_low();
        if ((uint32_t)(now - g_lv_temp_last_ms) >= 2000U) {
            g_lv_temp_last_ms = now;
            void *cam_ch = lv_get_cam_ch();
            if (cam_ch) {
                uint8_t adc_buf[40];
                memset(adc_buf, 0, sizeof(adc_buf));
                if (cpucom_cam_cmd_0xc7(cam_ch, (int)(uintptr_t)adc_buf) &&
                    adc_buf[32] > 0U && adc_buf[32] < 255U) {
                    /* NTC thermistor (shutter_mirror_ops_5.c:620): hotter = lower ADC, 1.52 C / LSB */
                    int diff_lsb = (int)g_lv_temp_adc0 - (int)adc_buf[32];
                    int dc = (diff_lsb * 3) / 2;
                    if (dc < -15) dc = -15;
                    if (dc > 45)  dc = 45;
                    g_lv_temp_delta_c = (int16_t)dc;
                    if (g_lv_temp_valid) {
                        g_lv_temp_c = (int16_t)(g_lv_temp_start_c + dc);
                    }
                }
            }
        }
    }
    if (temp_c_out)  *temp_c_out  = (int)g_lv_temp_c;
    if (delta_c_out) *delta_c_out = (int)g_lv_temp_delta_c;
    if (valid_out)   *valid_out   = (int)g_lv_temp_valid;
    if (g_lv_open && g_lv_temp_valid && (g_lv_temp_c >= 55 || g_lv_temp_delta_c >= 18)) {
        (void)k10d_liveview_close();
        return 1;
    }
    return 0;
}

/* Fast 2x-binned 480-line Live View TG + PRIME CCD-FE mode (0 B .data — .bss only).
 * Silicon-verified on Body #1: 2-word Bank B1 patch (0x12cc=NOP keeping sub_0f4 r4c=164
 * paired V-clock + 0x12ce=LDI 504) + matched 10 PRIME MMIO regs & cls_1059d9d0 -> 480 lines.
 * Cuts capture from 332ms -> 208ms and HW 0x400D0000 deint from 95ms -> 45ms (22ms Mono),
 * while boosting dim-room signal ~2.3x. Always auto-restored to stock 976 on close / zoom! */
static uint8_t g_lv_fast_active;

#define LV_SPI2_CTRL  ((volatile uint16_t *)0x5c004020U)
#define LV_SPI2_DATA  ((volatile uint8_t  *)0x5c004023U)
#define LV_GPIO_CS0   ((volatile uint8_t  *)0x50000101U)
#define LV_GPIO_CS1   ((volatile uint8_t  *)0x5000010cU)

static uint8_t lv_spi2_byte(uint8_t tx) {
    (void)*LV_SPI2_DATA;
    *LV_SPI2_DATA = tx;
    *LV_SPI2_CTRL = (uint16_t)(*LV_SPI2_CTRL & 0xfdffU);
    *LV_SPI2_CTRL = (uint16_t)(*LV_SPI2_CTRL | 0x0100U);
    for (uint32_t spin = 0U; spin < 200000U; spin++) {
        if ((*LV_SPI2_CTRL & 0x0800U) != 0U) break;
    }
    *LV_SPI2_CTRL = (uint16_t)(*LV_SPI2_CTRL & 0xf7ffU);
    return *LV_SPI2_DATA;
}

static uint16_t lv_spi2_chip0_pulse(uint16_t tx16) {
    *LV_GPIO_CS1 = (uint8_t)(*LV_GPIO_CS1 | 0x10U); /* NEVER assert Chip 1 CS1 during TG ops */
    *LV_GPIO_CS0 = (uint8_t)(*LV_GPIO_CS0 & 0xefU);
    uint8_t hi = lv_spi2_byte((uint8_t)(tx16 >> 8));
    uint8_t lo = lv_spi2_byte((uint8_t)(tx16 & 0xffU));
    *LV_GPIO_CS0 = (uint8_t)(*LV_GPIO_CS0 | 0x10U);
    return (uint16_t)(((uint16_t)hi << 8) | (uint16_t)lo);
}

static void lv_tg_wr(uint16_t reg, uint16_t val) {
    if (reg == 0x0801U) return; /* hazard guard */
    (void)lv_spi2_chip0_pulse((uint16_t)(reg & 0x7fffU));
    (void)lv_spi2_chip0_pulse(val);
}

static uint16_t lv_tg_rd(uint16_t reg) {
    (void)lv_spi2_chip0_pulse((uint16_t)(reg | 0x8000U));
    return lv_spi2_chip0_pulse(0x0000U);
}

static void lv_prime_set_height(uint16_t h) {
    *(volatile uint16_t *)0x4000c24cU = h; *(volatile uint16_t *)0x4000c256U = h;
    *(volatile uint16_t *)0x4000c34cU = h; *(volatile uint16_t *)0x4000c356U = h;
    *(volatile uint16_t *)0x4000c44cU = h; *(volatile uint16_t *)0x4000c456U = h;
    *(volatile uint16_t *)0x4000c54cU = h; *(volatile uint16_t *)0x4000c556U = h;
    *(volatile uint16_t *)0x4000c728U = h; *(volatile uint16_t *)0x4000c828U = h;
    void *cap_ctrl = get_capture_seq_ctrl();
    if (cap_ctrl) {
        uint32_t geom = *(volatile uint32_t *)(uintptr_t)((uintptr_t)cap_ctrl + 0x30U);
        if (geom >= 0x80000000U && geom < 0x8ffff000U &&
            *(volatile uint32_t *)(uintptr_t)geom == 0x1059d9d0U) {
            *(volatile uint16_t *)(uintptr_t)(geom + 0x22U) = h;
            *(volatile uint16_t *)(uintptr_t)(geom + 0x38U) = h;
            *(volatile uint16_t *)(uintptr_t)(geom + 0x9eU) = h;
            *(volatile uint16_t *)(uintptr_t)(geom + 0xa2U) = h;
            *(volatile uint16_t *)(uintptr_t)(geom + 0xb8U) = h;
        }
    }
}

uint16_t k10d_lv_fast_lines(void) {
    return g_lv_fast_active ? 480U : 976U;
}

int k10d_lv_fast_tg_set(uint16_t lines) {
    if (lines == 480U) {
        if (g_lv_fast_active) return 1;
        lv_tg_wr(0x1400U, 0x0000U);
        lv_tg_wr(0x1429U, 0x0000U);
        /* Verify exact stock Bank B1 signature at 0x12cc/0x12ce before patching! */
        uint16_t w_cc = lv_tg_rd(0x12ccU);
        uint16_t w_ce = lv_tg_rd(0x12ceU);
        if (w_cc != 0x0709U || w_ce != 0xb3deU) {
            lv_tg_wr(0x1400U, 0x0001U);
            return 0; /* Bank B0 or unknown SRAM — gracefully stay on stock 976 */
        }
        lv_tg_wr(0x12ccU, 0x0000U); /* NOP: stay in stock sub_0f4 r4c=164 2x analog binning */
        lv_tg_wr(0x12ceU, 0xb1f8U); /* LDI 504 lines (> 480 active + margin) */
        int ok = (lv_tg_rd(0x12ccU) == 0x0000U && lv_tg_rd(0x12ceU) == 0xb1f8U);
        if (!ok) {
            lv_tg_wr(0x12ccU, 0x0709U);
            lv_tg_wr(0x12ceU, 0xb3deU);
            lv_tg_wr(0x1400U, 0x0001U);
            return 0;
        }
        lv_tg_wr(0x1400U, 0x0001U);
        lv_prime_set_height(480U);
        g_lv_fast_active = 1U;
        return 1;
    } else {
        if (!g_lv_fast_active) return 1;
        lv_tg_wr(0x1400U, 0x0000U);
        lv_tg_wr(0x1429U, 0x0000U);
        lv_tg_wr(0x12ccU, 0x0709U); /* Restore exact stock Bank B1 ROM 0x1059ba42 */
        lv_tg_wr(0x12ceU, 0xb3deU);
        lv_tg_wr(0x1400U, 0x0001U);
        lv_prime_set_height(976U);
        g_lv_fast_active = 0U;
        return 1;
    }
}

int k10d_liveview_close(void) {
    (void)k10d_lv_fast_tg_set(976U);
    if (!g_lv_open) return 1;
    g_lv_open = 0U;
    void *cam_ch = lv_get_cam_ch();
    if (!cam_ch || !k10d_rtos_dispatch_legal()) return 0;
    /* Exact reverse sequence: Curtain 2 close -> mirror down & re-cock -> exit factory mode */
    (void)cpucom_cam_cmd_0x8c(cam_ch, 0U);
    (void)cpucom_cam_cmd_0x8a(cam_ch, 1U, 0U);
    cpucom_cam_cmd_0x81(cam_ch);
    return 1;
}

int k10d_liveview_check_watchdog(uint32_t max_open_s, uint32_t max_idle_s) {
    if (!g_lv_open) return 0;
    uint32_t now = k10d_uptime_ms_low();
    uint32_t open_s = (now - g_lv_open_ms) / 1000U;
    uint32_t idle_s = (now - g_lv_last_ms) / 1000U;
    if ((max_open_s > 0U && open_s >= max_open_s) ||
        (max_idle_s > 0U && idle_s >= max_idle_s)) {
        (void)k10d_liveview_close();
        return 1;
    }
    return 0;
}
