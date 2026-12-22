/*
 * Pentax K10D Real Milbeaut M-4 Hardware Capture, JPEG Codec (0x40030000),
 * and Standard DCF/EXIF Media Pipeline.
 */
#ifndef K10D_PRIME_MEDIA_H
#define K10D_PRIME_MEDIA_H

#include <stdint.h>

typedef struct {
    uint16_t width;
    uint16_t height;
    uint8_t  subsampling;  /* 0=4:4:4, 1=4:2:2, 2=4:2:0 */
    uint8_t  has_exif;
    uint16_t iso;
    uint32_t exp_num;
    uint32_t exp_den;
    uint32_t fnum_num;
    uint32_t fnum_den;
    uint32_t focal_num;
    uint32_t focal_den;
    char     make[32];
    char     model[32];
    char     software[40];
    char     datetime[24];
    char     description[64];
} k10d_exif_info_t;

typedef struct {
    uint16_t out_w;
    uint16_t out_h;
    uint8_t  quality_idx;  /* 0=*** (Best), 1=** (Better), 2=* (Good) */
    uint8_t  wb_mode;      /* 0=AWB, 1=Daylight, 2=Shade, 3=Cloudy, 4=Tungsten, 5=Fluor */
    uint16_t iso;
    uint32_t exp_num;
    uint32_t exp_den;
    uint32_t fnum_num;
    uint32_t fnum_den;
    uint32_t focal_mm;
    const char *datetime;     /* "YYYY:MM:DD HH:MM:SS" */
    const char *description;  /* Film recipe + lens metadata */
} k10d_capture_params_t;

/* Parse SOF0/SOF2 dimensions + APP1 EXIF IFD0/ExifIFD from a JPEG buffer. */
void k10d_exif_parse(const uint8_t *jpg, uint32_t len, k10d_exif_info_t *out);

/* Decode a JPEG in SDRAM (K10D_PLAY_JPG_BUF or any buffer) directly into
 * Hardware Layer A (0x8FA7AC00, 640x480 planar YCbCr 4:2:0) using the
 * Milbeaut M-4 Hardware JPEG Codec at 0x40030000.
 * Returns 1 on hardware decode success, 0 on error/timeout. */
int k10d_prime_decode_jpeg_to_layer_a(const uint8_t *jpg, uint32_t jpg_len,
                                      k10d_exif_info_t *info_out,
                                      uint8_t hist16_out[16]);

/* Granular composable hardware driver stages (orchestrated from Lua!):
 *   Stage 1: CCD 2-field Deinterlace (0x400D0000) -> 12-bit packed RAW in SDRAM
 *   Stage 2: B2Y Bayer->YCbCr422 (0x40100000/0x40128000) with WB + 2D fine-tune + live CCM
 *   Stage 3: Hardware JPEG Encode (0x40030000) -> raw JPEG bitstream in SDRAM
 *   Stage 4: Standard EXIF 2.21 APP1 packaging -> final JPEG in SDRAM */
int k10d_prime_stage_deint(uint32_t *raw_addr_out, uint16_t *w_out, uint16_t *h_out,
                           const char **err_out);
int k10d_prime_stage_b2y(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                         uint16_t *w_out, uint16_t *h_out, const char **err_out);
int k10d_prime_stage_jpeg_encode(uint16_t out_w, uint16_t out_h, uint8_t quality_idx,
                                 uint32_t *raw_len_out, const char **err_out);
int k10d_prime_stage_package_exif(uint32_t raw_len, const k10d_capture_params_t *p,
                                  const uint8_t **out_buf, uint32_t *out_len,
                                  const char **err_out);
const uint8_t *k10d_prime_get_last_final_jpeg(uint32_t *len_out);

/* Run the full Milbeaut M-4 hardware capture pipeline (convenience wrapper over stages 1..4). */
int k10d_prime_capture_jpeg(const k10d_capture_params_t *p,
                            const uint8_t **out_buf, uint32_t *out_len,
                            const char **err_out);

/* Encode current Hardware Layer A (0x8FA7AC00, 640x480 planar YCbCr420) via
 * the Milbeaut M-4 Hardware JPEG Codec (0x40030000) with EXIF APP1 packaging
 * (used for in-camera Film Recipe Re-Development -> C:\DCIM\100PENTX\IMGPxxxx.JPG). */
int k10d_prime_encode_layer_a_jpeg(const k10d_capture_params_t *p,
                                   const uint8_t **out_buf, uint32_t *out_len,
                                   const char **err_out);

/* Compute 16-bin luma histogram directly from Layer A Y plane (0x8FA7AC00). */
void k10d_layer_a_compute_luma_hist(uint8_t hist16[16]);

#endif /* K10D_PRIME_MEDIA_H */
