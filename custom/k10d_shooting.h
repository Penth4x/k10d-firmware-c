#ifndef K10D_SHOOTING_H
#define K10D_SHOOTING_H

#include <stdint.h>

typedef struct {
    uint8_t  shooting_active;
    uint8_t  ccd_inited;
    uint8_t  ccd_armed;
    uint8_t  ccd_busy;
    uint32_t ccd_frame_seq;
    uint32_t dark_frame_seq;
    uint32_t ccd_aborts;
    uint32_t ccd_suspends;
    uint32_t ccd_last_ev;
    uint32_t ccd_ev_hist[8];
    uint32_t ccd_ev_count;
    uint32_t ccd_buf_addr;
    uint32_t last_afe_gain;
    uint32_t last_dig_gain;
    uint16_t last_iso_req;
    uint16_t rem_shots;
    uint8_t  buf_slots;
    uint8_t  mode_code;
} k10d_shooting_status_t;

/* Stage 3A: Companion MCU Active Shooting Mode (Top LCD, Viewfinder, Metering, AF, Mechanical Shutter).
 * Uses the exact Stock 1.31 CPUCOM handshake: cmd 0x04 -> cmd 0x05 -> cmd 0x01 (0x02) -> cmd 0x2f (10 01) -> cmd 0x03. */
int  k10d_shooting_enter(uint16_t rem_shots, uint8_t buf_slots);
int  k10d_shooting_leave(uint8_t mode_code);
int  k10d_shooting_update_rem(uint16_t rem_shots, uint8_t buf_slots);
int  k10d_shooting_sync_settings(void);
int  k10d_shooting_set_field14(int enable);

/* Stage 3B: Stock Task 7 (CaptureSequenceCtrl) Real Sony ICX493AQA 10 MP 2-Field CCD Readout.
 * Hooks CaptureSequenceCtrl's event_observer so Companion INT0 (vec 30) triggers the exact
 * stock TG/AFE + 19-tick reload-timer CH2 + 4-channel PRIME CCD DMA readout into SDRAM. */
int      k10d_shooting_ccd_init(void);
int      k10d_shooting_arm_ccd(int enable);
void     k10d_shooting_ensure_armed(void);
int      k10d_shooting_wait_ccd(uint32_t prev_seq, uint32_t timeout_ms);
int      k10d_shooting_capture_dark(uint32_t iso_val, uint32_t exp_ms);
uint32_t k10d_shooting_get_ccd_seq(void);
uint32_t k10d_shooting_get_dark_seq(void);
uint32_t k10d_shooting_get_ccd_buf(void);
void     k10d_shooting_set_iso_req(uint32_t iso_val);
uint32_t k10d_shooting_get_iso_req(void);
void     k10d_shooting_compute_afe_gain(uint32_t iso_val, uint8_t live_svd,
                                        uint32_t *afe_gain_out, uint32_t *dig_gain_out);
void     k10d_shooting_get_status(k10d_shooting_status_t *out);

/* Opt-in NuCORE NDX-2240 AFE & PRIME CCD-IF lab hooks (all disabled by default -> 0 impact). */
typedef struct {
    uint16_t reg;
    uint16_t v0;
    uint16_t v1;
} k10d_afe_spi_entry_t;

typedef struct {
    uint8_t  field_mask; /* 0=off, 1=Field0, 2=Field1, 3=both */
    uint16_t reg;
    uint16_t v0;
    uint16_t v1;
} k10d_afe_spi_patch_t;

typedef struct {
    /* Overrides (all 0 by default -> stock behavior) */
    uint8_t  afe_gain_ov_en;
    uint32_t afe_gain_ov[4];      /* R, Gr, Gb, B in stock 0x2000=1.0x units */
    uint8_t  dig_gain_ov_en;
    uint32_t dig_gain_ov[4];      /* R, Gr, Gb, B in stock 0x2000=1.0x units */
    uint8_t  pregain_ov_en;
    uint8_t  pregain_tier;        /* 0..2 (+0/+6/+12 dB) */
    uint8_t  ccd_pack_ov_en;
    uint8_t  ccd_pack_bits32;     /* 0x4000c240..c540 bits [3:1] (& 0x0e) */
    uint8_t  ccd_pack_bits98_en;
    uint8_t  ccd_pack_bits98;     /* 0x4000c240..c540 bits [9:8] (0..3) */
    uint8_t  spi_log_en;
    k10d_afe_spi_patch_t spi_patch[4];

    /* Live telemetry captured automatically during shots */
    void    *afe_ctrl_ptr;
    uint32_t last_cap_gains[4];
    uint16_t last_pga_f0[2];
    uint16_t last_pga_f1[2];
    uint16_t last_tier;
    uint16_t last_c240;
    uint16_t last_c340;
    uint16_t last_fe04;
    uint16_t last_fe318a;
    uint16_t spi_log_count;
    k10d_afe_spi_entry_t spi_log[64];
} k10d_afe_lab_t;

void     k10d_afe_lab_set_gains(int enable, uint32_t r, uint32_t gr, uint32_t gb, uint32_t b,
                                int tier_en, uint8_t tier);
void     k10d_afe_lab_set_dig_gains(int enable, uint32_t r, uint32_t gr, uint32_t gb, uint32_t b);
void     k10d_afe_lab_set_ccd_pack(int en32, uint8_t bits32, int en98, uint8_t bits98);
void     k10d_afe_lab_set_spi_patch(int idx, uint8_t field_mask, uint16_t reg, uint16_t v0, uint16_t v1);
void     k10d_afe_lab_clear_spi_patches(void);
void     k10d_afe_lab_set_spi_log(int enable);
int      k10d_afe_lab_spi_read(uint16_t reg, int ch, uint16_t *val_out);
int      k10d_afe_lab_spi_write(uint16_t reg, uint16_t v0, uint16_t v1);
const k10d_afe_lab_t *k10d_afe_lab_get(void);

/* Internal callbacks invoked from cpu/src under #ifdef K10D_CUSTOM_LVGL_LUA */
void     k10d_afe_lab_on_tier(uint16_t *tier_inout);
void     k10d_afe_lab_on_afe_init(void *afe_ptr);
void     k10d_afe_lab_on_afe_apply(void *afe_ptr, int field_idx, uint16_t pga0, uint16_t pga1);
void     k10d_afe_lab_on_spi_write(uint16_t reg, uint16_t v0, uint16_t v1);
void     k10d_afe_lab_on_ccd_pack(uint32_t *bits32_inout, uint32_t *bits98_inout);
void     k10d_afe_lab_on_ccd_done(void);

/* Electronic-Shutter Live View (reversible Companion 0x80/0x8a/0x8c/0x81 mirror+shutter lifecycle) */
int      k10d_shooting_fe_is_warm(void);
void     k10d_shooting_mark_fe_warm(void);
int      k10d_liveview_open(const char **err_out);
int      k10d_liveview_close(void);
int      k10d_liveview_is_open(void);
void     k10d_liveview_touch(void);
uint32_t k10d_liveview_open_sec(void);
uint32_t k10d_liveview_idle_sec(void);
int      k10d_liveview_poll_temp(int *temp_c_out, int *delta_c_out, int *valid_out);
int      k10d_liveview_check_watchdog(uint32_t max_open_s, uint32_t max_idle_s);
int      k10d_lv_fast_tg_set(uint16_t lines);
uint16_t k10d_lv_fast_lines(void);

#endif /* K10D_SHOOTING_H */
