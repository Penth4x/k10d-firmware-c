/*
 * Pentax K10D Real Milbeaut M-4 Hardware Capture, JPEG Codec (0x40030000),
 * and Standard DCF/EXIF Media Pipeline.
 */
#ifndef K10D_PRIME_MEDIA_H
#define K10D_PRIME_MEDIA_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint16_t width;
    uint16_t height;
    uint8_t  subsampling;  /* 0=4:4:4, 1=4:2:2, 2=4:2:0 */
    uint8_t  has_exif;
    uint8_t  sof_marker;   /* 0xC0=Baseline, 0xC2=Progressive, 0xC3=Lossless */
    uint8_t  pad0;
    uint16_t iso;
    uint16_t as_shot_wb_r; /* DNG tag 0xC628 AsShotNeutral -> Q8 Red gain (0 = absent) */
    uint16_t as_shot_wb_b; /* DNG tag 0xC628 AsShotNeutral -> Q8 Blue gain (0 = absent) */
    uint32_t exp_num;
    uint32_t exp_den;
    uint32_t fnum_num;
    uint32_t fnum_den;
    uint32_t focal_num;
    uint32_t focal_den;
    uint32_t thumb_off;    /* File offset of embedded EXIF IFD1 JPEG thumbnail (0 = absent) */
    uint32_t thumb_len;    /* Byte length of embedded EXIF IFD1 JPEG thumbnail */
    char     make[32];
    char     model[32];
    char     software[40];
    char     datetime[24];
    char     description[64];
    char     artist[40];
    char     lens_model[48];
} k10d_exif_info_t;

typedef struct {
    uint16_t out_w;
    uint16_t out_h;
    uint8_t  quality_idx;  /* 0=*** (Best), 1=** (Better), 2=* (Good) */
    uint8_t  wb_mode;      /* 0=AWB, 1=Daylight, 2=Shade, 3=Cloudy, 4=Tungsten, 5=Fluor */
    uint8_t  desq_idx;     /* 0=1.00x, 1=1.33x, 2=1.50x, 3=1.80x, 4=2.00x */
    uint8_t  pad0;
    uint16_t iso;
    uint32_t exp_num;
    uint32_t exp_den;
    uint32_t fnum_num;
    uint32_t fnum_den;
    uint32_t focal_mm;
    uint16_t focal_min_mm;    /* EXIF 2.3 0xA432 LensSpecification min focal length (0 -> focal_mm) */
    uint16_t focal_max_mm;    /* EXIF 2.3 0xA432 LensSpecification max focal length (0 -> focal_mm) */
    uint16_t max_ap_x10;      /* Wide-open max aperture x10 (e.g. 15 = f/1.5) for 0x9205 & 0xA432 */
    int16_t  ev_bias_thirds;  /* User EV comp in 1/3-EV steps for 0x9204 ExposureBiasValue */
    const char *datetime;     /* "YYYY:MM:DD HH:MM:SS" */
    const char *description;  /* Film recipe + lens metadata */
    const char *lens_model;   /* EXIF 2.3 0xA434 LensModel (e.g. "Helios 44-2 58mm f/2.0") */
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
typedef struct {
    int32_t  fe_8100;   /* >=0: override 0x40128100 low mode bits (e.g. 0x00/0x10/0x20/0x30) */
    int32_t  fe_8102;   /* >=0: override 0x40128102 Bayer phase (0x0000/0x4000/0x8000/0xC000) */
    int32_t  lut_0002;  /* >=0: override 0x40100002 input mode (0x0000/0x0200/0x0300) */
    int32_t  fe_8108;   /* >=0: override 0x40128108 input shift (default 0x0007 = 0 EV; 0 = +2 EV) */
    int32_t  b2y_c00;   /* >=0: override 0x40100c00 control (default 0x0800) */
    int32_t  b2y_b00;   /* >=0: override 0x40100b00 YCbCr enable (default 0x8000) */
    uint32_t raw_va;    /* !=0: alternate 12-bit packed RAW SDRAM VA (non-destructive High-ISO!) */
    uint8_t  skip_init; /* 1: keep caller's manual MMIO/LUT state untouched */
} k10d_prime_b2y_opts_t;

int k10d_prime_stage_deint(uint32_t *raw_addr_out, uint16_t *w_out, uint16_t *h_out,
                           const char **err_out);
int k10d_prime_stage_b2y(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                         uint16_t *w_out, uint16_t *h_out, const char **err_out);
int k10d_prime_stage_b2y_ex(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                            const k10d_prime_b2y_opts_t *opts,
                            uint16_t *w_out, uint16_t *h_out, const char **err_out);
/* Slice #62: Single-strip 640x480 Real Milbeaut M-4 Hardware B2Y Preview straight to Layer A!
 * Input: 672x496 packed-12-bit BE RGGB mini-RAW (stride 1008 B, 16px/8px Bayer guard margins).
 * Runs in ~3 ms on real K10D silicon with 100% hardware WYSIWYG parity (CCM/MCAS/0xB000/0xC000). */
int k10d_prime_stage_b2y_mini_to_fb(const uint8_t *mini_raw_672x496,
                                    uint32_t dst_ycbcr420_va,
                                    uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                    uint8_t skip_init);
int k10d_prime_stage_b2y_mini_to_layer_a(const uint8_t *mini_raw_672x496,
                                         uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                         uint8_t skip_init);
uint8_t *k10d_prime_get_mini_raw_buf(void);
uint8_t *k10d_prime_get_ycbcr_scratch_buf(uint32_t *bytes_out);
uint8_t *k10d_prime_get_kdc_cache_buf(uint32_t *bytes_out);
int k10d_prime_stage_desqueeze_ycbcr(uint8_t desq_idx, uint16_t *h_out,
                                     const char **err_out);
typedef int (*k10d_stream_write_fn)(const uint8_t *buf, uint32_t len, void *ctx);
/* Slice #78: Full-resolution horizontal anamorphic desqueeze (5152/5824/6976/7744 x 2592, up to 20.1 MP!)
 * via 2-half Catmull-Rom horizontal upscale + Milbeaut M-4 HW JPEG DRI restart-marker row interleaving
 * + embedded 640px EXIF IFD1 preview JPEG for instant on-camera playback!
 * Streams stitched JPEG directly via write_cb in 64 KB 16B-aligned chunks (zero extra Pool 1 RAM!). */
int k10d_prime_desqueeze_encode_and_stream(uint8_t desq_idx, uint8_t quality_idx,
                                           const k10d_capture_params_t *p,
                                           k10d_stream_write_fn write_cb, void *ctx,
                                           uint16_t *out_w_out, uint16_t *out_h_out,
                                           uint32_t *total_bytes_out, const char **err_out);
int k10d_prime_stage_jpeg_encode(uint16_t out_w, uint16_t out_h, uint8_t quality_idx,
                                 uint32_t *raw_len_out, const char **err_out);
int k10d_prime_stage_package_exif(uint32_t raw_len, const k10d_capture_params_t *p,
                                  const uint8_t **out_buf, uint32_t *out_len,
                                  const char **err_out);
const uint8_t *k10d_prime_get_last_final_jpeg(uint32_t *len_out);

/* Build a 1024-byte Big-Endian TIFF/DNG 1.1+ (or uncompressed TIFF-EP PEF) header
 * for the 3936x2624 12-bit packed RGGB Bayer RAW frame sitting in SDRAM after
 * k10d_prime_stage_deint(). When preview_jpg_len > 0, embeds IFD1 pointing to the
 * preview JPEG at offset 1024 and places the 12-bit RAW strip at the next 512B boundary. */
uint32_t k10d_prime_build_raw_header(const k10d_capture_params_t *p, int is_dng,
                                     uint32_t preview_jpg_len,
                                     uint16_t preview_w, uint16_t preview_h,
                                     uint8_t hdr_buf[1536], uint32_t *raw_bytes_out);
const uint8_t *k10d_prime_get_raw_buf(uint32_t *len_out);
const uint8_t *k10d_prime_get_raw_jpg_buf(void);
void k10d_tiff_parse_exif(const uint8_t *tiff, uint32_t len, k10d_exif_info_t *out);
int  k10d_tiff_find_preview_jpeg(const uint8_t *tiff, uint32_t len,
                                 uint32_t *jpg_off_out, uint32_t *jpg_len_out);

/* Single-IFD scanner for TIFF/DNG/PEF headers (supports remote SubIFD seeks beyond 4 KB
 * and Stock Pentax K10D DNG IFD0 160x120 uncompressed RGB24 thumbnails!). */
typedef struct {
    uint32_t jpg_off;
    uint32_t jpg_len;
    uint32_t rgb_off;
    uint32_t rgb_len;
    uint16_t rgb_w;
    uint16_t rgb_h;
    uint32_t raw_off;
    uint32_t raw_len;
    uint16_t raw_w;
    uint16_t raw_h;
    uint32_t next_ifd;
    uint32_t sub_ifds[4];
    int      n_sub;
} k10d_tiff_ifd_scan_t;

int  k10d_tiff_scan_ifd_buf(const uint8_t *buf, uint32_t buf_len, uint32_t buf_file_off,
                            uint32_t ifd_file_off, int le, k10d_tiff_ifd_scan_t *out);
int  k10d_tiff_find_raw_strip(const uint8_t *tiff, uint32_t len,
                              uint32_t *strip_off_out, uint32_t *strip_len_out);

/* Full TIFF/DNG/PEF RAW descriptor (supports uncompressed DNG/PEF comp=1 AND
 * Pentax PEF lossless Huffman-DPCM comp=65535 with MakerNote 0x0220 / 0x0201). */
typedef struct {
    uint32_t strip_off;
    uint32_t strip_len;
    uint16_t width;
    uint16_t height;
    uint16_t compression;   /* 1 = uncompressed 12-bit BE, 65535 = Pentax PEF Huffman */
    uint16_t huff_init;     /* 0x40090014 initial predictor (default 0) */
    uint16_t huff_regs[13]; /* 0x40090016..002E packed (code12 << 4) | len */
    uint8_t  has_huff;
    uint8_t  has_wb;
    uint16_t wb_r;          /* MakerNote 0x0201 WhiteBalance Q8 Red gain (0 = absent) */
    uint16_t wb_b;          /* MakerNote 0x0201 WhiteBalance Q8 Blue gain (0 = absent) */
} k10d_raw_info_t;

int  k10d_tiff_find_raw_info(const uint8_t *tiff, uint32_t len, k10d_raw_info_t *out);

/* Hardware 0x40090000 PEF lossless Huffman-DPCM decode -> 12-bit BE packed RAW in SDRAM. */
int  k10d_prime_decode_pef_hw(const uint8_t *comp_src, uint32_t comp_len,
                              uint8_t *raw_dst, uint16_t w, uint16_t h,
                              const k10d_raw_info_t *info);

/* Hardware IMGP Engine C (0x400600C0): 12-bit BE packed Bayer blend/sub/blur/hot-pixel.
 * mode: 0x00/0x01 Q7 weighted blend/sub (da/e2), 0x02 3x3 blur, 0x03/0x83 hot-pixel counter
 * (-> *count_out from 0x400600F4), 0x05 same-color hot-pixel suppressor, 0x06 5x5 blur. */
int  k10d_prime_imgp_c_run(uint8_t mode, uint8_t phase_d8,
                           const uint8_t *src0, const uint8_t *src1, uint8_t *dst,
                           uint16_t w, uint16_t h,
                           uint16_t s0_px, uint16_t s1_px, uint16_t dst_px,
                           const uint16_t da[4], const uint16_t e2[4],
                           uint16_t clip_max, uint16_t *count_out);

/* Hardware B2Y downscaled preview (0x40100D00..0D20 + direct 4:2:0 0x40128202=0 / 0x40100E00=0x8101)
 * directly from full 3936x2624 12-bit packed RAW into planar YCbCr 4:2:0 (zero CPU loop!). */
int  k10d_prime_stage_b2y_downscaled_to_planes(const uint8_t *raw_3936x2624,
                                               uint32_t roi_x, uint32_t roi_y,
                                               uint16_t in_w, uint16_t in_h,
                                               uint8_t hdiv, uint8_t vdiv,
                                               uint32_t dst_y_va, uint32_t dst_cb_va, uint32_t dst_cr_va,
                                               uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                               uint8_t skip_init);
int  k10d_prime_stage_b2y_downscaled_to_fb(const uint8_t *raw_3936x2624,
                                           uint32_t roi_x, uint32_t roi_y,
                                           uint16_t in_w, uint16_t in_h,
                                           uint8_t hdiv, uint8_t vdiv,
                                           uint32_t dst_ycbcr420_va,
                                           uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                           uint8_t skip_init);
int  k10d_prime_stage_b2y_downscaled_to_layer_a(const uint8_t *raw_3936x2624,
                                                uint32_t roi_x, uint32_t roi_y,
                                                uint16_t in_w, uint16_t in_h,
                                                uint8_t hdiv, uint8_t vdiv,
                                                uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                                uint8_t skip_init);
int  k10d_prime_hw_jpeg_encode_420_buf(uint32_t y_va, uint32_t cb_va, uint32_t cr_va,
                                       uint16_t w, uint16_t h, uint8_t quality_idx,
                                       uint32_t dst_va, uint32_t max_bytes, uint32_t *out_len);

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

/* Snapshot current 1x Layer A (640x480 YCbCr420) for lossless zoom/pan playback,
 * and apply 1x..20x digital zoom + pan (-100..+100) from the snapshot onto Layer A. */
void k10d_layer_a_snapshot_orig(void);
void k10d_layer_a_apply_zoom(int zoom, int pan_x, int pan_y);

/* Slice #50: Fast (~15 ms) direct downsample of the already-developed planar 4:2:2
 * SDRAM capture buffer (K10D_CAP_Y/CB/CR) straight into Layer A (640x480 YCbCr420),
 * bypassing the 1.2s full-resolution JPEG decode round-trip on Instant Review. */
int k10d_prime_blit_cap_ycbcr_to_layer_a(void);
int k10d_prime_has_cap_ycbcr(void);
void k10d_layer_a_apply_preview_assist(int assist_mode, int desq_idx, int zoom2x, uint8_t hist16[16]);
uint32_t k10d_prime_get_arena_base(void);
uint32_t k10d_prime_get_arena_size(void);
uint16_t *k10d_prime_get_thumb_rgb_buf(void);

/* Clear Layer A to dark matte and hardware-decode a JPEG into a (dx,dy,dw,dh) thumbnail on Layer A. */
void k10d_layer_a_clear_dark(void);
int  k10d_prime_decode_jpeg_to_thumb(const uint8_t *jpg, uint32_t jpg_len,
                                     int dx, int dy, int dw, int dh);
int  k10d_layer_a_draw_rgb24_thumb(const uint8_t *rgb, int sw, int sh,
                                   int dx, int dy, int dw, int dh);
/* 64-slot (~3.1 MB Pool-1 SDRAM) LRU YCbCr 4:2:0 thumbnail cache for instant gallery paging */
int  k10d_thumb_cache_blit(const char *path, uint32_t file_size, int dx, int dy, int dw, int dh);
void k10d_thumb_cache_store(const char *path, uint32_t file_size, int dx, int dy, int dw, int dh);
void k10d_thumb_cache_invalidate(const char *path);
int  k10d_layer_a_thumb_save(void);
int  k10d_layer_a_thumb_commit(int dx, int dy, int dw, int dh);
/* Allocate/verify Pool 1 SDRAM scratch arena (~52.5 MB via OG mempool_get_block(..., 0)). */
int      k10d_prime_ensure_buffers(void);
uint8_t *k10d_prime_get_play_buf(uint32_t *max_len_out);
uint8_t *k10d_prime_get_usb_stage_buf(uint32_t *max_len_out);
const uint8_t *k10d_prime_get_play_orig_buf(void);
uint8_t *k10d_prime_get_hdr_scratch(void);
int      k10d_prime_format_cap_diag(char *buf, size_t cap);
uint8_t *k10d_prime_get_raw_buf_mut(uint32_t *len_out);
void     k10d_prime_ensure_b2y_hw_inited(void);
void     k10d_prime_set_awb_gains(uint16_t r_gain, uint16_t b_gain);
void     k10d_prime_get_wb_gains(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                 int32_t *out_r, int32_t *out_g, int32_t *out_b);
int      k10d_prime_get_ycbcr_planes(uint8_t **y_out, uint8_t **cb_out, uint8_t **cr_out,
                                     uint16_t *w_out, uint16_t *h_out);
int      k10d_prime_stage_crop(uint16_t crop_w, uint16_t crop_h,
                               uint16_t *w_out, uint16_t *h_out, const char **err_out);
int      k10d_prime_stage_crop_ex(uint16_t crop_w, uint16_t crop_h,
                                  int32_t x_off, int32_t y_off,
                                  uint16_t *w_out, uint16_t *h_out, const char **err_out);
int      k10d_prime_contact_sheet_init(uint16_t *w_out, uint16_t *h_out);
int      k10d_prime_contact_sheet_tile(uint8_t slot, const char *caption);
int      k10d_prime_contact_sheet_commit(void);

/* Slice #73b: Real-silicon Milbeaut M-4 SDRAM DMA coherency barrier (Body #1 PPWB2.BIN).
 * The FR60 SDRAM bridge has a non-snooped 32B posted write buffer and 32B read line buffer.
 * With ui_tid=24's stack in fast on-chip SRAM (0x6a005400), SDRAM sentinel/input writes are
 * no longer accidentally evicted by SDRAM stack spills before DMA kicks, nor is DMA output
 * snooped by the 32B read line buffer. Writing our dedicated 64B-aligned .bss SDRAM fence
 * evicts any dirty 32B posted write line to SDRAM; reading it back drains the fence and
 * evicts any DMA output line from the 32B read line buffer. Call before & after every DMA! */
extern volatile uint32_t g_k10d_sdram_dma_fence[16];
static inline void k10d_sdram_dma_barrier(void) {
    __asm__ volatile ("" ::: "memory");
    g_k10d_sdram_dma_fence[0] = 0U;
    (void)g_k10d_sdram_dma_fence[0];
    (void)g_k10d_sdram_dma_fence[8];
    __asm__ volatile ("" ::: "memory");
}
int      k10d_prime_gallery_frame(const char *title, const char *meta, int style,
                                  uint16_t *w_out, uint16_t *h_out);
int      k10d_prime_diptych_init(int style, uint16_t *w_out, uint16_t *h_out);
int      k10d_prime_diptych_slot(uint8_t slot, int style);
int      k10d_prime_diptych_finish(const char *title, const char *meta, int style);
void     k10d_prime_set_artist(const char *name);
const char *k10d_prime_get_artist(void);

typedef struct {
    uint16_t f1_ratio_x100;   /* Field 1 / Field 0 exposure ratio * 100 */
    uint16_t gain_x100;       /* Applied display gain * 100 */
    uint16_t mean_gr;         /* Active Field-0 Gr mean (ADU) */
    uint16_t sharp_score;     /* Center-ROI focus sharpness metric (0..999) */
    uint16_t render_ms;       /* Deint + Layer A blit latency (ms) */
    uint8_t  hist16[16];      /* Normalized 0..42px 16-bin luma histogram */
} k10d_lv_stats_t;

/* Fast Electronic-Shutter Live View renderer: HW deint -> direct 320x214 Bayer sampling ->
 * 640x480 Layer A YUV420 with auto F1/F0 normalization, 1:1 native focus zoom, and Cyan peaking. */
int k10d_liveview_render_raw(int mode, int zoom, int pan_x, int pan_y, int gain_ev,
                             k10d_lv_stats_t *st_out);
int k10d_prime_normalize_field1_raw(uint32_t *ratio_x100_out);

#endif /* K10D_PRIME_MEDIA_H */
