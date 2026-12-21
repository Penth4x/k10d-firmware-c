#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_event_task.h"
#include "usb_msc_session.h"
#include "settings_snapshot.h"
#include "settings_dispatcher_mgr.h"
#include "usb_task_mgr.h"

/* @k10d get_sram_buffer_pointer @ 0x104b0288
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM address, initializing it once via two unknown helper calls.
 * summary:
 *   Checks the global flag iRam80049208; if zero, sets it to 1 and calls
 *   alloc_and_zero_small_struct_104b046c and prepend_to_singly_linked_list with SDRAM
 *   arguments. Always returns the constant SDRAM address 0x800491fc. The specific role of
 *   the buffer or the initialization helpers is not determinable from the provided
 *   pseudocode and unnamed callees.
 * @end */
uint32_t usb_task_mgr_get_instance(void)

{
  if (iRam80049208 == 0) {
    iRam80049208 = 1;
    usb_task_mgr_new((void *)0x800491fc/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106b0/*SDRAM*/);
  }
  return 0x800491fc/*SDRAM*/;
}

/* @k10d init_object_with_two_ids_104b02ba @ 0x104b02ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a new object instance and registers it with a parent container using two
 *   identifier values.
 * summary:
 *   The function allocates a new object via cls_105b7994_new and stores the pointer in
 *   param_1. It calls a virtual method on an object obtained from
 *   get_or_create_singleton_object_104ea7f6, passing param_2. It then invokes two functions
 *   at 0x104afcb2 with arguments 1 and 2, respectively, passing values derived from puVar1
 *   and piVar2. Finally, it calls call_helper_on_field_at_offset_0x40 on piVar2.
 * @end */
void usb_task_mgr_init(int *param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int *piVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  puVar1 = (uint32_t *)usb_msc_session_get_instance();
  piVar2 = (int *)get_or_create_singleton_object_104ea7f6();
  usb_msc_session_init((UsbMscSession *)(uintptr_t)(puVar1),param_2);
  (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2,param_2);
  usb_task_mgr_init_vendor_ctx(param_1);
  iVar3 = usb_event_task_new((uint32_t *)0x0,2);
  *param_1 = iVar3;
  (((vtbl_entry*)(*(int *)(iVar3 + 0x10)))[3].fn)(iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0x10)))[3].adj,0);
  usb_event_task_register_mode((int)(*param_1), (uint32_t)(1), (uint32_t)(*puVar1), (uint32_t)(0));
  iVar3 = *param_1;
  uVar4 = FUN_104eac02((int)(piVar2));
  uVar5 = FUN_104eabfc((int)(piVar2));
  usb_event_task_register_mode((int)(iVar3), (uint32_t)(2), (uint32_t)(uVar4), (uint32_t)(uVar5));
  get_or_init_sram_block_104b3d52();
  uVar4 = call_two_helpers_and_return_104b3df8();
  usb_msc_session_set_transport((UsbMscSession *)(uintptr_t)(puVar1),(void *)(uintptr_t)uVar4);
  if (*param_1 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = *param_1 + 0x1c;
  }
  FUN_104eab7a((int)(piVar2), (uint32_t)(iVar3));
  call_helper_on_field_at_offset_0x40(piVar2,param_2);
  return;
}

/* @k10d invoke_virtual_slot_with_zero @ 0x104b03a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers then invokes virtual slot 3 of an object with argument 0.
 * summary:
 *   The function first calls get_or_init_sram_buffer_104af136 and
 *   call_three_init_routines_104af1dc. It then loads a pointer from offset 0x10 of the
 *   object in param_1 and performs a virtual call to slot 3 (offset 0x24) with a this-
 *   adjustment from offset 0x20 and a single argument of 0. The specific subsystem is not
 *   identifiable from the available callees.
 * @end */
void usb_task_mgr_start(int *param_1, uint32_t param_x1)

{
  int iVar1;
  
  usb_msc_session_start((UsbMscSession *)(uintptr_t)((uint32_t *)usb_msc_session_get_instance()));
  iVar1 = *(int *)(*param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[4].fn)(*param_1 + (int)((vtbl_entry*)(iVar1))[4].adj,0);
  return;
}

/* @k10d invoke_virtual_slot_two_and_call_two_helpers @ 0x104b03d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object if non-null, then calls two unnamed helper
 *   functions.
 * summary:
 *   Reads the first pointer from param_1; if non-null, performs a Cfront-style virtual call
 *   to slot 2 (offset 0x10 in the vtable pointer, slot index (0xc-4)/8=1? actually
 *   (0xc-4)/8=1, wait: offset 0xc in vtable means slot (0xc-4)/8 = 1, but the this-adjust
 *   is from offset 8. Let me re-read: `(**(code **)(*(int *)(iVar1 + 0x10) + 0xc))` -
 *   vtable ptr at iVar1+0x10, entry at +0xc. Slot = (0xc - 4)/8 = 1. So it's slot 1, not 2.
 *   The this-adjust is `*(short *)(*(int *)(iVar1 + 0x10) + 8)`. It passes 3 as the second
 *   argument. Then calls get_or_init_sram_buffer_104af136 and release_three_object_handles
 *   unconditionally. The callees are unnamed, so the subsystem is unclear.
 * @end */
void usb_task_mgr_teardown(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x10)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x10) + 8) + iVar1,3);
  }
  usb_msc_session_teardown((UsbMscSession *)(uintptr_t)((int *)(uint32_t)usb_msc_session_get_instance()));
  return;
}

/* @k10d call_single_helper_on_object_104b0406 @ 0x104b0406
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the first word of the passed object pointer.
 * summary:
 *   The function takes a pointer to an undefined4, dereferences it, and passes that value
 *   as the sole argument to kernel_diag_taskstack. It is called as virtual method slot 5 of
 *   class cls_105b8204. No other operations or side effects are visible in the pseudocode.
 * @end */
void usb_task_mgr_diag_stack(uint32_t *param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((*param_1)));
  return;
}

/* @k10d FUN_104b0416 @ 0x104b0416
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_task_mgr_set_callback(int *param_1,uint32_t param_2)

{
  *(uint32_t *)(*param_1 + 0x30) = param_2;
  return;
}

/* @k10d FUN_104b041e @ 0x104b041e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_task_mgr_set_transport(int *param_1,uint32_t param_2)

{
  *(uint32_t *)(*param_1 + 0x2c) = param_2;
  return;
}

/* @k10d FUN_104b0426 @ 0x104b0426
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int usb_task_mgr_get_ep_iface(int *param_1)

{
  int iVar1;
  
  if (*param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *param_1 + 0x18;
  }
  return iVar1;
}

/* @k10d FUN_104b0436 @ 0x104b0436
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after call_single_helper_on_object_104b0406 0x104b0406)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int usb_task_mgr_get_vendor_iface(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 8) + 4;
  }
  return iVar1;
}

/* @k10d forward_params_to_unnamed_callee @ 0x104b0446
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an integer from get_or_init_sram_buffer_104af136 and forwards it with the
 *   caller's arguments to build_pointer_array_from_sources.
 * summary:
 *   This function acts as a thin wrapper. It calls get_or_init_sram_buffer_104af136 to
 *   obtain an integer value, then passes that value along with param_2, param_3, and
 *   param_4 to build_pointer_array_from_sources. No other side effects or memory operations
 *   are visible in the pseudocode.
 * @end */
void usb_task_mgr_init_luns(uint32_t param_1,void *param_2,void *param_3,int param_4)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)usb_msc_session_get_instance();
  usb_msc_session_init_luns((UsbMscSession *)(uintptr_t)(iVar1),(void **)param_2,(void **)param_3,param_4);
  return;
}

/* @k10d alloc_and_zero_small_struct_104b046c @ 0x104b046c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte heap block (or uses a provided pointer) and zeroes its three words.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0xc) to obtain a 12-byte block; on success (or if
 *   a non-NULL pointer was passed) it writes 0 to the first three 32-bit words of the
 *   block. The allocated pointer is not returned to the caller, so the caller must already
 *   hold a reference or this is a fire-and-forget initialization helper. No camera-specific
 *   MMIO or subsystem behavior is visible.
 * @end */
void usb_task_mgr_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b0490 @ 0x104b0490
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_task_mgr_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d init_object_with_two_ids_104b04a8 @ 0x104b04a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_task_mgr_init_vendor_ctx(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  iVar1 = (uint32_t)(uintptr_t)settings_disp_mgr_get_instance();
  uVar3 = *(uint32_t *)(iVar1 + 4);
  uVar2 = (uint32_t)settings_snap_new((SettingsSnapshot *)(uintptr_t)((uint32_t *)0x0));
  *(uint32_t *)((int)param_1 + 4) = uVar2;
  iVar1 = (int)cls_105d8b38_new(0);
  *(int *)((int)param_1 + 8) = iVar1;
  *(uint32_t *)(iVar1 + 8) = *(uint32_t *)((int)param_1 + 4);
  *(uint32_t *)(*(int *)((int)param_1 + 8) + 0x10) = uVar3;
  uVar2 = (uint32_t)(uintptr_t)usb_msc_session_get_instance();
  usb_msc_session_set_ext_arg((UsbMscSession *)(uintptr_t)(uVar2),*(uint32_t *)((int)param_1 + 8));
  return;
}
