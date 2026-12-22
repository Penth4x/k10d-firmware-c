/* ---------------------------------------------------------------------------
 * ae_settings_calc_driver.h — ExifTagValueDecoder & EXIF/AE settings helpers
 * (Target #187 Phase B, 112 functions in cpu/src/common/ae_settings_calc_driver.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_AE_SETTINGS_CALC_DRIVER_H
#define K10D_AE_SETTINGS_CALC_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

/* ExifTagValueDecoder (cls_105d6dc8, 0x04 bytes; vtable 0x105d6dc8, ctor @ 0x1051dc12)
 * Embedded tag-value decoder helper in ExifTagParser (+0x14), TiffIfdTagParser (+0x18),
 * and cls_105d66dc (+0x18). */
typedef struct ExifTagValueDecoder {
    uint32_t vtable; /* +0x00: &DAT_105d6dc8 */
} ExifTagValueDecoder;
_Static_assert(sizeof(ExifTagValueDecoder) == 0x04, "ExifTagValueDecoder size");
_Static_assert(offsetof(ExifTagValueDecoder, vtable) == 0x00, "ExifTagValueDecoder.vtable");

/* ExifTagValueDecoder (2 methods) */
void exif_tag_value_decoder_new(ExifTagValueDecoder *self);
void exif_tag_value_decoder_delete(ExifTagValueDecoder *self, uint32_t flags);

/* EXIF tag value decoders, 0x50-byte mode-grid descriptors, 0xb34-byte 6-slot
 * image info sets, and 12-byte short tag buffers (110 functions) */
uint32_t query_mode_state_if_type_three(uint32_t param_1,int *param_2,int param_3);
uint32_t process_type2_event_and_store_result(uint32_t param_1,int param_2,int param_3);
uint32_t dispatch_param3_handler(uint32_t param_1,int param_2,int param_3);
bool accumulate_array_values_by_type(uint32_t param_1,int param_2,void *param_3);
bool compute_offset_by_type(uint32_t param_1,int param_2,void *param_3,int param_4);
bool dispatch_by_type_field_1051ddee(uint32_t param_1,uint *param_2,void *param_3);
bool read_value_by_type_1051de34(uint32_t param_1,int param_2,void *param_3);
bool compute_offset_if_type_four(uint32_t param_1,int param_2,void *param_3,int param_4);
bool check_object_type_and_query(uint32_t param_1,int param_2,void *param_3);
uint32_t query_status_code_and_map(uint32_t param_1,int param_2,int param_3);
uint32_t check_status_and_set_result(uint32_t param_1,int param_2,int param_3);
uint32_t check_status_and_set_flag(uint32_t param_1,int param_2,int param_3);
uint32_t check_uniform_array_values(uint32_t param_1,int param_2,int param_3);
bool check_and_copy_if_type_two(uint32_t param_1,int param_2,void *param_3);
bool check_type_and_copy_two_values_1051e070(uint32_t param_1,int param_2,void *param_3);
bool check_type_and_copy_two_values_1051e0ac(uint32_t param_1,int param_2,void *param_3);
uint32_t map_mode_status_to_code(uint32_t param_1,int param_2,void *param_3);
bool check_type_and_store_result(uint32_t param_1,int param_2,void *param_3);
bool check_and_extract_pair_values(uint32_t param_1,int param_2,void *param_3);
bool check_and_copy_two_values(uint32_t param_1,int param_2,void *param_3);
bool query_param_by_type(uint32_t param_1,int *param_2,void *param_3);
bool read_value_by_type_1051e246(uint32_t param_1,int param_2,void *param_3);
bool parse_two_byte_ascii_values(uint32_t param_1,int param_2,void *param_3);
uint32_t check_string_fits_buffer(uint32_t param_1,void *param_2,int param_3);
uint32_t check_string_has_trailing_space(uint32_t param_1,void *param_2,int param_3);
void init_0x50_byte_object_1051e422(uint8_t *param_1);
void free_heap_if_flagged_1051e492(void *param_1,uint param_2);
void store_byte_to_pointer_1051e4aa(uint8_t *param_1,uint8_t param_2);
void write_byte_at_offset_one(int param_1,uint8_t param_2);
void write_two_bytes_at_offset(int param_1,uint8_t param_2,uint8_t param_3);
void write_byte_at_offset_four(int param_1,uint8_t param_2);
void set_byte_at_offset_five(int param_1,uint8_t param_2);
void write_two_bytes_to_offset_six_1051e4ca(int param_1,uint16_t param_2);
void write_two_bytes_at_offset_eight_1051e4d0(int param_1,uint16_t param_2);
void store_byte_at_offset_10(int param_1,uint8_t param_2);
void set_byte_at_offset_11(int param_1,uint8_t param_2);
void write_array_element_1051e4e2(int param_1,int param_2,uint32_t param_3);
void store_byte_at_offset_0x4c(int param_1,uint8_t param_2);
uint8_t read_byte_at_offset_one_1051e4f6(int param_1);
uint8_t read_byte_at_offset_four_1051e508(int param_1);
uint8_t read_byte_at_offset_five_1051e50e(int param_1);
uint16_t read_offset_six_word_1051e514(int param_1);
uint16_t read_offset_8_word(int param_1);
uint8_t read_byte_at_offset_10_1051e520(int param_1);
uint8_t read_byte_at_offset_11(int param_1);
uint32_t read_array_element_at_offset(int param_1,int param_2);
uint16_t read_table_entry_at_offset(int param_1,int param_2);
uint16_t read_second_word_from_pointer_array(int param_1,int param_2);
void call_via_indexed_pointer(int param_1,int param_2,int param_3);
void write_entry_via_offset(int param_1,int param_2,int param_3);
bool compare_bytes_at_offsets_1051e580(int param_1);
bool check_byte_range_condition_1051e592(int param_1);
bool check_byte_at_offset_five_1051e668(int param_1);
bool check_byte_increment_1051e676(int param_1);
void subtract_byte_from_byte_1051e68a(int param_1);
void adjust_byte_field_with_wrap(int param_1);
void decrement_byte_at_offset_5_1051e6b6(int param_1);
void increment_byte_if_below_limit_1051e6c6(int param_1);
void increment_modulo_counter_1051e6de(int param_1);
void decrement_cyclic_index_1051e7aa(int param_1);
void decrement_byte_at_offset_four(int param_1);
void clear_byte_at_offset_five_1051e82a(int param_1);
uint8_t read_byte_at_offset_0x4c_1051e83a(int param_1);
void init_0x50_byte_object_1051e840(uint8_t *param_1);
void free_heap_if_flagged_1051e8ae(void *param_1,uint param_2);
void store_byte_to_pointer_1051e8c6(uint8_t *param_1,uint8_t param_2);
void set_second_byte_of_struct(int param_1,uint8_t param_2);
void set_byte_at_offset_four(int param_1,uint8_t param_2);
void write_byte_at_offset_five(int param_1,uint8_t param_2);
void write_two_bytes_at_offset_six(int param_1,uint16_t param_2);
void write_two_bytes_at_offset_eight_1051e8ec(int param_1,uint16_t param_2);
void set_byte_at_offset_10(int param_1,uint8_t param_2);
void write_array_element_1051e8f8(int param_1,int param_2,uint32_t param_3);
void write_byte_to_offset_0x4c(int param_1,uint8_t param_2);
uint8_t read_byte_at_offset_one_1051e90c(int param_1);
uint8_t read_byte_at_offset_four_1051e91e(int param_1);
uint8_t read_byte_at_offset_five_1051e924(int param_1);
uint16_t read_offset_six_word_1051e92a(int param_1);
uint16_t read_offset_8_field(int param_1);
uint8_t read_byte_at_offset_10_1051e936(int param_1);
uint16_t read_pointer_from_table(int param_1,int param_2);
uint32_t call_function_from_table(int param_1,int param_2);
bool compare_bytes_at_offsets_1051e968(int param_1);
bool check_byte_range_condition_1051e97a(int param_1);
bool check_byte_at_offset_five_1051ea50(int param_1);
bool check_byte_increment_1051ea5e(int param_1);
void subtract_byte_from_byte_1051ea72(int param_1);
void adjust_byte_field_by_offset(int param_1);
void decrement_byte_at_offset_5_1051ea9e(int param_1);
void increment_byte_if_below_limit_1051eaae(int param_1);
void increment_modulo_counter_1051eac6(int param_1);
void decrement_cyclic_index_1051eb92(int param_1);
void decrement_char_at_offset(int param_1);
void clear_byte_at_offset_five_1051ec12(int param_1);
uint8_t read_byte_at_offset_0x4c_1051ec22(int param_1);
uint16_t * alloc_and_zero_struct_1051ec28(uint16_t *param_1);
void free_heap_if_flagged_1051ec9e(void *param_1,uint param_2);
void initialize_three_block_struct(uint16_t *param_1);
void write_byte_at_offset_1051ed5c(void *param_1,int param_2,uint8_t param_3);
uint8_t read_byte_at_offset_1051ed64(void *param_1,int param_2);
int find_first_active_entry(int param_1,int param_2);
uint16_t * alloc_and_copy_struct(uint16_t *param_1,uint16_t *param_2);
uint16_t * deep_copy_struct_with_subblocks(uint16_t *param_1,uint16_t *param_2);
void alloc_and_zero_twelve_bytes_1051ef2e(uint16_t *param_1);
void free_heap_if_flag_set_1051ef6c(int param_1,uint param_2);
void zero_out_16_byte_buffer(uint16_t *param_1);
void copy_bytes_with_offset(void *param_1,char *param_2);
void copy_twelve_byte_struct(uint16_t *param_1,uint16_t *param_2);
void FUN_1051e8d0(int param_1,uint8_t param_2,uint8_t param_3);
int FUN_1051f00e(int param_1);

#endif /* K10D_AE_SETTINGS_CALC_DRIVER_H */
