#ifndef K10D_EXIF_MN_TAG_FILLER_H
#define K10D_EXIF_MN_TAG_FILLER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_filler_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifMakerNoteTagFiller {
    ExifTagFillerBase base; /* +0x00..+0x07 (source@+0x00, vtable@+0x04 = 0x105b6554) */
    uint32_t slot_1_info;   /* +0x08 */
    uint32_t slot_3_info;   /* +0x0c */
    uint32_t meta_00;       /* +0x10 */
    uint32_t meta_1c;       /* +0x14 */
    uint32_t meta_30;       /* +0x18 */
    uint32_t meta_7c;       /* +0x1c */
    uint32_t meta_9c;       /* +0x20 */
    uint32_t meta_a4;       /* +0x24 */
    uint32_t meta_b0;       /* +0x28 */
    uint32_t meta_c4;       /* +0x2c */
    uint32_t meta_d8;       /* +0x30 */
    uint32_t meta_ec;       /* +0x34 */
    uint32_t meta_fc;       /* +0x38 */
    uint32_t meta_10c;      /* +0x3c */
    uint32_t meta_4bc;      /* +0x40 */
    uint32_t meta_164;      /* +0x44 */
    uint32_t meta_4a8;      /* +0x48 */
    uint32_t meta_4b0;      /* +0x4c */
    uint32_t iso_table;     /* +0x50 */
    uint32_t meta_4d0_val;  /* +0x54 */
    uint32_t meta_root;     /* +0x58 */
    uint32_t sram_5c;       /* +0x5c */
    uint32_t meta_4c4_val;  /* +0x60 */
    uint32_t cal_data;      /* +0x64 */
    uint32_t raw_dev_table; /* +0x68 */
    uint32_t custom_table;  /* +0x6c */
} ExifMakerNoteTagFiller;

_Static_assert(sizeof(ExifMakerNoteTagFiller) == 0x70, "ExifMakerNoteTagFiller size");
_Static_assert(offsetof(ExifMakerNoteTagFiller, base.vtable) == 0x04, "ExifMakerNoteTagFiller.vtable");
_Static_assert(offsetof(ExifMakerNoteTagFiller, slot_1_info) == 0x08, "ExifMakerNoteTagFiller.slot_1_info");
_Static_assert(offsetof(ExifMakerNoteTagFiller, meta_164) == 0x44, "ExifMakerNoteTagFiller.meta_164");
_Static_assert(offsetof(ExifMakerNoteTagFiller, iso_table) == 0x50, "ExifMakerNoteTagFiller.iso_table");
_Static_assert(offsetof(ExifMakerNoteTagFiller, cal_data) == 0x64, "ExifMakerNoteTagFiller.cal_data");
_Static_assert(offsetof(ExifMakerNoteTagFiller, custom_table) == 0x6c, "ExifMakerNoteTagFiller.custom_table");

ExifMakerNoteTagFiller *exif_mn_tag_filler_new(ExifMakerNoteTagFiller *self);
void exif_mn_tag_filler_delete(ExifMakerNoteTagFiller *self,uint param_2);
uint32_t exif_mn_tag_filler_init(ExifMakerNoteTagFiller *self);
void exif_mn_tag_filler_release_tables(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_fill_tag(ExifMakerNoteTagFiller *self,ushort *param_2);
uint32_t exif_mn_tag_filler_bind_source(ExifMakerNoteTagFiller *self);
void exif_mn_tag_filler_clear_ptrs(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_bind_metadata(ExifMakerNoteTagFiller *self);
void exif_mn_tag_filler_encode_date(ExifMakerNoteTagFiller *self,uint8_t *param_2);
void exif_mn_tag_filler_encode_time(ExifMakerNoteTagFiller *self,uint8_t *param_2);
void exif_mn_tag_filler_fill_version(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_preview_size(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_preview_len(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_preview_start(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_model_id(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_date(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_time(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_quality(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_flash_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_focus_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_af_point(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_exposure_time(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_fnumber(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_iso(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_exposure_comp(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_metering_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_auto_bracketing(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_white_balance(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_wb_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_focal_length(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_saturation(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_contrast(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_sharpness(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_world_time_loc(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_hometown_city(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_dest_city(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_hometown_dst(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_dest_dst(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_dsp_fw_ver(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_cpu_fw_ver(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_effective_lv(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_image_processing(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_picture_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_drive_mode(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_sensor_size(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_color_space(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_image_area_offset(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_raw_image_size(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_data_scaling(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_preview_borders(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_lens_type(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_sensitivity_adj(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_img_proc_count(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_camera_temp(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_ae_lock(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_noise_reduction(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_flash_exp_comp(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_image_tone(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_color_temp(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_color_temp_preset(ExifMakerNoteTagFiller *self,void *param_2,uint32_t param_3);
void exif_mn_tag_filler_fill_sr_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_shutter_count(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_raw_dev_proc(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_black_point(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_white_point(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_shot_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_ae_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_lens_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_flash_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_ae_metering_segs(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_flash_metering_segs(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_slave_flash_segs(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_wb_rggb_levels(ExifMakerNoteTagFiller *self,void *param_2,uint32_t param_3);
void exif_mn_tag_filler_fill_camera_batt_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_filter_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_custom_levels(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_color_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_saturation_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_contrast_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_sharpness_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_lens_corr(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_camera_settings(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_ae_info2(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_color_matrix(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_raw_dev_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_tone_curves(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_unknown_3ff(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_sensor_info(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_fill_debug_info(ExifMakerNoteTagFiller *self,int param_2);
bool exif_mn_tag_filler_is_manual_mode(ExifMakerNoteTagFiller *self);
uint exif_mn_tag_filler_get_picture_mode_code(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_get_drive_mode_flags(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_map_iso_to_tag(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_map_iso_to_index(ExifMakerNoteTagFiller *self);
int exif_mn_tag_filler_get_wb_shift_ab(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_get_wb_shift_gm(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_map_signed_ev_step(ExifMakerNoteTagFiller *self,uint32_t param_2);
uint16_t exif_mn_tag_filler_get_cal_table_a(ExifMakerNoteTagFiller *self,int param_2);
uint16_t exif_mn_tag_filler_get_cal_table_b(ExifMakerNoteTagFiller *self,int param_2);
ushort exif_mn_tag_filler_encode_obfuscated_u16(ExifMakerNoteTagFiller *self,short param_2);
void exif_mn_tag_filler_init_raw_dev_table(ExifMakerNoteTagFiller *self);
void exif_mn_tag_filler_init_custom_table(ExifMakerNoteTagFiller *self);
uint32_t exif_mn_tag_filler_get_sensor_dim(ExifMakerNoteTagFiller *self,int param_2);
uint32_t exif_mn_tag_filler_get_cal_word(ExifMakerNoteTagFiller *self,int param_2);
void exif_mn_tag_filler_pack_u16(ExifMakerNoteTagFiller *self,uint8_t *param_2,int param_3,int param_4);
void exif_mn_tag_filler_pack_u32(ExifMakerNoteTagFiller *self,uint8_t *param_2,uint param_3,int param_4);

#endif /* K10D_EXIF_MN_TAG_FILLER_H */
