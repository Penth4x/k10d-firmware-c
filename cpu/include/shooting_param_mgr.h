/* Target #206 Phase B: ShootingParamMgr (cpu/src/common/shooting_param_mgr.c) declarations.
 * 98 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SHOOTING_PARAM_MGR_H
#define K10D_SHOOTING_PARAM_MGR_H

#include "frv_intrinsics.h"

#include "structs.h"

void cls_105d74ac_new(cls_105d74ac *param_1);
void cls_105d74ac_delete(uint32_t *param_1,uint param_2);
cls_105d7f58 * cls_105d77cc_new(cls_105d77cc *param_1);
void cls_105d77cc_delete(cls_105d77cc *param_1,uint param_2);
void reset_two_fields_after_base_call(cls_105d77cc *param_1);
uint32_t select_first_matching_ram_entry(cls_105d77cc *param_1,int param_2);
uint32_t transition_state_via_virtual_call(cls_105d77cc *param_1,int param_2);
void dispatch_state_transition_105215ae(cls_105d77cc *param_1);
void cls_105d786c_new(cls_105d786c *param_1);
void cls_105d786c_delete(uint32_t *param_1,uint param_2);
void store_vtable_and_free_if_flagged_10521650(uint32_t *param_1,uint param_2);
cls_105d7b7c * cls_105d7b7c_new(cls_105d7b7c *param_1);
void cls_105d7b7c_delete(cls_105d7b7c *param_1,uint param_2);
void reset_field_at_offset_0x24_10521734(cls_105d7b7c *param_1);
void invoke_virtual_slot_two_1052174e(cls_105d7b7c *param_1);
void dispatch_virtual_method_on_two_objects(cls_105d7b7c *param_1);
uint32_t clear_flag_and_call_callback(cls_105d7b7c *param_1,int param_2);
void dispatch_state_transition_event_10521812(cls_105d7b7c *param_1,int param_2);
uint32_t call_virtual_slot_with_arg_three(cls_105d7b7c *param_1,uint32_t param_2,uint32_t param_3);
uint32_t call_virtual_slot_with_arg_five(cls_105d7b7c *param_1,uint32_t param_2,uint32_t param_3);
void dispatch_state_transition_event_105218c8(cls_105d7b7c *param_1,int param_2);
int cls_105d7f58_new(cls_105d7f58 *param_1);
void cls_105d7f58_delete(cls_105d7f58 *param_1,uint param_2);
void call_0x10521cba(uint32_t param_1);
void invoke_virtual_slot_16(cls_105d7f58 *param_1);
void call_virtual_slot_17(cls_105d7f58 *param_1);
void invoke_virtual_slot_18_105219f0(cls_105d7f58 *param_1);
void call_virtual_slot_19_10521a0c(cls_105d7f58 *param_1);
void store_vtable_and_free_if_flagged_10521a28(uint32_t *param_1,uint param_2);
void store_vtable_and_free_if_flagged_10521a48(uint32_t *param_1,uint param_2);
void destructor_free_if_flagged_10521a68(uint32_t *param_1,uint param_2);
int cls_105d8304_new(cls_105d8304 *param_1);
void cls_105d831c_delete(int param_1,uint param_2);
void call_subroutine_and_clear_offset_0x14(int param_1);
void set_flag_and_invoke_virtual_slot_10521b4c(cls_105d7b7c *param_1);
void reset_flag_and_call_virtual_slot(cls_105d7b7c *param_1);
void dispatch_virtual_slot_17(cls_105d7b7c *param_1);
void invoke_virtual_slot_18_10521bb0(cls_105d7b7c *param_1);
void call_virtual_slot_19_10521bcc(cls_105d7b7c *param_1);
uint32_t dispatch_virtual_slot_two_10521be8(cls_105d7b7c *param_1,int param_2);
void call_virtual_slot_16(cls_105d7b7c *param_1);
void store_vtable_and_free_if_flagged_10521c48(uint32_t *param_1,uint param_2);
void cls_105d86e0_new(cls_105d86e0 *param_1);
void cls_105d86e0_delete(int param_1,uint param_2);
void invoke_virtual_slot_10_on_state(cls_105d86e0 *param_1,int param_2);
uint32_t invoke_virtual_slot_11_if_flag_set(cls_105d86e0 *param_1);
void transition_state_if_virtual_call_succeeds(cls_105d86e0 *param_1);
int advance_state_machine(int *param_1,int param_2);
void reset_state_and_invoke_virtual_10521dd6(cls_105d86e0 *param_1);
void reset_state_and_invoke_virtual_10521e08(cls_105d86e0 *param_1);
void store_vtable_and_free_if_flagged_10521e4e(uint32_t *param_1,uint param_2);
void store_vtable_and_free_if_flagged_10521e6e(uint32_t *param_1,uint param_2);
uint32_t get_or_create_singleton_object_10521e8e(void);
uint32_t init_two_heap_objects_10521ec0(cls_105d8830 *param_1);
uint32_t invoke_virtual_slot_two_on_two_members_10521f36(cls_105d8830 *param_1);
void invoke_virtual_slot_two_on_two_members_10521f7c(cls_105d8830 *param_1);
cls_1059e380 * cls_105d8830_new(cls_105d8830 *param_1);
void cls_105d8830_delete(cls_105d8830 *param_1,uint param_2);
void store_vtable_and_free_if_flagged_1052208a(uint32_t *param_1,uint param_2);
cls_105bde1c * cls_105d8ab4_new(cls_105d8ab4 *param_1);
void cls_105d8ab4_delete(cls_105d8ab4 *param_1,uint param_2);
void cls_105d8ae4_new(cls_105d8ae4 *param_1);
void cls_105d8ae4_delete(uint32_t *param_1,uint param_2);
uint32_t * cls_105d8b38_new(uint32_t *param_1);
void cls_105d8b38_delete(cls_105d8b38 *param_1,uint param_2);
void clear_flag_and_call_two_helpers_1052226c(void *param_1);
uint32_t update_buffer_size_and_dispatch(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint32_t copy_if_flag_clear(int param_1,void *param_2,uint32_t param_3,int param_4);
uint32_t return_constant_eight_10522352(void);
uint32_t check_flag_and_dispatch_10522356(int *param_1,int param_2,uint32_t param_3);
uint32_t write_status_word_to_buffer(cls_105d8b38 *param_1,int param_2,int param_3);
uint32_t dispatch_by_type_id(int *param_1,int param_2,uint32_t param_3);
uint32_t dispatch_event_to_object_10522406(int *param_1,uint8_t param_2,uint8_t param_3);
uint32_t dispatch_mode_transition_10522484(int *param_1,int param_2);
void zero_array_from_struct(int param_1);
cls_105b7748 * cls_105d8bc8_new(cls_105d8bc8 *param_1,uint32_t *param_2);
void cls_105d8bc8_delete(cls_105d8bc8 *param_1,uint param_2);
void dispatch_virtual_slot_two_105225bc(cls_105d8bc8 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dispatch_virtual_slot_three_10522630(cls_105d8bc8 *param_1);
void release_object_at_offset_0x20(cls_105d8bc8 *param_1);
void FUN_10521cba(uint32_t *param_1);
void FUN_10521fd2(int param_1,uint32_t param_2);
void FUN_10521608(int param_1);
uint32_t empty_stub_10521458(uint32_t param_1);
uint32_t empty_stub_1052145a(uint32_t param_1);
uint32_t return_1_stub_1052145c(void);
void FUN_10521600(int param_1);
uint32_t return_0_stub_10521670(void);
uint32_t FUN_105217c4(int param_1,int param_2);
uint32_t empty_stub_10521934(uint32_t param_1);
uint32_t empty_stub_10521936(uint32_t param_1);
uint32_t return_1_stub_105219d0(void);
uint32_t return_0_stub_10521bac(void);
uint32_t empty_stub_10521cc6(uint32_t param_1);
uint32_t empty_stub_10521cc8(uint32_t param_1);
uint32_t FUN_10521e3a(int *param_1,int param_2);
void FUN_10522118(int param_1,uint32_t param_2);
void FUN_105223ec(int param_1,uint32_t param_2);

#endif /* K10D_SHOOTING_PARAM_MGR_H */
