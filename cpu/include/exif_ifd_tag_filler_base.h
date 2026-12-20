/* ---------------------------------------------------------------------------
 * exif_ifd_tag_filler_base.h — ExifIfdTagFillerBase (cls_105b6174, 0x30 bytes: ExifIFD + InteropIFD 26-tag value filler base), 45 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IFD_TAG_FILLER_BASE_H
#define EXIF_IFD_TAG_FILLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

int exif_ifd_tag_filler_base_new(cls_105b6174 *param_1);
void exif_ifd_tag_filler_base_delete(cls_105b6174 *param_1,uint param_2);
uint32_t exif_ifd_tag_filler_base_init(uint32_t param_x0, uint32_t param_x1);
uint32_t exif_ifd_tag_filler_base_noop(uint32_t param_1);
uint32_t exif_ifd_tag_filler_base_fill_tag(cls_105b6174 *param_1,uint32_t param_2,int param_3);
uint32_t exif_ifd_tag_filler_base_bind_photo(cls_105b6174 *param_1);
void exif_ifd_tag_filler_base_clear_ptrs(cls_105b6174 *param_1);
uint32_t exif_ifd_tag_filler_base_cache_ptrs(cls_105b6174 *param_1);
uint32_t exif_ifd_tag_filler_base_on_exif_tag(uint32_t param_1,ushort *param_2);
uint32_t exif_ifd_tag_filler_base_on_interop_tag(uint32_t param_1,short *param_2);
void exif_ifd_fill_exposure_time(int param_1,int param_2);
void exif_ifd_fill_fnumber(int param_1,int param_2);
void exif_ifd_fill_exposure_program(int param_1,int param_2);
void exif_ifd_fill_iso_speed(int param_1,int param_2);
void exif_ifd_fill_exif_version(uint32_t param_1,int param_2);
void exif_ifd_fill_datetime_orig(int param_1,int param_2);
void exif_ifd_fill_datetime_digitized(int param_1,int param_2);
void exif_ifd_fill_exposure_bias(uint32_t param_1,int param_2);
void exif_ifd_fill_flash(int param_1,int param_2);
void exif_ifd_fill_metering_mode(int param_1,int param_2);
void exif_ifd_fill_focal_length(uint32_t param_1,int param_2);
uint32_t exif_ifd_fill_makernote_noop(uint32_t param_1);
void exif_ifd_fill_flashpix_version(uint32_t param_1,int param_2);
void exif_ifd_fill_color_space(int param_1,int param_2);
void exif_ifd_fill_sensing_method(uint32_t param_1,int param_2);
void exif_ifd_fill_file_source(uint32_t param_1,int param_2);
void exif_ifd_fill_scene_type(uint32_t param_1,int param_2);
void exif_ifd_fill_custom_rendered(uint32_t param_1,int param_2);
void exif_ifd_fill_exposure_mode(int param_1,int param_2);
void exif_ifd_fill_white_balance(int param_1,int param_2);
void exif_ifd_fill_focal_len_35mm(int param_1,int param_2);
void exif_ifd_fill_scene_capture_type(int param_1,int param_2);
void exif_ifd_fill_contrast(int param_1,int param_2);
void exif_ifd_fill_saturation(int param_1,int param_2);
void exif_ifd_fill_sharpness(int param_1,int param_2);
void exif_ifd_fill_subject_dist_range(int param_1,int param_2);
void exif_ifd_fill_gamma(int param_1,int param_2);
void exif_ifd_fill_interop_index(int param_1,int param_2);
void exif_ifd_fill_interop_version(uint32_t param_1,int param_2);
void exif_ifd_calc_sv_apex(int param_1,uint32_t *param_2);
void exif_ifd_calc_ev_bias_rational(int param_1,int *param_2);
bool exif_ifd_is_adobe_rgb(int param_1);
bool exif_ifd_is_green_mode(int param_1);
uint8_t exif_ifd_get_capture_mode(int param_1);
uint8_t exif_ifd_get_scene_mode(int param_1);

#endif /* EXIF_IFD_TAG_FILLER_BASE_H */
