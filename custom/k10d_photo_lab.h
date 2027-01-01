/*
 * Pentax K10D Mobile Photo Lab & Mini Darktable Engine (Slice #21)
 *
 * Pure-integer, zero-float FR60-native C core driving real Milbeaut M-4 PRIME hardware:
 *   1. 256 MiB SDRAM Warm-RAW Ring Buffer (up to 6 full 10.2 MP 12-bit RAWs kept warm
 *      in Pool 0 SDRAM even in JPEG-only mode -> instant re-editing & re-development!)
 *   2. 12-bit Bayer RAW Scene Analyzer (sparse 96x64 histogram -> p01/p50/p99 + Grey-World AWB
 *      + automatic exposure/black/white-point Filmic parameters)
 *   3. Scene-Referred Darktable Filmic RGB + Color Balance RGB Hardware Loader:
 *      - 4096-entry 12-bit->8-bit Filmic tone curve (0x4010C000 / D000-F000 R/G/B split-tone)
 *      - 4096-entry Highlight Neutralization LUT (0x4010B000)
 *      - Skin-Protected 12-Sector MCAS Vibrance (0x40100560..0x401006DF)
 *      - 5x5 Clarity Edge Enhancement (0x40100800..0x4010080E) + YNR (0x40100700)
 *      - Optional 0x400A0000 8x8 DCT micro-contrast / Proto #2 High-ISO Garrote NR pass
 *   4. Interactive ~150 ms 640x480 RAW-to-Layer-A WYSIWYG Live Preview (uses the exact
 *      same 4096-entry Filmic LUTs + live 3x3 CCM + MCAS Vibrance as 10.2 MP B2Y!)
 *   5. Mode 0 0x400A0000 8x8 2D-DCT Focus Peaking Overlay & Sharpness Score (0..100)
 */
#ifndef K10D_PHOTO_LAB_H
#define K10D_PHOTO_LAB_H

#include <stddef.h>
#include <stdint.h>

#define K10D_RAW_RING_MAX  6

typedef struct {
    uint32_t raw_va;        /* 15,492,096 B 12-bit BE packed RGGB RAW in SDRAM */
    uint32_t seq_id;        /* Monotonic capture counter */
    uint32_t exp_num;
    uint32_t exp_den;
    uint16_t iso;
    uint16_t fnum_x10;
    uint16_t focal_mm;
    uint16_t p01;           /* 12-bit 1st-percentile black floor (0..4095) */
    uint16_t p50;           /* 12-bit median luminance (0..4095) */
    uint16_t p99;           /* 12-bit 99th-percentile highlight ceiling (0..4095) */
    uint16_t awb_r;         /* Measured Q8 Red WB gain (0x0100 = 1.0) */
    uint16_t awb_b;         /* Measured Q8 Blue WB gain (0x0100 = 1.0) */
    uint8_t  valid;
    uint8_t  pad0;
    char     path[64];      /* Associated DCIM path (e.g. C:\DCIM\100PENTX\IMGP0004.JPG) */
    char     name[24];      /* Basename (e.g. IMGP0004.JPG) */
} k10d_raw_ring_slot_t;

typedef struct {
    uint16_t p01;
    uint16_t p50;
    uint16_t p99;
    uint16_t awb_r;
    uint16_t awb_b;
    int8_t   auto_ev_tenths; /* Recommended exposure shift (-20..+20, tenths of EV) */
    int8_t   auto_black;     /* Recommended black point (-10..+10) */
    int8_t   auto_contrast;  /* Recommended Filmic contrast (-10..+15) */
    int8_t   auto_shadows;   /* Recommended shadow lift (-15..+15) */
    int8_t   auto_highlights;/* Recommended highlight roll-off (-15..+15) */
    int8_t   auto_vibrance;  /* Recommended skin-protected vibrance (-10..+15) */
} k10d_raw_scene_stats_t;

typedef struct {
    int8_t  exp_ev_tenths;   /* -30..+30 (-3.0..+3.0 EV) */
    int8_t  contrast;        /* -10..+15 (Filmic S-curve slope; default +5) */
    int8_t  shadows;         /* -15..+15 (shadow lift/crush; default +3) */
    int8_t  highlights;      /* -15..+15 (highlight recovery/roll-off; default +4) */
    int8_t  black_pt;        /* -10..+10 (black toe anchor; default 0) */
    int8_t  vibrance;        /* -10..+25 (12-sector MCAS skin-protected boost; default 0) */
    int8_t  saturation;      /* -20..+25 (12-sector MCAS uniform perceptual saturation; default 0) */
    int8_t  brilliance;      /* -20..+20 (Darktable Color Balance RGB mid/hi brilliance; default 0) */
    int8_t  clarity;         /* -5..+10  (5x5 EE clarity & YNR; default 0) */
    int8_t  split_sh;        /* -10..+10 (shadow cool<->warm tint; default 0) */
    int8_t  split_hi;        /* -10..+10 (highlight cool<->warm tint; default 0) */
    uint8_t dct_mode;        /* 0=Off, 1=Crisp Micro+, 2=Proto #2 4-Pass Fast, 3=Proto #2 16-Pass Col-4 */
    uint8_t wb_mode;         /* 0=Auto(RAW), 1=Daylight..6=Flash */
    int8_t  wb_ba;           /* -7..+7 Blue-Amber fine tune */
    int8_t  wb_gm;           /* -7..+7 Green-Magenta fine tune */
    uint8_t bw_filter;       /* Slice #40: 0=Off, 1=Yellow#8, 2=Orange#21, 3=Red#25, 4=Green#11, 5=Blue#47 */
} k10d_lab_dev_t;

/* ---- Warm-RAW 256 MiB SDRAM Ring Buffer ---- */
int  k10d_raw_ring_push(const char *path, uint16_t iso, uint32_t exp_num,
                        uint32_t exp_den, uint16_t fnum_x10, uint16_t focal_mm);
int  k10d_raw_ring_find_by_path(const char *path);
int  k10d_raw_ring_load_to_cap(int slot);
int  k10d_raw_ring_count(void);
int  k10d_raw_ring_capacity(void);
const k10d_raw_ring_slot_t *k10d_raw_ring_get(int slot);

extern uint32_t g_k10d_ext_iso_target;

/* ---- 12-bit RAW Scene Analyzer & Filmic/MCAS Hardware Loader ---- */
typedef struct {
    uint8_t  luma[16];     /* 0..36 bar heights (0.5 EV/bar, -7.5..0 EV) */
    uint8_t  r[16];        /* 0..30 bar heights */
    uint8_t  g[16];        /* 0..30 bar heights */
    uint8_t  b[16];        /* 0..30 bar heights */
    uint16_t mean_12;      /* 0..4095 mean 12-bit RAW luma */
    uint8_t  clip_pct;     /* % Bayer quads with any channel >= 4090 */
    uint8_t  shad_pct;     /* % Bayer quads with luma <= 48 */
    uint8_t  clip_r_pct;   /* % R >= 4090 */
    uint8_t  clip_g_pct;   /* % G >= 4090 */
    uint8_t  clip_b_pct;   /* % B >= 4090 */
    uint8_t  valid;
} k10d_raw_hist_t;

typedef struct {
    uint32_t bl[16], br[16], bg[16], bb[16];
    uint32_t sum_luma;
    uint32_t total;
    uint32_t clip_any, clip_r, clip_g, clip_b, shad;
} k10d_raw_hist_accum_t;

void k10d_lab_set_as_shot_wb(uint16_t wb_r, uint16_t wb_b);
int  k10d_lab_analyze_raw(k10d_raw_scene_stats_t *out);
void k10d_lab_raw_hist_accum_pair(const uint8_t *row0, const uint8_t *row1,
                                  uint32_t raw_w, k10d_raw_hist_accum_t *acc);
int  k10d_lab_raw_hist_finish(const k10d_raw_hist_accum_t *acc, k10d_raw_hist_t *out);
int  k10d_lab_raw_hist_from_buf(const uint8_t *raw, uint32_t raw_len, k10d_raw_hist_t *out);
void k10d_lab_default_dev(k10d_lab_dev_t *out);
void k10d_lab_dev_from_scene(const k10d_raw_scene_stats_t *sc, k10d_lab_dev_t *out);
void k10d_lab_apply_dev_hw(const k10d_lab_dev_t *dev, const k10d_raw_scene_stats_t *sc);
void k10d_lab_build_b000_lut(uint8_t b000[4096], int8_t highlights, int8_t ev_tenths);
void k10d_lab_apply_tone_to_luts(uint8_t lr[4096], uint8_t lg[4096], uint8_t lb[4096],
                                 const k10d_lab_dev_t *dev);
int  k10d_lab_run_dct_post(uint8_t dct_mode, uint16_t iso);
int  k10d_lab_run_nr_layer_a(uint8_t dct_mode, uint16_t iso);

/* ---- Interactive 640x480 RAW -> Layer A Live Preview (WYSIWYG Mini Darktable) ---- */
int  k10d_lab_preview_raw_to_layer_a(const k10d_lab_dev_t *dev,
                                     const k10d_raw_scene_stats_t *sc,
                                     uint8_t hist16_out[16]);

/* WYSIWYG 640x480 preview of loaded K10F v3 (.K10) binary (exact B2Y LUTs + CCM + post-ops!) */
int  k10d_lab_preview_k10f_to_layer_a(const k10d_lab_dev_t *dev,
                                      uint32_t rtc_ymd,
                                      uint8_t hist16_out[16]);

/* ---- Mode 0 0x400A0000 8x8 2D-DCT Focus Peaking & Sharpness Metering ---- */
int  k10d_lab_dct_focus_peak(int threshold, int *score_out, int *blocks_out, int *hw_dct_out);

/* ---- Slice #23: Pro Mobile Darktable & Playback Tools ---- */
/* Highlight (>=hi_thr, red) & Shadow (<=lo_thr, cyan) diagonal clipping zebras on Layer A */
int  k10d_lab_zebra_overlay(int hi_thr, int lo_thr, int *hi_pct_out, int *lo_pct_out);

/* Razor-sharp 1:1 native sensor-pixel crop (640x480 or 320x240->2x) straight from 12-bit Bayer RAW */
int  k10d_lab_raw_loupe(int pan_x, int pan_y, int zoom_2x, uint8_t desq_idx);

/* Render neutral Stock RAW on the left [0..split_x) of Layer A for seamless HW Before/After compare */
int  k10d_lab_preview_begin_offscreen(void);
int  k10d_lab_preview_end_offscreen(int commit_to_layer_a);
int  k10d_lab_split_before_left(int split_x, uint8_t desq_idx, int after_already_desq);
int  k10d_lab_split_wipe(int split_x);
int  k10d_lab_split_restore_after(void);

/* Slice #29: Dimmed letterbox/pillarbox preview mask + gold crop border on Layer A
 * aspect_idx: 0=3:2 Full, 1=4:3, 2=4:5, 3=1:1, 4=16:9, 5=65:24 XPan */
int  k10d_lab_aspect_mask_layer_a(uint8_t aspect_idx);

/* Slice #61: Live in-place vertical anamorphic desqueeze on 640x480 Layer A preview
 * desq_idx: 0=1.00x, 1=1.33x (360px), 2=1.50x (320px), 3=1.80x (264px), 4=2.00x (240px) */
int  k10d_lab_desqueeze_layer_a(uint8_t desq_idx);

/* Slice #80: Cropped live preview (samples exact sensor ROI + letterboxes/pillarboxes Layer A
 * to true aspect ratio when outside Crop settings; pass cw=0 to restore full 3:2 frame) */
void k10d_lab_set_preview_crop(uint16_t x0, uint16_t y0, uint16_t cw, uint16_t ch);
int  k10d_lab_fit_crop_layer_a(void);

/* Slice #62: Real-Silicon High-ISO Dual-Gear Pipeline & 100% Hardware Film Lab Preview */
typedef struct {
    int32_t ob_l[4];   /* Left-zone  botOB(2616..2623) median/mean for R, G0, G1, B */
    int32_t ob_m[4];   /* Mid-zone   botOB(2616..2623) median/mean for R, G0, G1, B */
    int32_t ob_r[4];   /* Right-zone botOB(2616..2623) median/mean for R, G0, G1, B */
    int32_t sig_adu;   /* Measured live read-noise sigma in 12-bit ADU */
    uint8_t valid;
} k10d_bot_ob_t;

int      k10d_lab_measure_bot_ob(k10d_bot_ob_t *out);
int      k10d_lab_apply_hw_ob_b2y(int enable, uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                  int32_t ped_override, int32_t tau_override);
int      k10d_lab_run_ys_garrote_full(uint16_t iso, uint32_t shifts, int32_t tau_override);
int      k10d_lab_prepare_high_iso_raw(uint8_t mode, uint16_t iso,
                                       uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                       uint8_t is_bw,
                                       uint32_t *out_raw_va, int32_t *out_ped_y12);
void     k10d_lab_set_preview_loupe(int enable, int pan_x, int pan_y, uint8_t desq_idx);
uint32_t k10d_lab_get_hw_miss_count(void);

/* Slice #66/#67: Per-Body Hardware Fingerprint (Factory NOR 0x10006000 + 0x100E0000 + 0x107E0000)
 * + Direct ob_avg-Anchored Multi-ISO 16x12x4 Color-Skew, Static Row-Bias & Warm/Hot-Pixel Calibration (KDC2) */
#define K10D_DARK_CAL_MAGIC_V2        0x3243444BU /* "KDC2" */
#define K10D_DARK_CAL_MAX_HOT         4096U
#define K10D_DARK_CAL_STOPS           4U          /* ISO 1600, 3200, 6400, 12800 */

typedef struct {
    uint32_t magic;                      /* K10D_DARK_CAL_MAGIC_V2 ("KDC2") */
    uint16_t version;                    /* 2 */
    uint16_t iso_mask;                   /* bit0=1600, bit1=3200, bit2=6400, bit3=12800 */
    uint64_t body_id;                    /* full 64-bit factory NOR fingerprint */
    int16_t  cal_temp_c;                 /* body temp C at calibration time */
    uint16_t exp_ms;                     /* integration ms (e.g. 50) */
    uint16_t n_frames;                   /* frames per stop */
    uint16_t n_hot;                      /* persistent warm+hot pixel count (0..4096) */
    int16_t  skew_q4[4][4][12][16];      /* 6144 B: 4 ISO stops x 4 Bayer x 12y x 16x Q4 relative to ob_avg */
    int8_t   row_bias_q2[4][1296];       /* 5184 B: HF static horizontal row bias at ISO 12800 (Q2) */
    uint32_t crc32;                      /* CRC32 over header (crc32=0) + hot_px[0..n_hot-1] */
} k10d_dark_cal_v2_hdr_t;

typedef struct {
    uint8_t  valid;
    uint8_t  version;          /* 1=KDC1, 2=KDC2 */
    uint16_t iso_mask;         /* KDC2 bitmask of calibrated ISO stops */
    char     body_hex[9];
    char     path[40];
    uint16_t cal_iso;          /* highest calibrated ISO (e.g. 12800) */
    int16_t  cal_temp_c;
    uint16_t exp_ms;
    uint16_t n_frames;
    uint16_t n_hot;
    int32_t  max_skew_x10;     /* max abs 2D skew in 0.1 ADU units at cal_iso */
} k10d_dark_cal_info_t;

uint64_t k10d_body_id_u64(void);
void     k10d_body_id_hex(char out[9]);
void     k10d_lab_dark_cal_get_path(char out[40]);
int      k10d_lab_dark_cal_set_blob(const uint8_t *blob, size_t len, const char **err_out);
int      k10d_lab_dark_cal_export_blob(uint8_t *out, size_t cap, size_t *out_len);
void     k10d_lab_dark_cal_get_info(k10d_dark_cal_info_t *out);
int      k10d_lab_calibrate_dark_stack(uint16_t iso, uint8_t n_frames, uint16_t exp_ms,
                                       int16_t temp_c, const char **err_out);

/* Slice #72: Restore non-destructively healed hot pixels back to 12-bit RAW after B2Y finishes */
void k10d_lab_hot_pixel_restore_raw12(void);

/* Hardware IMGP Engine C (0x400600C0) 12-bit packed Bayer RAW operations (Body #2 silicon-verified):
 * - Dark-frame subtraction: dst = clamp((128 * light - dark_scale_q7 * dark) >> 7, 0, 4095)
 * - Weighted RAW stacking:  dst = clamp((wa_q7 * raw_a + wb_q7 * raw_b) >> 7, 0, 4095)
 * - Hot-pixel threshold counter (0x400600F4) & universal same-color hot-pixel suppressor (mode 0x05) */
int  k10d_lab_hw_dark_subtract(const uint8_t *dark_raw12, int16_t dark_scale_q7, uint8_t *dst_raw12);
int  k10d_lab_hw_raw_blend(const uint8_t *raw_a, const uint8_t *raw_b,
                           int16_t wa_q7, int16_t wb_q7, uint8_t *dst_raw12);
int  k10d_lab_hw_hot_pixel_count(const uint8_t *raw12, uint16_t thr12, uint16_t *count_out);
int  k10d_lab_hw_hot_pixel_scrub(const uint8_t *src_raw12, uint8_t *dst_raw12);
int  k10d_lab_build_raw_thumb_jpeg(const uint8_t **jpg_out, uint32_t *len_out);

/* Slice #71: Shared HW DMA & fast-copy primitives exposed to hotfixable SDRAM C kernels */
void k10d_lab_fast_memcpy_u32(void *dst, const void *src, size_t n);
int  k10d_lab_hw_400a_strip(uint16_t mode, const void *src_aligned, void *dst_aligned,
                            uint16_t src_stride, uint16_t dst_stride,
                            uint16_t width_px, uint16_t height_px);
int  k10d_lab_rc_resize_dual(uint32_t in0, uint32_t out0, uint32_t in1, uint32_t out1,
                             uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                             uint16_t out_w, uint16_t out_h, uint16_t out_stride);
int  k10d_lab_rc_shift_x_1to1(uint32_t in_va, uint32_t out_va, uint16_t stride,
                              uint16_t out_w, uint16_t out_h, uint16_t x_start_q8);

/* 16-bit SDRAM Bayer RAW Stacking Engine (Star-Aligned Mean SNR Stack & Max Live Composite) */
int  k10d_raw_stack_clear(void);
int  k10d_raw_stack_add(int mode);   /* mode: 0 = star-aligned mean (up to 16 frames), 1 = max (Live Composite) */
int  k10d_raw_stack_add_ex(int mode, int align, int *dx_out, int *dy_out, int *votes_out);
int  k10d_raw_stack_finish(void);    /* packs result back into K10D_CAP_RAW_BUF */
int  k10d_raw_stack_count(void);

#endif /* K10D_PHOTO_LAB_H */
