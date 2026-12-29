/*
 * Pentax K10D On-Camera K10F v3 (.K10) Binary Film Recipe Interpreter (Slice #22)
 *
 * Single source of truth with K10D Film Lab (prime_isp_core.c / filmlab.js):
 * Reads exact big-endian K10F v3 binaries directly from C:\RECIPES\*.K10 or
 * C:\PENTH4X\RECIPES\*.K10 on SD card, loads the 20,732 B Milbeaut M-4 B2Y
 * register blob (3x3 CCM, M2, 12-sector MCAS, 0xB000 HN-LUT, 0xC000/D000-F000
 * tone curves) directly into hardware MMIO, and executes the ordered post-B2Y
 * op list (YNR, 5x5 EE, 0x400A DCT, 17^3 Tetrahedral 3D LUT, RESCON Tone/444
 * Matrix, Silver-Halide Film Grain, Radial Vignette, Mono Lock, 90s Quartz Date).
 */
#ifndef K10D_K10F_H
#define K10D_K10F_H

#include <stdint.h>

#define K10F_MAX_BYTES         65536U

/* K10F v3 header flags (u16 BE @ offset 6) */
#define K10F_HDR_OB_PEDESTAL   (1U << 0)
#define K10F_HDR_GMACTL_SHARED (1U << 1)
#define K10F_HDR_HN_B000       (1U << 2)
#define K10F_HDR_MCAS_EN       (1U << 3)
#define K10F_HDR_B2Y_444_RGB   (1U << 4)

/* K10F v3 ordered post-B2Y opcodes */
#define K10F_OP_YNR            1U
#define K10F_OP_EE             2U
#define K10F_OP_LUT3D_17       3U
#define K10F_OP_DCT400A        4U
#define K10F_OP_RESCON_CHROMA  5U
#define K10F_OP_RESCON_TONE    6U
#define K10F_OP_HALATION       7U
#define K10F_OP_GRAIN          8U
#define K10F_OP_VIGNETTE       9U
#define K10F_OP_MONO_LOCK      10U
#define K10F_OP_QUARTZ_DATE    11U
#define K10F_OP_RESCON_UP444   12U
#define K10F_OP_RESCON_444_MAT 13U
#define K10F_OP_RESCON_DN422   14U
#define K10F_OP_RESCON_BOOST   15U
#define K10F_OP_DEHAZE         16U
#define K10F_OP_DESQUEEZE      17U

typedef struct {
    uint8_t  loaded;
    uint8_t  op_count;
    uint16_t hdr_flags;
    uint16_t wb_r;
    uint16_t wb_b;
    uint16_t exposure_q8;
    uint16_t ob_pedestal;
    uint32_t file_len;
    uint32_t b2y_off;
    uint32_t ops_off;
    char     name[32];
    char     summary[48];
} k10d_k10f_info_t;

int  k10d_k10f_load_buf(const uint8_t *buf, uint32_t len, const char *name);
void k10d_k10f_clear(void);
int  k10d_k10f_is_loaded(void);
const k10d_k10f_info_t *k10d_k10f_get_info(void);

/* Copy loaded K10F v3 4096-entry R/G/B tone curves, 0x4010B000 HN LUT, and 3x3 CCM/M2 matrices (0 MMIO writes!) */
int  k10d_k10f_copy_luts(uint8_t r_out[4096], uint8_t g_out[4096], uint8_t b_out[4096]);
int  k10d_k10f_copy_b000(uint8_t b000_out[4096]);
int  k10d_k10f_get_matrices(int32_t m1_out[9], int32_t m2_out[9]);

/* Load K10F v3 20.7 KB B2Y register blob + optional user EV / Film Lab tone sliders into Milbeaut M-4 MMIO */
int  k10d_k10f_apply_b2y(void);
int  k10d_k10f_apply_b2y_ex(int8_t ev_tenths);
#include "k10d_photo_lab.h"
int  k10d_k10f_apply_b2y_dev(const k10d_lab_dev_t *dev);
int  k10d_k10f_apply_b2y_tone(int8_t ev_tenths, int8_t black_pt, int8_t highlights,
                              int8_t shadows, int8_t contrast, int8_t split_sh, int8_t split_hi);

/* Execute ordered post-B2Y ops on the live 10.2 MP (or active) planar YCbCr 4:2:2 capture buffers */
int  k10d_k10f_run_post_ops(uint32_t rtc_ymd);

/* Fast 640x480 preview of K10F v3 post-ops directly on Hardware Layer A (YCbCr 4:2:0) */
int  k10d_k10f_apply_post_layer_a(uint32_t rtc_ymd);

/* Apply standalone Silver-Halide Grain, Radial Vignette, and/or 90s Quartz Date on Layer A or 10.2 MP capture */
int  k10d_k10f_apply_fx_layer_a(uint16_t grain_amt, uint16_t vig_amt, uint32_t date_ymd);
int  k10d_k10f_apply_fx_capture(uint16_t grain_amt, uint16_t vig_amt, uint32_t date_ymd);
int  k10d_k10f_apply_dehaze_layer_a(uint16_t strength, uint16_t distance);
int  k10d_k10f_apply_dehaze_capture(uint16_t strength, uint16_t distance);

/* Serialize live Milbeaut M-4 B2Y MMIO registers (+ optional inherited & explicit FX ops) into K10F v3 binary */
uint32_t k10d_k10f_serialize_hw(uint8_t *out, uint32_t cap, const char *name,
                                uint16_t wb_r, uint16_t wb_b,
                                int inherit_loaded_ops, int force_mono,
                                uint16_t extra_grain, uint16_t extra_vig, int extra_date);

/* Slice #62: Diagnostic counter for Dual-RESCON hardware misses (0 silent SW fallbacks!) */
uint32_t k10d_k10f_get_hw_miss_count(void);

/* Slice #64: All 51 t3mujinpack film stocks baked into NOR ROM (.rodata, 0 .data, 0 RAM) */
int  k10d_k10f_rom_count(void);
int  k10d_k10f_rom_meta(int idx, const char **name_out, const char **tag_out,
                        uint8_t *cat_out, uint8_t *is_bw_out, uint32_t *color_out);
int  k10d_k10f_load_rom_preset(int idx);

#endif /* K10D_K10F_H */
