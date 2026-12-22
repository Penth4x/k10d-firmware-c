/* Target #211 Phase B: ae_settings_mgr_277 (cpu/src/common/ae_settings_mgr_277.c) declarations.
 * 18 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_AE_SETTINGS_MGR_277_H
#define K10D_AE_SETTINGS_MGR_277_H

#include "frv_intrinsics.h"

#include "structs.h"

void call_subroutine_with_offset_field_1051d2c8(int param_1, uint32_t);
cls_1059e408 * cls_105d6d68_new(cls_105d6d68 *param_1);
void cls_105d6d68_delete(cls_105d6d68 *param_1,uint param_2);
uint32_t dispatch_virtual_event_on_child(cls_105d6d68 *param_1,int param_2);
void branch_on_param_two_and_call_helpers(int param_1,int param_2);
void * get_or_init_singleton_object_1051d40e(void);
void update_camera_state_flags(void *state_obj, int entry_idx, uint new_val);
uint32_t read_bounded_array_element_1051d696(void *param_1,int param_2);
void write_per_entry_buffer_blocks(int param_1,int param_2);
void initialize_settings_block(int param_1);
int cls_105d6e14_new(cls_105d6e14 *param_1);
void cls_105d6e14_delete(cls_105d6e14 *param_1,uint param_2);
uint32_t get_or_create_singleton_1051f11c(void);
int dispatch_state_transition_1051f14e(cls_105d6e14 *param_1,int param_2,int *param_3, uint32_t);
int initialize_object_with_four_helpers_1051f21a(cls_105d6e14 *param_1, uint32_t, uint32_t, uint32_t);
void call_two_init_helpers_1051f242(cls_105d6e14 *param_1);
uint32_t empty_stub_1051d6a8(uint32_t param_1);
uint8_t FUN_1051db2e(int param_1,int param_2,int param_3);

#endif /* K10D_AE_SETTINGS_MGR_277_H */
