/*
 * SysBufStateOpsA (80 system buffer state helpers from 251_, VA 0x104e0340..0x104e1577)
 * Consolidated from 251_buffer_state_manager (80 functions).
 * VA range: 0x104e0340..0x104e1416.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sys_buf_state_ops_a.h"
#include "usb_event_handler_base.h"
#include "usb_fsm_base.h"
#include "sys_buf_state_ops_b.h"
#include "state_buf_ops_b.h"

/* @k10d allocate_and_zero_struct_104e0340 @ 0x104e0340
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint32_t * allocate_and_zero_struct_104e0340(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x28), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(uint16_t *)(param_1 + 1) = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    *(uint16_t *)(param_1 + 4) = 0;
    initialize_lens_update_object(param_1 + 5,0x14);
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
  }
  return param_1;
}

/* @k10d copy_twenty_byte_struct @ 0x104e039a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 20-byte structure from param_1 into a local buffer via a series of field
 *   copies.
 * summary:
 *   Initializes a 32-byte local buffer to zero. Calls copy_bytes_if_capacity_ok with the
 *   buffer and a 0x20 size, then calls copy_bytes_forward eight times to copy specific
 *   4-byte and 2-byte fields from param_1 into the local buffer. The function appears to be
 *   a serialization or copy routine for a fixed-size data structure.
 * @end */

__attribute__((noinline, noipa)) void copy_twenty_byte_struct(uint8_t *param_1,uint *param_2)

{
  uint32_t buf[8];                  /* one 0x20-byte block: filled by copy_bytes_if_capacity_ok */
  buf[0] = 0;
  buf[1] = 0;
  buf[2] = 0;
  buf[3] = 0;
  buf[4] = 0;
  buf[5] = 0;
  buf[6] = 0;
  buf[7] = 0;
  copy_bytes_if_capacity_ok(param_2,buf,0x20,0);
  copy_bytes_forward(&buf[0],param_1,4);
  copy_bytes_forward((uint8_t *)((int)&buf[1] + 2),(uint8_t *)(param_1 + 4),(uint)(2));
  copy_bytes_forward(&buf[2],param_1 + 0xc,4);
  copy_bytes_forward(&buf[3],param_1 + 0x14,4);
  copy_bytes_forward(&buf[4],param_1 + 0x18,4);
  copy_bytes_forward(&buf[5],param_1 + 0x1c,4);
  copy_bytes_forward(&buf[6],param_1 + 0x20,4);
  copy_bytes_forward(&buf[7],param_1 + 0x24,4);
  return;
}

/* @k10d get_object_field_at_offset_0x14 @ 0x104e0478
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint32_t get_object_field_at_offset_0x14(int param_1)

{
  return *(uint32_t *)(param_1 + 0x14);
}

/* @k10d get_field_at_offset_0x18 @ 0x104e0480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t get_field_at_offset_0x18(int param_1)

{
  return *(uint32_t *)(param_1 + 0x18);
}

/* @k10d FUN_104e048a @ 0x104e048a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after get_field_at_offset_0x18 0x104e0480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e048a(int param_1)

{
  return *(uint32_t *)(param_1 + 0x1c);
}

/* @k10d FUN_104e04a8 @ 0x104e04a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 251_buffer_state_manager (address-natural: after get_field_at_offset_0x18 0x104e0480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e04a8(uint32_t *param_1)

{
  *param_1 = 0xffffffff;
  *(uint16_t *)(param_1 + 1) = 0xffff;
  param_1[2] = 0xffff;
  param_1[3] = 0xffffffff;
  *(uint16_t *)(param_1 + 4) = 0xffff;
  param_1[5] = 0xffffffff;
  param_1[6] = 0xffffffff;
  param_1[7] = 0xffffffff;
  param_1[8] = 0xffffffff;
  param_1[9] = 0xffffffff;
  return;
}

/* @k10d delete_object_if_flagged_104e04de @ 0x104e04de
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets the vtable pointer to the class vtable and frees the object if the low bit of
 *   param_2 is set.
 * summary:
 *   This is virtual slot 1 of cls_105bca40, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x105bca40 into the object header, then calls heap_free on the
 *   object if param_2 & 1 is true. The heap_free callee is the standard operator delete
 *   path. No camera-specific behavior is evident.
 * @end */

void delete_object_if_flagged_104e04de(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bca40/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d deallocate_object_if_flagged_104e04fe @ 0x104e04fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores the class vtable pointer into the object and frees it if the low bit of the
 *   second argument is set.
 * summary:
 *   This is virtual slot 1 of cls_105bca58. It first checks that the object pointer is non-
 *   null, then writes the vtable address 0x105bca58 into the object's first word. If bit 0
 *   of param_2 is set, it calls heap_free on the object. This matches the C++ deleting
 *   destructor idiom where the vtable is restored before freeing the block.
 * @end */

void deallocate_object_if_flagged_104e04fe(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bca58/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105bca40_new @ 0x104e051e
 * name: verified (structural evidence: heap_alloc(0x102c) when NULL; stores vtable 0x105bca40; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bca40 (vtable 0x105bca40, 0x102c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x102c) when NULL; stores vtable 0x105bca40; returns param_1
 * @end */

cls_105b7d6c * cls_105bca40_new(cls_105bca40 *param_1)

{
  if ((param_1 != (cls_105bca40 *)0x0) ||
     (param_1 = (cls_105bca40 *)heap_alloc((void *)0x102c), (cls_105b7d6c *)param_1 != (cls_105b7d6c *)0x0))
  {
    usb_event_handler_base_new((UsbEventHandlerBase *)(uintptr_t)((cls_105b7d6c *)param_1));
    ((cls_105b7d6c *)param_1)->field1_0x4 = 0x105bca40/*ROM*/;
    ((cls_105b7d6c *)param_1)->field2_0x8 = 0x105bca58/*ROM*/;
    ((cls_105b7d6c *)param_1)->field_0x0 = 0x105bca70/*ROM*/;
    ((cls_105b7d6c *)param_1)->field1_0x4 = 0x105bcab8/*ROM*/;
    ((cls_105b7d6c *)param_1)->field2_0x8 = 0x105bcad0/*ROM*/;
    ((cls_105b7d6c *)param_1)->field3_0xc = 0;
    ((cls_105b7d6c *)(param_1 + 0x101))->field_0x0 = 0;
    ((cls_105b7d6c *)(param_1 + 0x101))->field1_0x4 = 0;
    ((cls_105b7d6c *)(param_1 + 0x101))->field2_0x8 = 0;
    ((cls_105b7d6c *)(param_1 + 0x101))->field3_0xc = 0;
    ((cls_105b7d6c *)(param_1 + 0x102))->field_0x0 = 0;
    ((cls_105b7d6c *)(param_1 + 0x102))->field1_0x4 = 0;
    ((cls_105b7d6c *)(param_1 + 0x102))->field2_0x8 = 0;
    fill_byte_array((cls_105b7d6c *)(param_1 + 1),0,0x1000);
  }
  return (cls_105b7d6c *)param_1;
}

/* @k10d cls_105bca70_delete @ 0x104e05b4
 * name: verified (structural evidence: stores vtable 0x105bca70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bca70 (vtable 0x105bca70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bca70 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105bca70_delete(uint32_t *param_1,uint param_2)

{
  if (param_1 != (uint32_t *)0x0) {
    *param_1 = 0x105bca70/*ROM*/;
    param_1[1] = 0x105bcab8/*ROM*/;
    param_1[2] = 0x105bca58/*ROM*/;
    param_1[1] = 0x105bca40/*ROM*/;
    usb_event_handler_base_delete((UsbEventHandlerBase *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_104e0608 @ 0x104e0608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bca70_delete 0x104e05b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e0608(int param_1)

{
  *(uint32_t *)(param_1 + 0x1010) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x1024) = 0;
  return 1;
}

/* @k10d FUN_104e0620 @ 0x104e0620
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bca70_delete 0x104e05b4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t FUN_104e0620(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1018) = param_2;
  return 1;
}

/* @k10d FUN_104e062a @ 0x104e062a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 251_buffer_state_manager (address-natural: after FUN_104e0620 0x104e0620)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e062a(int param_1)

{
  if (*(int *)(param_1 + 0xc) == 2) {
    *(uint32_t *)(param_1 + 0x1010) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
  }
  return;
}

/* @k10d empty_stub_104e0640 @ 0x104e0640
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 251_buffer_state_manager (address-natural: after FUN_104e0620 0x104e0620)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104e0640(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d store_pair_and_invoke_virtual @ 0x104e0642
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t store_pair_and_invoke_virtual(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  *(uint32_t *)(param_1 + 0x1024) = param_2;
  *(uint32_t *)(param_1 + 0x1028) = param_3;
  iVar1 = **(int **)(param_1 + 0x1020);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 0x1020) + (int)((vtbl_entry*)(iVar1))[2].adj,param_2,param_3);
  return 1;
}

/* @k10d set_object_field_and_invoke_virtual_104e066a @ 0x104e066a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint32_t set_object_field_and_invoke_virtual_104e066a(int param_1,uint32_t param_2)

{
  int iVar1;
  
  *(uint32_t *)(param_1 + 0x1028) = param_2;
  *(uint32_t *)(param_1 + 0x1024) = 0x4009;
  iVar1 = **(int **)(param_1 + 0x1020);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 0x1020) + (int)((vtbl_entry*)(iVar1))[2].adj,param_2);
  return 1;
}

/* @k10d process_pending_object_request @ 0x104e0696
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

void process_pending_object_request(int param_1)

{
  int iVar1;
  
  *(uint32_t *)(param_1 + 0x1010) = 0;
  if (*(int *)(param_1 + 0x1024) != 0) {
    iVar1 = FUN_104e3268((int)(*(uint32_t *)(param_1 + 0x1014)), *(uint *)(param_1 + 0x1024));
    *(int *)(param_1 + 0x1010) = iVar1;
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 8)))[3].fn)
                (((vtbl_entry*)(*(int *)(iVar1 + 8)))[3].adj + iVar1,*(uint32_t *)(param_1 + 0x1028));
      *(uint32_t *)(param_1 + 0xc) = 2;
      *(uint32_t *)(param_1 + 0x1028) = 0;
      *(uint32_t *)(param_1 + 0x1024) = 0;
    }
  }
  return;
}

/* @k10d select_and_call_handler_by_index @ 0x104e06fa
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 1/2 index to a 0x4002/0x4003 code and calls a handler with it, returning 1.
 * summary:
 *   Takes param_1 and an index param_2. If param_2 is 2 it uses code 0x4003, if 1 it uses
 *   0x4002, otherwise it returns 1 without calling anything. For valid indices it calls
 *   store_pair_and_invoke_virtual(param_1, code) and returns 1. The callee's role is
 *   unknown, so the subsystem cannot be determined.
 * @end */

__attribute__((noinline, noipa)) uint32_t select_and_call_handler_by_index(uint32_t param_1,int param_2, uint32_t param_3)
{
  bool bVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_2 == 2) {
    uVar2 = 0x4003;
    bVar1 = false;
  }
  else {
    if (param_2 == 1) {
      uVar2 = 0x4002;
      goto LAB_104e071c;
    }
    bVar1 = true;
  }
  if (bVar1) {
    return 1;
  }
LAB_104e071c:
  store_pair_and_invoke_virtual(param_1,uVar2, (uint32_t)param_3);
  return 1;
}

/* @k10d FUN_104e0726 @ 0x104e0726
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 251_buffer_state_manager (address-natural: after select_and_call_handler_by_index 0x104e06fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_104e0726(int param_1)

{
  *(uint32_t *)(param_1 + 0x1010) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  return 1;
}

/* @k10d cls_105bce58_new @ 0x104e0736
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105bce58; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bce58 (vtable 0x105bce58, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105bce58; returns param_1
 * @end */

int cls_105bce58_new(cls_105bce58 *param_1)

{
  if ((param_1 != (cls_105bce58 *)0x0) ||
     (param_1 = (cls_105bce58 *)heap_alloc((void *)0x30), param_1 != (cls_105bce58 *)0x0)) {
    usb_fsm_base_new((UsbFsmBase *)(uintptr_t)((cls_105b7da4 *)param_1));
    param_1->field_0x8 = 0x105bce58/*ROM*/;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105bce58_delete @ 0x104e0792
 * name: verified (structural evidence: stores vtable 0x105bce58 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bce58 (vtable 0x105bce58): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bce58 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105bce58_delete(cls_105bce58 *param_1,uint param_2)

{
  if (param_1 != (cls_105bce58 *)0x0) {
    param_1->field_0x8 = 0x105bce58/*ROM*/;
    usb_fsm_base_delete((UsbFsmBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_104e07ca @ 0x104e07ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bce58_delete 0x104e0792)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t
FUN_104e07ca(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7)

{
  *(uint32_t *)(param_1 + 0x14) = param_3;
  *(uint32_t *)(param_1 + 0x24) = param_2;
  *(uint32_t *)(param_1 + 0x10) = param_4;
  *(uint32_t *)(param_1 + 0x28) = param_5;
  *(uint32_t *)(param_1 + 0x18) = param_6;
  *(uint32_t *)(param_1 + 0x2c) = param_7;
  return 1;
}

/* @k10d FUN_104e07f0 @ 0x104e07f0
 * unit: 251_buffer_state_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

uint32_t FUN_104e07f0(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return 1;
}

/* @k10d call_with_field_at_offset_0x18 @ 0x104e07f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to a single
 *   callee.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x18, and forwards it as
 *   the sole argument to build_and_send_packet. No other operations, side effects, or state
 *   changes are visible in the pseudocode. The role of the callee and the meaning of the
 *   0x18 field are unknown.
 * @end */

void call_with_field_at_offset_0x18(int param_1)

{
  build_and_send_packet((uint32_t *)(*(uint32_t *)(param_1 + 0x18)));
  return;
}

/* @k10d dispatch_slot_two_on_flag @ 0x104e080a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

void dispatch_slot_two_on_flag(cls_105bce58 *param_1)

{
  if (param_1->field_0x0 == 1) {
    call_subroutine_on_field_0x28(param_1);
  }
  *(uint32_t *)(param_1->field_0x14 + 8) = 0;
  invoke_virtual_then_call_helper_104e0c0e(param_1);
  return;
}

/* @k10d initialize_object_if_null @ 0x104e082e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Checks if the first field of the object is zero and, if so, calls a helper to set it,
 *   then invokes two other methods before returning a value from a fourth call.
 * summary:
 *   The function takes a pointer to an object and checks if the first integer field is 0.
 *   If it is, it calls call_helper_on_field_0x28_104e0bfc with the object pointer; if that
 *   returns non-zero, it calls init_two_pointers_via_helper with the object and 1, then
 *   invoke_virtual_then_call_helper_104e0c0e with the object, and finally returns the
 *   result of dispatch_state_handler called with the object, 2, and 0. If the initial check
 *   fails or the helper returns 0, it returns 0. This appears to be a lazy initialization
 *   or state transition routine for a class object.
 * @end */

uint32_t initialize_object_if_null(cls_105bce58 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if ((param_1->field_0x0 == 0) && (iVar1 = call_helper_on_field_0x28_104e0bfc((int)param_1), iVar1 != 0)) {
    init_two_pointers_via_helper(param_1,1);
    invoke_virtual_then_call_helper_104e0c0e(param_1);
    uVar2 = dispatch_state_handler((int *)param_1, 2, 0);
  }
  return uVar2;
}

/* @k10d reset_state_if_active @ 0x104e0860
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Checks if the first field of the object is 1, and if so, calls two helper functions and
 *   sets the field to 0.
 * summary:
 *   The function reads the first integer of the object pointed to by param_1. If the value
 *   is 1, it calls init_two_pointers_via_helper with a second argument of 0, then calls
 *   call_subroutine_on_field_0x28, and finally sets the first field to 0. It returns true
 *   if the initial value was 1, false otherwise. The specific roles of the callees are
 *   unknown, but the pattern suggests a state transition or cleanup operation triggered by
 *   a specific state flag.
 * @end */

bool reset_state_if_active(cls_105bce58 *param_1)

{
  bool bVar1;
  
  bVar1 = param_1->field_0x0 == 1;
  if (bVar1) {
    init_two_pointers_via_helper(param_1,0);
    call_subroutine_on_field_0x28(param_1);
    param_1->field_0x0 = 0;
  }
  return bVar1;
}

/* @k10d call_helper_with_four_and_zero @ 0x104e0886
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper passing the object pointer, 4, and 0.
 * summary:
 *   This is virtual slot 5 of cls_105bce58. It forwards its first argument (the object
 *   pointer) to dispatch_state_handler along with the constants 4 and 0, then returns. No
 *   other state is touched and the callee's role is unknown.
 * @end */

void call_helper_with_four_and_zero(cls_105bce58 *param_1)

{
  dispatch_state_handler((void *)param_1,4,0);
  return;
}

/* @k10d call_helper_with_args_5_0 @ 0x104e0892
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the object pointer and constants 5 and 0.
 * summary:
 *   This function is a thin wrapper that invokes dispatch_state_handler, passing the input
 *   pointer as the first argument, the integer 5 as the second, and 0 as the third. It is
 *   virtual method slot 6 of class cls_105bce58. No other operations or side effects are
 *   visible in the pseudocode.
 * @end */

void call_helper_with_args_5_0(cls_105bce58 *param_1)

{
  dispatch_state_handler((void *)param_1,5,0);
  return;
}

/* @k10d call_helper_with_arg_six @ 0x104e089e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper function passing the first argument, the constant 6, and the second
 *   argument.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   dispatch_state_handler, inserting the constant 6 as the second argument. It is virtual
 *   method slot 7 of class cls_105bce58. No other side effects or state changes are visible
 *   in the pseudocode.
 * @end */

void call_helper_with_arg_six(cls_105bce58 *param_1,uint32_t param_2)

{
  dispatch_state_handler((void*)param_1,6,param_2);
  return;
}

/* @k10d call_helper_with_constant_seven @ 0x104e08aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to dispatch_state_handler, inserting the constant 7 as the
 *   second parameter.
 * summary:
 *   A one-line wrapper that calls dispatch_state_handler with param_1, the literal 7, and
 *   param_2. It is virtual slot 8 of cls_105bce58. No other side effects or globals are
 *   touched.
 * @end */

void call_helper_with_constant_seven(cls_105bce58 *param_1,uint32_t param_2)

{
  dispatch_state_handler((void *)param_1,7,param_2);
  return;
}

/* @k10d call_helper_with_fixed_args_104e08b6 @ 0x104e08b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the object pointer and two fixed integer
 *   arguments.
 * summary:
 *   This function is a thin wrapper that calls dispatch_state_handler, passing the input
 *   pointer as the first argument, 8 as the second, and 0 as the third. It is virtual slot
 *   9 of class cls_105bce58. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */

void call_helper_with_fixed_args_104e08b6(cls_105bce58 *param_1)

{
  dispatch_state_handler((void *)param_1, 8, 0);
  return;
}

/* @k10d call_helper_with_args_nine_zero @ 0x104e08c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the object pointer, 9, and 0 as arguments.
 * summary:
 *   This function is a thin wrapper that calls dispatch_state_handler with param_1, 9, and
 *   0. It is virtual method slot 10 of class cls_105bce58. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

void call_helper_with_args_nine_zero(cls_105bce58 *param_1)

{
  dispatch_state_handler((void *)param_1,9,0);
  return;
}

/* @k10d dispatch_event_via_vtable_104e08ce @ 0x104e08ce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and branches based on the return code to handle
 *   success or failure.
 * summary:
 *   The function retrieves a virtual table pointer from an object structure at param_1 +
 *   0x1c and calls a method (slot 2) with arguments from param_1. If the method returns 1,
 *   it performs a secondary virtual call on an object at param_1 + 0x20. If the initial
 *   method returns a non-1 value and param_1 + 0x20 is non-null, it calls a different
 *   virtual method (slot 3) on an object at param_1 + 0x24. In the failure path, it calls
 *   build_and_send_packet with the value at param_1 + 0x18. The specific camera subsystem
 *   is not identifiable from the generic C++ object manipulation.
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_event_via_vtable_104e08ce(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x1c) + 0x14);
  iVar1 = (((vtbl_entry*)(iVar1))[2].fn)
                    (*(int *)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,
                     *(uint32_t *)(param_1 + 0x18),*(uint32_t *)(param_1 + 0x20));
  if (iVar1 == 1) {
    iVar1 = *(int *)(param_1 + 0x20);
    if (iVar1 != 0) {
      iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 0x40)))[2].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 0x40)))[2].adj + iVar1);
      if (iVar1 == 1) {
        return 2;
      }
      if (iVar1 == 5) {
        return 2;
      }
    }
  }
  else if (*(int *)(param_1 + 0x20) != 0) {
    iVar1 = **(int **)(param_1 + 0x24);
    (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x24) + (int)((vtbl_entry*)(iVar1))[4].adj);
    return 2;
  }
  build_and_send_packet((uint32_t *)(*(uint32_t *)(param_1 + 0x18)));
  return 3;
}

/* @k10d init_two_pointers_via_helper @ 0x104e0958
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Zeros two struct fields, calls a helper to populate them, and stores a flag in globals
 *   if non-zero.
 * summary:
 *   The function writes zero to offsets 0x1c and 0x20 of the object pointed to by param_1.
 *   It then calls lookup_table_entry_by_index_104e31de with the value at offset 0xc, the
 *   constant 0x1008, and the addresses of the two zeroed fields. If the helper leaves
 *   either field non-zero, the function stores param_2 into the corresponding global
 *   variable (DAT_8001090c or uRam80010930).
 * @end */

__attribute__((noinline, noipa)) void init_two_pointers_via_helper(void *param_1,uint8_t param_2)

{
  *(uint32_t *)((int)param_1 + 0x1c) = 0;
  *(uint32_t *)((int)param_1 + 0x20) = 0;
  lookup_table_entry_by_index_104e31de(*(uint32_t *)((int)param_1 + 0xc),0x1008,(int *)((int)param_1 + 0x1c),(uint32_t *)((int)param_1 + 0x20));
  if (*(int *)((int)param_1 + 0x1c) != 0) {
    DAT_8001090c/*SDRAM*/ = param_2;
  }
  if (*(int *)((int)param_1 + 0x20) != 0) {
    uRam80010930 = param_2;
  }
  return;
}

/* @k10d dispatch_state_handler @ 0x104e09a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) bool dispatch_state_handler(int *param_1, int param_2, uint32_t param_x2)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  
  iVar1 = param_1[1];
  if (iVar1 == 1) {
    uVar2 = dispatch_state_command_104e0a14(param_1,param_2);
  }
  else if (iVar1 == 2) {
    uVar2 = dispatch_state_command_104e0a68(param_1,param_2);
  }
  else if (iVar1 == 3) {
    uVar2 = dispatch_state_command_104e0ac6(param_1,param_2);
  }
  else {
    bVar3 = set_flag_if_param_is_two(param_1,param_2);
    uVar2 = (uint)bVar3;
  }
  bVar3 = usb_fsm_base_set_state((UsbFsmBase *)(uintptr_t)(param_1),uVar2);
  return bVar3;
}

/* @k10d set_flag_if_param_is_two @ 0x104e09f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper and sets the first word of param_1 to 1 when param_2 equals 2, returning
 *   true in that case.
 * summary:
 *   Checks if param_2 is 2. If so, calls invoke_virtual_on_nested_object with param_1 and
 *   writes 1 to the first element of the param_1 array. Returns a boolean indicating
 *   whether param_2 was 2. The role of invoke_virtual_on_nested_object is unknown.
 * @end */

__attribute__((noinline, noipa)) bool set_flag_if_param_is_two(uint32_t *param_1,int param_2)

{
  if (param_2 == 2) {
    invoke_virtual_on_nested_object(param_1);
    *param_1 = 1;
  }
  return param_2 == 2;
}

/* @k10d dispatch_state_command_104e0a14 @ 0x104e0a14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_state_command_104e0a14(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 3) {
    *param_1 = 0;
    return 1;
  }
  if (param_2 == 4) {
    if (*param_1 == 1) {
      invoke_virtual_on_nested_object(param_1);
      invoke_virtual_then_call_helper_104e0c0e(param_1);
      return 1;
    }
  }
  else {
    if (param_2 != 5) {
      if (param_2 != 6) {
        return 0;
      }
      uVar1 = init_struct_and_call_helpers((int)param_1);
      return uVar1;
    }
    if (*param_1 == 1) {
      invoke_virtual_on_nested_object(param_1);
      return 1;
    }
  }
  return 0;
}

/* @k10d dispatch_state_command_104e0a68 @ 0x104e0a68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_state_command_104e0a68(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  switch(param_2) {
  case 3:
    *param_1 = 0;
    break;
  case 4:
    if (*param_1 == 1) {
      invoke_virtual_on_nested_object(param_1);
      invoke_virtual_then_call_helper_104e0c0e(param_1);
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    break;
  case 5:
    if (*param_1 == 1) {
      invoke_virtual_on_nested_object(param_1);
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    break;
  case 6:
  case 7:
    uVar1 = invoke_virtual_method_and_branch(param_1);
    break;
  case 8:
  case 9:
    uVar1 = invoke_callback_at_offset_0x18(param_1);
  default:
    break;
  }
  return uVar1;
}

/* @k10d dispatch_state_command_104e0ac6 @ 0x104e0ac6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t dispatch_state_command_104e0ac6(int *param_1,int param_2)

{
  if (param_2 == 3) {
    *param_1 = 1;
    return 3;
  }
  if (param_2 == 7) {
    if (*param_1 != 1) {
      return 0;
    }
    dispatch_event_to_object_104e0e92(param_1[6]);
  }
  else if (param_2 == 4) {
    if (*param_1 != 1) {
      return 0;
    }
    invoke_virtual_then_call_helper_104e0c0e(param_1);
  }
  else {
    if (param_2 != 5) {
      return 1;
    }
    if (*param_1 != 1) {
      return 0;
    }
  }
  invoke_virtual_on_nested_object(param_1);
  return 1;
}

/* @k10d invoke_virtual_on_nested_object @ 0x104e0b26
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a nested object pointer and calls a virtual method with a computed this-
 *   adjustment.
 * summary:
 *   The function extracts a pointer from param_1+0x10, then calls fill_byte_array on a sub-
 *   object with arguments 0 and 0x40. It then performs a Cfront-style virtual call on the
 *   object at param_1+0x24, using the vtable slot at offset 0xc and a this-adjustment from
 *   offset 8. The virtual call passes the adjusted object, the sub-object pointer, and the
 *   base pointer as arguments.
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_on_nested_object(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  
  pvVar1 = (void *)(*(uint32_t **)((int)param_1 + 0x10))[2];
  uVar2 = **(uint32_t **)((int)param_1 + 0x10);
  fill_byte_array(pvVar1,0,0x40);
  iVar3 = **(int **)((int)param_1 + 0x24);
  (((vtbl_entry*)(iVar3))[1].fn)
            ((int)*(int **)((int)param_1 + 0x24) + (int)*(short *)(iVar3 + 8),pvVar1,uVar2,0);
  return;
}

/* @k10d init_struct_and_call_helpers @ 0x104e0b64
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes two fields in a struct, then calls three helper functions with struct members as
 *   arguments.
 * summary:
 *   The function takes a pointer to a structure, sets offsets 0x1c and 0x20 to zero. It
 *   then calls copy_twenty_byte_struct with values from offsets 0x14 and 0x10, calls
 *   lookup_table_entry_by_index_104e31de with values from offsets 0xc and 0x14 plus the
 *   zeroed fields, and finally calls dispatch_event_via_vtable_104e08ce with the struct
 *   pointer, returning its result. The specific subsystem is not identifiable from the
 *   available information.
 * @end */

__attribute__((noinline, noipa)) uint32_t init_struct_and_call_helpers(int param_1)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x20) = 0;
  copy_twenty_byte_struct(*(uint8_t **)(param_1 + 0x14),*(uint **)(param_1 + 0x10));
  lookup_table_entry_by_index_104e31de((int)(*(uint32_t *)(param_1 + 0xc)),(uint)(*(uint16_t *)(*(int *)(param_1 + 0x14) + 4)), (int *)(param_1 + 0x1c),(uint32_t *)(param_1 + 0x20));
  uVar1 = dispatch_event_via_vtable_104e08ce(param_1);
  return uVar1;
}

/* @k10d invoke_virtual_method_and_branch @ 0x104e0baa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object and returns 3 if the result is 1 or 9, otherwise 2.
 * summary:
 *   The function dereferences a pointer at offset 0x20 of param_1 to get an object, then
 *   calls virtual slot 3 (offset 0x1c) on that object. If the return value is 1 or 9, it
 *   calls build_and_send_packet with the value at offset 0x18 of param_1 and returns 3.
 *   Otherwise, it returns 2. The specific camera subsystem role is not determinable from
 *   the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_and_branch(void *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)((int)param_1 + 0x20) + 0x40);
  iVar2 = (((vtbl_entry*)(iVar2))[3].fn)(*(int *)((int)param_1 + 0x20) + (int)((vtbl_entry*)(iVar2))[3].adj)
  ;
  if ((iVar2 == 1) || (iVar2 == 9)) {
    build_and_send_packet((uint32_t *)(*(uint32_t *)((int)param_1 + 0x18)));
    uVar1 = 3;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}

/* @k10d invoke_callback_at_offset_0x18 @ 0x104e0be8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls the function pointer stored at offset 0x18 of the given structure and returns 3.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as an argument to
 *   build_and_send_packet. It then returns the constant 3. The callee build_and_send_packet
 *   is not named, so the specific behavior of the invoked routine is unknown. The return
 *   value 3 may indicate a status code or a fixed response value.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_callback_at_offset_0x18(void *param_1)

{
  build_and_send_packet((uint32_t *)(*(uint32_t *)((int)param_1 + 0x18)));
  return 3;
}

/* @k10d call_helper_on_field_0x28_104e0bfc @ 0x104e0bfc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x28 of the object in param_1 and passes it to
 *   init_struct_with_flag_and_callback, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x28 and forwards that value as
 *   the sole argument to init_struct_with_flag_and_callback. It is invoked as virtual
 *   method slot 3 of class cls_105bce58. No camera subsystem is identifiable from the
 *   pseudocode or the single unnamed callee.
 * @end */

__attribute__((noinline, noipa)) uint32_t call_helper_on_field_0x28_104e0bfc(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = init_struct_with_flag_and_callback((char *)(*(uint32_t *)(param_1 + 0x28)));
  return uVar1;
}

/* @k10d invoke_virtual_then_call_helper_104e0c0e @ 0x104e0c0e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on an object stored at offset 0x2c, then calls a helper with the
 *   value at offset 0x18.
 * summary:
 *   The function dereferences param_1+0x2c to get an object pointer, then performs a
 *   virtual call to slot 2 (offset 0x14) on that object, passing a this-adjusted pointer.
 *   It then calls invoke_virtual_slot_two_on_two_objects_104e0fd8 with the 32-bit value
 *   stored at param_1+0x18. The role of the object and helper is not determinable from the
 *   available information.
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_then_call_helper_104e0c0e(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x2c);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar1))[2].adj);
  invoke_virtual_slot_two_on_two_objects_104e0fd8(*(uint32_t *)((int)param_1 + 0x18));
  return;
}

/* @k10d call_subroutine_on_field_0x28 @ 0x104e0c3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void call_subroutine_on_field_0x28(void *param_1)

{
  call_single_helper_104e4ffa(*(uint32_t *)((int)param_1 + 0x28));
  return;
}

/* @k10d store_vtable_and_free_if_flagged_104e0c4e @ 0x104e0c4e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of param_2 is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x105bce28 (a vtable pointer) into
 *   the first word of the object, and if bit 0 of param_2 is set, calls heap_free on the
 *   object. This matches the C++ operator delete idiom where the vtable is restored before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_104e0c4e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bce28/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_104e0c6e @ 0x104e0c6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105bce40 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom where the vtable is restored before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_104e0c6e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bce40/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105bd140_new @ 0x104e0c8e
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105bd140; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bd140 (vtable 0x105bd140, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105bd140; returns param_1
 * @end */

int cls_105bd140_new(cls_105bd140 *param_1)

{
  if ((param_1 != (cls_105bd140 *)0x0) ||
     (param_1 = (cls_105bd140 *)heap_alloc((void *)0x44), param_1 != (cls_105bd140 *)0x0)) {
    cls_105bd93c_new((cls_105bd93c *)param_1);
    param_1->field_0x8 = (uintptr_t)((void *)0x105bd140/*ROM*/);
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x30 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x38 = 0;
    param_1->field_0x3c = 0;
    param_1->field_0x40 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105bd140_delete @ 0x104e0d02
 * name: verified (structural evidence: stores vtable 0x105bd140 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bd140 (vtable 0x105bd140): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bd140 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline, noipa)) void cls_105bd140_delete(cls_105bd140 *param_1,uint param_2)

{
  if (param_1 != (cls_105bd140 *)0x0) {
    param_1->field_0x8 = (uint32_t)0x105bd140/*ROM*/;
    cls_105bd93c_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_104e0d3a @ 0x104e0d3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bd140_delete 0x104e0d02)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e0d3a(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  return;
}

/* @k10d FUN_104e0d42 @ 0x104e0d42
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bd140_delete 0x104e0d02)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e0d42(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x3c) = param_2;
  *(uint32_t *)(param_1 + 0x40) = param_3;
  return;
}

/* @k10d build_and_send_packet @ 0x104e0d4c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a packet in a local buffer using a copy routine and transmits it via a send
 *   function.
 * summary:
 *   The function calculates a total length based on param_1[0xc] and updates param_1[3]. It
 *   initializes a local buffer and populates it with fields from param_1 using
 *   copy_bytes_forward, which appears to be a memory copy or serialization routine.
 *   Finally, it calls bounded_byte_copy to transmit the constructed buffer and
 *   invoke_virtual_method_on_object_104e1232 to update the state of param_1. The specific
 *   subsystem (e.g., lens communication or sensor control) is not determinable from the
 *   provided callees.
 * @end */

__attribute__((noinline, noipa)) void build_and_send_packet(uint32_t *param_1)

{
  struct {
    uint32_t local_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_a;
  } _cfg_2c;
  int iVar1;
  uint uVar2;
  param_1[3] = param_1[0xc] * 4 + param_1[3];
  _cfg_2c.uStack_a = 3;
  _cfg_2c.local_2c = 0;
  _cfg_2c.uStack_28 = 0;
  _cfg_2c.uStack_24 = 0;
  _cfg_2c.uStack_20 = 0;
  _cfg_2c.uStack_1c = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_14 = 0;
  _cfg_2c.uStack_10 = 0;
  copy_bytes_forward(param_1 + 3,&_cfg_2c.local_2c,4);
  copy_bytes_forward(&_cfg_2c.uStack_a,&_cfg_2c.uStack_28,2);
  copy_bytes_forward((uint8_t *)(param_1 + 4),(uint8_t *)((int)&_cfg_2c.uStack_28 + 2),(uint)(2));
  copy_bytes_forward(param_1 + 6,&_cfg_2c.uStack_24,4);
  uVar2 = 0;
  if (param_1[0xc] != 0) {
    iVar1 = 0;
    do {
      copy_bytes_forward((uint8_t *)((int)param_1 + iVar1 + 0x1c),(uint8_t *)((int)&_cfg_2c.uStack_20 + iVar1),(uint)(4));
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 4;
    } while (uVar2 < (uint)param_1[0xc]);
  }
  bounded_byte_copy((uint *)*param_1,&_cfg_2c.local_2c,param_1[0xc] * 4 + 0xc,0);
  invoke_virtual_method_on_object_104e1232(param_1,param_1[3]);
  return;
}

/* @k10d zero_struct_fields_104e0e38 @ 0x104e0e38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void zero_struct_fields_104e0e38(int param_1)

{
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint16_t *)(param_1 + 0x10) = 0;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x18) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x20) = 0;
  *(uint32_t *)(param_1 + 0x24) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x30) = 0;
  *(uint32_t *)(param_1 + 0x34) = 0;
  *(uint32_t *)(param_1 + 0x38) = 0;
  return;
}

/* @k10d FUN_104e0e6c @ 0x104e0e6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 251_buffer_state_manager (address-natural: after zero_struct_fields_104e0e38 0x104e0e38)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e0e6c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}

/* @k10d FUN_104e0e74 @ 0x104e0e74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after zero_struct_fields_104e0e38 0x104e0e38)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e0e74(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x20) = param_2;
  return;
}

/* @k10d FUN_104e0e7e @ 0x104e0e7e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after zero_struct_fields_104e0e38 0x104e0e38)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104e0e7e(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}

/* @k10d dispatch_event_to_object_104e0e92 @ 0x104e0e92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches an event to an object based on a type code and state flag.
 * summary:
 *   The function reads a state flag at offset 0x10 and an event code at offset 0x34 from
 *   the input structure. It selects one of two object pointers (at 0x40 or 0x3c) based on
 *   the event code and performs a virtual method call on the selected object. The specific
 *   virtual slot is determined by the event code and the state flag. Finally, it clears the
 *   event code and the data field at offset 0x38.
 * @end */

__attribute__((noinline, noipa)) void dispatch_event_to_object_104e0e92(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x34);
  if (*(short *)(param_1 + 0x10) == 0x2001) {
    switch(iVar1) {
    case 1:
      iVar1 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
      (((vtbl_entry*)(iVar1))[7].fn)
                (*(int *)(param_1 + 0x40) + (int)((vtbl_entry*)(iVar1))[7].adj,
                 *(uint32_t *)(param_1 + 0x38));
      break;
    case 2:
      iVar1 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)(param_1 + 0x40) + (int)((vtbl_entry*)(iVar1))[8].adj,
                 *(uint32_t *)(param_1 + 0x38));
      break;
    case 3:
      iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
      (((vtbl_entry*)(iVar1))[7].fn)
                (*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[7].adj,
                 *(uint32_t *)(param_1 + 0x38));
      break;
    case 4:
      iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
      (((vtbl_entry*)(iVar1))[8].fn)
                (*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[8].adj,
                 *(uint32_t *)(param_1 + 0x38));
      break;
    case 5:
      iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
      (((vtbl_entry*)(iVar1))[3].fn)(*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[3].adj);
      break;
    case 6:
      iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
      (((vtbl_entry*)(iVar1))[4].fn)(*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[4].adj);
    default:
      break;
    }
  }
  else if ((iVar1 == 1) || (iVar1 == 2)) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
    (((vtbl_entry*)(iVar1))[9].fn)
              (*(int *)(param_1 + 0x40) + (int)((vtbl_entry*)(iVar1))[9].adj,
               *(uint32_t *)(param_1 + 0x38));
  }
  else if ((iVar1 == 3) || (iVar1 == 4)) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
    (((vtbl_entry*)(iVar1))[9].fn)
              (*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[9].adj,
               *(uint32_t *)(param_1 + 0x38));
  }
  *(uint32_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x34) = 0;
  return;
}

/* @k10d invoke_virtual_slot_two_on_two_objects_104e0fd8 @ 0x104e0fd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void invoke_virtual_slot_two_on_two_objects_104e0fd8(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x40) + 0xc);
  (((vtbl_entry*)(iVar1))[2].fn)(*(int *)(param_1 + 0x40) + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)(*(int *)(param_1 + 0x3c) + 0xc);
  (((vtbl_entry*)(iVar1))[2].fn)(*(int *)(param_1 + 0x3c) + (int)((vtbl_entry*)(iVar1))[2].adj);
  return;
}

/* @k10d virtual_delete_object @ 0x104e1012
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Sets the vtable pointer to the class vtable and frees the object if the heap flag bit
 *   is set.
 * summary:
 *   This is virtual slot 3 of cls_105bd140, acting as a deleting destructor. It writes the
 *   vtable address 0x105bd150 into the object header and calls heap_free on the object when
 *   param_2 bit 0 is set. The heap_free callee is the standard operator delete path that
 *   stores the vtable before freeing.
 * @end */

void virtual_delete_object(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bd150/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d set_vtable_and_free_if_flagged @ 0x104e1032
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed vtable pointer into the object and frees it when the low bit of param_2
 *   is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105bd168 (a vtable pointer) into the
 *   object's first word. If the low bit of param_2 is set, calls heap_free on the object.
 *   This matches the C++ deleting-destructor idiom of storing a vtable then freeing when
 *   the flag indicates a heap allocation.
 * @end */

void set_vtable_and_free_if_flagged(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105bd168/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105bd454_new @ 0x104e1052
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105bd454; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bd454 (vtable 0x105bd454, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105bd454; returns param_1
 * @end */

int cls_105bd454_new(cls_105bd454 *param_1)

{
  if ((param_1 != (cls_105bd454 *)0x0) ||
     (param_1 = (cls_105bd454 *)heap_alloc((void *)0x18), param_1 != (cls_105bd454 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105bd454/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105bd454_delete @ 0x104e1088
 * name: verified (structural evidence: stores vtable 0x105bd454 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bd454 (vtable 0x105bd454): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bd454 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bd454_delete(cls_105bd454 *param_1,uint param_2)

{
  if (param_1 != (cls_105bd454 *)0x0) {
    param_1->field_0x14 = (uint32_t)0x105bd454/*ROM*/;
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_status_check @ 0x104e10c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helpers and setting fields based on the second
 *   helper's return value.
 * summary:
 *   Calls release_object_members on the object, then calls validate_sequence_counter. If
 *   the second call returns 0, returns 9. Otherwise, writes 0x100d to a sub-object field,
 *   copies a value from the object's first pointer to another field, sets a field to 2, and
 *   returns 1. The specific subsystem is not identifiable from the provided code.
 * @end */

uint32_t init_object_with_status_check(cls_105bd454 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    uVar2 = 9;
  }
  else {
    *(uint16_t *)(param_1->field_0x10 + 4) = 0x100d;
    uVar2 = 1;
    *(uint32_t *)(param_1->field_0x10 + 0xc) = *(uint32_t *)(param_1->field_0x0 + 0xc);
    *(uint32_t *)(param_1->field_0x4 + 0x34) = 2;
  }
  return uVar2;
}

/* @k10d cls_105bd6c8_new @ 0x104e110a
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105bd6c8; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bd6c8 (vtable 0x105bd6c8, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105bd6c8; returns param_1
 * @end */

int cls_105bd6c8_new(cls_105bd6c8 *param_1)

{
  if ((param_1 != (cls_105bd6c8 *)0x0) ||
     (param_1 = (cls_105bd6c8 *)heap_alloc((void *)0x18), param_1 != (cls_105bd6c8 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105bd6c8/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105bd6c8_delete @ 0x104e1140
 * name: verified (structural evidence: stores vtable 0x105bd6c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bd6c8 (vtable 0x105bd6c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bd6c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105bd6c8_delete(cls_105bd6c8 *param_1,uint param_2)

{
  if (param_1 != (cls_105bd6c8 *)0x0) {
    param_1->field_0x14 = (uint32_t)0x105bd6c8/*ROM*/;
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104e1178 @ 0x104e1178
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helpers and conditionally setting up a sub-object
 *   with a virtual call.
 * summary:
 *   Calls release_object_members and validate_sequence_counter on the input pointer. If the
 *   second call returns non-zero, it writes 0x100c to a sub-object, invokes a virtual
 *   method (slot 5) with argument 0x80, copies a value from the parent, and sets two fields
 *   to 3 and 1. Returns 9 on failure or 1 on success.
 * @end */

uint32_t init_object_with_two_ids_104e1178(cls_105bd6c8 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  if (iVar1 == 0) {
    uVar2 = 9;
  }
  else {
    *(uint16_t *)(param_1->field_0x10 + 4) = 0x100c;
    iVar1 = *(int *)(param_1->field_0x10 + 0x40);
    (((vtbl_entry*)(iVar1))[6].fn)(param_1->field_0x10 + (int)((vtbl_entry*)(iVar1))[6].adj,0x80);
    uVar2 = 1;
    *(uint32_t *)(param_1->field_0x10 + 0xc) = *(uint32_t *)(param_1->field_0x0 + 0xc);
    *(uint32_t *)(param_1->field_0x4 + 0x30) = 3;
    *(uint32_t *)(param_1->field_0x4 + 0x34) = 1;
  }
  return uVar2;
}

/* @k10d cls_105bd93c_new @ 0x104e11e6
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105bd93c; returns param_1)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bd93c (vtable 0x105bd93c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105bd93c; returns param_1
 * @end */

__attribute__((noinline, noipa)) void cls_105bd93c_new(cls_105bd93c *param_1)

{
  if ((param_1 != (cls_105bd93c *)0x0) ||
     (param_1 = (cls_105bd93c *)heap_alloc((void *)0xc), param_1 != (cls_105bd93c *)0x0)) {
    param_1->field_0x8 = (uint32_t)&DAT_105bd93c/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
  }
  return;
}

/* @k10d cls_105bd93c_delete @ 0x104e1210
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105bd93c: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Sets the object's vtable pointer (at offset 8) to 0x105bd93c, then calls heap_free on
 *   the object if param_2 has bit 0 set. This is virtual slot 1 of cls_105bd93c and is
 *   invoked by the deleting destructors of cls_105bd140 and cls_105bde1c, indicating it is
 *   a base-class cleanup routine. The object size is 0xc bytes per the vtable structure.
 * @end */

__attribute__((noinline, noipa)) void cls_105bd93c_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 8) = &DAT_105bd93c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d invoke_virtual_method_on_object_104e1232 @ 0x104e1232
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object pointer and returns a status code based on the
 *   result.
 * summary:
 *   The function dereferences the first argument to obtain an object pointer, then performs
 *   a virtual call to slot 2 (offset 0x14) of that object's vtable. It passes the object
 *   (with this-adjustment), a value from the first argument's structure, the second
 *   parameter, and 0 as arguments. It returns 1 if the virtual call returns non-zero, or 9
 *   if it returns zero. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint32_t invoke_virtual_method_on_object_104e1232(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)param_1[1];
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    (param_1[1] + (int)((vtbl_entry*)(iVar2))[2].adj,*(uint32_t *)(*param_1 + 8),
                     param_2,0);
  uVar1 = 1;
  if (iVar2 == 0) {
    uVar1 = 9;
  }
  return uVar1;
}

/* @k10d alloc_and_zero_small_struct_104e125e @ 0x104e125e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void alloc_and_zero_small_struct_104e125e(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(uint8_t *)(param_1 + 1) = 0;
    param_1[2] = 0;
    param_1[5] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return;
}

/* @k10d FUN_104e1294 @ 0x104e1294
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 78 bytes)
 * unit: 251_buffer_state_manager (address-natural: after alloc_and_zero_small_struct_104e125e 0x104e125e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t
FUN_104e1294(uint32_t *param_1,uint param_2,uint param_3,uint32_t param_4,uint8_t param_5)

{
  uint32_t uVar1;
  
  if ((param_2 == (((uint)((int)param_2 >> 1) >> 0x1e) + param_2 & 0xfffffffc)) &&
     (param_3 == (((uint)((int)param_3 >> 1) >> 0x1e) + param_3 & 0xfffffffc))) {
    param_1[3] = param_2;
    param_1[4] = param_3;
    *param_1 = param_4;
    *(uint8_t *)(param_1 + 1) = param_5;
    param_1[5] = 0;
    param_1[2] = param_1[3];
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d copy_bytes_if_flag_set @ 0x104e12e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint32_t copy_bytes_if_flag_set(int param_1,void *param_2,int param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  if (((param_3 == 1) || (param_3 == 2)) || (param_3 == 4)) {
    if (*(char *)(param_1 + 4) == '\x01') {
      copy_bytes_forward(param_2,(char *)(*(int *)(param_1 + 8) + param_4), (uint32_t)param_3);
      uVar2 = 1;
    }
    else {
      iVar1 = *(int *)(param_1 + 8);
      while (param_3 != 0) {
        param_3 = param_3 + -1;
        *(uint8_t *)(param_3 + iVar1 + param_4) = *(uint8_t *)(param_3 + (int)param_2);
      }
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d copy_buffer_if_enabled @ 0x104e132a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from a source buffer to param_2 if param_3 is 1, 2, or 4 and a
 *   flag is set.
 * summary:
 *   Checks if param_3 is 1, 2, or 4. If so, it checks a byte at offset 4 of the object
 *   pointed to by param_1. If that byte is 1, it calls copy_bytes_forward with a computed
 *   address. Otherwise, it performs a byte-wise copy of param_3 bytes from the buffer at
 *   *(param_1+8)+param_4 to param_2. Returns 1 on success, 0 if param_3 is not 1, 2, or 4.
 * @end */

uint32_t copy_buffer_if_enabled(int param_1,void *param_2,int param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  if (((param_3 == 1) || (param_3 == 2)) || (param_3 == 4)) {
    if (*(char *)(param_1 + 4) == '\x01') {
      copy_bytes_forward((uint8_t *)(*(int *)(param_1 + 8) + param_4),(uint8_t *)(uint32_t)param_2,(uint)((uint32_t)param_3));
      uVar2 = 1;
    }
    else {
      iVar1 = *(int *)(param_1 + 8);
      while (param_3 != 0) {
        param_3 = param_3 + -1;
        *(uint8_t *)(param_3 + (int)param_2) = *(uint8_t *)(param_3 + iVar1 + param_4);
      }
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d bounded_byte_copy @ 0x104e136e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from param_2 to a destination offset within the buffer described
 *   by param_1, returning 1 on success or 0 if the destination range exceeds the buffer
 *   size.
 * summary:
 *   The function checks if the destination offset (param_4) plus length (param_3) fits
 *   within the size stored at *param_1. If it fits, it performs a byte-wise copy from
 *   param_2 to the address calculated as param_1[2] + param_4 + param_3 (iterating
 *   backwards). It returns 1 if the copy was performed, or 0 if the bounds check failed. No
 *   callees are invoked.
 * @end */

__attribute__((noinline, noipa)) uint32_t bounded_byte_copy(uint *param_1,void *param_2,int param_3,int param_4)

{
  uint uVar1;
  uint32_t uVar2;
  
  if (*param_1 < (uint)(param_4 + param_3)) {
    uVar2 = 0;
  }
  else {
    uVar1 = param_1[2];
    while (param_3 != 0) {
      param_3 = param_3 + -1;
      *(uint8_t *)(param_3 + uVar1 + param_4) = *(uint8_t *)(param_3 + (int)param_2);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d copy_bytes_if_capacity_ok @ 0x104e1394
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) uint32_t copy_bytes_if_capacity_ok(uint *param_1,void *param_2,int param_3,int param_4)

{
  uint uVar1;
  uint32_t uVar2;
  
  if (*param_1 < (uint)(param_4 + param_3)) {
    uVar2 = 0;
  }
  else {
    uVar1 = param_1[2];
    while (param_3 != 0) {
      param_3 = param_3 + -1;
      *(uint8_t *)(param_3 + (int)param_2) = *(uint8_t *)(param_3 + uVar1 + param_4);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d call_indirect_and_return_double_plus_one @ 0x104e13ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls an indirect function pointer with a computed offset and returns (param_4+1)*2.
 * summary:
 *   The function dereferences a code pointer at 0x104e1622 and calls it with param_2, a
 *   value computed from param_1's fields (offset 0xc plus an index from offset 0x14 scaled
 *   by 4, plus param_3), and param_4. It then returns (param_4 + 1) * 2. No callees are
 *   identified in the database, so the specific subsystem role cannot be determined from
 *   the available information.
 * @end */

int call_indirect_and_return_double_plus_one(int param_1,void *param_2,int param_3,int param_4)

{
  FUN_104e1622((int)param_2, (int)(*(int *)(param_1 + 0xc + *(int *)(param_1 + 0x14) * 4) + param_3), (int)(param_4));
  return (param_4 + 1) * 2;
}

/* @k10d invoke_virtual_method_and_return_flag @ 0x104e13ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * @end */

uint invoke_virtual_method_and_return_flag(int param_1,void *param_2,int param_3,int param_4)

{
  FUN_104e1658
            (*(int *)(param_1 + 0xc + *(int *)(param_1 + 0x14) * 4) + param_3,(int)param_2,param_4);
  return param_4 - 1U >> 1;
}

/* @k10d copy_row_blocks_to_buffer @ 0x104e1416
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_5 row blocks of param_4 bytes from param_2 into a destination buffer at
 *   param_1[2]+param_3.
 * summary:
 *   Checks that the destination buffer size (*param_1) is large enough for
 *   param_4*param_5+param_3 bytes. If param_1[1] is 1, it calls copy_bytes_forward for each
 *   row block; otherwise it performs a manual byte-wise copy. Returns 1 on success, 0 if
 *   the buffer is too small. The caller is a virtual method of cls_105be9a0, but the
 *   specific camera subsystem is not determinable from the pseudocode alone.
 * @end */

uint32_t copy_row_blocks_to_buffer(uint *param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int iStack_c;
  
  if (*param_1 < (uint)(param_4 * param_5 + param_3)) {
    uVar3 = 0;
  }
  else {
    iVar4 = 0;
    iVar5 = param_1[2] + param_3;
    if (*(char *)(param_1 + 1) == '\x01') {
      if (param_5 != 0) {
        iStack_c = param_5 + -3;
        if (2 < iStack_c) {
          do {
            copy_bytes_forward((uint8_t *)(param_2 + iVar4),(uint8_t *)(iVar5 + iVar4),(uint)(param_4));
            iVar4 = iVar4 + param_4;
            copy_bytes_forward((uint8_t *)(param_2 + iVar4),(uint8_t *)(iVar5 + iVar4),(uint)(param_4));
            iVar4 = iVar4 + param_4;
            copy_bytes_forward((uint8_t *)(param_2 + iVar4),(uint8_t *)(iVar5 + iVar4),(uint)(param_4));
            iStack_c = iStack_c + -3;
            iVar4 = iVar4 + param_4;
          } while (-1 < iStack_c);
        }
        iStack_c = iStack_c + 2;
        if (-1 < iStack_c) {
          do {
            copy_bytes_forward((uint8_t *)(param_2 + iVar4),(uint8_t *)(iVar5 + iVar4),(uint)(param_4));
            iStack_c = iStack_c + -1;
            iVar4 = iVar4 + param_4;
          } while (-1 < iStack_c);
          return 1;
        }
      }
    }
    else if (param_5 != 0) {
      iVar1 = param_5 + -3;
      if (2 < iVar1) {
        do {
          iVar2 = param_4;
          while (iVar2 != 0) {
            iVar2 = iVar2 + -1;
            *(uint8_t *)(iVar2 + iVar5 + iVar4) = *(uint8_t *)(iVar2 + param_2 + iVar4);
          }
          iVar4 = iVar4 + param_4;
          iVar2 = param_4;
          while (iVar2 != 0) {
            iVar2 = iVar2 + -1;
            *(uint8_t *)(iVar2 + iVar5 + iVar4) = *(uint8_t *)(iVar2 + param_2 + iVar4);
          }
          iVar4 = iVar4 + param_4;
          iVar2 = param_4;
          while (iVar2 != 0) {
            iVar2 = iVar2 + -1;
            *(uint8_t *)(iVar2 + iVar5 + iVar4) = *(uint8_t *)(iVar2 + param_2 + iVar4);
          }
          iVar1 = iVar1 + -3;
          iVar4 = iVar4 + param_4;
        } while (-1 < iVar1);
      }
      for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
        iVar2 = param_4;
        while (iVar2 != 0) {
          iVar2 = iVar2 + -1;
          *(uint8_t *)(iVar2 + iVar5 + iVar4) = *(uint8_t *)(iVar2 + param_2 + iVar4);
        }
        iVar4 = iVar4 + param_4;
      }
    }
    uVar3 = 1;
  }
  return uVar3;
}

