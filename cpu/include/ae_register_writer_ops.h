#ifndef K10D_AE_REGISTER_WRITER_OPS_H
#define K10D_AE_REGISTER_WRITER_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * AeRegisterWriterOps (55 flat C AE register writer helpers).
 * Consolidated from cpu/src/273_ae_register_writer/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void arw_FUN_10514cd4(void);
void arw_FUN_10514e52(int param_1,uint8_t param_2);
uint32_t arw_FUN_10514e9c(int param_1);
void arw_ae_reg_writer_a(int param_1,void *param_2);
void arw_ae_reg_writer_b(int param_1,void *param_2);
uint arw_build_feature_flag_mask(int param_1,int param_2);
uint32_t arw_call_helper_with_constant_0x17(void);
void arw_call_subroutine_on_field_0x44(int param_1);
void arw_call_subroutine_with_offset_10515fa6(int param_1,int param_2);
void arw_call_two_helpers_on_object_10514cfa(int param_1,int r5_in);
void arw_check_and_dispatch_event_10515eac(int param_1,void *param_2);
bool arw_check_flag_and_call_helper_10515bb2(int param_1,void *param_2);
uint32_t arw_check_mode_flag_or_byte(int param_1);
uint32_t arw_dispatch_event_by_id_10514056(cls_105d624c *param_1,int param_2,int *param_3);
void arw_dispatch_event_or_fallback(int param_1,int *param_2);
void arw_dispatch_event_queue_items(cls_105d624c *param_1);
void arw_dispatch_event_via_vtable_10515690(int param_1,void *param_2);
void arw_dispatch_event_via_vtable_105159bc(int param_1,void *param_2);
void arw_dispatch_event_with_flags(int param_1,void *param_2);
void arw_dispatch_state_to_virtual_slot(int param_1,void *param_2);
uint32_t arw_empty_stub_10514050(uint32_t param_1);
void arw_empty_stub_10514cde(void);
uint32_t arw_empty_stub_10515ee8(uint32_t param_1);
void arw_empty_stub_10516398(void);
void arw_forward_param_to_callee_10515fbc(int param_1,void *param_2);
void arw_forward_two_params_with_offset_10515f7e(int param_1,int param_2);
void arw_forward_two_params_with_offset_10515f92(int param_1,int param_2);
uint32_t arw_get_value_if_flag_set_10514eb4(int param_1);
void arw_init_object_and_call_virtual(int param_1,void *param_2);
void arw_init_object_and_dispatch_virtual(int param_1,void *param_2);
uint32_t arw_init_object_with_four_helpers_10513fda(cls_105d624c *param_1);
void arw_init_object_with_vcall_and_state(int param_1,void *param_2);
void arw_init_object_with_virtual_call_10515968(int param_1,void *param_2);
void arw_init_object_with_virtual_call_10515eea(int param_1,void *param_2);
void arw_init_object_with_vtable_call(int param_1,void *param_2);
uint32_t arw_init_three_buffer_pools(int param_1,uint8_t *param_2,void *param_3);
void arw_initialize_event_node(int param_1,void *param_2);
void arw_initialize_event_node_and_dispatch(int param_1,void *param_2);
void arw_initialize_event_object(int param_1,void *param_2);
uint arw_prepare_and_dispatch_event_10515402(int param_1,int *param_2,int param_3,int param_4,char param_5,int param_6,
                 int param_7,uint param_8);
uint arw_prepare_and_dispatch_event_105154de(int param_1,int param_2,int param_3,uint8_t param_4,uint param_5);
void arw_process_entry_list_until_sentinel(int param_1,void *param_2);
void arw_process_event_if_type_three(int param_1,void *param_2);
void arw_queue_event_with_state(int param_1,void *param_2);
uint32_t arw_read_field_at_offset_0x178(int param_1);
uint32_t arw_read_field_at_offset_0x78(int param_1);
uint32_t arw_read_field_at_offset_248(int param_1);
void arw_release_buffer_slot_by_index(int param_1,int param_2,uint32_t param_3);
uint32_t arw_return_0_stub_10514052(void);
uint32_t arw_return_1_stub_105143bc(void);
void arw_set_flag_and_call_helper_10514d72(int param_1,int param_2);
void arw_set_flag_at_offset_0x34c(int param_1);
void arw_set_mode_state_and_notify(int param_1,int param_2,int param_3);
uint32_t arw_set_two_flags_and_call_helper_twice(cls_105d624c *param_1,int param_2);
void arw_update_object_state_and_notify_1051576a(int param_1,void *param_2);

#endif /* K10D_AE_REGISTER_WRITER_OPS_H */