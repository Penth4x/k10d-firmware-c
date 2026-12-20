/* ---------------------------------------------------------------------------
 * exif_ifd_tag_filler_base.h — ExifIfdTagFillerBase (cls_105b6174, 0x30 bytes: ExifIFD + InteropIFD 26-tag value filler base), 45 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IFD_TAG_FILLER_BASE_H
#define EXIF_IFD_TAG_FILLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_filler_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifIfdTagFillerBase {
  ExifTagFillerBase base;    /* +0x00: source@+0x00, vtable@+0x04 (0x105b6174) */
  uint32_t capture_meta;     /* +0x08: *(source + 4) capture metadata block */
  uint32_t hdr_info;         /* +0x0c: capture_meta + 0x00 */
  uint32_t ae_info;          /* +0x10: capture_meta + 0x30 */
  uint32_t time_info;        /* +0x14: capture_meta + 0x1c */
  uint32_t lens_info;        /* +0x18: capture_meta + 0x7c */
  uint32_t flash_info;       /* +0x1c: capture_meta + 0xfc */
  uint32_t custom_info;      /* +0x20: capture_meta + 0x4bc */
  uint32_t color_info;       /* +0x24: capture_meta + 0x164 */
  void *mode_info;           /* +0x28: capture_meta + 0x4a8 */
  uint32_t helper_singleton; /* +0x2c: get_or_init_heap_block() */
} ExifIfdTagFillerBase;

_Static_assert(sizeof(ExifIfdTagFillerBase) == 0x30, "ExifIfdTagFillerBase size");
_Static_assert(offsetof(ExifIfdTagFillerBase, capture_meta) == 0x08, "capture_meta offset");
_Static_assert(offsetof(ExifIfdTagFillerBase, ae_info) == 0x10, "ae_info offset");
_Static_assert(offsetof(ExifIfdTagFillerBase, color_info) == 0x24, "color_info offset");
_Static_assert(offsetof(ExifIfdTagFillerBase, helper_singleton) == 0x2c, "helper_singleton offset");

ExifIfdTagFillerBase *exif_ifd_tag_filler_base_new(ExifIfdTagFillerBase *self);
void exif_ifd_tag_filler_base_delete(ExifIfdTagFillerBase *self, uint flags);
uint32_t exif_ifd_tag_filler_base_init(uint32_t param_x0, uint32_t param_x1);
uint32_t exif_ifd_tag_filler_base_noop(uint32_t param_1);
uint32_t exif_ifd_tag_filler_base_fill_tag(ExifIfdTagFillerBase *self, uint32_t tag, int ifd_group);
uint32_t exif_ifd_tag_filler_base_bind_photo(ExifIfdTagFillerBase *self);
void exif_ifd_tag_filler_base_clear_ptrs(ExifIfdTagFillerBase *self);
uint32_t exif_ifd_tag_filler_base_cache_ptrs(ExifIfdTagFillerBase *self);
uint32_t exif_ifd_tag_filler_base_on_exif_tag(ExifIfdTagFillerBase *self, ushort *tag);
uint32_t exif_ifd_tag_filler_base_on_interop_tag(ExifIfdTagFillerBase *self, short *tag);
void exif_ifd_fill_exposure_time(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_fnumber(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_exposure_program(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_iso_speed(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_exif_version(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_datetime_orig(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_datetime_digitized(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_exposure_bias(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_flash(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_metering_mode(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_focal_length(ExifIfdTagFillerBase *self, int tag);
uint32_t exif_ifd_fill_makernote_noop(uint32_t param_1);
void exif_ifd_fill_flashpix_version(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_color_space(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_sensing_method(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_file_source(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_scene_type(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_custom_rendered(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_exposure_mode(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_white_balance(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_focal_len_35mm(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_scene_capture_type(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_contrast(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_saturation(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_sharpness(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_subject_dist_range(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_gamma(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_interop_index(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_fill_interop_version(ExifIfdTagFillerBase *self, int tag);
void exif_ifd_calc_sv_apex(ExifIfdTagFillerBase *self, uint32_t *out_sv);
void exif_ifd_calc_ev_bias_rational(ExifIfdTagFillerBase *self, int *out_pair);
bool exif_ifd_is_adobe_rgb(ExifIfdTagFillerBase *self);
bool exif_ifd_is_green_mode(ExifIfdTagFillerBase *self);
uint8_t exif_ifd_get_capture_mode(ExifIfdTagFillerBase *self);
uint8_t exif_ifd_get_scene_mode(ExifIfdTagFillerBase *self);

#endif /* EXIF_IFD_TAG_FILLER_BASE_H */
