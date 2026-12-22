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


/* Remaining module declarations moved verbatim from cpu/include/funcs.h */
int cls_105b6554_new(cls_105b6554 *param_1);
void cls_105b6554_delete(cls_105b6554 *param_1,uint param_2);
uint32_t initialize_object_state_104a387c(cls_105b6554 *param_1);
void release_two_handles(cls_105b6554 *param_1);
uint32_t dispatch_event_by_code_104a38f0(cls_105b6554 *param_1,ushort *param_2);
uint32_t dispatch_virtual_slot_with_guard(cls_105b6554 *param_1);
uint32_t init_struct_with_offset_table(cls_105b6554 *param_1);
void read_four_status_bytes(int param_1,uint8_t *param_2);
void read_three_byte_status(int param_1,uint8_t *param_2);
void call_helper_with_fixed_args_104a47ae(uint32_t param_1,int param_2);
void call_helper_with_param_and_zeros_104a47c8(uint32_t param_1,int param_2);
void send_two_short_values_104a47dc(int param_1,int param_2);
void forward_param_to_helper_104a4814(int param_1,int param_2);
void forward_param_to_helper_104a482e(int param_1,int param_2);
void forward_param_to_helper_104a4848(int param_1,int param_2);
void call_two_helpers_with_stack_buffer(uint32_t param_1,int param_2);
void write_two_byte_value_104a488a(uint32_t param_1,int param_2);
void query_and_report_state(int param_1,int param_2);
void query_exposure_mode_state_104a4900(int param_1,int param_2);
void query_object_state_and_report_104a4a3a(int param_1,int param_2);
void map_virtual_call_result_to_code(int param_1,int param_2);
void compute_exposure_time_value(int param_1,int param_2);
void collect_and_send_object_properties(int param_1,int param_2);
void select_and_send_value(uint32_t param_1,int param_2);
void compute_and_write_offset_value(int param_1,int param_2);
void query_and_forward_state(int param_1,int param_2);
void query_and_report_object_state_104a4ecc(int param_1,int param_2);
void map_state_to_code_and_write(int param_1,int param_2);
void map_mode_value_to_code(int param_1,int param_2);
void read_four_virtual_values_and_pack(int param_1,int param_2);
void remap_mode_index_and_dispatch(int param_1,int param_2);
void map_status_to_index_and_write(int param_1,int param_2);
void map_mode_index_to_state(int param_1,int param_2);
void query_and_set_flag_104a52a2(int param_1,int param_2);
void read_byte_from_buffer_and_write_104a52d2(int param_1,int param_2);
void read_byte_from_buffer_and_write_104a5300(int param_1,int param_2);
void check_flag_and_set_bit(int param_1,int param_2);
void query_and_set_flag_104a535e(int param_1,int param_2);
void write_four_inverted_bytes(int param_1,int param_2);
void write_four_inverted_status_bytes(int param_1,int param_2);
void compute_and_write_checksum(int param_1,int param_2);
void call_single_param_helper(uint32_t param_1,int param_2);
void report_two_virtual_states(int param_1,int param_2);
void query_and_report_four_states(int param_1,int param_2);
void write_two_scaled_shorts(int param_1,int param_2);
void check_and_set_flag_104a58b4(int param_1,int param_2);
void send_two_short_values_104a58e4(int param_1,int param_2);
void write_two_shorts_from_struct(int param_1,int param_2);
void forward_param2_and_struct_field(int param_1,int param_2);
void extract_and_send_four_bytes(int param_1,int param_2);
void query_and_report_object_state_104a59c2(int param_1,int param_2);
void call_helper_with_offset_value_104a5a86(int param_1,int param_2);
void call_helper_with_param_and_zeros_104a5aa8(uint32_t param_1,int param_2);
void invoke_virtual_and_clear_slots(int param_1,int param_2);
void invoke_virtual_slot_and_set_flag_104a5b1a(int param_1,int param_2);
void forward_flag_from_object_field(int param_1,int param_2);
void dispatch_virtual_call_and_store_result(int param_1,int param_2);
void map_flag_to_two_state(int param_1,int param_2);
void dispatch_mode_specific_handler_104a5c2c(int param_1,int param_2);
void write_four_bytes_to_mmio_block_104a5c9c(uint32_t param_1,void *param_2,uint32_t param_3);
void call_virtual_slot_and_forward_104a5d16(int param_1,int param_2);
void compute_and_store_checksum(int param_1,int param_2);
void call_helper_with_zero_and_one(uint32_t param_1,int param_2);
void write_four_values_to_target(int param_1,int param_2);
void write_four_shifted_values(int param_1,int param_2);
void call_virtual_slot_and_forward_104a5ee2(int param_1,int param_2);
void call_virtual_slot_and_forward_result_104a5f12(int param_1,int param_2);
void call_virtual_slot_and_forward_104a5f42(int param_1,int param_2);
void call_virtual_slot_and_forward_104a5f72(int param_1,int param_2);
void call_virtual_method_and_forward_result_104a5fa2(int param_1,int param_2);
void call_virtual_method_and_pass_result(int param_1,int param_2);
void call_virtual_method_and_forward_result_104a6002(int param_1,int param_2);
void compute_four_channel_weights(int param_1,void *param_2,uint32_t param_3);
void write_five_values_to_param2(int param_1,int param_2);
void call_virtual_slot_and_forward_104a62f6(int param_1,int param_2);
void call_helper_with_offset_0x6c(int param_1,int param_2);
void process_two_sample_blocks(uint32_t param_1,int param_2);
void write_three_words_to_buffer_104a6402(int param_1,int param_2);
void write_three_words_to_buffer_104a64bc(int param_1,int param_2);
void copy_four_words_from_struct(int param_1,int param_2);
void call_virtual_slot_and_forward_result_104a65f8(int param_1,int param_2);
void copy_buffer_to_new_heap_block(int param_1,int param_2);
void build_exposure_parameter_table_104a66a0(int param_1,int param_2);
void collect_eight_values_and_send(int param_1,int param_2);
void call_if_pointer_at_offset_0x68(int param_1,int param_2);
void copy_three_values_from_struct(int param_1,int param_2);
void copy_buffer_at_offset(int param_1,int param_2);
void call_if_pointer_at_offset_0x4f0(int param_1,int param_2);
void call_handler_if_present(int param_1,int param_2);
bool query_object_slot_three_104a6a48(int param_1);
uint query_two_byte_status_flags(int param_1);
uint32_t check_mode_status_flags(int param_1);
uint32_t map_status_code_to_enum(int param_1);
uint32_t map_iso_code_to_index(int param_1);
int query_status_by_index(int param_1);
uint32_t query_parameter_by_index(int param_1);
uint32_t compute_bitwise_not_offset(uint32_t param_1,uint32_t param_2);
void initialize_two_entry_table(int param_1);
void initialize_parameter_table(int param_1);
uint32_t get_field_from_struct_at_offset(int param_1,int param_2);
void write_two_byte_value_104a7246(uint32_t param_1,uint8_t *param_2,int param_3,int param_4);

#endif /* K10D_EXIF_MN_TAG_FILLER_H */
