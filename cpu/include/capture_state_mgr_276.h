/* Target #201 Phase B: CaptureStateMgr276 (cpu/src/common/capture_state_mgr_276.c) declarations.
 * 54 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_CAPTURE_STATE_MGR_276_H
#define K10D_CAPTURE_STATE_MGR_276_H

#include "frv_intrinsics.h"

#include "structs.h"

void copy_struct_field_at_offset(int param_1,int param_2);
void copy_struct_field_to_offset(int param_1,void *param_2);
void query_and_map_state_code(int param_1,void *param_2);
void write_two_values_to_param2_1051c818(uint32_t param_1,int param_2);
void init_two_field_struct(uint32_t param_1,void *param_2);
void call_helper_with_zero_and_two_1051c868(uint32_t param_1,void *param_2);
void copy_block_at_offset_0x40(int param_1,void *param_2);
void format_and_send_message_1051c894(int param_1,int param_2);
void write_parameter_array_to_device(int param_1,void *param_2);
void write_array_from_table(int param_1,void *param_2);
void write_parameter_array_to_object(int param_1,int param_2);
void forward_flag_to_helper(uint32_t param_1,void *param_2,int param_3);
void dispatch_by_two_byte_field(uint32_t param_1,void *param_2,uint *param_3);
void dispatch_param_by_type_1051caaa(uint32_t param_1,void *param_2,int param_3);
void loop_call_helper_with_index(uint32_t param_1,void *param_2,int param_3);
void map_mode_value_to_state(uint32_t param_1,void *param_2,int param_3);
void map_mode_value_to_command(uint32_t param_1,void *param_2,int param_3);
void map_state_to_three_way_flag(uint32_t param_1,void *param_2,int param_3);
void map_mode_value_to_index(uint32_t param_1,void *param_2,int param_3);
void set_two_values_from_mode_table(uint32_t param_1,void *param_2,int param_3);
void forward_param_to_helper_1051cc30(uint32_t param_1,void *param_2,int param_3);
void forward_param_to_helper_1051cc46(uint32_t param_1,void *param_2,int param_3);
void dispatch_param_by_type_1051cc5c(uint32_t param_1,void *param_2,int param_3);
void dispatch_param_by_type_1051cc98(uint32_t param_1,void *param_2,int param_3);
void dispatch_by_short_field(uint32_t param_1,void *param_2,int param_3);
void set_two_flags_by_param(uint32_t param_1,void *param_2,int param_3);
void initialize_four_channel_state(uint32_t param_1,void *param_2,int param_3);
cls_105b6174 * cls_105d6c88_new(cls_105d6c88 *param_1);
void cls_105d6c88_delete(cls_105d6c88 *param_1,uint param_2);
uint32_t dispatch_virtual_slot_by_mode_1051ce00(cls_105d6c88 *param_1,uint32_t param_2,int param_3);
uint32_t call_helper_if_check_passes_1051ce40(cls_105d6c88 *param_1);
void clear_field_at_offset_0x30(cls_105d6c88 *param_1);
uint32_t store_second_field_result(cls_105d6c88 *param_1);
uint32_t dispatch_three_short_codes(cls_105d6c88 *param_1,short *param_2);
void write_four_bytes_to_address(uint32_t param_1,void *param_2);
void call_helper_with_param2_and_offset_0x30(int param_1,void *param_2);
void forward_param_to_helper_1051cf18(int param_1,void *param_2);
cls_105d6c2c * cls_105d6ce0_new(cls_105d6ce0 *param_1);
void cls_105d6ce0_delete(cls_105d6ce0 *param_1,uint param_2);
uint32_t dispatch_virtual_slot_9_1051cfae(cls_105d6ce0 *param_1,uint32_t param_2,int param_3,int param_4);
uint32_t dispatch_param_after_init(cls_105d6ce0 *param_1);
void clear_two_word_fields_1051d02a(cls_105d6ce0 *param_1);
uint32_t read_two_status_words(cls_105d6ce0 *param_1);
uint32_t dispatch_two_magic_codes(cls_105d6ce0 *param_1,ushort *param_2,uint *param_3,uint32_t param_4);
void call_helper_with_zero_and_six(uint32_t param_1,int param_2);
void invoke_two_virtual_methods_1051d0bc(int param_1,int param_2);
int cls_105d6d30_new(cls_105d6d30 *param_1,uint16_t *param_2,int param_3);
void cls_105d6d30_delete(cls_105d6d30 *param_1,uint param_2);
void init_small_struct_or_alloc(uint8_t *param_1);
void free_if_flag_set_1051d1de(void *param_1,uint param_2);
cls_1059e458 * cls_105d6d48_new(cls_105d6d48 *param_1);
void cls_105d6d48_delete(cls_105d6d48 *param_1,uint param_2);
uint32_t dispatch_virtual_message_0x118001(cls_105d6d48 *param_1,int param_2);
uint32_t return_1_stub_1051d2c4(void);

#endif /* K10D_CAPTURE_STATE_MGR_276_H */
