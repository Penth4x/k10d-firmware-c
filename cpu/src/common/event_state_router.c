/*
 * #217 EventStateRouter (20 mode/event state router helpers from 124_/113_): clean Phase-A consolidation
 * Consolidated from 124_ui_state_router, 113_screen_element_registry (20 functions).
 * VA range: 0x1042f67c..0x10435436.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "event_state_router.h"
#include "rtos_semaphore.h"
#include "rtos_msg_task.h"
#include "mode_state_ops.h"
#include "camera_settings_store.h"
#include "nv_settings_record_helpers.h"
#include "display_sync_init_125.h"
#include "media_drive_mgr.h"
#include "rtos_mutex.h"
#include "cpucom_status_ctx.h"
#include "rtos_event_flag.h"
#include "service_registry.h"
#include "mode_event_ops.h"
#include "imaging_ctx_ops.h"
#include "event_node_ops_b.h"

/* @k10d link_first_entry_in_list @ 0x1042f67c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 113_screen_element_registry (unit names are model-proposed)
 * @end */

bool link_first_entry_in_list(void *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  
  iVar1 = *param_2;
  iVar2 = iVar1 * 4;
  bVar3 = *(int *)((int)param_1 + iVar2 + 0x30) == 0;
  if (bVar3) {
    *(int **)((int)param_1 + iVar2 + 0x30) = param_2;
    write_field_at_index(*(void **)((int)param_1 + 0xcc),iVar1,param_2[5]);
  }
  return bVar3;
}

/* @k10d register_first_entry_in_slot @ 0x1042f6b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 113_screen_element_registry (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the first empty slot of a per-object array and calls a handler if
 *   it was empty.
 * summary:
 *   Reads an index from *param_2, computes an offset into a 0x80-byte region of param_1,
 *   and checks if the slot is NULL. If empty, it writes param_2 into the slot and calls
 *   write_field_at_offset_104e747c with a pointer from param_1+0xcc, the index, and
 *   param_2[5]. Returns true if the slot was previously empty.
 * @end */

bool register_first_entry_in_slot(void *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  
  iVar1 = *param_2;
  iVar2 = iVar1 * 4;
  bVar3 = *(int *)((int)param_1 + iVar2 + 0x80) == 0;
  if (bVar3) {
    *(int **)((int)param_1 + iVar2 + 0x80) = param_2;
    write_field_at_offset_104e747c(*(void **)((int)param_1 + 0xcc),iVar1,param_2[5]);
  }
  return bVar3;
}

/* @k10d alloc_and_init_event_node @ 0x1042f6e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 113_screen_element_registry (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int alloc_and_init_event_node(int param_1,uint32_t *param_2)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  uint32_t *puVar4;
  
  iVar1 = rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x20)), (int)(_DAT_105a2bf4/*ROM*/));
  if (iVar1 != 0) {
    puVar2 = (uint32_t *)heap_alloc((void *)0x34);
    if (puVar2 != (uint32_t *)0x0) {
      puVar3 = puVar2;
      puVar4 = puVar3;
      puVar4[4] = 0x1059ef9c/*ROM*/;
      *puVar4 = 0;
      puVar4[1] = 0;
      puVar4[2] = 0;
      *(uint8_t *)(puVar4 + 3) = 0;
      puVar3[9] = 0x1059ef9c/*ROM*/;
      puVar3[5] = 0;
      puVar3[6] = 0;
      puVar3[7] = 0;
      *(uint8_t *)(puVar3 + 8) = 0;
      puVar3[10] = 0;
      *(uint8_t *)(puVar3 + 0xb) = 0;
      puVar3[0xc] = 0;
      *puVar2 = *param_2;
      puVar2[1] = param_2[1];
      puVar2[2] = param_2[2];
      *(uint8_t *)(puVar2 + 3) = *(uint8_t *)(param_2 + 3);
      puVar2[5] = param_2[5];
      puVar2[6] = param_2[6];
      puVar2[7] = param_2[7];
      *(uint8_t *)(puVar2 + 8) = *(uint8_t *)(param_2 + 8);
      puVar2[10] = param_2[10];
      *(uint8_t *)(puVar2 + 0xb) = *(uint8_t *)(param_2 + 0xb);
      puVar2[0xc] = param_2[0xc];
      rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)puVar2, 0x2);
    }
  }
  return iVar1;
}

/* @k10d dispatch_param_two_recursive @ 0x10435094
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Selects a value based on param_2, calling get_setting_0x99_as_bool and recursing when
 *   param_2 is 3.
 * summary:
 *   The function branches on param_2. If param_2 is 1 it returns DAT_105bb610, if 2 it
 *   returns DAT_105bb614, and if 3 it calls get_setting_0x99_as_bool(param_1) and then
 *   recursively calls itself with that result as the new param_2. For any other value it
 *   returns 0. The caller is mso_set_field_at_offset_0x14_1043506a.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_param_two_recursive(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = _DAT_105bb610/*ROM*/;
  if (((param_2 != 1) && (uVar1 = _DAT_105bb614/*ROM*/, param_2 != 2)) && (uVar1 = 0, param_2 == 3)) {
    uVar1 = get_setting_0x99_as_bool(param_1);
    uVar1 = dispatch_param_two_recursive(param_1,uVar1);
  }
  return uVar1;
}

/* @k10d get_setting_0x99_as_bool @ 0x104350d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns setting 0x99 as a 1/2
 *   boolean-like value.
 * summary:
 *   Calls camera_settings_store_is_dirty on the object at param_1+0xc; if true, calls
 *   settings_refresh_working_copy to sync the working copy. Then reads setting ID 0x99 via
 *   setting_get. Returns 2 if the value is 2, otherwise returns 1. The specific meaning of
 *   setting 0x99 is not determinable from the provided context.
 * @end */

__attribute__((noinline, noipa)) uint32_t get_setting_0x99_as_bool(int param_1)

{
  bool bVar3;
  int iVar1;
  uint32_t uVar2;
  
  bVar3 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar3) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x99);
  uVar2 = 2;
  if (iVar1 != 2) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d initialize_object_field_with_value @ 0x10435112
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Initializes a field at offset 20 of an object and optionally sets it to a computed
 *   value.
 * summary:
 *   The function takes an object pointer (param_2) and initializes the field at offset 20
 *   (param_2 + 5) by calling store_value_to_pointer_1043554a with 1 and
 *   store_byte_at_offset_0xc_1043555a with 0. If param_3 is non-zero, it calls
 *   get_value_if_flag_one with param_1 and param_3, then stores the result in the same
 *   field via write_field_at_offset_four_1043554e. It always returns 1.
 * @end */

__attribute__((noinline, noipa)) uint32_t initialize_object_field_with_value(uint32_t param_1,uint32_t *param_2,int param_3)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  
  puVar2 = param_2 + 5;
  store_value_to_pointer_1043554a(puVar2,1);
  store_byte_at_offset_0xc_1043555a((int)puVar2,0);
  if (param_3 != 0) {
    uVar1 = get_value_if_flag_one(param_1,param_3);
    write_field_at_offset_four_1043554e((int)puVar2,uVar1);
  }
  return 1;
}

/* @k10d get_value_if_flag_one @ 0x10435142
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Returns the value of DAT_105bb618 if param_2 is 1, otherwise returns 0.
 * summary:
 *   The function checks if the second argument equals 1. If true, it loads and returns the
 *   32-bit value stored at DAT_105bb618. If false, it returns 0. The role of DAT_105bb618
 *   is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

__attribute__((noinline, noipa)) uint32_t get_value_if_flag_one(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 1) {
    uVar1 = _DAT_105bb618/*ROM*/;
  }
  return uVar1;
}

/* @k10d dispatch_mode_change_request_10435152 @ 0x10435152
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Validates a mode change parameter and dispatches it to a handler or state setter.
 * summary:
 *   The function takes a mode identifier in param_3 and routes it based on its value. For
 *   values 1, 2, and 3, it calls initialize_object_field_with_value with a mapped index.
 *   For 0 and other values, it queries check_setting_0x99_enabled and conditionally calls
 *   either initialize_object_field_with_value or mso_set_field_at_offset_0x14_1043506a. It
 *   always returns 1, indicating success or completion of the dispatch logic.
 * @end */

uint32_t dispatch_mode_change_request_10435152(uint32_t param_1,void *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 == 1) {
    iVar2 = 1;
  }
  else if (param_3 == 2) {
    iVar2 = 2;
  }
  else {
    if (param_3 == 3) {
      iVar2 = 1;
LAB_104351b0:
      initialize_object_field_with_value(param_1,param_2,iVar2);
      return 1;
    }
    if (param_3 == 0) {
      iVar1 = check_setting_0x99_enabled(param_1);
      iVar2 = 0;
      if (iVar1 != 0) goto LAB_104351b0;
    }
    else {
      iVar2 = check_setting_0x99_enabled(param_1);
      if (iVar2 != 0) {
        iVar2 = 1;
        goto LAB_104351b0;
      }
      iVar2 = 3;
    }
  }
  mso_set_field_at_offset_0x14_1043506a(param_1,(int)param_2,iVar2);
  return 1;
}

/* @k10d write_value_to_struct_offset_104351c2 @ 0x104351c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Writes a computed value to offset 0x14 of a structure, optionally after calling a
 *   helper.
 * summary:
 *   The function first calls store_value_to_pointer_1043554a with the address of the field
 *   at offset 0x14 and the constant 2. If param_3 is non-zero, it calls
 *   return_zero_stub_104351ec with param_1 and param_3, then writes the result to the same
 *   field via write_field_at_offset_four_1043554e. It always returns 1. The specific role
 *   of the structure and the helper functions is not determinable from the provided
 *   context.
 * @end */

uint32_t write_value_to_struct_offset_104351c2(uint32_t param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  store_value_to_pointer_1043554a((uint32_t *)((int)param_2 + 0x14),(uint32_t)(2));
  if (param_3 != 0) {
    uVar1 = return_zero_stub_104351ec(param_1,param_3);
    write_field_at_offset_four_1043554e((int)param_2 + 0x14,uVar1);
  }
  return 1;
}

/* @k10d return_zero_stub_104351ec @ 0x104351ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t return_zero_stub_104351ec(uint32_t param_x0, uint32_t param_x1)

{
  return 0;
}

/* @k10d set_flag_and_call_helper_104351f0 @ 0x104351f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */

void set_flag_and_call_helper_104351f0(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (param_2 == 0) {
    uVar1 = 2;
  }
  *(uint32_t *)((int)param_1 + 0x40) = uVar1;
  media_drive_mgr_dispatch_cmd1((MediaDriveMgr *)(uintptr_t)(*(int **)((int)param_1 + 0x5c)),param_2,2);
  return;
}

/* @k10d write_field_at_offset_0x5c @ 0x10435210
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at param_1+0x5c to media_drive_mgr_dispatch_cmd2 along with
 *   param_2 and a constant 2.
 * summary:
 *   The function dereferences the integer pointer located at offset 0x5c within the
 *   structure pointed to by param_1. It passes this dereferenced value, param_2, and the
 *   constant 2 as arguments to the callee media_drive_mgr_dispatch_cmd2. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

void write_field_at_offset_0x5c(int param_1,int param_2)

{
  media_drive_mgr_dispatch_cmd2((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),param_2,2);
  return;
}

/* @k10d set_flag_and_call_helper_10435224 @ 0x10435224
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */

void set_flag_and_call_helper_10435224(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (param_2 == 0) {
    uVar1 = 2;
  }
  *(uint32_t *)(param_1 + 0x40) = uVar1;
  media_drive_mgr_dispatch_cmd34((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),param_2,2);
  return;
}

/* @k10d call_helper_with_offset_5c_10435244 @ 0x10435244
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x5c of the input object and passes it to a helper with
 *   argument 2.
 * summary:
 *   The function dereferences the input parameter at offset 0x5c and passes that value
 *   along with the constant 2 to media_drive_mgr_check_slots_ready. It returns the result of that call
 *   directly. The specific role of the object or the helper is not determinable from the
 *   provided pseudocode and unknown callee name.
 * @end */

uint32_t call_helper_with_offset_5c_10435244(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = media_drive_mgr_check_slots_ready((MediaDriveMgr *)(uintptr_t)(*(uint32_t *)(param_1 + 0x5c)),2);
  return uVar1;
}

/* @k10d check_object_state_and_invoke_slot @ 0x10435258
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Checks a state via a callee and, if zero, invokes virtual slot 2 of an object with
 *   argument 0xc, returning 1 on success.
 * summary:
 *   The function first calls read_byte_at_offset_0x15 with param_1. If that returns 0 and
 *   param_2 is non-null, it performs a virtual call to slot 2 (offset 0x14) of the object
 *   pointed to by param_2, passing 0xc as the argument. It returns 1 if the virtual call
 *   succeeds (non-zero), otherwise 0. The specific subsystem is not identifiable from the
 *   provided context.
 * @end */

uint32_t check_object_state_and_invoke_slot(uint32_t param_1,int *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (param_2 != (int *)0x0) {
    iVar2 = read_byte_at_offset_0x15(param_1);
    uVar1 = 0;
    if ((iVar2 == 0) &&
       (iVar2 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0xc),
       iVar2 != 0)) {
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d query_object_state_and_set_flag @ 0x1043529a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */

uint32_t query_object_state_and_set_flag(int param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_2 != (int *)0x0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
    iVar1 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,5);
    if (iVar1 == 0) {
      iVar1 = (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,5);
      if (iVar1 != 0) {
        *(uint32_t *)(param_1 + 0x44) = 1;
        uVar2 = 1;
      }
    }
    else {
      *(uint32_t *)(param_1 + 0x44) = 2;
      uVar2 = 1;
    }
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
  }
  return uVar2;
}

/* @k10d clear_pointer_at_offset_0x44 @ 0x1043530a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Reads and clears a pointer at offset 0x44 of a struct, optionally calling two helpers
 *   on the pointer at offset 0x48.
 * summary:
 *   The function takes a struct pointer (param_1) and a flag (param_2). It always reads the
 *   32-bit value at offset 0x44 and returns it. If param_2 is non-zero, it first calls
 *   call_kernel_with_short_id on the pointer at offset 0x48, then clears the value at
 *   offset 0x44 to 0, and finally calls check_kernel_call_success_10459d88 on the pointer
 *   at offset 0x48. The callees are not named, so their specific roles are unknown, but the
 *   pattern suggests a conditional cleanup or release operation associated with the object
 *   at offset 0x48.
 * @end */

uint32_t clear_pointer_at_offset_0x44(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(param_1 + 0x44);
  }
  else {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
    uVar1 = *(uint32_t *)(param_1 + 0x44);
    *(uint32_t *)(param_1 + 0x44) = 0;
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x48)));
  }
  return uVar1;
}

/* @k10d set_two_flags_on_object_10435344 @ 0x10435344
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 124_ui_state_router (unit names are model-proposed)
 * @end */

void set_two_flags_on_object_10435344(int param_1,int param_2,int param_3)

{
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0x11,param_3 != 0);
  cpucom_status_ctx_set_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))), 0xf,param_2 != 0);
  return;
}

/* @k10d dispatch_event_with_timeout_10435380 @ 0x10435380
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Selects a status code based on param_2, sends it via imaging_ctx_store_value_and_set_flag,
 *   and waits for a flag with a timeout.
 * summary:
 *   The function branches on param_2 to determine a status value (1, 2, 7, or 0), calling
 *   0x10433ce8 if param_2 is 2. It then calls eventflag_clr_flg on a pointer derived from
 *   param_1, followed by imaging_ctx_store_value_and_set_flag which likely sends a message or
 *   command. If imaging_ctx_store_value_and_set_flag succeeds and param_3 is positive, it
 *   calls check_kernel_call_success_10459fea and waits on a flag object (twai_flg_obj) with
 *   a timeout. Finally, it resets the status to 0 via imaging_ctx_store_value_and_set_flag and
 *   clears the flag if the wait succeeded.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_with_timeout_10435380(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  if (param_2 == 1) {
    uVar2 = 1;
  }
  else if (param_2 == 2) {
    iVar1 = read_byte_at_offset_0x14(param_1);
    if (iVar1 == 0) {
      uVar2 = 2;
    }
    else {
      uVar2 = 7;
    }
  }
  else {
    uVar2 = 0;
  }
  puVar3 = (uint32_t *)(param_1 + 0x38);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
  iVar1 = imaging_ctx_store_value_and_set_flag((int)(*(uint32_t *)(param_1 + 0x60)),(char *)(param_1 + 4),(int)(uVar2));
  if ((iVar1 != 0) && (rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar3), 0x40, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/), 0 < param_3)) {
    check_kernel_call_success_10459fea(param_3);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar3), 0x40);
    iVar1 = imaging_ctx_store_value_and_set_flag((int)(*(uint32_t *)(param_1 + 0x60)),(char *)(param_1 + 4),(int)(0));
    if (iVar1 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(puVar3), 0x40, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    }
  }
  return;
}

/* @k10d invoke_virtual_method_with_zero @ 0x10435436
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 124_ui_state_router (unit names are model-proposed)
 * purpose:
 *   Obtains an object, allocates a 0xb8-byte block, and calls a virtual method on it with
 *   argument 0.
 * summary:
 *   Calls get_or_init_sram_buffer_104277bc to get a base pointer, then passes it and size
 *   0xb8 to read_table_entry_field to obtain a derived object pointer. It then performs a
 *   virtual function call on that object, using the vtable offset 0x7c and a this-
 *   adjustment from offset 0x78, passing 0 as the sole argument. The specific subsystem is
 *   not identifiable from the provided callees.
 * @end */

void invoke_virtual_method_with_zero(uint32_t param_x0)

{
  void *pvVar1;
  int iVar2;
  
  pvVar1 = (void *)service_registry_get_instance();
  iVar2 = service_registry_lookup(pvVar1,0xb8);
  (((vtbl_entry*)(*(int *)(iVar2 + 4)))[15].fn)(iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 4)))[15].adj,0);
  return;
}

