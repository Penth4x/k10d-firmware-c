/* ---------------------------------------------------------------------------
 * capture_session_mgr.h — CaptureSessionMgr & 0x10000-byte capture buffer /
 * playback catalog session helpers (Target #191 Phase B, 40 functions in
 * cpu/src/common/capture_session_mgr.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_CAPTURE_SESSION_MGR_H
#define K10D_CAPTURE_SESSION_MGR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

bool init_buffer_with_size_0x10000(int param_1);
void invoke_virtual_slot_two_104bf5b6(int param_1);
bool invoke_virtual_method_and_check_flag(int param_1,uint32_t param_2);
bool invoke_virtual_method_on_object_104bf634(int param_1,uint32_t param_2);
void call_if_condition_met(uint32_t param_1,uint32_t param_2);
bool invoke_object_method_and_check_flag_104bf6b6(int param_1,uint32_t param_2);
bool invoke_object_method_and_check_flag_104bf71e(int param_1,uint32_t param_2);
bool invoke_virtual_method_on_object_104bf786(int param_1,uint32_t param_2);
bool invoke_virtual_method_on_object_104bf7ee(int param_1,uint32_t param_2);
bool invoke_object_callback_and_release(int param_1);
bool invoke_callback_and_check_flag(int param_1,uint32_t param_2);
bool invoke_virtual_method_on_object_104bf940(int param_1,uint32_t param_2);
bool invoke_object_method_and_check_flag_104bf9c0(int param_1,void *param_2);
uint32_t invoke_virtual_method_on_object_104bfa34(int param_1, uint32_t param_x1, uint32_t param_x2);
bool invoke_virtual_method_on_object_104bfa5a(int param_1,uint32_t param_2);
bool invoke_object_method_and_reset_flag(int param_1,void *param_2);
uint32_t invoke_virtual_method_on_object_104bfb44(int param_1,uint32_t param_2,void *param_3);
bool invoke_virtual_method_on_object_104bfb72(int param_1,void *param_2);
uint32_t invoke_virtual_method_on_object_104bfbea(int param_1,uint32_t param_2,void *param_3);
bool invoke_object_method_with_lock(int param_1,uint32_t param_2,uint32_t param_3);
bool invoke_virtual_method_on_object_104bfc92(int param_1,uint32_t param_2);
bool invoke_object_callback_with_lock(int param_1,uint32_t param_2,uint32_t param_3);
bool invoke_virtual_method_on_subobject_104bfd7e(int param_1,uint32_t param_2);
bool reset_and_dispatch_object_state(int param_1,uint32_t param_2);
uint32_t invoke_virtual_method_on_object_104bfe70(int param_1,uint32_t param_2,uint32_t param_3);
bool invoke_virtual_callback_on_object_104bfe9e(int param_1,uint32_t param_2);
bool invoke_virtual_callback_on_object_104bff0c(int param_1,void *param_2);
bool invoke_object_callback_and_check_flag(int param_1,uint32_t param_2);
uint32_t update_active_object_state(int param_1,int param_2,uint32_t *param_3,int param_4,uint32_t param_5);
uint32_t configure_and_start_capture_session(int param_1,int param_2,uint32_t *param_3,int param_4,uint32_t param_5);
void release_and_finalize_object(int param_1);
void init_object_with_two_helpers_104c0426(int param_1);
uint32_t configure_mode_state_and_dispatch(int param_1,void *param_2,int param_3,int param_4);
uint32_t process_entry_pair_and_dispatch(int param_1);
uint32_t configure_state_block_and_dispatch(int param_1,void *param_2,int param_3,int param_4);
int update_array_flags_via_virtual_call(int param_1);
uint32_t init_event_handler_context(int param_1,int param_2,uint param_3,int *param_4);
void init_object_with_params_104c0a34(int param_1,void *param_2,uint16_t param_3,uint32_t param_4);
uint32_t init_object_with_params_and_dispatch(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5,
            char param_6);
int copy_three_byte_state_to_array(int param_1);

#endif /* K10D_CAPTURE_SESSION_MGR_H */
