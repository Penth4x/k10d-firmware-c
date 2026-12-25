/*
 * SettingsCoreOpsF (68 core settings helpers from 167_, VA 0x1047a61a..0x1047bc36)
 * Consolidated from 167_settings_manager (68 functions).
 * VA range: 0x1047a61a..0x1047bc36.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_core_ops_f.h"
#include "rtos_heap_pool.h"
#include "runtime_list_ops.h"
#include "storage_subsystem.h"
#include "sdfs_locked.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"
#include "dcf_req_handler.h"
#include "fat_dev_ctx.h"
#include "fat_drive_desc.h"
#include "imaging_ctx_ops.h"
#include "rtos_task.h"
#include "exif_subsystem_facade.h"
#include "settings_mgr_168.h"
#include "settings_handle_mgr.h"
#include "capture_state_mgr_276.h"
#include "mode_state_ctrl_107.h"
#include "settings_core_ops_a.h"
#include "settings_core_ops_d.h"
#include "dcf_settings_proxy.h"
#include "fat_geom_req.h"
#include "calendar_date.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"
#include "settings_core_ops_e.h"

/* @k10d invoke_callback_at_offset_4 @ 0x1047a61a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls the function pointer stored at offset 4 of the object passed in param_1 and
 *   returns 1.
 * summary:
 *   The function dereferences the pointer at param_1 + 4 and executes it as a code pointer.
 *   It unconditionally returns 1 after the call. No other side effects or memory writes are
 *   visible in the pseudocode.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_callback_at_offset_4(int param_1, uint32_t param_x1)

{
  FUN_10478d98((int)(*(uint32_t *)(param_1 + 4)), (ushort *)(param_x1));
  return 1;
}

/* @k10d call_two_helpers_and_combine @ 0x1047a62e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from param_1, calls two helper functions with it, and passes their
 *   results to a third function.
 * summary:
 *   The function dereferences the field at offset 4 of the object in param_1. It passes
 *   this value to two separate functions at 0x10478e56 and 0x10478c52. The return values of
 *   these two calls, along with param_2, are then passed as arguments to a third function
 *   at 0x104df5cc. The final return value is the result of this third call.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_two_helpers_and_combine(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = FUN_10478e56((int)(*(uint32_t *)(param_1 + 4)));
  uVar2 = FUN_10478c52((int)(*(uint32_t *)(param_1 + 4)));
  uVar1 = FUN_104df5cc((int *)(param_2), (int)(uVar1), (int)(uVar2));
  return uVar1;
}

/* @k10d allocate_and_init_buffer_1047a664 @ 0x1047a664
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_and_init_buffer_1047a664(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = allocate_200k_heap_block();
  if (iVar1 != 0) {
    FUN_10478e4c((int)(*(uint32_t *)(param_1 + 4)), (uint32_t)(iVar1), (uint32_t)(0x32000));
    uVar2 = dispatch_state_based_on_flag_10478e08(*(uint32_t *)(param_1 + 4));
    release_heap_block_1047a6ec(param_1,(void *)iVar1);
  }
  return uVar2;
}

/* @k10d FUN_1047a6a2 @ 0x1047a6a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 167_settings_manager (address-natural: after allocate_and_init_buffer_1047a664 0x1047a664)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1047a6a2(uint32_t param_1,int param_2)

{
  return param_2 == 0;
}

/* @k10d call_helper_with_second_field_1047a6ac @ 0x1047a6ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 4 of the object pointed to by param_1 to a single
 *   callee.
 * summary:
 *   The function dereferences param_1, reads the 32-bit field at offset +4, and passes it
 *   as the sole argument to remove_list_entries_below_threshold. It performs no other
 *   operations and returns void. The role of the callee and the object layout are unknown.
 * @end */

void call_helper_with_second_field_1047a6ac(int param_1, uint32_t param_x1)
{
  remove_list_entries_below_threshold(*(uint32_t *)(param_1 + 4),(int *)(uint32_t)param_x1);
  return;
}

/* @k10d call_helper_with_second_field_1047a6be @ 0x1047a6be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 4 of the object pointed to by param_1 to
 *   remove_list_node_by_key.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset +4, and
 *   forwards it as the sole argument to remove_list_node_by_key. No other side effects or
 *   state changes are visible. The caller is create_and_configure_object_1047c484.
 * @end */

void call_helper_with_second_field_1047a6be(int param_1, uint32_t param_x1, uint32_t param_x2)
{
  remove_list_node_by_key(*(uint32_t *)(param_1 + 4),(uint32_t)param_x1,(int *)(uint32_t)param_x2);
  return;
}

/* @k10d allocate_200k_heap_block @ 0x1047a6d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t allocate_200k_heap_block(void)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,(void *)0x32000,0);
  return uVar2;
}

/* @k10d release_heap_block_1047a6ec @ 0x1047a6ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void release_heap_block_1047a6ec(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_2);
  return;
}

/* @k10d alloc_zeroed_word_1047a70a @ 0x1047a70a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap block and zero-initializes it, or uses the provided pointer if
 *   non-NULL.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(4) to obtain a 4-byte block. In either case, if
 *   the resulting pointer is non-NULL, it writes 0 to the first word of the block. The
 *   function returns void, so the allocated pointer is not returned to the caller, though
 *   the caller (a virtual method slot) may rely on side effects or the input pointer.
 * @end */

__attribute__((noinline, noipa)) void alloc_zeroed_word_1047a70a(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
  }
  return;
}

/* @k10d free_heap_block_if_flagged_1047a726 @ 0x1047a726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void free_heap_block_if_flagged_1047a726(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d get_or_create_singleton_object_1047a73e @ 0x1047a73e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_or_create_singleton_object_1047a73e(void)

{
  if (iRam800487e8 == 0) {
    iRam800487e8 = 1;
    cls_105aa710_new((cls_105aa710 *)0x800487dc/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffb0/*SDRAM*/);
  }
  return 0x800487dc/*SDRAM*/;
}

/* @k10d init_object_with_two_members @ 0x1047a770
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t init_object_with_two_members(void *param_1)

{
  struct {
    uint32_t uStack_14;
    int iStack_10;
    uint32_t uStack_c;
  } _cfg_14;
  uint32_t uVar1;
  int iVar2;
  int *piVar3;
  uVar1 = (uint32_t)(cls_105aa5ec_new(0));
  *(uint32_t *)((int)param_1 + 8) = uVar1;
  uVar1 = (uint32_t)(cls_105aa6e8_new(0));
  *(uint32_t *)((int)param_1 + 4) = uVar1;
  alloc_two_word_pair_1047a414(&_cfg_14.uStack_14);
  iVar2 = storage_subsystem_get_instance();
  _cfg_14.uStack_14 = *(uint32_t *)(iVar2 + 0xc);
  iVar2 = storage_subsystem_get_instance();
  _cfg_14.iStack_10 = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(*(void **)(iVar2 + 0xc)), 0);
  piVar3 = *(int **)((int)param_1 + 8);
  iVar2 = *piVar3;
  (((vtbl_entry*)(iVar2))[2].fn)((int)piVar3 + (int)((vtbl_entry*)(iVar2))[2].adj,&_cfg_14.uStack_14);
  alloc_zeroed_word_1047a70a(&_cfg_14.uStack_c);
  _cfg_14.uStack_c = *(uint32_t *)((int)param_1 + 8);
  iVar2 = **(int **)((int)param_1 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)((int)param_1 + 4) + (int)((vtbl_entry*)(iVar2))[2].adj,&_cfg_14.uStack_c);
  free_heap_block_if_flagged_1047a726(&_cfg_14.uStack_c,2);
  free_if_flag_set_1047a434(&_cfg_14.uStack_14,2);
  return uVar1;
}

/* @k10d invoke_virtual_slot_3_on_two_members_1047a836 @ 0x1047a836
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_3_on_two_members_1047a836(cls_105aa710 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d release_two_child_objects_1047a872 @ 0x1047a872
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 3 on two child objects, then virtual slot 1 with argument 3 on
 *   both if non-null.
 * summary:
 *   The function reads two object pointers from offsets 0x8 and 0x4 of the input structure.
 *   For each, it calls virtual slot 3 (vtable offset 0x24) with a this-adjusted pointer. It
 *   then re-reads both pointers and, if non-null, calls virtual slot 1 (vtable offset 0xc)
 *   with argument 3. This pattern is consistent with releasing or detaching two child
 *   components from a parent object.
 * @end */

void release_two_child_objects_1047a872(cls_105aa710 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1->field_0x8;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x4;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d empty_virtual_slot5_1047a8da @ 0x1047a8da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Empty virtual method (slot 5) that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_105aa710, which derives from cls_1059e380. No callees are invoked and no memory is
 *   accessed, so no specific camera subsystem role can be inferred from the code alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t empty_virtual_slot5_1047a8da(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105aa710_new @ 0x1047a8dc
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105aa710; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa710 (vtable 0x105aa710, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105aa710; returns param_1
 * @end */

__attribute__((noinline, noipa)) cls_1059e380 * cls_105aa710_new(cls_105aa710 *param_1)

{
  if ((param_1 != (cls_105aa710 *)0x0) || (param_1 = (cls_105aa710 *)heap_alloc((void *)0xc), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uint32_t)((void *)0x105aa710/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uint32_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uint32_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105aa710_delete @ 0x1047a91a
 * name: verified (structural evidence: stores vtable 0x105aa710 to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa710 (vtable 0x105aa710): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa710 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105aa710_delete(cls_105aa710 *param_1,uint param_2)

{
  if (param_1 != (cls_105aa710 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105aa710/*ROM*/;
    object_base_delete((ObjectBase *)(void *)(&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_1047a950 @ 0x1047a950
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after cls_105aa710_delete 0x1047a91a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint FUN_1047a950(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d cls_105aa8bc_new @ 0x1047a958
 * name: verified (structural evidence: heap_alloc(0x1a8) when NULL; stores vtable 0x105aa8bc; returns param_1)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa8bc (vtable 0x105aa8bc, 0x1a8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1a8) when NULL; stores vtable 0x105aa8bc; returns param_1
 * @end */

uint32_t * cls_105aa8bc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1a8), param_1 != (uint32_t *)0x0)) {
    dcf_req_handler_new((DcfReqHandler *)param_1);
    rtos_msg_task_new((RtosMsgTask *)(param_1 + 1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 8));
    *param_1 = 0x105aa8bc/*ROM*/;
    param_1[5] = 0x105aa9a4/*ROM*/;
    param_1[8] = 0x105aa9c4/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 9)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0xb)));
    dcf_reply_buf_new((DcfReplyBuf *)(param_1 + 0xd));
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 0x12));
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
    param_1[0x19] = 0;
    param_1[0x1a] = 0xffffffff;
    *(uint8_t *)(param_1 + 0x1b) = 0;
    param_1[0x1c] = 0;
    alloc_and_init_small_object(param_1 + 0x1d);
    fat_dev_ctx_new((FatDevCtx *)(uintptr_t)((cls_105aae7c *)(param_1 + 0x22)));
  }
  return param_1;
}

/* @k10d cls_105aa8bc_delete @ 0x1047aa2e
 * name: verified (structural evidence: stores vtable 0x105aa8bc to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa8bc (vtable 0x105aa8bc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa8bc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105aa8bc_delete(cls_105aa8bc *param_1, uint param_2)

{
  if (param_1 != (cls_105aa8bc *)0x0) {
    param_1->field_0x0 = 0x105aa8bc/*ROM*/;
    param_1->field_0x14 = 0x105aa9a4/*ROM*/;
    param_1->field_0x20 = 0x105aa9c4/*ROM*/;
    fat_dev_ctx_delete((FatDevCtx *)(uintptr_t)((cls_105aae7c *)((char *)param_1 + 0x88)), 2);
    destroy_and_maybe_free_object(((char *)param_1 + 0x74),2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x48)), 2);
    dcf_reply_buf_delete((DcfReplyBuf *)((char *)param_1 + 0x34),2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x2c)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x24)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    rtos_msg_task_delete((RtosMsgTask *)(void *)((char *)param_1 + 0x4),0);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d initialize_object_from_source_1047aae8 @ 0x1047aae8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from a source struct into an object and initializes several sub-objects.
 * summary:
 *   Writes two 32-bit values from param_2 into offsets 0x64 and 0x68 of param_1. Uses the
 *   value at offset 0x68 as an index to fetch four additional values from arrays returned
 *   by get_or_create_sram_object_10478100, get_or_create_singleton_object_1047a73e,
 *   storage_subsystem_get_instance, and get_or_create_sram_object_104a79b2, storing
 *   them at offsets 0x50-0x60. Calls wait_flg_obj twice to initialize sub-objects at
 *   offsets 0x24 and 0x2c, and calls rtos_task_alloc_and_create with parameters (0x14,
 *   0x1800, 4) on a sub-object at offset 4, returning whether the result is positive.
 * @end */

bool initialize_object_from_source_1047aae8(void *param_1,uint32_t *param_2)

{
  int iVar1;
  
  *(uint32_t *)((int)param_1 + 100) = *param_2;
  *(uint32_t *)((int)param_1 + 0x68) = param_2[1];
  iVar1 = get_or_create_sram_object_10478100();
  *(uint32_t *)((int)param_1 + 0x50) =
       *(uint32_t *)(*(int *)((int)param_1 + 0x68) * 4 + iVar1 + 0x24);
  iVar1 = get_or_create_singleton_object_1047a73e();
  *(uint32_t *)((int)param_1 + 0x54) =
       *(uint32_t *)(*(int *)((int)param_1 + 0x68) * 4 + iVar1 + 4);
  iVar1 = storage_subsystem_get_instance();
  *(uint32_t *)((int)param_1 + 0x58) = *(uint32_t *)(iVar1 + 0xc);
  iVar1 = storage_subsystem_get_instance();
  *(uint32_t *)((int)param_1 + 0x5c) = *(uint32_t *)(iVar1 + 0x10);
  iVar1 = (int)(uintptr_t)exif_subsystem_facade_get_instance();
  *(uint32_t *)((int)param_1 + 0x60) = *(uint32_t *)(iVar1 + 4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)((int)param_1 + 0x24)), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)((int)param_1 + 0x2c)), 0x80000000/*SDRAM*/);
  iVar1 = rtos_task_alloc_and_create((RtosTask *)(((int)param_1 + 4)),0x14,0x1800,4);
  return 0 < iVar1;
}

/* @k10d call_subroutine_on_offset_field_1047ab9e @ 0x1047ab9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object's field at offset 0x48 and returns 1.
 * summary:
 *   This is virtual slot 3 of cls_105aa8bc. It takes the object pointer (param_1), adds
 *   0x48 to address a member field, and passes that address to fat_drive_desc_clear. It
 *   unconditionally returns 1. The specific role of the field at 0x48 and the callee's
 *   behavior are unknown.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_subroutine_on_offset_field_1047ab9e(int param_1)

{
  fat_drive_desc_clear((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  return 1;
}

/* @k10d empty_stub_1047abb4 @ 0x1047abb4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 167_settings_manager (address-natural: after call_subroutine_on_offset_field_1047ab9e 0x1047ab9e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t empty_stub_1047abb4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_command_by_type_1047abb6 @ 0x1047abb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_command_by_type_1047abb6(int param_1,int param_2,void *param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0x60000) {
    uVar1 = dispatch_event_if_pending(param_1,param_3);
  }
  else if (param_2 < 0x60001) {
    if (param_2 == 0x41000) {
      uVar1 = set_flag_from_state_and_update(param_1,param_3);
    }
    else if (param_2 == 0x50000) {
      uVar1 = copy_struct_and_invoke_virtual(param_1,(int)param_3);
    }
  }
  else if (param_2 == 0x60001) {
    uVar1 = update_object_state_and_notify_1047c5f4(param_1,(int)param_3);
  }
  else if (param_2 == 0x60003) {
    uVar1 = copy_and_notify_state_change(param_1,(int)param_3);
  }
  return uVar1;
}

/* @k10d allocate_and_init_event_struct_1047ac40 @ 0x1047ac40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, initializes its fields with
 *   parameters, and passes a related pointer to rtos_msg_task_send.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer, likely a heap allocation or
 *   object creation. Writes param_2 to offset 8, the constant 1 to offset 4, and param_3 to
 *   the address stored at offset 0xc. Finally, calls rtos_msg_task_send with param_1 + 4.
 *   The specific subsystem is not identifiable from the provided callees.
 * @end */

void allocate_and_init_event_struct_1047ac40(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 1;
  **(uint32_t **)(iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047ac7c @ 0x1047ac7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, fills its fields with param_2, 2,
 *   and param_3, then calls rtos_msg_task_send.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly
 *   allocated or retrieved structure. It writes param_2 to offset 8, the constant 2 to
 *   offset 4, and param_3 to the location pointed to by the pointer at offset 0xc. Finally,
 *   it invokes rtos_msg_task_send with param_1 + 4 as the argument. The specific subsystem
 *   or data structure type is not identifiable from the provided pseudocode and unknown
 *   callees.
 * @end */

void allocate_and_init_struct_with_params_1047ac7c(int param_1,uint32_t param_2,uint32_t param_3)

{
  int * iVar1;
  
  iVar1 = alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)iVar1 + 8) = param_2;
  *(uint32_t *)((int)iVar1 + 4) = 2;
  **(uint32_t **)((int)iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047acb8 @ 0x1047acb8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, initializes its fields with the
 *   given parameters, and calls rtos_msg_task_send.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly
 *   allocated or retrieved structure. It then writes param_2 to offset 8, the constant 4 to
 *   offset 4, and the address of param_3 to offset 12 of this structure. Finally, it calls
 *   rtos_msg_task_send with param_1 + 4 as the argument. The specific roles of the callees
 *   and the structure are not identifiable from the provided information.
 * @end */

void allocate_and_init_struct_with_params_1047acb8(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,1));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 4;
  **(uint32_t **)(iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d init_struct_with_params_1047acf4 @ 0x1047acf4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure via alloc_dynamic_array_header and populates its fields with the
 *   provided parameters.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer, then writes param_2 to
 *   offset 8, the constant 8 to offset 4, and param_3 to the location pointed to by the
 *   pointer at offset 0xc. Finally, calls rtos_msg_task_send with param_1 + 4. The specific
 *   subsystem is not identifiable from the provided information.
 * @end */

void init_struct_with_params_1047acf4(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 8;
  **(uint32_t **)(iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_1047ad30 @ 0x1047ad30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure and initializes its fields with provided parameters.
 * summary:
 *   Calls alloc_dynamic_array_header to obtain a pointer to a newly allocated or managed
 *   block. Writes 0x10 to offset 4, param_2 to offset 8, and sets up a pointer at offset
 *   0xc to param_4. Writes param_5 to offset 4 of the pointed-to structure. Finally calls
 *   rtos_msg_task_send with param_1 + 4.
 * @end */

void allocate_and_init_struct_1047ad30(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,2);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x10;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_fill_struct_1047ad78 @ 0x1047ad78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure and populates its fields with the provided parameters.
 * summary:
 *   Calls alloc_dynamic_array_header with arguments 0 and 2 to obtain a pointer to a newly
 *   allocated or retrieved object. Writes param_2 to offset 8, the constant 0x20 to offset
 *   4, and sets up a pointer at offset 0xc to param_4, then writes param_5 to offset 4 of
 *   that pointed-to structure. Finally, calls rtos_msg_task_send with param_1 + 4.
 * @end */

void allocate_and_fill_struct_1047ad78(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,2));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x20;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_fill_struct_1047adc0 @ 0x1047adc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure, initializes its fields with parameters, and calls a
 *   helper on param_1.
 * summary:
 *   Calls alloc_dynamic_array_header(0,3) to obtain a pointer to a newly allocated or
 *   retrieved structure. Writes param_2 to offset 8, sets offset 4 to 0x40, and stores
 *   param_4 at the address pointed to by offset 0xc. Then writes param_5 and param_6 to
 *   offsets 4 and 8 of that dereferenced pointer. Finally calls rtos_msg_task_send with
 *   param_1 + 4 as the argument. The specific subsystem is not identifiable from the
 *   provided information.
 * @end */

void allocate_and_fill_struct_1047adc0(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,3));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x40;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 8) = param_6;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047ae12 @ 0x1047ae12
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte struct, initializes its fields with the provided parameters, and
 *   passes a related pointer to a helper.
 * summary:
 *   Calls alloc_dynamic_array_header(0, 2) to obtain a pointer to a newly allocated or
 *   retrieved structure. Writes param_2 to offset 8, sets offset 4 to 0x80, and stores
 *   param_4 at the address pointed to by the pointer at offset 0xc. Additionally writes
 *   param_5 to offset 4 of that dereferenced pointer. Finally calls rtos_msg_task_send with
 *   param_1 + 4. The specific subsystem is not identifiable from the provided information.
 * @end */

void allocate_and_init_struct_with_params_1047ae12(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,2));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x80;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047ae5a @ 0x1047ae5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, fills its fields with the given
 *   parameters, and calls rtos_msg_task_send.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly
 *   allocated or retrieved structure. It then writes param_2 to offset 8, the constant
 *   0x100 to offset 4, and param_4 to the location pointed to by the pointer at offset 0xc.
 *   Finally, it calls rtos_msg_task_send with param_1 + 4 as the argument. The specific
 *   roles of the structure and the callees are not determinable from the provided
 *   information.
 * @end */

void allocate_and_init_struct_with_params_1047ae5a(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int * iVar1;
  
  iVar1 = alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)iVar1 + 8) = param_2;
  *(uint32_t *)((int)iVar1 + 4) = 0x100;
  **(uint32_t **)((int)iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_1047ae98 @ 0x1047ae98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure, initializes its fields with parameters, and passes a
 *   related pointer to a helper.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   retrieved object. Writes param_2 to offset 8, the constant 0x200 to offset 4, and
 *   param_4 to the address stored at offset 0xc. Finally, calls rtos_msg_task_send with
 *   param_1 + 4 as the argument. The specific subsystem is not identifiable from the
 *   provided code and callees.
 * @end */

void allocate_and_init_struct_1047ae98(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x200;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047aed6 @ 0x1047aed6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, fills its fields with param_2,
 *   0x400, and param_4, then calls rtos_msg_task_send.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer, then writes param_2 to
 *   offset 8, 0x400 to offset 4, and param_4 to the location pointed to by offset 0xc.
 *   Finally calls rtos_msg_task_send with param_1+4. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

void allocate_and_init_struct_with_params_1047aed6(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x400;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d init_struct_with_flag_and_param @ 0x1047af14
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure, sets a flag at offset 4 and stores param_2 at offset 8, then
 *   calls a helper with param_1+4.
 * summary:
 *   Calls alloc_dynamic_array_header(0,0) to obtain a pointer (likely an allocation or
 *   object creation). Writes 0x20000 to offset 4 and param_2 to offset 8 of the returned
 *   structure. Finally calls rtos_msg_task_send with param_1+4 as the argument. The
 *   specific subsystem is not determinable from the available information.
 * @end */

void init_struct_with_flag_and_param(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,0);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x20000;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x1);
  return;
}

/* @k10d init_struct_with_timeout @ 0x1047af4a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure, sets a timeout field to 0x40000, stores a parameter, and
 *   triggers a callback.
 * summary:
 *   Calls alloc_dynamic_array_header(0,0) to obtain a pointer, likely allocating a new
 *   object. Writes 0x40000 to offset 4 and param_2 to offset 8 of this object. Finally,
 *   calls rtos_msg_task_send with param_1 + 4 as an argument. The specific subsystem is not
 *   identifiable from the provided information.
 * @end */

void init_struct_with_timeout(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,0);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x40000;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x1);
  return;
}

/* @k10d init_struct_with_offset_and_flag @ 0x1047af80
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure, sets fields at offsets 4 and 8, and calls a helper with a
 *   derived pointer.
 * summary:
 *   Calls alloc_dynamic_array_header(0,0) to obtain a pointer (likely an allocation or
 *   object creation). Writes 0x80000 to offset 4 and param_2 to offset 8 of the returned
 *   structure. Calls rtos_msg_task_send with param_1 + 4 as the argument. The specific
 *   subsystem is not identifiable from the available information.
 * @end */

void init_struct_with_offset_and_flag(int param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,0);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x80000;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d check_flag_and_copy_or_queue @ 0x1047afb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag object; if set, copies 6 bytes and calls a virtual method, otherwise
 *   allocates a struct and stores pointers.
 * summary:
 *   The function first calls init_object_with_three_queries. It then checks a flag using
 *   twai_flg_obj with a specific address and value. If the flag is true, it copies 6 bytes
 *   from param_1+0x48 to param_4, initializes a stack buffer, and invokes virtual slot 2 on
 *   param_2 with ID 0x10036. If the flag is false, it allocates memory via
 *   alloc_dynamic_array_header, stores param_2 and param_4 into the allocated structure,
 *   and calls rtos_msg_task_send.
 * @end */

void check_flag_and_copy_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[5];
    uint32_t uStack_c;
  } frame_;
  init_object_with_three_queries((int)(param_1)/* B-3: stock r4 = param_1 */);
  frame_.uStack_c = 0;
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x80000003/*SDRAM*/, (uint32_t *)(void *)(&frame_.uStack_c), iRam105a2af4);
  if (bVar1) {
    iVar2 = 6;
    do {
      iVar2 = iVar2 + -1;
      *(uint8_t *)(iVar2 + param_4) = *(uint8_t *)(iVar2 + param_1 + 0x48);
    } while (iVar2 != 0);
    dcf_reply_buf_new((DcfReplyBuf *)frame_.auStack_20);
    frame_.auStack_20[0] = 0;
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x10036,frame_.auStack_20);
    dcf_reply_buf_delete((DcfReplyBuf *)frame_.auStack_20,2);
  }
  else {
    iVar2 = (uintptr_t)(alloc_dynamic_array_header(0,1));
    *(int **)(iVar2 + 8) = param_2;
    *(uint32_t *)(iVar2 + 4) = 0x200000;
    **(int **)(iVar2 + 0xc) = param_4;
    rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar2, 0x2);
  }
  return;
}

/* @k10d allocate_and_init_struct_with_params_1047b074 @ 0x1047b074
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, initializes its fields with the
 *   given parameters, and calls rtos_msg_task_send.
 * summary:
 *   The function calls alloc_dynamic_array_header(0, 2) to obtain a pointer to a newly
 *   allocated or retrieved structure. It then writes param_2 to offset 8, sets offset 4 to
 *   0x800, and uses param_4 as a pointer to store param_5 at offset 4 of the pointed-to
 *   location. Finally, it calls rtos_msg_task_send with param_1 + 4 as the argument. The
 *   specific subsystem is not identifiable from the provided information.
 * @end */

void allocate_and_init_struct_with_params_1047b074(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,2));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x800;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_1047b0be @ 0x1047b0be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure, initializes its fields with parameters, and passes a
 *   related pointer to a helper.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   retrieved object. Writes param_2 to offset 8, the constant 0x1000 to offset 4, and
 *   param_4 to the address stored at offset 0xc. Finally, calls rtos_msg_task_send with
 *   param_1 + 4 as the argument. The specific subsystem is not identifiable from the
 *   provided code and callees.
 * @end */

void allocate_and_init_struct_1047b0be(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x1000;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_1047b0fc @ 0x1047b0fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block and initializes its fields with provided parameters and a
 *   constant.
 * summary:
 *   Calls alloc_dynamic_array_header with arguments 0 and 2 to obtain a pointer. Writes
 *   param_2 to offset 8, 0x2000 to offset 4, and param_4 to the address stored at offset
 *   0xc. Writes param_5 to offset 4 of the address stored at offset 0xc. Finally calls
 *   rtos_msg_task_send with param_1 + 4.
 * @end */

void allocate_and_init_struct_1047b0fc(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,2));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x2000;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  *(uint32_t *)(*(int *)(iVar1 + 0xc) + 4) = param_5;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d init_struct_with_params_1047b146 @ 0x1047b146
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header and initializes its fields with the
 *   provided parameters.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer, then writes param_2 to
 *   offset 8, 0x4000 to offset 4, and param_4 to the location pointed to by the pointer at
 *   offset 0xc. Finally calls rtos_msg_task_send with param_1 + 4. The specific subsystem
 *   is not identifiable from the available information.
 * @end */

void init_struct_with_params_1047b146(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x4000;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d allocate_and_init_struct_1047b184 @ 0x1047b184
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 16-byte structure and initializes its fields with provided parameters.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   retrieved object. Writes param_2 to offset 8, the constant 0x8000 to offset 4, and
 *   param_4 to the address stored at offset 0xc. Finally, calls rtos_msg_task_send with
 *   param_1 + 4 as an argument. The specific subsystem is not identifiable from the
 *   provided information.
 * @end */

void allocate_and_init_struct_1047b184(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x8000;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x2);
  return;
}

/* @k10d init_struct_with_fixed_size @ 0x1047b1c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure, sets its size field to 0x100000, and stores three parameters
 *   into its fields.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a new object. Writes
 *   0x100000 to offset 4, param_2 to offset 8, and param_4 to the address pointed to by
 *   offset 0xc. Finally calls rtos_msg_task_send with param_1 + 4. The specific subsystem
 *   is not identifiable from the provided code and callees.
 * @end */

void init_struct_with_fixed_size(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0x100000;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar1, 0x1);
  return;
}

/* @k10d copy_block_and_dispatch_or_queue @ 0x1047b202
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void copy_block_and_dispatch_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  /* stock frame offsets 0x20..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_20[5];
    uint32_t uStack_c;
  } frame_;
  init_object_with_three_queries((int)(param_1)/* B-3: stock r4 = param_1 */);
  frame_.uStack_c = 0;
  bVar1 = rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 0x80000003/*SDRAM*/, (uint32_t *)(void *)(&frame_.uStack_c), iRam105a2af4);
  if (bVar1) {
    iVar2 = 0x14;
    do {
      iVar2 = iVar2 + -4;
      *(uint32_t *)(iVar2 + param_4) = *(uint32_t *)(iVar2 + param_1 + 0x74);
    } while (iVar2 != 0);
    dcf_reply_buf_new((DcfReplyBuf *)frame_.auStack_20);
    frame_.auStack_20[0] = 0;
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x1000f,frame_.auStack_20);
    dcf_reply_buf_delete((DcfReplyBuf *)frame_.auStack_20,2);
  }
  else {
    iVar2 = (uintptr_t)(alloc_dynamic_array_header(0,1));
    *(int **)(iVar2 + 8) = param_2;
    *(uint32_t *)(iVar2 + 4) = 0x10000;
    **(int **)(iVar2 + 0xc) = param_4;
    rtos_msg_task_send((RtosMsgTask *)(param_1 + 4), (void *)iVar2, 0x1);
  }
  return;
}

/* @k10d dispatch_event_handler @ 0x1047b2be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_event_handler(void *param_1,void *param_2)

{
  code *pcVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  vtbl_entry *psVar6;
  
  *(void **)((int)param_1 + 0x70) = param_2;
  iVar4 = 0;
  if (iRam105aa740 != 0) {
    iVar2 = 0;
    do {
      if (*(int *)((int)param_2 + 4) == *(int *)(iVar2 + 0x105aa740/*ROM*/)) {
        piVar5 = (int *)((int)param_1 + 0x34);
        dcf_reply_buf_reset((DcfReplyBuf *)piVar5);
        iVar4 = iVar4 * 0x10;
        iVar2 = (int)*(short *)(iVar4 + 0x105aa748/*ROM*/) + (int)param_1;
        pcVar1 = *(code **)(iVar4 + 0x105aa74c/*ROM*/);
        if (-1 < *(short *)(iVar4 + 0x105aa74a/*ROM*/)) {
          psVar6 = (vtbl_entry *)(*(int *)((short)(intptr_t)pcVar1 + iVar2) + *(short *)(iVar4 + 0x105aa74a/*ROM*/) * 8);
          iVar2 = psVar6->adj + iVar2;
          pcVar1 = (code *)psVar6->fn;
        }
        (*pcVar1)(iVar2);
        piVar3 = *(int **)(*(int *)((int)param_1 + 0x70) + 8);
        iVar2 = *piVar3;
        (((vtbl_entry*)(iVar2))[2].fn)
                  ((int)piVar3 + (int)((vtbl_entry*)(iVar2))[2].adj,*(uint32_t *)(iVar4 + 0x105aa744/*ROM*/),
                   piVar5);
        if (*piVar5 == 1) {
          set_mode_flag_from_state(param_1);
        }
        break;
      }
      piVar5 = (int *)(iVar2 + 0x105aa750/*ROM*/);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 0x10;
    } while (*piVar5 != 0);
  }
  free_object_if_flag_set_1052107a(*(void **)((int)param_1 + 0x70),3);
  *(uint32_t *)((int)param_1 + 0x70) = 0;
  return;
}

/* @k10d build_and_send_status_packet_1047b38a @ 0x1047b38a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a 2-byte status packet from object flags and sends it via a helper function.
 * summary:
 *   The function checks a condition via fat_drive_desc_is_ready. If true, it retrieves a
 *   sub-object pointer and initializes a local structure (_cfg_18.uStack_18) using
 *   init_small_struct_or_alloc. It then populates the structure with boolean flags derived
 *   from calls to settings_getter with various IDs (0xc2, 0x9c, 0xa3, 0x3d) and values from
 *   the sub-object. Finally, it calls free_if_flag_set_1051d1de to transmit the 2-byte
 *   packet.
 * @end */

void build_and_send_status_packet_1047b38a(int param_1)

{
  struct {
    uint8_t uStack_18;
    uint8_t uStack_17;
    int iStack_14;
    uint8_t uStack_10;
    uint8_t uStack_f;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_18;
  int iVar1;
  char cVar2;
  int iVar3;
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar3 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    init_small_struct_or_alloc(&_cfg_18.uStack_18);
    _cfg_18.iStack_14 = iVar3 + 0x124;
    _cfg_18.uStack_e = *(uint16_t *)(iVar3 + 300);
    _cfg_18.uStack_c = *(uint16_t *)(iVar3 + 0x12e);
    iVar1 = *(int *)(iVar3 + 0x120);
    if (iVar1 != 0) {
      if (*(int *)(iVar3 + 4) == 0) {
        _cfg_18.uStack_f = 1;
      }
      else if (*(int *)(iVar3 + 4) == 1) {
        _cfg_18.uStack_f = 0;
      }
      else {
        cVar2 = settings_getter(iVar1,0xc2);
        _cfg_18.uStack_f = 1;
        if (cVar2 != '\0') {
          _cfg_18.uStack_f = 0;
        }
      }
      cVar2 = settings_getter(iVar1,0x9c);
      _cfg_18.uStack_18 = cVar2 == '\x01';
      cVar2 = settings_getter(iVar1,0xa3);
      _cfg_18.uStack_17 = cVar2 != '\x02';
      cVar2 = settings_getter(iVar1,0x3d);
      _cfg_18.uStack_10 = cVar2 == '\0';
      /* stock passes the ADDRESS of the record (r6 = r11 = fp-16, mov r11,r6 in the delay slot at 0x1047b452):
       * process_event_and_update_state reads its flags through it (update_object_state_field: +8) */
      iVar1 = increment_two_counters_on_nonzero_check(*(int *)(param_1 + 0x50),iVar3,(uint32_t)(uintptr_t)&_cfg_18.uStack_18);
      if (iVar1 == 0) {
        *(uint32_t *)(param_1 + 0x34) = 1;
      }
      else {
        *(uint32_t *)(param_1 + 0x34) = 0;
        iVar1 = FUN_10477ffe((uint32_t)(*(uint32_t *)(param_1 + 0x50)), (short *)(iVar3 + 8));
        if (iVar1 != 0) {
          *(uint8_t *)(param_1 + 0x80) = 0;
        }
      }
    }
    free_if_flag_set_1051d1de(&_cfg_18.uStack_18,2);
  }
  return;
}

/* @k10d clear_flag_if_two_checks_pass_1047b49a @ 0x1047b49a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two values derived from param_1 and clears a 4-byte field at offset 0x34 if both
 *   are non-zero.
 * summary:
 *   Calls fat_drive_desc_is_valid with param_1+0x48 and increment_counters_on_nonzero_check
 *   with the value at param_1+0x50. If both return non-zero, writes 0 to the 4-byte field
 *   at param_1+0x34. No other side effects are visible.
 * @end */

void clear_flag_if_two_checks_pass_1047b49a(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = increment_counters_on_nonzero_check(*(int *)(param_1 + 0x50),**(uint **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d process_event_queue_entry_1047b4d8 @ 0x1047b4d8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag on an object, then either updates a timer with a value from a linked list
 *   node or calls a handler with node data.
 * summary:
 *   The function first calls fat_drive_desc_is_ready on a field at offset 0x48 to check a
 *   condition. If true, it dereferences a pointer chain to get a node (iVar3) and calls
 *   decrement_counter_on_nonzero_result on a field at offset 0x50. If that second check
 *   passes, it inspects a byte at offset 0x18 of the node. If the byte is zero, it reads a
 *   short at offset 0x0a (clamping 9999 to 0), calls dcf_settings_proxy_get_instance, and
 *   passes the result and the short to dcf_settings_proxy_set_file_num. If the
 *   byte is non-zero, it clears the byte and calls send_struct_via_handler with the object,
 *   a pointer to node+8, and a value from node+4. Finally, it clears a field at offset 0x34
 *   of the object.
 * @end */

void process_event_queue_entry_1047b4d8(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar3 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    iVar1 = decrement_counter_on_nonzero_result(*(int *)(param_1 + 0x50),(uint32_t)iVar3);
    if (iVar1 != 0) {
      if (*(char *)(iVar3 + 0x18) == '\0') {
        uVar4 = *(ushort *)(iVar3 + 10);
        if (uVar4 == 9999) {
          uVar4 = 0;
        }
        uVar2 = dcf_settings_proxy_get_instance();
        dcf_settings_proxy_set_file_num((DcfSettingsProxy *)(uintptr_t)uVar2,uVar4);
      }
      else {
        *(uint8_t *)(iVar3 + 0x18) = 0;
        send_struct_via_handler((int)(param_1),(uint16_t *)(iVar3 + 8),(uint32_t)(*(uint32_t *)(iVar3 + 4)));
      }
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}

/* @k10d clear_field_if_two_checks_pass_1047b55e @ 0x1047b55e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two derived values from an object and clears a 4-byte field at offset 0x34 if
 *   both are non-zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at param_1+0x48. If that
 *   result is non-zero, it calls decrement_counter_on_success with the value at
 *   param_1+0x50. If the second call also returns non-zero, it writes 0 to the 4-byte field
 *   at param_1+0x34. The specific roles of the callees and the object fields are not
 *   determinable from the provided information.
 * @end */

void clear_field_if_two_checks_pass_1047b55e(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = decrement_counter_on_success(*(int *)(param_1 + 0x50),**(uint **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d copy_four_bytes_and_check_state @ 0x1047b59c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies four bytes from a pointer derived from an object field and conditionally calls a
 *   handler if a stack value differs.
 * summary:
 *   The function first calls fat_drive_desc_is_valid with an offset (param_1 + 0x48) and
 *   proceeds only if the result is non-zero. It then dereferences a nested pointer
 *   structure starting at param_1 + 0x70 to obtain a source address, copies four bytes from
 *   that address to the stack, and calls forward_field_at_offset_0x10 with the value at
 *   param_1 + 0x50. If that call returns non-zero and the first copied byte differs from a
 *   stack variable, it calls create_and_configure_object_1047c484 and clears the 32-bit
 *   value at param_1 + 0x34.
 * @end */

/* Refresh the current request's 4-byte value pair through the object at +0x50, and if its first
 * halfword changed, reconfigure for the new value (stock 0x1047b59c: the old pair is copied to a frame
 * local before the refresh and compared after it). */
void copy_four_bytes_and_check_state(int param_1, uint32_t param_2)
{
  uint8_t old[4];
  uint8_t *pair;
  uint32_t key;
  int i;

  (void)param_2;
  if (fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48))) == 0) {
    return;
  }
  key = **(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
  pair = *(uint8_t **)(*(int *)(*(int *)(param_1 + 0x70) + 0xc) + 4);
  i = 4;
  do {
    i = i - 1;
    old[i] = pair[i];
  } while (i != 0);
  if (forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),key,(void *)pair) == 0) {
    return;
  }
  if (*(uint16_t *)old != *(uint16_t *)pair) {
    create_and_configure_object_1047c484(param_1,(uint32_t)*(uint16_t *)pair);
  }
  *(uint32_t *)(param_1 + 0x34) = 0;
}

/* @k10d clear_field_if_two_checks_pass_1047b606 @ 0x1047b606
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two derived values from an object and clears a 4-byte field if both are non-
 *   zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at offset 0x48 of the object
 *   passed in param_1. If that result is non-zero, it calls
 *   call_with_offset_c_field_10477e7a with the value at offset 0x50. If the second call
 *   also returns non-zero, it writes 0 to the 4-byte field at offset 0x34 of the object.
 *   The specific roles of the object and the two callee functions are not determinable from
 *   the provided information.
 * @end */

void clear_field_if_two_checks_pass_1047b606(int param_1)

{
  int iVar1;
  uint *puVar3;
  
  /* the current request's payload (stock: ld @(0x70,p1); ld @(0xc,..)), its two words are the arguments */
  puVar3 = *(uint **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_with_offset_c_field_10477e7a(*(int *)(param_1 + 0x50),*puVar3,puVar3[1]), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d clear_field_if_two_checks_pass_1047b648 @ 0x1047b648
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value at offset 0x48, checks it is non-zero, then checks a value at offset 0x50
 *   via a helper, and clears the field at offset 0x34 if both pass.
 * summary:
 *   The function calls fat_drive_desc_is_valid with param_1+0x48. If the result is non-zero,
 *   it calls call_subroutine_with_offset_c_10477e8c with the value stored at param_1+0x50.
 *   If that second call also returns non-zero, it writes 0 to the 4-byte field at
 *   param_1+0x34. The specific subsystem is not identifiable from the available
 *   information.
 * @end */

void clear_field_if_two_checks_pass_1047b648(int param_1)

{
  int iVar1;
  uint32_t *puVar2;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if (iVar1 != 0) {
    puVar2 = *(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
    iVar1 = call_subroutine_with_offset_c_10477e8c(*(int *)(param_1 + 0x50),puVar2[0],puVar2[1],puVar2[2]);
    if (iVar1 != 0) {
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}

/* @k10d clear_flag_if_two_checks_pass_1047b68e @ 0x1047b68e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two conditions on an object and clears a 4-byte field at offset 0x34 if both are
 *   non-zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at param_1+0x48. If that
 *   result is non-zero, it calls call_helper_with_offset_c_10477e9e with the value at
 *   param_1+0x50. If the second result is also non-zero, it writes 0 to the 4-byte field at
 *   param_1+0x34. The specific roles of the callees and the object fields are not
 *   determinable from the provided information.
 * @end */

void clear_flag_if_two_checks_pass_1047b68e(int param_1)

{
  int iVar1;
  uint *puVar3;
  
  /* the current request's payload (stock: ld @(0x70,p1); ld @(0xc,..)), its two words are the arguments */
  puVar3 = *(uint **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_helper_with_offset_c_10477e9e(*(int *)(param_1 + 0x50),*puVar3 & 0xffff,puVar3[1]), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d clear_field_if_two_checks_pass_1047b6d2 @ 0x1047b6d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two values derived from param_1 and clears a 4-byte field at offset 0x34 if both
 *   are non-zero.
 * summary:
 *   Calls fat_drive_desc_is_valid with param_1+0x48 and call_helper_on_field_c with the
 *   value at param_1+0x50. If both return non-zero, writes 0 to the 4-byte field at
 *   param_1+0x34. No other side effects are visible.
 * @end */

void clear_field_if_two_checks_pass_1047b6d2(int param_1)

{
  int iVar1;
  uint *puVar3;
  
  /* the current request's payload (stock: ld @(0x70,p1); ld @(0xc,..)), its two words are the arguments */
  puVar3 = *(uint **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_helper_on_field_c(*(int *)(param_1 + 0x50),*puVar3 & 0xffff,puVar3[1]), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d clear_flag_if_two_checks_pass_1047b716 @ 0x1047b716
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a 32-bit field at offset 0x34 in a struct if two helper checks on fields at 0x48
 *   and 0x50 both return non-zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at param_1+0x48. If that
 *   result is non-zero, it calls call_helper_with_offset_c_10477f30 with the value at
 *   param_1+0x50. If the second result is also non-zero, it writes 0 to the 32-bit field at
 *   param_1+0x34. The specific roles of the helper functions and the struct fields are not
 *   determinable from the provided information.
 * @end */

void clear_flag_if_two_checks_pass_1047b716(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_helper_with_offset_c_10477f30(*(int *)(param_1 + 0x50),**(uint **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d process_object_state_transition_1047b754 @ 0x1047b754
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void process_object_state_transition_1047b754(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    *(int *)(iVar1 + 0x14) = param_1 + 0x20;
    iVar1 = link_object_into_list_10477ee6(*(int *)(param_1 + 0x50),iVar1);
    if (iVar1 == 0) {
      if (*(char *)(param_1 + 0x44) == '\0') {
        *(uint32_t *)(param_1 + 0x34) = 1;
      }
      else {
        allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
        *(uint32_t *)(param_1 + 0x34) = 2;
      }
    }
    else {
      allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
      iVar1 = call_helper_with_offset_0x1c(*(int *)(param_1 + 0x50));
      if (iVar1 != 0) {
        *(uint8_t *)(param_1 + 0x80) = 1;
      }
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}

/* @k10d submit_request_and_handle_result @ 0x1047b7e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Submits a request built from object fields and handles success or failure outcomes.
 * summary:
 *   Checks a condition via fat_drive_desc_is_ready on the field at param_1+0x48. If true,
 *   builds a local struct using values from a pointer at param_1+0x70 and calls
 *   link_object_into_list_10477ee6 to submit the request. On success, sets a flag at
 *   param_1+0x34. On failure, calls cleanup/error handlers
 *   (allocate_and_init_buffer_1047a664, call_helper_with_offset_0x1c), potentially sets a
 *   flag at param_1+0x80, and manipulates a queue or list via
 *   dcf_settings_proxy_get_instance/5a/48. Finally, calls fat_geom_req_delete
 *   to finalize the local struct.
 * @end */

void submit_request_and_handle_result(int param_1)

{
  struct {   /* stock SP-0x20 .. SP-0x8 (0x18 bytes; fat_geom_req_new zeroes 0x18) */
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;  /* +0x0a */
    uint32_t pad_14;     /* +0x0c */
    uint32_t pad_10;     /* +0x10 */
    int iStack_c;        /* +0x14 */
  } _cfg_20;
  int iVar1;
  uint32_t uVar2;
  uint16_t *puVar3;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    puVar3 = (uint16_t *)**(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
    fat_geom_req_new((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20));
    _cfg_20.iStack_c = param_1 + 0x20;
    _cfg_20.uStack_20 = 1;
    _cfg_20.uStack_1c = 1;
    _cfg_20.uStack_18 = *puVar3;
    _cfg_20.uStack_16 = puVar3[1];
    iVar1 = link_object_into_list_10477ee6(*(int *)(param_1 + 0x50),(int)&_cfg_20.uStack_20);
    if (iVar1 == 0) {
      *(uint32_t *)(param_1 + 0x34) = 1;
    }
    else {
      allocate_and_init_buffer_1047a664(*(uint32_t *)(param_1 + 0x54));
      iVar1 = call_helper_with_offset_0x1c(*(int *)(param_1 + 0x50));
      if (iVar1 != 0) {
        *(uint8_t *)(param_1 + 0x80) = 1;
      }
      iVar1 = dcf_settings_proxy_get_instance();
      iVar1 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar1);
      if (0 < iVar1) {
        uVar2 = dcf_settings_proxy_get_instance();
        dcf_settings_proxy_set_file_num((DcfSettingsProxy *)(uintptr_t)uVar2,iVar1 - 1U & 0xffff);
      }
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(&_cfg_20.uStack_20), 2);
  }
  return;
}

/* @k10d register_object_with_callback @ 0x1047b8b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag, then registers a pointer within a target object and calls a helper,
 *   setting a status code based on the result.
 * summary:
 *   The function first calls fat_drive_desc_is_ready with a pointer offset by 0x48. If the
 *   result is non-zero, it dereferences a pointer chain from offset 0x70 to get a target
 *   object. It stores the address of param_1+0x20 into the target object at offset 0x14. It
 *   then calls unlink_node_and_call_handler with a value from param_1+0x50 and the target
 *   object. Finally, it sets a status field at param_1+0x34 to 0, 1, or 2 depending on the
 *   return value of unlink_node_and_call_handler and the value at param_1+0x44.
 * @end */

void register_object_with_callback(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    *(int *)(iVar1 + 0x14) = param_1 + 0x20;
    iVar1 = unlink_node_and_call_handler(*(int *)(param_1 + 0x50),iVar1);
    if (iVar1 == 0) {
      if (*(char *)(param_1 + 0x44) == '\0') {
        *(uint32_t *)(param_1 + 0x34) = 1;
      }
      else {
        *(uint32_t *)(param_1 + 0x34) = 2;
      }
    }
    else {
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}

/* @k10d process_object_event_1047b918 @ 0x1047b918
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

/* Stock 0x1047b918: a 0x68-byte object at fp-0x68 (alloc_and_init_0x68_struct initialises all of it),
 * the request's two halfwords at +0x58/+0x5a, the callback's answer read back from +0, +3, +2. */
void process_object_event_1047b918(int param_1)
{
  uint32_t obj_[0x68 / 4];
  uint8_t *obj = (uint8_t *)obj_;
  uint16_t *src;
  uint8_t *dst;

  if (fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48))) == 0) {
    return;
  }
  src = (uint16_t *)**(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
  alloc_and_init_0x68_struct((uint16_t *)obj);
  *(uint16_t *)(obj + 0x58) = src[0];
  *(uint16_t *)(obj + 0x5a) = src[1];
  if (invoke_callback_at_offset_4(*(uint32_t *)(param_1 + 0x54),(int)obj) != 0) {
    dst = *(uint8_t **)(*(int *)(*(int *)(param_1 + 0x70) + 0xc) + 4);
    *(uint16_t *)dst = *(uint16_t *)obj;
    dst[2] = obj[3];
    dst[3] = obj[2];
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  free_object_if_flag_set_1047a4c0((uint16_t *)obj,2);
}

/* @k10d process_object_state_change_1047b99e @ 0x1047b99e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */

void process_object_state_change_1047b99e(int param_1, uint32_t param_2, uint32_t param_3)
{
  int iVar1;
  bool bVar2;
  uint16_t auStack_c[2];
  
  iVar1 = fat_drive_desc_is_ready((FatDriveDesc *)(uintptr_t)(param_1 + 0x48));
  if (iVar1 != 0) {
    iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
    auStack_c[0] = *(uint16_t *)(iVar1 + 8);
    auStack_c[1] = *(uint16_t *)(iVar1 + 10);
    if (*(int *)(iVar1 + 4) == 1) {
      iVar1 = process_object_with_helper_chain((int)(param_1),(uint16_t *)(&auStack_c[0]),(ushort *)(*(uint32_t *)(iVar1 + 0xc)));
      bVar2 = iVar1 == 0;
    }
    else if (*(int *)(iVar1 + 4) == 3) {
      iVar1 = dispatch_state_transition_1047bfb0(param_1,(short *)(&auStack_c[0]),(short *)(*(uint32_t *)(iVar1 + 0xc)));
      bVar2 = iVar1 == 0;
    }
    else {
      bVar2 = true;
    }
    if (bVar2) {
      *(uint32_t *)(param_1 + 0x34) = 1;
    }
    else {
      *(uint32_t *)(param_1 + 0x34) = 0;
    }
  }
  return;
}

/* @k10d clear_field_on_two_checks @ 0x1047ba14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two derived values from an object and clears a 4-byte field if both are non-
 *   zero.
 * summary:
 *   Reads a pointer at param_1+0x48 and passes it to fat_drive_desc_is_valid. If the result
 *   is non-zero, it calls call_two_helpers_and_combine with a value from param_1+0x54 and a
 *   double-dereferenced value from param_1+0x70. If that second call also returns non-zero,
 *   it writes 0 to the 4-byte field at param_1+0x34. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

void clear_field_on_two_checks(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) &&
     (iVar1 = call_two_helpers_and_combine(*(int *)(param_1 + 0x54),
                           **(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d copy_and_init_struct_block @ 0x1047ba52
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 16-byte block from a helper result into a struct and initializes related
 *   fields.
 * summary:
 *   Checks a value at param_1+0x48, then calls query_status_and_fill_result to obtain 16
 *   bytes which are copied into param_1+0x74 and then forwarded to a sub-object at
 *   param_1+0x70+0xc. It initializes a local 16-byte buffer to zero, calls
 *   alloc_and_init_small_struct_1045c524 with a constant, and performs several small helper
 *   calls (dcf_settings_proxy_get_instance, dcf_settings_proxy_is_file_num_mem_on,
 *   dcf_settings_proxy_is_color_srgb, dcf_settings_proxy_is_folder_date_mode) to populate local variables.
 *   Finally it calls call_helper_with_field_0x1c, stores the result and a boolean flag into
 *   the sub-object, and calls dcf_settings_proxy_set_slot_value. The function appears to be
 *   a setup/initialization routine for a data structure.
 * @end */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void copy_and_init_struct_block(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint8_t *puVar4;
  uint8_t auStack_54 [16];
  uint8_t *apuStack_30 [4];
  struct {   /* one 16-byte object (stock r14-0x18): init_small_struct_or_alloc fills +0..+0x0D */
    uint8_t auStack_20[2];
    uint8_t _pad2[2];
    uint16_t *puStack_1c;
    uint8_t uStack_18;
    uint8_t _pad9;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint8_t _pade[2];
  } _cfg_20;
  uint16_t auStack_10 [4];
  
  puVar4 = auStack_54;
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if (iVar1 != 0) {
    imaging_ctx_alloc_zeroed_struct((uint32_t *)(apuStack_30 + 1));
    iVar1 = query_status_and_fill_result(param_1, (uint32_t *)(apuStack_30 + 1));
    if (iVar1 != 0) {
      iVar1 = 0xc;
      do {
        iVar3 = iVar1 + -4;
        *(uint32_t *)(iVar3 + param_1 + 0x74) = *(uint32_t *)((int)apuStack_30 + iVar1);
        iVar1 = iVar3;
      } while (iVar3 != 0);
      iVar3 = 0x14;
      iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
      do {
        iVar3 = iVar3 + -4;
        *(uint32_t *)(iVar3 + iVar1) = *(uint32_t *)(iVar3 + param_1 + 0x74);
      } while (iVar3 != 0);
      puVar4[3] = 0;
      puVar4[7] = 0;
      puVar4[0xb] = 0;
      puVar4[0xf] = 0;
      calendar_date_new(auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar4[3],puVar4[7],puVar4[0xb],puVar4[0xf]);
      iVar3 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
      rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar3 + 4)), auStack_10);
      apuStack_30[0] = &_cfg_20.auStack_20[0];
      init_small_struct_or_alloc(_cfg_20.auStack_20);
      _cfg_20.puStack_1c = auStack_10;
      _cfg_20.auStack_20[0] = dcf_settings_proxy_is_file_num_mem_on((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.auStack_20[1] = dcf_settings_proxy_is_color_srgb((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.uStack_18 = dcf_settings_proxy_is_folder_date_mode((DcfSettingsProxy *)(uintptr_t)dcf_settings_proxy_get_instance());
      _cfg_20.uStack_14 = 0;
      _cfg_20.uStack_16 = 0;
      iVar3 = call_helper_with_field_0x1c(*(int *)(param_1 + 0x50),(char *)apuStack_30[0]);
      *(int *)(iVar1 + 0x10) = iVar3;
      *(bool *)(iVar1 + 0xc) = iVar3 != 0;
      uVar2 = dcf_settings_proxy_get_instance();
      dcf_settings_proxy_set_slot_value((DcfSettingsProxy *)(uintptr_t)uVar2,*(uint32_t *)(param_1 + 0x68),iVar3);
      *(uint32_t *)(param_1 + 0x34) = 0;
      free_if_flag_set_1051d1de(apuStack_30[0],2);
      calendar_date_delete(auStack_10,2);
    }
    imaging_ctx_free_if_flag_set(apuStack_30 + 1,2);
  }
  return;
}

/* @k10d init_object_with_flag_and_zero @ 0x1047bbbe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the object, conditionally zeroes offset 0x34, and initializes offset
 *   0x2c with a flag.
 * summary:
 *   The function takes a pointer to an object and calls process_status_flags_and_dispatch
 *   with it. If the return value is non-zero, it writes 0 to offset 0x34 of the object. It
 *   then calls eventflag_clr_flg with a pointer to offset 0x2c and the constant 0x80000000,
 *   followed by set_flg_obj on the same offset. The specific subsystem is not identifiable
 *   from the provided code and callees.
 * @end */

void init_object_with_flag_and_zero(void *param_1)

{
  int iVar1;
  
  iVar1 = process_status_flags_and_dispatch(param_1);
  if (iVar1 != 0) {
    *(uint32_t *)((int)param_1 + 0x34) = 0;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x2c)), 0x80000000/*SDRAM*/);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x2c)), 0x2);
  return;
}

/* @k10d clear_offset_if_predicate_true @ 0x1047bbf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a predicate on param_1 and, if it returns true, writes zero to the 4-byte field
 *   at offset 0x34 of the object.
 * summary:
 *   The function invokes check_and_cleanup_object_field with param_1 as its sole argument
 *   and interprets the return value as a boolean. When the predicate is true, it stores 0
 *   into the 32-bit field located at param_1 + 0x34. No other side effects or globals are
 *   touched.
 * @end */

void clear_offset_if_predicate_true(void *param_1)

{
  bool bVar1;
  
  bVar1 = check_and_cleanup_object_field(param_1);
  if (bVar1) {
    *(uint32_t *)((int)param_1 + 0x34) = 0;
  }
  return;
}

/* @k10d clear_flag_if_check_passes @ 0x1047bc12
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a check function and, if it returns non-zero, zeroes a 4-byte field and sets a
 *   byte flag in the object.
 * summary:
 *   Invokes check_and_execute_object_action with no arguments. If the return value is non-
 *   zero, writes 0 to the 4-byte offset 0x34 of the object pointed to by param_1 and sets
 *   the byte at offset 0x80 to 1. No other side effects are visible.
 * @end */

__attribute__((noinline, noipa)) void clear_flag_if_check_passes(int param_1)

{
  int iVar1;
  
  iVar1 = check_and_execute_object_action((void *)(uint32_t)param_1);
  if (iVar1 != 0) {
    *(uint32_t *)(param_1 + 0x34) = 0;
    *(uint8_t *)(param_1 + 0x80) = 1;
  }
  return;
}

/* @k10d FUN_1047bc36 @ 0x1047bc36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 167_settings_manager (address-natural: after clear_flag_if_check_passes 0x1047bc12)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1047bc36(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar2 = 6;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_1 + 0x48);
  } while (iVar2 != 0);
  *(uint32_t *)(param_1 + 0x34) = 0;
  return;
}

