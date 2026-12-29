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

#endif /* K10D_SHOOTING_H */
