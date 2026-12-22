/*
 * CameraModeOpsB (63 camera mode/shooting helpers from 255_, VA 0x104ea168..0x104eb596)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104ea168..0x104eb596.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_mode_ops_b.h"
#include "object_base.h"
#include "ui_mode_subsys_mgr.h"
#include "usb_pipe_pair_base.h"
#include "usb_ctrl_dispatcher.h"
#include "rtos_heap_pool.h"
#include "usb_device_facade.h"
#include "sys_buf_state_ops_a.h"
#include "sys_buf_state_ops_b.h"
#include "state_buf_ops_b.h"
#include "usb_fsm_base.h"
#include "sys_param_mgr.h"
#include "shooting_param_mgr.h"
#include "state_buf_ops_a.h"
#include "camera_mode_ops_a.h"
#include "runtime_list_ops.h"
#include "camera_mode_ops_c.h"

/* @k10d return_0_stub_104ea168 @ 0x104ea168
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea168(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea16c @ 0x104ea16c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea16c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea170 @ 0x104ea170
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea170(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea174 @ 0x104ea174
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea174(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea178 @ 0x104ea178
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea178(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea17c @ 0x104ea17c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea17c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea180 @ 0x104ea180
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea180(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea184 @ 0x104ea184
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea184(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea188 @ 0x104ea188
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea188(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea18c @ 0x104ea18c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea18c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea190 @ 0x104ea190
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea190(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea194 @ 0x104ea194
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea194(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea198 @ 0x104ea198
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea198(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea19c @ 0x104ea19c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea19c(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea1a0 @ 0x104ea1a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1a0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1a4 @ 0x104ea1a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1a4(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1a8 @ 0x104ea1a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1a8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1ac @ 0x104ea1ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1ac(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1b0 @ 0x104ea1b0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1b0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1b4 @ 0x104ea1b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1b4(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea1b8 @ 0x104ea1b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea1b8(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea1bc @ 0x104ea1bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1bc(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea1c0 @ 0x104ea1c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea1c0(void)

{
  return 0;
}

/* @k10d cls_105c2050_new @ 0x104ea1c4
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105c2050; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c2050 (vtable 0x105c2050, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105c2050; returns param_1
 * @end */

uint32_t * cls_105c2050_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1c), param_1 != (uint32_t *)0x0)) {
    ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)((uint32_t *)(param_1 + 1)));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)((param_1 + 2))));
    *param_1 = 0x105c2050/*ROM*/;
    param_1[1] = 0x105c2098/*ROM*/;
    param_1[2] = 0x105c20b0/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
  }
  return param_1;
}

/* @k10d cls_105c2050_delete @ 0x104ea236
 * name: verified (structural evidence: stores vtable 0x105c2050 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2050 (vtable 0x105c2050): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2050 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c2050_delete(cls_105c2050 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2050 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2050/*ROM*/);
    param_1->field_0x4 = 0x105c2098/*ROM*/;
    param_1->field_0x8 = 0x105c20b0/*ROM*/;
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    ui_event_iface_base_delete((UiEventIfaceBase *)(void *)(&param_1->base_1059e490), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_7_104ea29c @ 0x104ea29c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 7 of the object stored at offset 0x14 of the input object and
 *   returns the result.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x14 to obtain a sub-object. It then
 *   performs a virtual call to slot 7 (offset 0x3c) of that sub-object's vtable, applying
 *   the this-adjustment from offset 0x38. The return value of the virtual call is returned
 *   directly. No specific camera subsystem behavior is evident from the pseudocode alone.
 * @end */

uint32_t invoke_virtual_slot_7_104ea29c(cls_105c2050 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(uint32_t*)(param_1->field_0x14);
  uVar1 = (((vtbl_entry*)(iVar2))[7].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar2))[7].adj);
  return uVar1;
}

/* @k10d invoke_virtual_slot_8_on_member @ 0x104ea2b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_8_on_member(cls_105c2050 *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(uint32_t*)(param_1->field_0x14);
  uVar1 = (((vtbl_entry*)(iVar2))[8].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar2))[8].adj,param_2);
  return uVar1;
}

/* @k10d dispatch_virtual_call_on_flag @ 0x104ea2d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_virtual_call_on_flag(cls_105c2050 *param_1,uint param_2)

{
  uint32_t uVar1;
  int *piVar2;
  int iVar3;
  
  uVar1 = 0;
  if ((param_2 & 0xffff0000) == 0x1170000) {
    iVar3 = *(uint32_t*)(param_1->field_0x14);
    uVar1 = (((vtbl_entry*)(iVar3))[9].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar3))[9].adj,param_2);
  }
  else {
    piVar2 = (void*)(param_1->field_0x10);
    if (piVar2 != (int *)0x0) {
      uVar1 = (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2,param_2);
    }
  }
  return uVar1;
}

/* @k10d return_1_stub_104ea326 @ 0x104ea326
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after dispatch_virtual_call_on_flag 0x104ea2d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea326(void)

{
  return 1;
}

/* @k10d dispatch_mode_event_request @ 0x104ea32a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Dispatches a mode event request by invoking a virtual method on one of two objects
 *   selected by the high bits of the request word.
 * summary:
 *   The function checks if the high 16 bits of param_2 equal 0x13. If so, it dereferences
 *   the object pointer at param_1+0x14 and calls its virtual slot at offset 0x5c (slot 11).
 *   Otherwise, it dereferences the object pointer at param_1+0xc and calls its virtual slot
 *   at offset 0x1c (slot 3). The this-pointer for the virtual call is adjusted by the short
 *   value stored at the corresponding offset minus 4 (0x58 or 0x18). This acts as a
 *   polymorphic dispatcher for mode events, likely routing specific event types to
 *   different handler objects within the mode state structure.
 * @end */

/* forwards the event code (r5) and its argument (r6) unchanged into the virtual call
 * (stock touches only r4; qemu FRN_ARITY arity 3) */
void dispatch_mode_event_request(cls_105c2050 *param_1,uint param_2,uint32_t param_3)

{
  int iVar1;
  
  if ((param_2 & 0xffff0000) == 0x130000) {
    iVar1 = *(uint32_t *)(param_1->field_0x14);
    (((vtbl_entry*)(iVar1))[11].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[11].adj, param_2, param_3);
  }
  else {
    iVar1 = *(uint32_t *)(param_1->field_0xc);
    (((vtbl_entry*)(iVar1))[3].fn)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar1))[3].adj, param_2, param_3);
  }
  return;
}

/* @k10d copy_fields_into_linked_object @ 0x104ea372
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Copies three fields from param_1 into an object obtained via
 *   get_or_create_sram_object_1039fa94 and stores the pointer at param_1+0x14.
 * summary:
 *   Calls get_or_create_sram_object_1039fa94 to get a base pointer, dereferences offset +4
 *   to get a target object, and stores that target at param_1+0x14. It then copies the
 *   value at param_1+0x18 into target+0x9c, param_1+0xc into target+0x2c, and param_1+0x10
 *   into target+0x30. The caller is a virtual method slot 3 of cls_1059c10c, but the
 *   specific camera subsystem is not determinable from the code alone.
 * @end */

void copy_fields_into_linked_object(void *param_1)

{
  int iVar1;
  
  iVar1 = (uint32_t)(uintptr_t)ui_mode_subsys_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  *(int *)((int)param_1 + 0x14) = iVar1;
  *(uint32_t *)(iVar1 + 0x9c) = *(uint32_t *)((int)param_1 + 0x18);
  *(uint32_t *)(*(int *)((int)param_1 + 0x14) + 0x2c) = *(uint32_t *)((int)param_1 + 0xc);
  *(uint32_t *)(*(int *)((int)param_1 + 0x14) + 0x30) = *(uint32_t *)((int)param_1 + 0x10);
  return;
}

/* @k10d invoke_virtual_slot_12_104ea3ae @ 0x104ea3ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_12_104ea3ae(cls_105c2050 *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = *(uint32_t *)(param_1->field_0x14);
  (((vtbl_entry*)(iVar1))[12].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[12].adj,param_2);
  return;
}

/* @k10d invoke_virtual_slot_13_104ea3ca @ 0x104ea3ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_13_104ea3ca(cls_105c2050 *param_1)

{
  int iVar1;
  
  iVar1 = *(uint32_t *)(param_1->field_0x14);
  (((vtbl_entry*)(iVar1))[13].fn)((int)param_1->field_0x14 + (int)((vtbl_entry*)(iVar1))[13].adj);
  return;
}

/* @k10d cls_105c20d0_new @ 0x104ea3e6
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105c20d0; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c20d0 (vtable 0x105c20d0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105c20d0; returns param_1
 * @end */

cls_105b81b0 * cls_105c20d0_new(cls_105c20d0 *param_1)

{
  if ((param_1 != (cls_105c20d0 *)0x0) ||
     (param_1 = (cls_105c20d0 *)heap_alloc((void *)0x10), (cls_105b81b0 *)param_1 != (cls_105b81b0 *)0x0)) {
    usb_pipe_pair_base_new((UsbPipePairBase *)(uintptr_t)((cls_105b81b0 *)param_1));
    ((cls_105b81b0 *)param_1)->field_0x0 = 0x105c20d0/*ROM*/;
    ((cls_105b81b0 *)param_1)->field1_0x4 = 0;
    ((cls_105b81b0 *)param_1)->field2_0x8 = 0;
    ((cls_105b81b0 *)param_1)->field3_0xc = 0;
  }
  return (cls_105b81b0 *)param_1;
}

/* @k10d cls_105c20d0_delete @ 0x104ea42a
 * name: verified (structural evidence: stores vtable 0x105c20d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c20d0 (vtable 0x105c20d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c20d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105c20d0_delete(cls_105c20d0 *param_1,uint param_2)

{
  if (param_1 != (cls_105c20d0 *)0x0) {
    param_1->field_0x0 = 0x105c20d0/*ROM*/;
    usb_pipe_pair_base_delete((UsbPipePairBase *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_104ea460 @ 0x104ea460
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after cls_105c20d0_delete 0x104ea42a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea460(void)

{
  return 1;
}

/* @k10d FUN_104ea464 @ 0x104ea464
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 255_debug_menu_settings (address-natural: after cls_105c20d0_delete 0x104ea42a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104ea464(int param_1)

{
  if (*(int *)(param_1 + 8) != 0) {
    *(uint32_t *)(param_1 + 8) = 0;
  }
  return;
}

/* @k10d invoke_object_method_if_enabled @ 0x104ea474
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Checks an enable flag via a helper and, if set, invokes virtual slot 3 on a sub-object,
 *   returning the success status.
 * summary:
 *   The function reads a field at offset 8 of the input object and passes it to
 *   release_object_member_and_flag. If the helper returns non-zero, it clears the field at
 *   offset 12 and retrieves a pointer from offset 4. It then performs a virtual call to
 *   slot 3 (offset 0x1c) on that sub-object with a this-adjustment and a zero argument. The
 *   function returns 0 if the sub-object is null or the virtual call returns 0, otherwise
 *   it returns 1.
 * @end */

uint32_t invoke_object_method_if_enabled(cls_105c20d0 *param_1)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = usb_ctrl_dispatcher_reset((UsbCtrlDispatcher *)(uintptr_t)(param_1->field_0x8));
  if (iVar2 == 0) {
    uVar3 = 0;
  }
  else {
    param_1->field_0xc = 0;
    piVar1 = (int *)param_1->field_0x4;
    if ((piVar1 != (int *)0x0) &&
       (iVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0),
       iVar2 == 0)) {
      return 0;
    }
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d get_status_or_default_five @ 0x104ea4be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns a status code from a callee if an object field is zero, otherwise returns 5.
 * summary:
 *   Checks the integer at offset 0xc of the object pointed to by param_1. If it is zero,
 *   calls dispatch_on_state_field_104ea53c with the object pointer and returns its result.
 *   If the field is non-zero, returns the constant 5. The role of the object and the
 *   meaning of the status codes are not determinable from the provided pseudocode and
 *   unknown callee.
 * @end */

int get_status_or_default_five(cls_105c20d0 *param_1)

{
  int iVar1;
  
  if (param_1->field_0xc == 0) {
    iVar1 = dispatch_on_state_field_104ea53c((int)param_1);
  }
  else {
    iVar1 = 5;
  }
  return iVar1;
}

/* @k10d call_virtual_slot_and_fallback_104ea4d6 @ 0x104ea4d6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and calls a fallback function if the result is
 *   not 5.
 * summary:
 *   The function dereferences a pointer at offset 4 of param_1 to get an object pointer. It
 *   then performs a virtual call to slot 7 (offset 0x3c) of that object's vtable, passing
 *   the object as the first argument. If the return value of this virtual call is not 5, it
 *   calls dispatch_on_state_field_104ea53c with the original param_1 and returns that
 *   result. Otherwise, it returns 5.
 * @end */

__attribute__((noinline, noipa)) int call_virtual_slot_and_fallback_104ea4d6(cls_105c20d0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  iVar1 = (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[7].adj);
  if (iVar1 != 5) {
    iVar1 = dispatch_on_state_field_104ea53c((int)param_1);
  }
  return iVar1;
}

/* @k10d return_5_stub_104ea504 @ 0x104ea504
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after call_virtual_slot_and_fallback_104ea4d6 0x104ea4d6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_5_stub_104ea504(void)

{
  return 5;
}

/* @k10d call_virtual_slot_and_fallback_104ea508 @ 0x104ea508
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and calls a fallback function if the result is
 *   not 5.
 * summary:
 *   The function dereferences a pointer at offset 4 of param_1 to get an object pointer. It
 *   then performs a virtual call to slot 9 (offset 0x4c) on that object, passing the object
 *   pointer adjusted by a short value at offset 0x48. If the return value of this virtual
 *   call is not 5, it calls dispatch_on_state_field_104ea53c with the original param_1 and
 *   returns that result. Otherwise, it returns 5.
 * @end */

__attribute__((noinline, noipa)) int call_virtual_slot_and_fallback_104ea508(cls_105c20d0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  iVar1 = (((vtbl_entry*)(iVar1))[9].fn)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[9].adj);
  if (iVar1 != 5) {
    iVar1 = dispatch_on_state_field_104ea53c((int)param_1);
  }
  return iVar1;
}

/* @k10d FUN_104ea536 @ 0x104ea536
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 255_debug_menu_settings (address-natural: after call_virtual_slot_and_fallback_104ea508 0x104ea508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104ea536(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d dispatch_on_state_field_104ea53c @ 0x104ea53c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Loops calling one of three handlers based on the value at offset 0xc of the input
 *   struct until the result is not 2 or 4.
 * summary:
 *   Reads the 4-byte field at param_1+0xc and branches: value 1 calls
 *   set_field_and_query_object(param_1), value 2 calls check_and_clear_flag_on_result(),
 *   otherwise calls set_flag_and_call_helper_104ea572(param_1). The returned value is re-
 *   tested in a do-while loop, repeating the dispatch while it equals 2 or 4, then returns
 *   the final value. No camera-specific subsystem is identifiable from the pseudocode or
 *   the unnamed callees.
 * @end */

__attribute__((noinline, noipa)) int dispatch_on_state_field_104ea53c(int param_1)

{
  int iVar1;
  
  do {
    if (*(int *)(param_1 + 0xc) == 1) {
      iVar1 = set_field_and_query_object(param_1);
    }
    else if (*(int *)(param_1 + 0xc) == 2) {
      iVar1 = check_and_clear_flag_on_result((uint32_t)param_1);
    }
    else {
      iVar1 = set_flag_and_call_helper_104ea572(param_1);
    }
  } while ((iVar1 == 2) || (iVar1 == 4));
  return iVar1;
}

/* @k10d set_flag_and_call_helper_104ea572 @ 0x104ea572
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t set_flag_and_call_helper_104ea572(int param_1)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0xc) = 1;
  uVar1 = usb_ctrl_dispatcher_bind_ep0((UsbCtrlDispatcher *)(uintptr_t)(*(int *)(param_1 + 8)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 4));
  return uVar1;
}

/* @k10d set_field_and_query_object @ 0x104ea590
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Sets a field at offset 0xc to 2, calls a helper on the object at offset 8, and clears
 *   the field if the helper returns 2 or 4.
 * summary:
 *   The function writes the constant 2 to the 4-byte field at param_1 + 0xc. It then
 *   dereferences the pointer at param_1 + 8 and passes it to
 *   invoke_object_method_with_three_words. If the return value from
 *   invoke_object_method_with_three_words is 2 or 4, the field at param_1 + 0xc is reset to
 *   0. The return value of invoke_object_method_with_three_words is returned to the caller.
 * @end */

__attribute__((noinline, noipa)) int set_field_and_query_object(int param_1)

{
  int iVar1;
  
  *(uint32_t *)(param_1 + 0xc) = 2;
  iVar1 = usb_ctrl_dispatcher_handle_setup((UsbCtrlDispatcher *)(uintptr_t)(*(int **)(param_1 + 8)));
  if ((iVar1 == 4) || (iVar1 == 2)) {
    *(uint32_t *)(param_1 + 0xc) = 0;
  }
  return iVar1;
}

/* @k10d check_and_clear_flag_on_result @ 0x104ea5bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a field from param_1, clears another field if the result is 2 or 4,
 *   and returns the result.
 * summary:
 *   The function reads the integer at offset 0x8 of the object pointed to by param_1 and
 *   passes it to invoke_virtual_slot_4_104b27c8. If the returned value is 2 or 4, it writes
 *   0 to the field at offset 0xc of the object. The return value from the callee is passed
 *   back to the caller. The specific role of the fields and the callee is not determinable
 *   from the provided information.
 * @end */

__attribute__((noinline, noipa)) int check_and_clear_flag_on_result(int param_1)

{
  int iVar1;
  
  iVar1 = usb_ctrl_dispatcher_on_data_done((UsbCtrlDispatcher *)(uintptr_t)(*(int *)(param_1 + 8)));
  if ((iVar1 == 2) || (iVar1 == 4)) {
    *(uint32_t *)(param_1 + 0xc) = 0;
  }
  return iVar1;
}

/* @k10d get_cached_high_nibble @ 0x104ea604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

byte get_cached_high_nibble(void)

{
  if (cRam80010c54 == '\0') {
    bRam80010c55 = DAT_50000109 & 0xf0;
    cRam80010c54 = '\x01';
  }
  return bRam80010c55;
}

/* @k10d read_dat_50000000_upper_nibble @ 0x104ea632
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Returns the upper nibble (bits 12-15) of the 16-bit value at DAT_50000000.
 * summary:
 *   The function reads the global variable DAT_50000000 and masks it with 0xf000 to extract
 *   bits 12 through 15. It returns this masked value as a ushort. No other memory locations
 *   are accessed and no functions are called.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_dat_50000000_upper_nibble(void)

{
  return _DAT_50000000 & 0xf000;
}

/* @k10d cls_105c23c4_new @ 0x104ea72e
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105c23c4; returns param_1)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c23c4 (vtable 0x105c23c4, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105c23c4; returns param_1
 * @end */

__attribute__((noinline, noipa)) int cls_105c23c4_new(cls_105c23c4 *param_1)

{
  if ((param_1 != (cls_105c23c4 *)0x0) ||
     (param_1 = (cls_105c23c4 *)heap_alloc((void *)0x1c), param_1 != (cls_105c23c4 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    param_1->field_0x14 = (uintptr_t)((void *)0x105c23c4/*ROM*/);
    param_1->field_0x18 = 0x101d;
  }
  return (int)param_1;
}

/* @k10d cls_105c23c4_delete @ 0x104ea76c
 * name: verified (structural evidence: stores vtable 0x105c23c4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c23c4 (vtable 0x105c23c4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c23c4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c23c4_delete(cls_105c23c4 *param_1,uint param_2)

{
  if (param_1 != (cls_105c23c4 *)0x0) {
    param_1->field_0x14 = (uint)(0x105c23c4);
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d set_state_and_increment_counter @ 0x104ea7a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls a helper, sets a state field based on param_1[6], and increments a global
 *   counter.
 * summary:
 *   The function first calls release_object_members with the object pointer. It then checks
 *   the value at offset 0x18 (param_1[6]) of the object: if it is 0x1000, it passes 0x2005
 *   to initialize_linked_struct_fields; otherwise (including 0x101d), it passes 0x2000.
 *   Finally, it increments the global variable at 0x80010908 and returns 1. The specific
 *   camera subsystem is not identifiable from the provided pseudocode and unknown callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t set_state_and_increment_counter(cls_105c23c4 *param_1)

{
  uint32_t uVar1;
  
  release_object_members(&param_1->base_105bbbb4);
  if (param_1->field_0x18 == 0x1000) {
    uVar1 = 0x2005;
  }
else {
    uVar1 = 0x2000;
  }
  initialize_linked_struct_fields(&param_1->base_105bbbb4,uVar1);
  _DAT_80010908/*SDRAM*/ = _DAT_80010908/*SDRAM*/ + 1;
  return 1;
}

/* @k10d get_or_create_singleton_object_104ea7f6 @ 0x104ea7f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void * get_or_create_singleton_object_104ea7f6(void)

{
  if (iRam80059ff8 == 0) {
    iRam80059ff8 = 1;
    cls_105c26f0_new((cls_105c26f0 *)0x80059f5c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010c7c/*SDRAM*/);
  }
  return (void *)0x80059f5c/*SDRAM*/;
}

/* @k10d init_camera_pipeline_objects @ 0x104ea82e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a suite of subsystem objects and buffers, storing pointers in
 *   the object structure.
 * summary:
 *   Allocates multiple heap objects (sizes 0xc8, 0x30, 0x102c, 0x18, 0x28, 0x44, 0x80,
 *   0x54) and two 0x20000-byte memory pool blocks. Initializes these objects via
 *   constructors and virtual calls, linking them together by storing pointers in the
 *   object's fields (offsets 0x4 to 0x3c). Finally, calls three helper functions
 *   (allocate_and_register_subobjects, initialize_object_subsystems_104eb426,
 *   initialize_object_subsystem_104eb5da) passing the object and its newly allocated
 *   components.
 * @end */

__attribute__((noinline, noipa)) uint32_t init_camera_pipeline_objects(cls_105c26f0 *param_1)

{
  void *puVar1;
  void *puVar2;
  cls_105bce58 *pcVar3;
  cls_105bca40 *pcVar4;
  int iVar5;
  void *pvVar6;
  cls_105bd140 *pcVar7;
  cls_105bc4d8 *pcVar8;
  cls_105bc1c4 *pcVar9;
  void *puVar10;
  void *puVar11;
  void *puVar12;
  void *puVar13;
  void *puVar14;
  uint32_t *puVar15;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[5];
    uint8_t pad_0_[16];
    uint32_t uStack_10;
    uint32_t uStack_c;
  } frame_;
  puVar15 = (uint32_t *)frame_.auStack_34;
  frame_.uStack_10 = 1;
  puVar2 = (void *)heap_alloc((void *)200);
  if (puVar2 == 0) {
    puVar2 = (void *)0x0;
  }
  else {
    alloc_and_zero_struct_104e3164(puVar2);
  }
  param_1->field_0x4 = (uintptr_t)(puVar2);
  pcVar3 = (cls_105bce58 *)heap_alloc((void *)0x30);
  if (pcVar3 == (cls_105bce58 *)0x0) {
    pcVar3 = (cls_105bce58 *)0x0;
  }
  else {
    cls_105bce58_new(pcVar3);
  }
  param_1->field_0x8 = (uintptr_t)((void *)pcVar3);
  if (pcVar3 != (cls_105bce58 *)0x0) {
    FUN_104e07f0((int)(pcVar3),param_1->field_0x4);
  }
  pcVar4 = (cls_105bca40 *)heap_alloc((void *)0x102c);
  if (pcVar4 == (cls_105bca40 *)0x0) {
    pcVar4 = (cls_105bca40 *)0x0;
  }
  else {
    cls_105bca40_new(pcVar4);
  }
  param_1->field_0xc = (uintptr_t)((void *)pcVar4);
  if (pcVar4 != (cls_105bca40 *)0x0) {
    pcVar4[0x101].field_0x4 = param_1->field_0x4;
  }
  puVar2 = (void *)get_shared_sram_buffer();
  param_1->field_0x10 = (uintptr_t)(puVar2);
  if (puVar2 != 0) {
    if (param_1->field_0xc == 0) {
      puVar1 = (void *)0x0;
    }
    else {
      puVar1 = (void *)((uintptr_t)(param_1->field_0xc + 8));
    }
    *(void **)((char*)puVar2 + 0x80) = puVar1;
  }
  iVar5 = (int)(uintptr_t)usb_device_facade_get_instance();
  if (iVar5 == 0) {
    frame_.uStack_c = 0;
  }
  else {
    frame_.uStack_c = usb_device_facade_get_hdc_iface();
  }
  pvVar6 = (void *)get_system_heap();
  puVar2 = (void *)heap_alloc((void *)0x18);
  if (puVar2 == 0) {
    puVar2 = (void *)0x0;
  }
  else {
    alloc_and_zero_small_struct_104e125e(puVar2);
  }
  param_1->field_0x14 = (uintptr_t)(puVar2);
  if (pvVar6 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = mempool_get_block(pvVar6,(void *)0x20000,3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x14));
  if (puVar2 != 0) {
    *(uint8_t *)((int)puVar15 + 3) = 1;
    frame_.uStack_10 = FUN_104e1294((uint32_t *)(puVar2), (uint)(iVar5), (uint)(iVar5 + 0x10000), (uint32_t)(0x10000), (uint8_t)(1));   /* stack arg: stock stores it at @(r15+3, byte) */
  }
  puVar2 = (void *)heap_alloc((void *)0x18);
  if (puVar2 == 0) {
    puVar2 = (void *)0x0;
  }
  else {
    alloc_and_zero_small_struct_104e125e(puVar2);
  }
  param_1->field_0x18 = (uintptr_t)(puVar2);
  if (pvVar6 != 0) {
    iVar5 = mempool_get_block(pvVar6,(void *)0x20000,3);
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x18));
  if (puVar2 != 0) {
    *(uint8_t *)((int)puVar15 + 3) = 1;
    frame_.uStack_10 = FUN_104e1294((uint32_t *)(puVar2), (uint)(iVar5), (uint)(iVar5 + 0x10000), (uint32_t)(0x10000), (uint8_t)(1));   /* stack arg: stock stores it at @(r15+3, byte) */
  }
  puVar2 = (void *)heap_alloc((void *)0x28);
  if (puVar2 == 0) {
    puVar2 = (void *)0x0;
  }
  else {
    allocate_and_zero_struct_104e0340(puVar2);
  }
  param_1->field_0x30 = (uintptr_t)(puVar2);
  pcVar7 = (cls_105bd140 *)heap_alloc((void *)0x44);
  if (pcVar7 == (cls_105bd140 *)0x0) {
    pcVar7 = (cls_105bd140 *)0x0;
  }
  else {
    cls_105bd140_new(pcVar7);
  }
  param_1->field_0x34 = (uintptr_t)((void *)pcVar7);
  if (pcVar7 != (cls_105bd140 *)0x0) {
    FUN_104e0d3a((uint32_t *)(pcVar7), (uint32_t)(param_1->field_0x18), (uint32_t)(frame_.uStack_c));
  }
  puVar2 = (void *)((uintptr_t)(param_1->field_0x8));
  if (puVar2 != 0) {
    puVar10 = (void *)((uintptr_t)(param_1->field_0x30));
    puVar11 = (void *)((uintptr_t)(param_1->field_0x14));
    puVar1 = (void *)((uintptr_t)(param_1->field_0x34));
    puVar13 = (void *)((uintptr_t)(param_1->field_0xc));
    *puVar15 = param_1->field_0x10;
    puVar15[1] = (uintptr_t)(puVar1);
    puVar15[2] = (uintptr_t)(puVar13);
    FUN_104e07ca((int)(puVar2), (uint32_t)(frame_.uStack_c), (uint32_t)(puVar10), (uint32_t)(puVar11), (uint32_t)(*puVar15), (uint32_t)(puVar15[1]), (uint32_t)(puVar15[2]));
  }
  if (param_1->field_0xc != 0) {
    FUN_104e0620((int)(param_1->field_0xc), (uint32_t)(param_1->field_0x10));
  }
  pcVar8 = (cls_105bc4d8 *)heap_alloc((void *)0x80);
  if (pcVar8 == (cls_105bc4d8 *)0x0) {
    pcVar8 = (cls_105bc4d8 *)0x0;
  }
  else {
    cls_105bc4d8_new(pcVar8);
  }
  param_1->field_0x38 = (uintptr_t)((void *)pcVar8);
  if (pcVar8 != (cls_105bc4d8 *)0x0) {
    puVar2 = (void *)((uintptr_t)(param_1->field_0x18));
    puVar1 = (void *)((uintptr_t)(param_1->field_0x30));
    puVar10 = (void *)((uintptr_t)(param_1->field_0x10));
    puVar11 = (void *)((uintptr_t)(param_1->field_0x34));
    *puVar15 = frame_.uStack_c;
    puVar15[1] = (uintptr_t)(puVar11);
    frame_.uStack_10 = FUN_104dfad6((int)(pcVar8), (uint32_t)(puVar2), (uint32_t)(puVar1), (uint32_t)(puVar10), (uint32_t)(*puVar15), (uint32_t)(puVar15[1]));
  }
  if (param_1->field_0x4 != 0) {
    frame_.uStack_10 = FUN_104e32d6((int)(param_1->field_0x4), (int)(param_1->field_0x38));
  }
  pcVar9 = (cls_105bc1c4 *)heap_alloc((void *)0x54);
  if (pcVar9 == (cls_105bc1c4 *)0x0) {
    pcVar9 = (cls_105bc1c4 *)0x0;
  }
  else {
    cls_105bc1c4_new(pcVar9);
  }
  param_1->field_0x3c = (uintptr_t)((void *)pcVar9);
  if (pcVar9 != (cls_105bc1c4 *)0x0) {
    puVar2 = (void *)((uintptr_t)(param_1->field_0x14));
    puVar1 = (void *)((uintptr_t)(param_1->field_0x30));
    puVar10 = (void *)((uintptr_t)(param_1->field_0x10));
    puVar11 = (void *)((uintptr_t)(param_1->field_0x34));
    *puVar15 = frame_.uStack_c;
    puVar15[1] = (uintptr_t)(puVar11);
    frame_.uStack_10 = FUN_104dfad6((int)(pcVar9), (uint32_t)(puVar2), (uint32_t)(puVar1), (uint32_t)(puVar10), (uint32_t)(*puVar15), (uint32_t)(puVar15[1]));
  }
  if (param_1->field_0x4 != 0) {
    frame_.uStack_10 = FUN_104e32e6((int)(param_1->field_0x4), (int)(param_1->field_0x3c));
  }
  puVar11 = (void *)((uintptr_t)(param_1->field_0x4));
  puVar13 = (void *)((uintptr_t)(param_1->field_0x14));
  puVar12 = (void *)((uintptr_t)(param_1->field_0x18));
  puVar1 = (void *)((uintptr_t)(param_1->field_0x30));
  puVar10 = (void *)((uintptr_t)(param_1->field_0x10));
  puVar2 = (void *)((uintptr_t)(param_1->field_0x3c));
  puVar14 = (void *)((uintptr_t)(param_1->field_0x38));
  *puVar15 = param_1->field_0x34;
  puVar15[1] = (uintptr_t)(puVar1);
  puVar15[2] = (uintptr_t)(puVar10);
  puVar15[3] = (uintptr_t)(puVar2);
  puVar15[4] = (uintptr_t)(puVar14);
  allocate_and_register_subobjects((int)param_1,(uint32_t)(puVar11),(uint32_t)(puVar13),(uint32_t)(puVar12),(uint32_t)(*puVar15),(uint32_t)(puVar15[1]),(uint32_t)(puVar15[2]),(uint32_t)(puVar15[3]), (uint32_t)(puVar15[4]));
  initialize_object_subsystems_104eb426((int)(param_1),(uint32_t)(param_1->field_0x4),(uint32_t)(frame_.uStack_c));
  initialize_object_subsystem_104eb5da((int)(param_1));
  return frame_.uStack_10;
}

/* @k10d FUN_104eab7a @ 0x104eab7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 255_debug_menu_settings (address-natural: after init_camera_pipeline_objects 0x104ea82e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104eab7a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(*(int *)(param_1 + 0xc) + 0x1020) = param_2;
  return;
}

/* @k10d invoke_virtual_slot_two_and_three @ 0x104eab86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on the object at offset 0xc, then virtual slot 3 on the object at
 *   offset 0x90 with argument 0, returning the first result.
 * summary:
 *   The function first calls initialize_object_and_call_virtual_slot_2 on the pointer at
 *   param_1+8. It then performs a virtual call to slot 2 (vtable offset 0x14) on the object
 *   stored at param_1+0xc, passing the this-adjusted pointer. It subsequently calls virtual
 *   slot 3 (vtable offset 0x1c) on the object at param_1+0x90 with a second argument of 0.
 *   The return value of the first virtual call is returned to the caller.
 * @end */

uint32_t invoke_virtual_slot_two_and_three(cls_105c26f0 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  usb_fsm_base_reset_and_start((UsbFsmBase *)(uintptr_t)((void*)(param_1->field_0x8)));
  iVar2 = *(int *)param_1->field_0xc;
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((void *)((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar2))[2].adj));
  iVar2 = *(int *)param_1->field_0x90;
  (((vtbl_entry*)(iVar2))[3].fn)((int)param_1->field_0x90 + (int)((vtbl_entry*)(iVar2))[3].adj,0);
  return uVar1;
}

/* @k10d call_four_initializers_104eabd0 @ 0x104eabd0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Invokes four helper functions in sequence, passing param_1 to the last three.
 * summary:
 *   The function calls destroy_object_members_104eb792 with no arguments, then calls
 *   invoke_virtual_slot_two_on_members_104eb276,
 *   invoke_virtual_slot_two_on_two_objects_104eb596, and invoke_virtual_slot_4_104eb672,
 *   each receiving param_1. It is virtual method slot 4 of cls_105c26f0. No side effects or
 *   global accesses are visible in this function itself.
 * @end */

__attribute__((noinline, noipa)) void call_four_initializers_104eabd0(cls_105c26f0 *param_1)

{
  destroy_object_members_104eb792((uint32_t)param_1);
  invoke_virtual_slot_two_on_members_104eb276((int)param_1);
  invoke_virtual_slot_two_on_two_objects_104eb596((int)param_1);
  invoke_virtual_slot_4_104eb672((int)param_1);
  return;
}

/* @k10d FUN_104eabfc @ 0x104eabfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 255_debug_menu_settings (address-natural: after call_four_initializers_104eabd0 0x104eabd0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104eabfc(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d FUN_104eac02 @ 0x104eac02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 255_debug_menu_settings (address-natural: after call_four_initializers_104eabd0 0x104eabd0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104eac02(int param_1)

{
  return *(uint32_t *)(param_1 + 8);
}

/* @k10d allocate_and_register_subobjects @ 0x104eac1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates 18 distinct objects into consecutive fields of a container, initializes each
 *   via a virtual call, and registers them with a manager.
 * summary:
 *   The function heap-allocates memory for 18 different object types using specific
 *   cls_*_new constructors and stores the pointers in consecutive 4-byte fields of the
 *   struct pointed to by param_1 (offsets 0x40 through 0x80). For each allocated object, it
 *   invokes a virtual method (slot 2) to initialize it with parameters derived from the
 *   function arguments. It then calls a function at 0x104e3288 to register each new object
 *   with a manager (param_2) using unique IDs ranging from 0x1000 to 0x101d. The caller is
 *   a virtual method of cls_105c26f0, indicating this is an initialization routine for a
 *   composite object.
 * @end */

__attribute__((noinline, noipa)) void allocate_and_register_subobjects(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
                 uint32_t param_9)

{
  short sVar1;
  code *pcVar2;
  cls_105be0a0 *pcVar3;
  cls_105bb920 *pcVar4;
  cls_105bdba0 *pcVar5;
  cls_105bf240 *pcVar6;
  cls_105bf53c *pcVar7;
  cls_105be3a8 *pcVar8;
  cls_105be9a0 *pcVar9;
  cls_105bec34 *pcVar10;
  cls_105be63c *pcVar11;
  cls_105befcc *pcVar12;
  cls_105bd454 *pcVar13;
  cls_105bf838 *pcVar14;
  cls_105bd6c8 *pcVar15;
  cls_1062190c *pcVar16;
  cls_10621c08 *pcVar17;
  cls_105c23c4 *pcVar18;
  uint32_t *puVar19;
  uint32_t auStack_2c[2];
  
  puVar19 = (uint32_t *)auStack_2c;
  pcVar3 = (cls_105be0a0 *)heap_alloc((void *)0x18);
  if (pcVar3 == (cls_105be0a0 *)0x0) {
    pcVar3 = (cls_105be0a0 *)0x0;
  }
  else {
    cls_105be0a0_new(pcVar3);
  }
  *(cls_105be0a0 **)(param_1 + 0x40) = pcVar3;
  if (pcVar3 != (cls_105be0a0 *)0x0) {
    sVar1 = *(short *)(pcVar3->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar3->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar3->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1001), (int)(*(uint32_t *)(param_1 + 0x40)));
  pcVar4 = (cls_105bb920 *)heap_alloc((void *)0x1c);
  if (pcVar4 == (cls_105bb920 *)0x0) {
    pcVar4 = (cls_105bb920 *)0x0;
  }
  else {
    cls_105bb920_new(pcVar4);
  }
  *(cls_105bb920 **)(param_1 + 0x44) = pcVar4;
  if (pcVar4 != (cls_105bb920 *)0x0) {
    sVar1 = *(short *)(pcVar4->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar4->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = 0;
    (*pcVar2)((int)&pcVar4->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1002), (int)(*(uint32_t *)(param_1 + 0x44)));
  pcVar5 = (cls_105bdba0 *)heap_alloc((void *)0x18);
  if (pcVar5 == (cls_105bdba0 *)0x0) {
    pcVar5 = (cls_105bdba0 *)0x0;
  }
  else {
    cls_105bdba0_new(pcVar5);
  }
  *(cls_105bdba0 **)(param_1 + 0x48) = pcVar5;
  if (pcVar5 != (cls_105bdba0 *)0x0) {
    sVar1 = *(short *)(pcVar5->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar5->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = 0;
    (*pcVar2)((int)&pcVar5->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1003), (int)(*(uint32_t *)(param_1 + 0x48)));
  pcVar6 = (cls_105bf240 *)heap_alloc((void *)0x18);
  if (pcVar6 == (cls_105bf240 *)0x0) {
    pcVar6 = (cls_105bf240 *)0x0;
  }
  else {
    cls_105bf240_new(pcVar6);
  }
  *(cls_105bf240 **)(param_1 + 0x4c) = pcVar6;
  if (pcVar6 != (cls_105bf240 *)0x0) {
    sVar1 = *(short *)(pcVar6->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar6->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar6->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1004), (int)(*(uint32_t *)(param_1 + 0x4c)));
  pcVar7 = (cls_105bf53c *)heap_alloc((void *)0x3c);
  if (pcVar7 == (cls_105bf53c *)0x0) {
    pcVar7 = (cls_105bf53c *)0x0;
  }
  else {
    cls_105bf53c_new(pcVar7);
  }
  *(cls_105bf53c **)(param_1 + 0x50) = pcVar7;
  if (pcVar7 != (cls_105bf53c *)0x0) {
    sVar1 = *(short *)(pcVar7->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar7->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar7->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1005), (int)(*(uint32_t *)(param_1 + 0x50)));
  pcVar8 = (cls_105be3a8 *)heap_alloc((void *)0x18);
  if (pcVar8 == (cls_105be3a8 *)0x0) {
    pcVar8 = (cls_105be3a8 *)0x0;
  }
  else {
    cls_105be3a8_new(pcVar8);
  }
  *(cls_105be3a8 **)(param_1 + 0x54) = pcVar8;
  if (pcVar8 != (cls_105be3a8 *)0x0) {
    sVar1 = *(short *)(pcVar8->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar8->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar8->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1006), (int)(*(uint32_t *)(param_1 + 0x54)));
  pcVar9 = (cls_105be9a0 *)heap_alloc((void *)0x18);
  if (pcVar9 == (cls_105be9a0 *)0x0) {
    pcVar9 = (cls_105be9a0 *)0x0;
  }
  else {
    cls_105be9a0_new(pcVar9);
  }
  *(cls_105be9a0 **)(param_1 + 0x58) = pcVar9;
  if (pcVar9 != (cls_105be9a0 *)0x0) {
    sVar1 = *(short *)(pcVar9->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar9->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar9->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1007), (int)(*(uint32_t *)(param_1 + 0x58)));
  pcVar10 = (cls_105bec34 *)heap_alloc((void *)0x20);
  if (pcVar10 == (cls_105bec34 *)0x0) {
    pcVar10 = (cls_105bec34 *)0x0;
  }
  else {
    cls_105bec34_new(pcVar10);
  }
  *(cls_105bec34 **)(param_1 + 0x5c) = pcVar10;
  if (pcVar10 != (cls_105bec34 *)0x0) {
    sVar1 = *(short *)(pcVar10->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar10->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar10->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1008), (int)(*(uint32_t *)(param_1 + 0x5c)));
  pcVar11 = (cls_105be63c *)heap_alloc((void *)0x20);
  if (pcVar11 == (cls_105be63c *)0x0) {
    pcVar11 = (cls_105be63c *)0x0;
  }
  else {
    cls_105be63c_new(pcVar11);
  }
  *(cls_105be63c **)(param_1 + 0x60) = pcVar11;
  if (pcVar11 != (cls_105be63c *)0x0) {
    sVar1 = *(short *)(pcVar11->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar11->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar11->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1009), (int)(*(uint32_t *)(param_1 + 0x60)));
  pcVar12 = (cls_105befcc *)heap_alloc((void *)0x1c);
  if (pcVar12 == (cls_105befcc *)0x0) {
    pcVar12 = (cls_105befcc *)0x0;
  }
  else {
    cls_105befcc_new(pcVar12);
  }
  *(cls_105befcc **)(param_1 + 100) = pcVar12;
  if (pcVar12 != (cls_105befcc *)0x0) {
    sVar1 = *(short *)(pcVar12->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar12->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar12->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x101b), (int)(*(uint32_t *)(param_1 + 100)));
  pcVar13 = (cls_105bd454 *)heap_alloc((void *)0x18);
  if (pcVar13 == (cls_105bd454 *)0x0) {
    pcVar13 = (cls_105bd454 *)0x0;
  }
  else {
    cls_105bd454_new(pcVar13);
  }
  *(cls_105bd454 **)(param_1 + 0x68) = pcVar13;
  if (pcVar13 != (cls_105bd454 *)0x0) {
    sVar1 = *(short *)(pcVar13->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar13->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_8;
    (*pcVar2)((int)&pcVar13->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x100d), (int)(*(uint32_t *)(param_1 + 0x68)));
  pcVar14 = (cls_105bf838 *)heap_alloc((void *)0x1c);
  if (pcVar14 == (cls_105bf838 *)0x0) {
    pcVar14 = (cls_105bf838 *)0x0;
  }
  else {
    cls_105bf838_new(pcVar14);
  }
  *(cls_105bf838 **)(param_1 + 0x6c) = pcVar14;
  if (pcVar14 != (cls_105bf838 *)0x0) {
    sVar1 = *(short *)(pcVar14->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar14->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar14->field_0x0 + (int)sVar1,param_4,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x100a), (int)(*(uint32_t *)(param_1 + 0x6c)));
  pcVar15 = (cls_105bd6c8 *)heap_alloc((void *)0x18);
  if (pcVar15 == (cls_105bd6c8 *)0x0) {
    pcVar15 = (cls_105bd6c8 *)0x0;
  }
  else {
    cls_105bd6c8_new(pcVar15);
  }
  *(cls_105bd6c8 **)(param_1 + 0x70) = pcVar15;
  if (pcVar15 != (cls_105bd6c8 *)0x0) {
    sVar1 = *(short *)(pcVar15->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar15->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_8;
    (*pcVar2)((int)&pcVar15->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x100c), (int)(*(uint32_t *)(param_1 + 0x70)));
  pcVar16 = (cls_1062190c *)heap_alloc((void *)0x18);
  if (pcVar16 == (cls_1062190c *)0x0) {
    pcVar16 = (cls_1062190c *)0x0;
  }
  else {
    cls_1062190c_new(pcVar16);
  }
  *(cls_1062190c **)(param_1 + 0x74) = pcVar16;
  if (pcVar16 != (cls_1062190c *)0x0) {
    sVar1 = *(short *)(pcVar16->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar16->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_8;
    (*pcVar2)((int)&pcVar16->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x100b), (int)(*(uint32_t *)(param_1 + 0x74)));
  pcVar17 = (cls_10621c08 *)heap_alloc((void *)0x18);
  if (pcVar17 == (cls_10621c08 *)0x0) {
    pcVar17 = (cls_10621c08 *)0x0;
  }
  else {
    cls_10621c08_new(pcVar17);
  }
  *(cls_10621c08 **)(param_1 + 0x78) = pcVar17;
  if (pcVar17 != (cls_10621c08 *)0x0) {
    sVar1 = *(short *)(pcVar17->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar17->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_8;
    (*pcVar2)((int)&pcVar17->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  FUN_104e3288((int)(param_2), (uint)(0x1012), (int)(*(uint32_t *)(param_1 + 0x78)));
  pcVar18 = (cls_105c23c4 *)heap_alloc((void *)0x1c);
  if (pcVar18 == (cls_105c23c4 *)0x0) {
    pcVar18 = (cls_105c23c4 *)0x0;
  }
  else {
    cls_105c23c4_new(pcVar18);
  }
  *(cls_105c23c4 **)(param_1 + 0x7c) = pcVar18;
  if (pcVar18 != (cls_105c23c4 *)0x0) {
    sVar1 = *(short *)(pcVar18->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar18->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar18->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  if (*(int *)(param_1 + 0x7c) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x7c) + 0x18) = 0x1000;
  }
  FUN_104e3288((int)(param_2), (uint)(0x1000), (int)(*(uint32_t *)(param_1 + 0x7c)));
  pcVar18 = (cls_105c23c4 *)heap_alloc((void *)0x1c);
  if (pcVar18 == (cls_105c23c4 *)0x0) {
    pcVar18 = (cls_105c23c4 *)0x0;
  }
  else {
    cls_105c23c4_new(pcVar18);
  }
  *(cls_105c23c4 **)(param_1 + 0x80) = pcVar18;
  if (pcVar18 != (cls_105c23c4 *)0x0) {
    sVar1 = *(short *)(pcVar18->field_0x14 + 0x18);
    pcVar2 = *(code **)(pcVar18->field_0x14 + 0x1c);
    *puVar19 = param_7;
    puVar19[1] = param_9;
    (*pcVar2)((int)&pcVar18->field_0x0 + (int)sVar1,param_3,param_5,param_6,*puVar19,puVar19[1]);
  }
  if (*(int *)(param_1 + 0x7c) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x7c) + 0x18) = 0x101d;
  }
  FUN_104e3288((int)(param_2), (uint)(0x101d), (int)(*(uint32_t *)(param_1 + 0x80)));
  return;
}

/* @k10d invoke_virtual_slot_two_on_members_104eb276 @ 0x104eb276
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_slot_two_on_members_104eb276(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x40);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x44);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x48);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x4c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x50);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x54);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x58);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x5c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x60);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 100);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x68);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x6c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x70);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x7c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x80);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x14)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x14) + 8) + iVar1,3);
  }
  return;
}

/* @k10d initialize_object_subsystems_104eb426 @ 0x104eb426
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes multiple heap objects and registers them with a parent
 *   structure.
 * summary:
 *   The function allocates several blocks of memory (0x18, 0x400, 0x24 bytes) and stores
 *   their pointers in fields of the object pointed to by param_1. It calls constructors
 *   (cls_105bfd6c_new, cls_10621600_new, cls_105d8ab4_new) for some of these blocks and
 *   invokes virtual methods on them. It also calls 0x104e32b0 to register these new objects
 *   with param_2 using specific IDs (0x4002, 0x4003, 0x4009). The specific roles of these
 *   objects are not clear from the provided callees.
 * @end */

__attribute__((noinline, noipa)) void initialize_object_subsystems_104eb426(int param_1,uint32_t param_2,uint32_t param_3)

{
  void *pv_alloc_;
  int iVar1;
  uint32_t uVar2;
  cls_105bfd6c *pcVar3;
  cls_10621600 *pcVar4;
  cls_105d8ab4 *pcVar5;
  uint32_t uVar6;
  pv_alloc_ = heap_alloc((void *)0x18);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    alloc_and_zero_small_struct_104e125e((uint32_t *)(iVar1));
  }
  *(int *)(param_1 + 0x1c) = iVar1;
  uVar2 = heap_alloc_2(0x400);
  *(uint32_t *)(param_1 + 0x28) = uVar2;
  uVar2 = heap_alloc_2(0x400);
  *(uint32_t *)(param_1 + 0x2c) = uVar2;
  iVar1 = *(int *)(param_1 + 0x1c);
  if (iVar1 != 0) {
    uVar6 = *(uint32_t *)(param_1 + 0x28);
    FUN_104e1294((uint32_t *)(iVar1), (uint)(uVar6), (uint)(uVar2), (uint32_t)(0x100), (uint8_t)(1));   /* stack args: stock stores them at @(r15+3) */
  }
  pcVar3 = (cls_105bfd6c *)heap_alloc((void *)0x24);
  if (pcVar3 == (cls_105bfd6c *)0x0) {
    pcVar3 = (cls_105bfd6c *)0x0;
  }
  else {
    cls_105bfd6c_new(pcVar3);
  }
  *(cls_105bfd6c **)(param_1 + 0x84) = pcVar3;
  if (pcVar3 != (cls_105bfd6c *)0x0) {
    (((vtbl_entry*)(pcVar3->field_0x8))[5].fn)
              ((int)&pcVar3->field_0x0 + (int)((vtbl_entry*)(pcVar3->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4002), (int)(*(uint32_t *)(param_1 + 0x84)));
  pcVar4 = (cls_10621600 *)heap_alloc((void *)0x24);
  if (pcVar4 == (cls_10621600 *)0x0) {
    pcVar4 = (cls_10621600 *)0x0;
  }
  else {
    cls_10621600_new(pcVar4);
  }
  *(cls_10621600 **)(param_1 + 0x88) = pcVar4;
  if (pcVar4 != (cls_10621600 *)0x0) {
    (((vtbl_entry*)(pcVar4->field_0x8))[5].fn)
              ((int)&pcVar4->field_0x0 + (int)((vtbl_entry*)(pcVar4->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4003), (int)(*(uint32_t *)(param_1 + 0x88)));
  pcVar5 = (cls_105d8ab4 *)heap_alloc((void *)0x24);
  if (pcVar5 == (cls_105d8ab4 *)0x0) {
    pcVar5 = (cls_105d8ab4 *)0x0;
  }
  else {
    cls_105d8ab4_new(pcVar5);
  }
  *(cls_105d8ab4 **)(param_1 + 0x8c) = pcVar5;
  /* dropped-null-guard FIX (d329): the decompiler dropped the `if (pcVar5 != 0)` guard that both
   * pcVar3 and pcVar4 have before their IDENTICAL vtable[5] calls. When heap_alloc returns 0 for
   * these debug-menu subsystems (pool empty/reserved — expected, and the two prior objects are
   * null-guarded), the unguarded call dereferenced a null object -> call to a null fn pointer
   * -> MENU LAYER-6 crash. Restore the guard to match pcVar3/pcVar4. */
  if (pcVar5 != (cls_105d8ab4 *)0x0) {
    (((vtbl_entry*)(pcVar5->field_0x8))[5].fn)
              ((int)&pcVar5->field_0x0 + (int)((vtbl_entry*)(pcVar5->field_0x8))[5].adj,
               *(uint32_t *)(param_1 + 0x1c),param_3);
  }
  FUN_104e32b0((int)(param_2), (uint)(0x4009), (int)(*(uint32_t *)(param_1 + 0x8c)));
  return;
}

/* @k10d invoke_virtual_slot_two_on_two_objects_104eb596 @ 0x104eb596
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_slot_two_on_two_objects_104eb596(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x84);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
  }
  iVar1 = *(int *)(param_1 + 0x8c);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
  }
  return;
}

