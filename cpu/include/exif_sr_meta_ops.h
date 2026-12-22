#ifndef K10D_EXIF_SR_META_OPS_H
#define K10D_EXIF_SR_META_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ExifSrMetaOps (39 EXIF/SR metadata & test-mode helpers from 289_)
 * Consolidated from 289_test_mode_ui (39 functions).
 * VA range: 0x1052d6d8..0x1052e9bc.
 */

void write_struct_fields_to_target_1052d6d8(int param_1);
uint32_t invoke_virtual_slot_3_with_arg_16(int param_1);
void send_thirty_three_bytes_1052d880(int param_1,int param_2);
void copy_flag_bytes_to_struct(int param_1,int param_2);
void send_thirty_three_bytes_1052dd40(int param_1,int param_2);
void copy_byte_flags_to_struct(int param_1,int param_2);
cls_105fa760 * cls_105fa760_new(cls_105fa760 *param_1);
void cls_105fa760_delete(uint32_t *param_1,uint param_2);
void scale_sensor_readings_by_gain(cls_105fa760 *param_1,void *param_2,void *param_3);
void alloc_if_null(void *param_1);
void free_heap_if_flagged_1052e424(void *param_1,uint param_2);
void FUN_1052e43c(uint32_t param_1,uint32_t param_2,int param_3,uint32_t param_4,int param_5, int param_6);
int construct_cls_105fa778_object(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void init_class_with_vtable_and_flag(void *param_1,uint param_2);
uint32_t copy_field_and_invoke_virtuals(int param_1,int *param_2,int param_3);
uint32_t invoke_four_virtual_methods(int param_1,int *param_2,int param_3);
void cls_105fa798_new(cls_105fa798 *param_1);
void cls_105fa798_delete(uint32_t *param_1,uint param_2);
bool check_magic_value_1052e65e(int *param_1);
void write_fill_pattern_to_word_1052e670(uint32_t *param_1,int param_2);
bool check_magic_value_1052e684(int *param_1);
void write_byte_at_offset_1052e70a(int param_1,int param_2,uint8_t param_3);
uint8_t read_byte_at_offset_1052e746(int param_1,int param_2);
void write_28_bytes_via_callee(uint32_t param_1,int param_2);
uint32_t copy_28_bytes_from_source(uint32_t param_1,int param_2);
cls_105ab830 * cls_105fa7c0_new(cls_105fa7c0 *this);
void cls_105fa7c0_delete(cls_105fa7c0 *param_1,uint param_2);
void call_single_address_helper_1052e87a(void);
void call_single_helper_with_address_1052e888(uint32_t, uint32_t);
void call_single_helper_with_sram_arg_1052e896(void);
void copy_16_words_from_rom_to_sram_1052e8a4(void);
void FUN_1052e8bc(void);
uint32_t FUN_1052e8d4(void);
uint32_t FUN_1052e8dc(void);
uint32_t return_0x20_stub_1052e8e4(void);
void call_helper_with_sram_address_1052e900(uint32_t, uint32_t);
void call_single_sram_address(uint32_t, uint32_t);
void cls_105fa8e4_new(cls_105fa8e4 *obj);
void delete_object_if_flag_set_1052e9bc(int param_1,uint param_2);

#endif /* K10D_EXIF_SR_META_OPS_H */
