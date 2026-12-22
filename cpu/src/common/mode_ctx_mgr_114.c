#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_ctx_mgr_114.h"
#include "settings_ctx_mgr_104.h"
#include "service_menu_host.h"
#include "service_menu_mgr.h"
#include "event_flag_sync_ops.h"
#include "rtos_semaphore.h"
#include "rtos_event_flag.h"
#include "object_base.h"
#include "rtos_task.h"
#include "rtos_alarm.h"
#include "rtos_mailbox.h"
#include "script_runner_mgr.h"
#include "script_runner_task.h"
#include "shooting_mode_ctx_ops.h"
#include "event_node_ops_b.h"

/* @k10d FUN_1042fe0a @ 0x1042fe0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 114_mode_context_manager (address-natural: after read_field_at_offset_0x6c 0x1042fdfa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1042fe0a(int param_1)

{
  return *(uint32_t *)(param_1 + 0x58);
}

/* @k10d FUN_1042fe12 @ 0x1042fe12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 114_mode_context_manager (address-natural: after read_field_at_offset_0x6c 0x1042fdfa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1042fe12(int param_1)

{
  return *(uint32_t *)(param_1 + 0xa4);
}

/* @k10d app_mode_activate @ 0x1042feb6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_or_init_mode_object)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a mode-specific object and lazily initializes its field at offset 0x14 if
 *   null.
 * summary:
 *   Calls read_struct_field_by_index_1042fe92 to obtain an object pointer based on param_1
 *   and param_2. If the object exists and its field at offset 0x14 is zero, it calls
 *   app_screen_factory_by_mode with a value from param_1+0xcc and param_2 to initialize
 *   that field. Returns the value stored in the field at offset 0x14.
 * @end */

int app_mode_activate(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  iVar2 = 0;
  if ((iVar1 != 0) && (iVar2 = *(int *)(iVar1 + 0x14), iVar2 == 0)) {
    iVar2 = (uintptr_t)(app_screen_factory_by_mode(*(uint32_t *)(param_1 + 0xcc),param_2,1));
    *(int *)(iVar1 + 0x14) = iVar2;
  }
  return iVar2;
}

/* @k10d call_and_forward_result @ 0x1043015c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls app_mode_activate and forwards its return value as the second argument to
 *   set_field_if_zero_1043018c.
 * summary:
 *   This function takes three parameters, calls app_mode_activate (which is noted in the
 *   brief as 'app_mode_activate' but is a tier-3 hypothesis), and passes the result along
 *   with param_1 and param_3 to set_field_if_zero_1043018c. It acts as a simple wrapper or
 *   dispatcher that chains these two calls together. No other side effects or global state
 *   modifications are visible in the pseudocode.
 * @end */

void call_and_forward_result(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = app_mode_activate((int)(param_1)/* B-3: stock r4 = param_1 */, param_2);
  set_field_if_zero_1043018c(param_1,uVar1,param_3);
  return;
}

/* @k10d call_helper_if_gate_passes @ 0x1042fd8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Checks a gate condition via app_mode_activate and conditionally invokes
 *   svc_menu_host_check_konami with a pointer from svc_menu_mgr_get_instance.
 * summary:
 *   The function first calls app_mode_activate with param_1 and the constant 3. If the
 *   result is non-zero, it retrieves a pointer from svc_menu_mgr_get_instance, dereferences the
 *   second word of that structure, and passes it along with param_2 to
 *   svc_menu_host_check_konami. The return value of svc_menu_host_check_konami is
 *   returned, or 0 if the initial check fails. The specific roles of the callees are
 *   unknown, so the behavior is described mechanically.
 * @end */

uint32_t call_helper_if_gate_passes(uint32_t param_1,void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = app_mode_activate(param_1,3);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = (int)(uintptr_t)svc_menu_mgr_get_instance();
    uVar2 = svc_menu_host_check_konami((ServiceMenuHost *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),param_2);
  }
  return uVar2;
}

/* @k10d call_helper_with_param_and_result @ 0x10430116
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_cached_value and passes its return value along with param_1 to
 *   get_flag_from_struct_offset.
 * summary:
 *   This function acts as a thin wrapper. It invokes get_or_init_cached_value to obtain a
 *   value, then immediately calls get_flag_from_struct_offset, providing the original
 *   parameter and the result from the first call as arguments. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

void call_helper_with_param_and_result(uint32_t param_1, uint32_t param_x1)

{
  uint32_t uVar1;
  
  uVar1 = get_or_init_cached_value((int)(param_1)/* B-3: stock r4 = param_1 */, param_x1);
  get_flag_from_struct_offset(param_1,uVar1);
  return;
}

/* @k10d call_two_helpers_and_free_results @ 0x104301ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions and conditionally calls a cleanup routine on their non-
 *   zero return values.
 * summary:
 *   The function calls app_mode_activate and get_or_init_cached_value (passing param_1 and
 *   param_3). If either returns a non-zero value, it calls
 *   efs_call_helper_with_offset_and_flag_104279d4 with the return value plus 8. The specific
 *   roles of the callees are unknown, so the behavior is described mechanically as a
 *   sequence of calls with conditional cleanup.
 * @end */

void call_two_helpers_and_free_results(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = app_mode_activate((uint32_t)param_1, (uint32_t)param_2);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = get_or_init_cached_value(param_1,param_3);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  return;
}

/* @k10d call_two_helpers_and_return_10430102 @ 0x10430102
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls app_mode_activate, passes its result and param_1 to get_flag_from_struct_offset,
 *   and returns that result.
 * summary:
 *   A thin wrapper that invokes app_mode_activate with no arguments, then calls
 *   get_flag_from_struct_offset with param_1 and the first function's return value,
 *   returning the second call's result. No other side effects are visible in the
 *   pseudocode. The caller is process_mode_transition_event_1042f7f0.
 * @end */

uint32_t call_two_helpers_and_return_10430102(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = app_mode_activate((int)(param_1)/* B-3: stock r4 = param_1 */, param_2);
  uVar1 = get_flag_from_struct_offset(param_1,uVar1);
  return uVar1;
}

/* @k10d check_field_not_equal_four @ 0x1042f9e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if the value at offset 0x20 of the object is not equal to 4.
 * summary:
 *   The function calls wait_sem_obj with the address of the field at offset 0x20 within the
 *   object pointed to by param_1. It compares the returned integer value against 4 and
 *   returns a boolean indicating whether they are different. The specific role of the field
 *   or the callee is not determinable from the provided information.
 * @end */

bool check_field_not_equal_four(int param_1)

{
  int iVar1;
  
  iVar1 = rtos_semaphore_query_count((RtosSemaphore *)(void *)(uintptr_t)((int *)(param_1 + 0x20)));
  return iVar1 != 4;
}

/* @k10d cls_1059f088_delete @ 0x1043032e
 * name: verified (structural evidence: stores vtable 0x1059f088 to *this; heap_free(this) under (param_2 & 1))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059f088 (vtable 0x1059f088): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059f088 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x10430340) overlaps instruction at (ram,0x1043033e)
    */

void cls_1059f088_delete(cls_1059f088 *param_1, uint param_2)

{
  if (param_1 != (cls_1059f088 *)0x0) {
    param_1->field_0x0 = 0x1059f088/*ROM*/;
    param_1->field_0x4 = 0x1059f0e8/*ROM*/;
    param_1->field_0x18 = 0x1059f108/*ROM*/;
    param_1->field_0x1c = 0x1059f120/*ROM*/;
    param_1->field_0x20 = 0x1059f140/*ROM*/;
    param_1->field_0x28 = 0x1059f158/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x90)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x84)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x7c)), 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x74)), 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)(uintptr_t)(((char *)param_1 + 0x6c)), 2);
    rtos_mailbox_delete((RtosMailbox *)((char *)param_1 + 0x64),2);
    cls_1059e298_delete((cls_1059e298 *)((char *)param_1 + 0x44), 2);
    rtos_alarm_delete((RtosAlarm *)((char *)param_1 + 0x24),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    ui_event_iface_base_delete((UiEventIfaceBase *)(void *)(&param_1->base_1059e490), 0);
    rtos_task_delete((RtosTask *)((char *)param_1 + 0x8),0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    reset_vtable_and_free_if_owned_10426e76(&param_1->base_1059e100,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_1059f088_new @ 0x104301ec
 * name: verified (structural evidence: heap_alloc(0xa8) when NULL; stores vtable 0x1059f088; returns param_1)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059f088 (vtable 0x1059f088, 0xa8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xa8) when NULL; stores vtable 0x1059f088; returns param_1
 * @end */

uint32_t * cls_1059f088_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xa8), param_1 != (uint32_t *)0x0)) {
    cls_1059e100_new(param_1);
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(param_1 + 1)));
    rtos_task_new((RtosTask *)(param_1 + 2));
    ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)(param_1 + 7)));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 8));
    rtos_alarm_new((RtosAlarm *)(param_1 + 9));
    *param_1 = 0x1059f088/*ROM*/;
    param_1[1] = 0x1059f0e8/*ROM*/;
    param_1[6] = 0x1059f108/*ROM*/;
    param_1[7] = 0x1059f120/*ROM*/;
    param_1[8] = 0x1059f140/*ROM*/;
    param_1[10] = 0x1059f158/*ROM*/;
    *(uint8_t *)(param_1 + 0xb) = 0;
    *(uint8_t *)((int)param_1 + 0x2d) = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    *(uint8_t *)(param_1 + 0x10) = 0;
    *(uint8_t *)((int)param_1 + 0x41) = 1;
    cls_1059e298_new((cls_1059e298 *)(param_1 + 0x11));
    rtos_mailbox_new((RtosMailbox *)(param_1 + 0x19));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x1b)));
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x1d)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x1f)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x21)));
    *(uint8_t *)(param_1 + 0x23) = 0;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)(param_1 + 0x24)));
    param_1[0x26] = 0;
    *(uint8_t *)(param_1 + 0x27) = 0;
    *(uint8_t *)((int)param_1 + 0x9d) = 0;
    *(uint8_t *)((int)param_1 + 0x9e) = 0;
    param_1[0x28] = 0;
    *(uint8_t *)(param_1 + 0x29) = 0;
  }
  return param_1;
}

/* @k10d forward_params_with_helper_result @ 0x10430174
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper to get a value and forwards it with the first and third arguments to
 *   another function.
 * summary:
 *   The function takes three parameters. It calls get_or_init_cached_value to obtain a
 *   value, then passes param_1, the result from get_or_init_cached_value, and param_3 to
 *   set_field_if_zero_1043018c. It does not return a value.
 * @end */

void forward_params_with_helper_result(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = get_or_init_cached_value((int)(param_1)/* B-3: stock r4 = param_1 */, param_2);
  set_field_if_zero_1043018c(param_1,uVar1,param_3);
  return;
}

/* @k10d get_byte_at_offset_c @ 0x1042ff58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

uint8_t get_byte_at_offset_c(int param_1,int param_2)

{
  int iVar1;
  uint8_t uVar2;
  
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint8_t *)(iVar1 + 0xc);
  }
  return uVar2;
}

/* @k10d get_field_at_offset_eight @ 0x1042ff44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_struct_field_by_index_1042fe92 and returns the 4-byte value at offset 8 of
 *   the returned pointer, or 0 if the call returns 0.
 * summary:
 *   The function invokes read_struct_field_by_index_1042fe92 with two integer arguments. If
 *   the callee returns 0, this function returns 0. Otherwise, it dereferences the pointer
 *   at offset 8 and returns that value. The specific role of
 *   read_struct_field_by_index_1042fe92 and the data structure it returns are unknown, so
 *   the semantic meaning of the field at offset 8 cannot be determined.
 * @end */

uint32_t get_field_at_offset_eight(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(iVar1 + 8);
  }
  return uVar2;
}

/* @k10d get_field_at_offset_four_1042ff1c @ 0x1042ff1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_struct_field_by_index_1042fe92 and returns the 32-bit value at offset 4 of
 *   the returned pointer, or 0 if the call returns 0.
 * summary:
 *   The function invokes read_struct_field_by_index_1042fe92 with two integer parameters.
 *   If the callee returns 0, this function returns 0. Otherwise, it dereferences the
 *   returned pointer plus 4 and returns that 32-bit value. The specific role of
 *   read_struct_field_by_index_1042fe92 and the data structure it returns are not provided,
 *   so the semantic meaning of the field at offset 4 cannot be determined.
 * @end */

uint32_t get_field_at_offset_four_1042ff1c(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(iVar1 + 4);
  }
  return uVar2;
}

/* @k10d get_field_at_offset_four_1042ff30 @ 0x1042ff30
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls a lookup function and returns the 4-byte value at offset 4 of the returned
 *   pointer, or 0 if the lookup fails.
 * summary:
 *   Invokes read_struct_field_by_index_1042fea4 with the two input parameters. If that call
 *   returns 0, this function returns 0. Otherwise it dereferences the returned pointer plus
 *   4 and returns that word. No other side effects are visible in the pseudocode.
 * @end */

uint32_t get_field_at_offset_four_1042ff30(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(iVar1 + 4);
  }
  return uVar2;
}

/* @k10d get_flag_from_struct_offset @ 0x1043012a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 or a value from a helper if param_2 is non-zero and a check on param_2+8
 *   passes.
 * summary:
 *   The function defaults the return value to 1. If param_2 is non-zero, it calls
 *   efs_check_flag_at_offset_eight with param_2+8. If that call returns non-zero, it calls
 *   efs_call_two_helpers_and_return_10427b54 with param_2+8 and returns that result. Otherwise,
 *   it returns 1. The specific role of the helpers and the struct at param_2+8 is unknown.
 * @end */

uint32_t get_flag_from_struct_offset(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 1;
  if (param_2 != 0) {
    iVar1 = efs_check_flag_at_offset_eight(param_2 + 8);
    if (iVar1 != 0) {
      uVar2 = efs_call_two_helpers_and_return_10427b54(param_2 + 8,0);
    }
  }
  return uVar2;
}

/* @k10d get_or_init_cached_value @ 0x1042feea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a cached value from an object, initializing it via a helper if the cache slot
 *   is empty.
 * summary:
 *   Calls read_struct_field_by_index_1042fea4 to obtain a pointer to an object. If the
 *   object exists and the field at offset 0x14 is zero, it calls app_screen_create_all with
 *   parameters derived from param_1 and param_2 to compute a value, stores it in that
 *   field, and returns it. Otherwise, it returns the existing value from offset 0x14.
 * @end */

int get_or_init_cached_value(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  iVar2 = 0;
  if ((iVar1 != 0) && (iVar2 = *(int *)(iVar1 + 0x14), iVar2 == 0)) {
    iVar2 = app_screen_create_all(*(uint32_t *)(param_1 + 0xcc),param_2);
    *(int *)(iVar1 + 0x14) = iVar2;
  }
  return iVar2;
}

/* @k10d get_value_if_flag_set_1042fdbe @ 0x1042fdbe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns a value from a global struct if a check on param_1 passes, otherwise returns 0.
 * summary:
 *   Calls get_or_init_cached_value with param_1 and constant 2. If the result is non-zero,
 *   it retrieves a pointer via get_or_init_singleton_object_104b50ec, dereferences the
 *   second field (offset +4), and passes it to call_subroutine_with_offset_0x60. Returns
 *   the result of call_subroutine_with_offset_0x60 or 0 if the initial check failed.
 * @end */

uint32_t get_value_if_flag_set_1042fdbe(uint32_t param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = get_or_init_cached_value(param_1,2);
  uVar2 = 0;
  if (iVar1 != 0) {
    ScriptRunnerMgr *mgr = script_runner_mgr_get_instance();
    uVar2 = script_runner_task_has_script(mgr->task);
  }
  return uVar2;
}

/* @k10d invoke_virtual_on_nine_objects @ 0x1042fb0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_on_nine_objects(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = app_mode_activate(param_1,0);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = app_mode_activate(param_1,1);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = app_mode_activate(param_1,2);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = app_mode_activate(param_1,3);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = app_mode_activate(param_1,4);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = get_or_init_cached_value(param_1,0);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = get_or_init_cached_value(param_1,1);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = get_or_init_cached_value(param_1,2);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  iVar1 = get_or_init_cached_value(param_1,3);
  if (iVar1 != 0) {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].fn)
                      ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[2].adj + iVar1 + 4);
    if (iVar2 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                ((int)((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1 + 4,param_2,param_3);
    }
  }
  return 1;
}

/* @k10d modset_dumper_menu_gate @ 0x1042fd5e
 * name: verified (structural evidence: decomp + d314 trace: the dumper-item visibility gate (was call_handler_if_gate_passes))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Display gate for the MODSET service/dumper menu item: activates rear MENU screen mode 3
 *   (app_mode_activate), then calls svc_menu_host_check_modset to set the show-flag
 *   (param_2) from MODSET.TXT existence.
 * summary:
 *   VERIFIED: decomp + d314 trace: the dumper-item visibility gate (was
 *   call_handler_if_gate_passes)
 * @end */

uint32_t modset_dumper_menu_gate(uint32_t param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = app_mode_activate(param_1,3);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = (int)(uintptr_t)svc_menu_mgr_get_instance();
    uVar2 = svc_menu_host_check_modset((ServiceMenuHost *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),param_2);
  }
  return uVar2;
}

/* @k10d process_mode_transition_event_1042f7f0 @ 0x1042f7f0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Handles a state change event by updating internal counters and dispatching virtual
 *   commands to a companion object.
 * summary:
 *   The function acquires a semaphore, reads several state values from param_1 and param_2,
 *   and compares them to determine if a transition occurred. It dispatches virtual calls
 *   (slot 2) to an object pointed to by param_2[10] with specific command codes
 *   (0x2000000-0x2000002) and parameters. It calls multiple helper functions (FUN_10430xxx)
 *   to update state, likely related to camera mode or exposure settings, before releasing
 *   the semaphore.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_mode_transition_event_1042f7f0(int param_1,int *param_2)

{
  uint8_t uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint32_t uVar9;
  uint32_t uVar10;
  int iVar11;
  uint32_t uVar12;
  uint32_t uVar13;
  int iVar14;
  int *piVar15;
  bool bVar16;
  
  iVar8 = read_field_at_offset_0x44((int)(param_1)/* B-3: stock r4 = param_1 */);
  uVar9 = get_field_at_offset_four_1042ff1c(param_1,iVar8);
  uVar10 = get_field_at_offset_eight(param_1,iVar8);
  iVar11 = read_field_at_offset_0x90(param_1);
  uVar12 = get_field_at_offset_four_1042ff30(param_1,iVar11);
  uVar13 = get_byte_at_offset_c(param_1,iVar11);
  iVar3 = *param_2;
  iVar4 = param_2[1];
  iVar5 = param_2[5];
  iVar6 = param_2[6];
  iVar7 = param_2[2];
  uVar1 = *(uint8_t *)(param_2 + 8);
  piVar15 = (int *)param_2[10];
  iVar14 = call_two_helpers_and_return_10430102(param_1,iVar8);
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x28)), _DAT_105a2bf0/*ROM*/);
  if (iVar14 == 0) {
    (((vtbl_entry*)(*piVar15))[2].fn)((int)((vtbl_entry*)(*piVar15))[2].adj + (int)piVar15,0x2000000,2);
  }
  else {
    cVar2 = *(char *)(param_2 + 0xb);
    bVar16 = false;
    if (cVar2 == '\0') {
      if (iVar11 != iVar5) {
        call_helper_with_param_and_result(param_1,iVar11);
      }
    }
    else {
      call_helper_with_param_and_result(param_1,iVar11);
      (((vtbl_entry*)(*piVar15))[2].fn)((int)((vtbl_entry*)(*piVar15))[2].adj + (int)piVar15,0x2000002,0);
      iVar14 = (((vtbl_entry*)(*piVar15))[2].fn)
                         ((int)((vtbl_entry*)(*piVar15))[2].adj + (int)piVar15,0x2000001,param_2[0xc]);
      bVar16 = iVar14 != 0;
    }
    store_two_values_in_object(param_1,iVar3,iVar4,iVar7);
    store_params_at_offsets_10430084(param_1,iVar5,iVar6,uVar1);
    (((vtbl_entry*)(*piVar15))[2].fn)((int)((vtbl_entry*)(*piVar15))[2].adj + (int)piVar15,0x2000000,1);
    forward_params_with_helper_result(param_1,iVar5,iVar6);
    if ((iVar11 < 4) && (iVar5 != iVar11)) {
      store_params_at_offsets_10430014(param_1,iVar11,uVar12,uVar13);
    }
    store_three_fields_in_object(param_1,iVar5,iVar6,uVar1);
    call_and_forward_result(param_1,iVar3,iVar4);
    if ((iVar8 < 5) && (iVar3 != iVar8)) {
      store_two_values_in_struct(param_1,iVar8,uVar9,uVar10);
    }
    store_pair_into_struct_and_buffer(param_1,iVar3,iVar4,iVar7);
    if (cVar2 == '\0') {
      iVar3 = *piVar15;
    }
    else {
      iVar3 = *piVar15;
      if (!bVar16) {
        (((vtbl_entry*)(iVar3))[2].fn)((int)((vtbl_entry*)(iVar3))[2].adj + (int)piVar15,0x2000000,2);
        goto LAB_1042f9d4;
      }
    }
    (((vtbl_entry*)(iVar3))[2].fn)((int)((vtbl_entry*)(iVar3))[2].adj + (int)piVar15,0x2000000,3);
  }
LAB_1042f9d4:
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x28)));
  return;
}

/* @k10d read_field_at_offset_0x44 @ 0x1042fdea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_0x44(int param_1)

{
  return *(uint32_t *)(param_1 + 0x44);
}

/* @k10d read_field_at_offset_0x6c @ 0x1042fdfa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_0x6c(int param_1)

{
  return *(uint32_t *)(param_1 + 0x6c);
}

/* @k10d read_field_at_offset_0x90 @ 0x1042fdf2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

uint32_t read_field_at_offset_0x90(int param_1)

{
  return *(uint32_t *)(param_1 + 0x90);
}

/* @k10d read_struct_field_by_index_1042fe92 @ 0x1042fe92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit field at offset 0x30 plus index*4 from a structure, or 0 if index is
 *   5 or greater.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If the index is
 *   less than 5, it dereferences the memory location at base + 0x30 + index*4 and returns
 *   the 32-bit value. Otherwise, it returns 0. It acts as a bounds-checked accessor for an
 *   array of five 32-bit integers located at offset 0x30 within a structure.
 * @end */

uint32_t read_struct_field_by_index_1042fe92(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 5) {
    uVar1 = *(uint32_t *)(param_1 + 0x30 + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d read_struct_field_by_index_1042fea4 @ 0x1042fea4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value at offset 0x80 plus index*4 in a structure, or 0 if the index
 *   is out of range.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If the index is
 *   less than 4, it dereferences the memory location at base + 0x80 + index*4 and returns
 *   the 32-bit value. Otherwise, it returns 0. There are no callees, so the specific nature
 *   of the structure or the meaning of the fields cannot be determined from this code
 *   alone.
 * @end */

uint32_t read_struct_field_by_index_1042fea4(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 < 4) {
    uVar1 = *(uint32_t *)(param_1 + 0x80 + param_2 * 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d release_five_mode_objects @ 0x1042fa04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

void release_five_mode_objects(uint32_t param_1)

{
  int iVar1;
  
  iVar1 = app_mode_activate(param_1,0);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = app_mode_activate(param_1,1);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = app_mode_activate(param_1,2);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = app_mode_activate(param_1,3);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = app_mode_activate(param_1,4);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = get_or_init_cached_value(param_1,0);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = get_or_init_cached_value(param_1,1);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = get_or_init_cached_value(param_1,2);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  iVar1 = get_or_init_cached_value(param_1,3);
  if (iVar1 != 0) {
    efs_call_helper_with_offset_and_flag_104279d4(iVar1 + 8);
  }
  return;
}

/* @k10d release_object_and_signal_semaphore @ 0x104300bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

void release_object_and_signal_semaphore(cls_1059efac *param_1,int param_2)

{
  process_mode_transition_event_1042f7f0((int)(param_1)/* B-3: stock r4 = param_1 */,(int *)(uint32_t)param_2);
  if (param_2 != 0) {
    *(uint32_t *)(param_2 + 0x24) = 0x1059ef9c/*ROM*/;
    if (param_2 != 0) {
      *(uint32_t *)(param_2 + 0x10) = 0x1059ef9c/*ROM*/;
    }
    heap_free((void *)(param_2));
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((void *)&param_1->field_0x20));
  return;
}

/* @k10d set_field_if_zero_1043018c @ 0x1043018c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 8 is zero and writes param_3 to it if so.
 * summary:
 *   Takes a pointer (param_2) and a value (param_3). If the pointer is non-null, it reads
 *   the integer at offset 8 via efs_check_flag_at_offset_eight. If that value is 0, it writes
 *   param_3 to that same location via efs_call_two_unnamed_helpers_10427a84. This acts as a
 *   conditional initialization or default-setting routine for a specific struct member.
 * @end */

void set_field_if_zero_1043018c(uint32_t param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  
  if (param_2 != 0) {
    iVar1 = efs_check_flag_at_offset_eight(param_2 + 8);
    if (iVar1 == 0) {
      efs_call_two_unnamed_helpers_10427a84(param_2 + 8,param_3);
    }
  }
  return;
}

/* @k10d store_pair_into_struct_and_buffer @ 0x1042ff6c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Writes two 32-bit values into a struct at offsets 0x48/0x4c and into a buffer obtained
 *   via a helper.
 * summary:
 *   The function stores param_2 at offset 0x44 of the object pointed to by param_1. It then
 *   calls read_struct_field_by_index_1042fe92 twice with (param_1, param_2) to obtain
 *   pointers, writing param_3 and param_4 at offsets +4 and +8 of those returned pointers
 *   respectively. Finally, it stores param_3 and param_4 at offsets 0x48 and 0x4c of the
 *   original object. The role of read_struct_field_by_index_1042fe92 is unknown, so the
 *   specific subsystem (e.g., exposure, AF) cannot be determined.
 * @end */

void store_pair_into_struct_and_buffer(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0x44) = param_2;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 8) = param_4;
  *(uint32_t *)(param_1 + 0x48) = param_3;
  *(uint32_t *)(param_1 + 0x4c) = param_4;
  return;
}

/* @k10d store_params_at_offsets_10430014 @ 0x10430014
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Stores three parameters into an object at fixed offsets and via a helper lookup.
 * summary:
 *   Writes param_2 to offset 0xb8, param_3 to 0xbc, and param_4 to 0xc4 of the object
 *   pointed to by param_1. It also calls read_struct_field_by_index_1042fea4 twice with
 *   param_1 and param_2, using the returned pointers to write param_3 at offset 4 and
 *   param_4 at offset 0xc of those returned structures. The function appears to initialize
 *   or update a configuration structure with multiple fields.
 * @end */

void store_params_at_offsets_10430014(int param_1,int param_2,uint32_t param_3,uint8_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0xb8) = param_2;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint8_t *)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(param_1 + 0xbc) = param_3;
  *(uint8_t *)(param_1 + 0xc4) = param_4;
  return;
}

/* @k10d store_params_at_offsets_10430084 @ 0x10430084
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Stores three parameters into an object at fixed offsets and via a helper lookup.
 * summary:
 *   Writes param_2 to offset 0xa4, param_3 to 0xa8, and param_4 to 0xb0 of the object
 *   pointed to by param_1. It also calls read_struct_field_by_index_1042fea4 twice with
 *   param_1 and param_2, using the returned pointer to write param_3 at offset +4 and
 *   param_4 at offset +0xc. The role of read_struct_field_by_index_1042fea4 is unknown, but
 *   it appears to return a pointer to a related structure or field.
 * @end */

void store_params_at_offsets_10430084(int param_1,int param_2,uint32_t param_3,uint8_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0xa4) = param_2;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint8_t *)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(param_1 + 0xa8) = param_3;
  *(uint8_t *)(param_1 + 0xb0) = param_4;
  return;
}

/* @k10d store_three_fields_in_object @ 0x1042ffa4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Writes three parameters into an object at fixed offsets and via a helper accessor.
 * summary:
 *   Stores param_2 at offset 0x90, param_3 at 0x94, and param_4 at 0x9c of the object
 *   pointed to by param_1. It also calls read_struct_field_by_index_1042fea4 twice with
 *   param_1 and param_2, writing param_3 to offset 4 and param_4 to offset 0xc of the
 *   returned pointer. The function appears to initialize or update a small struct with
 *   three fields.
 * @end */

void store_three_fields_in_object(int param_1,int param_2,uint32_t param_3,uint8_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0x90) = param_2;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fea4(param_1,param_2);
  *(uint8_t *)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(param_1 + 0x94) = param_3;
  *(uint8_t *)(param_1 + 0x9c) = param_4;
  return;
}

/* @k10d store_two_values_in_object @ 0x1043004c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Stores two 32-bit values into an object at offsets 0x5c and 0x60 and via a helper.
 * summary:
 *   Writes param_2 to offset 0x58 of the object pointed to by param_1. Calls
 *   read_struct_field_by_index_1042fe92 twice with param_1 and param_2, using the returned
 *   pointer to write param_3 at offset +4 and param_4 at offset +8. Also writes param_3 and
 *   param_4 directly to offsets 0x5c and 0x60 of the original object. The role of
 *   read_struct_field_by_index_1042fe92 is unknown, but it appears to return a pointer to a
 *   related structure or buffer.
 * @end */

void store_two_values_in_object(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0x58) = param_2;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 8) = param_4;
  *(uint32_t *)(param_1 + 0x5c) = param_3;
  *(uint32_t *)(param_1 + 0x60) = param_4;
  return;
}

/* @k10d store_two_values_in_struct @ 0x1042ffdc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * @end */

void store_two_values_in_struct(int param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  *(int *)(param_1 + 0x6c) = param_2;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 4) = param_3;
  iVar1 = read_struct_field_by_index_1042fe92(param_1,param_2);
  *(uint32_t *)(iVar1 + 8) = param_4;
  *(uint32_t *)(param_1 + 0x70) = param_3;
  *(uint32_t *)(param_1 + 0x74) = param_4;
  return;
}

/* @k10d wait_and_call_two_helpers @ 0x1042fac2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Waits on a semaphore at param_1+0x28, then calls two helpers and frees the result if
 *   non-zero.
 * summary:
 *   Acquires a semaphore object located at param_1+0x28 using twai_sem_obj with a timeout
 *   constant. If the wait succeeds, it calls read_field_at_offset_0x44(param_1) and passes
 *   the result to app_mode_activate(param_1, result). If app_mode_activate returns a non-
 *   zero value, it calls efs_invoke_virtual_slots_3_and_4 on that value plus 8. Finally, it
 *   signals the semaphore with sig_sem_obj and returns the original wait status.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int wait_and_call_two_helpers(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  iVar1 = rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x28)), (int)(_DAT_105a2bf4/*ROM*/));
  if (iVar1 != 0) {
    uVar2 = read_field_at_offset_0x44(param_1);
    iVar3 = app_mode_activate(param_1,uVar2);
    if (iVar3 != 0) {
      efs_invoke_virtual_slots_3_and_4(iVar3 + 8);
    }
    rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x28)));
  }
  return iVar1;
}
