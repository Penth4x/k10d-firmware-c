/* Target #203 Phase B: ModeCtxMgr114 (cpu/src/common/mode_ctx_mgr_114.c) declarations.
 * 37 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_MODE_CTX_MGR_114_H
#define K10D_MODE_CTX_MGR_114_H

#include "frv_intrinsics.h"

#include "structs.h"

void process_mode_transition_event_1042f7f0(int param_1,int *param_2);
bool check_field_not_equal_four(int param_1);
void release_five_mode_objects(uint32_t param_1);
int wait_and_call_two_helpers(int param_1);
uint32_t invoke_virtual_on_nine_objects(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint32_t modset_dumper_menu_gate(uint32_t param_1,uint32_t *param_2);
uint32_t call_helper_if_gate_passes(uint32_t param_1,void *param_2);
uint32_t get_value_if_flag_set_1042fdbe(uint32_t param_1);
uint32_t read_field_at_offset_0x44(int param_1);
uint32_t read_field_at_offset_0x90(int param_1);
uint32_t read_field_at_offset_0x6c(int param_1);
uint32_t read_struct_field_by_index_1042fe92(int param_1,int param_2);
uint32_t read_struct_field_by_index_1042fea4(int param_1,int param_2);
int app_mode_activate(int param_1,int param_2);
int get_or_init_cached_value(int param_1,int param_2);
uint32_t get_field_at_offset_four_1042ff1c(int param_1,int param_2);
uint32_t get_field_at_offset_four_1042ff30(int param_1,int param_2);
uint32_t get_field_at_offset_eight(int param_1,int param_2);
uint8_t get_byte_at_offset_c(int param_1,int param_2);
void store_pair_into_struct_and_buffer(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
void store_three_fields_in_object(int param_1,int param_2,uint32_t param_3,uint8_t param_4);
void store_two_values_in_struct(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
void store_params_at_offsets_10430014(int param_1,int param_2,uint32_t param_3,uint8_t param_4);
void store_two_values_in_object(int param_1,int param_2,uint32_t param_3,uint32_t param_4);
void store_params_at_offsets_10430084(int param_1,int param_2,uint32_t param_3,uint8_t param_4);
void release_object_and_signal_semaphore(cls_1059efac *param_1,int param_2);
uint32_t call_two_helpers_and_return_10430102(uint32_t param_1,uint32_t param_2);
void call_helper_with_param_and_result(uint32_t param_1, uint32_t param_x1);
uint32_t get_flag_from_struct_offset(uint32_t param_1,int param_2);
void call_and_forward_result(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void forward_params_with_helper_result(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void set_field_if_zero_1043018c(uint32_t param_1,int param_2,uint32_t param_3);
void call_two_helpers_and_free_results(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint32_t * cls_1059f088_new(uint32_t *param_1);
void cls_1059f088_delete(cls_1059f088 *param_1, uint param_2);
uint32_t FUN_1042fe0a(int param_1);
uint32_t FUN_1042fe12(int param_1);

#endif /* K10D_MODE_CTX_MGR_114_H */
