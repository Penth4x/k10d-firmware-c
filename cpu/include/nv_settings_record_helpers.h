/* Target #208 Phase B: NvSettingsRecordHelpers (cpu/src/settings/nv_settings_record_helpers.c) declarations.
 * 19 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_NV_SETTINGS_RECORD_HELPERS_H
#define K10D_NV_SETTINGS_RECORD_HELPERS_H

#include "frv_intrinsics.h"

#include "structs.h"

void store_byte_at_offset_0xc_1043555a(int param_1,uint8_t param_2);
void free_object_if_flag_set_10435560(int param_1,uint param_2);
void cls_1059f43c_delete(cls_1059e2e0 *param_1,uint param_2);
void free_object_if_flag_set_104355c4(int param_1,uint param_2);
bool check_magic_sentinel_104355e6(int *param_1);
void write_fill_pattern_word_104355f8(uint32_t *param_1,int param_2);
bool check_magic_value_1043560c(int *param_1);
void write_two_bytes_at_offset_four_1043561e(int param_1,uint16_t param_2);
void write_two_bytes_to_offset_six_10435624(int param_1,uint16_t param_2);
void write_two_bytes_at_offset_eight_1043562a(int param_1,uint16_t param_2);
void store_two_bytes_at_offset_ten(int param_1,uint16_t param_2);
void write_short_to_array_offset(int param_1,int param_2,uint16_t param_3);
uint16_t read_offset_four_10435660(int param_1);
uint16_t read_offset_six_word_10435666(int param_1);
uint16_t read_offset_eight_word(int param_1);
uint16_t read_offset_10_field(int param_1);
uint16_t read_two_byte_array_element(int param_1,int param_2);
void write_four_words_to_param(uint32_t param_1,uint *param_2);
uint32_t read_four_words_from_source(uint32_t param_1,uint32_t *param_2);

#endif /* K10D_NV_SETTINGS_RECORD_HELPERS_H */
