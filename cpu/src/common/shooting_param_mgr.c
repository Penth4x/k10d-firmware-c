/* Target #140 Phase A: ShootingParamMgr (280_settings_manager) verbatim consolidation (98 -> 1).
 * 0x10521418..0x10522684 consolidated from cpu/src/280_settings_manager/.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sys_param_mgr.h"
#include "shooting_param_mgr.h"
#include "object_base.h"
#include "usb_buf_util.h"
#include "settings_dispatcher.h"
#include "settings_snapshot.h"
#include "scsi_cmd_base.h"
#include "scsi_cdb_base.h"
#include "shooting_telemetry_ops.h"
#include "sys_buf_state_ops_b.h"
#include "state_buf_ops_b.h"

/* @k10d cls_105d74ac_new @ 0x10521418
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d74ac; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d74ac (vtable 0x105d74ac, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d74ac; returns param_1
 * @end */

void cls_105d74ac_new(cls_105d74ac *param_1)

{
  if ((param_1 != (cls_105d74ac *)0x0) ||
     (param_1 = (cls_105d74ac *)heap_alloc((void *)4), param_1 != (cls_105d74ac *)0x0)) {
    param_1->field_0x0 = 0x105d74ac/*ROM*/;
  }
  return;
}

/* @k10d cls_105d74ac_delete @ 0x10521438
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105d74ac: resets the vtable and frees the object when
 *   the heap flag bit0 is set.
 * summary:
 *   Sets the object's first word to the vtable address 0x105d74ac (marking it deleted) and,
 *   if param_2 bit0 is set, calls heap_free on the object. It is virtual slot 1 of
 *   cls_105d74ac and is invoked by the deleting destructor of cls_105bb314, indicating it
 *   is a base-class subobject of that class. No other members are touched, consistent with
 *   the 0x4-byte object size.
 * @end */

void cls_105d74ac_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d74ac/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d empty_stub_10521458 @ 0x10521458
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d74ac_delete 0x10521438)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10521458(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_1052145a @ 0x1052145a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d74ac_delete 0x10521438)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1052145a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_1_stub_1052145c @ 0x1052145c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d74ac_delete 0x10521438)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1052145c(void)

{
  return 1;
}

/* @k10d cls_105d77cc_new @ 0x10521460
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105d77cc; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d77cc (vtable 0x105d77cc, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105d77cc; returns param_1
 * @end */

cls_105d7f58 * cls_105d77cc_new(cls_105d77cc *param_1)

{
  if ((param_1 != (cls_105d77cc *)0x0) ||
     (param_1 = (cls_105d77cc *)heap_alloc((void *)0x1c), (cls_105d7f58 *)param_1 != (cls_105d7f58 *)0x0)) {
    cls_105d7f58_new((cls_105d7f58 *)param_1);
    ((cls_105d7f58 *)param_1)->field_0xc = 0x105d77cc/*ROM*/;
    ((cls_105d7f58 *)param_1)->field_0x10 = 0;
    ((cls_105d7f58 *)param_1)->field_0x14 = 0;
    ((cls_105d7f58 *)param_1)->field_0x18 = 0;
  }
  return (cls_105d7f58 *)param_1;
}

/* @k10d cls_105d77cc_delete @ 0x105214a6
 * name: verified (structural evidence: stores vtable 0x105d77cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d77cc (vtable 0x105d77cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d77cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d77cc_delete(cls_105d77cc *param_1,uint param_2)

{
  if (param_1 != (cls_105d77cc *)0x0) {
    param_1->field_0xc = 0x105d77cc/*ROM*/;
    cls_105d7f58_delete((cls_105d7f58 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d reset_two_fields_after_base_call @ 0x105214de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void reset_two_fields_after_base_call(cls_105d77cc *param_1)

{
  call_0x10521cba((uint32_t)(param_1));
  param_1->field_0x10 = 0;
  param_1->field_0x14 = 0;
  return;
}

/* @k10d select_first_matching_ram_entry @ 0x105214fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks three RAM addresses in order and returns the index and offset of the first non-
 *   zero match.
 * summary:
 *   The function reads a pointer from param_2 + 0x224 and calls
 *   compare_null_terminated_strings with that pointer and three sequential RAM addresses
 *   (0x80013400, 0x80013408, 0x80013410). It returns 0 if none match. If a match is found,
 *   it stores a small integer (2, 3, or 4) into param_1 + 0x10 and returns the
 *   corresponding offset (2, 4, or 6). The specific role of compare_null_terminated_strings
 *   is unknown, so the camera subsystem is not determinable.
 * @end */

uint32_t select_first_matching_ram_entry(cls_105d77cc *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  uint32_t uVar3;
  void *pvVar4;
  
  pvVar4 = *(void **)(param_2 + 0x224);
  iVar2 = compare_null_terminated_strings((void *)(pvVar4),(void *)(pvRam80013400));
  if (iVar2 == 0) {
    uVar3 = 2;
    uVar1 = 2;
  }
  else {
    iVar2 = compare_null_terminated_strings((void *)(pvVar4),(void *)(pvRam80013408));
    if (iVar2 == 0) {
      uVar3 = 4;
      uVar1 = 3;
    }
    else {
      iVar2 = compare_null_terminated_strings((void *)(pvVar4),(void *)(pvRam80013410));
      if (iVar2 != 0) {
        return 0;
      }
      uVar3 = 6;
      uVar1 = 4;
    }
  }
  param_1->field_0x10 = uVar1;
  return uVar3;
}

/* @k10d transition_state_via_virtual_call @ 0x10521568
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks state flags and invokes a virtual method on a nested object if conditions are
 *   met.
 * summary:
 *   The function verifies that param_1+0x10 is 2, param_1+0x14 is 1, and param_2 is 2. If
 *   true, it updates param_1+0x14 to 2, retrieves a pointer from param_1+0x18, and calls
 *   virtual slot 4 (offset 0x24) on that object. It then resets param_1+0x10 to 0 and
 *   returns 0; otherwise, it returns 1. No camera-specific subsystems are identifiable from
 *   the code.
 * @end */

uint32_t transition_state_via_virtual_call(cls_105d77cc *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 1;
  if (((param_1->field_0x10 == 2) && (param_1->field_0x14 == 1)) && (param_2 == 2)) {
    param_1->field_0x14 = 2;
    iVar2 = *(int *)param_1->field_0x18;
    (((vtbl_entry*)(iVar2))[4].fn)((int)param_1->field_0x18 + (int)((vtbl_entry*)(iVar2))[4].adj,param_2);
    param_1->field_0x10 = 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d dispatch_state_transition_105215ae @ 0x105215ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_state_transition_105215ae(cls_105d77cc *param_1)

{
  int iVar1;
  
  if (param_1->field_0x10 == 3) {
    iVar1 = *(int *)param_1->field_0x18;
    (((vtbl_entry*)(iVar1))[5].fn)((int)param_1->field_0x18 + (int)((vtbl_entry*)(iVar1))[5].adj);
  }
  else if (param_1->field_0x10 == 4) {
    iVar1 = *(int *)param_1->field_0x18;
    (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x18 + (int)((vtbl_entry*)(iVar1))[6].adj);
  }
  param_1->field_0x10 = 0;
  return;
}

/* @k10d FUN_10521600 @ 0x10521600
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_state_transition_105215ae 0x105215ae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10521600(int param_1)

{
  *(uint32_t *)(param_1 + 0x10) = 0;
  return;
}

/* @k10d FUN_10521608 @ 0x10521608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_state_transition_105215ae 0x105215ae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10521608(int param_1)

{
  *(uint32_t *)(param_1 + 0x14) = 1;
  return;
}

/* @k10d cls_105d786c_new @ 0x10521610
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d786c; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d786c (vtable 0x105d786c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d786c; returns param_1
 * @end */

void cls_105d786c_new(cls_105d786c *param_1)

{
  if ((param_1 != (cls_105d786c *)0x0) ||
     (param_1 = (cls_105d786c *)heap_alloc((void *)4), param_1 != (cls_105d786c *)0x0)) {
    param_1->field_0x0 = 0x105d786c/*ROM*/;
  }
  return;
}

/* @k10d cls_105d786c_delete @ 0x10521630
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105d786c: resets vtable and frees the object when the
 *   heap flag is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105d786c (its own class vtable) to mark it as
 *   deleted. If param_2 has bit 0 set, calls heap_free to release the object. This is
 *   virtual slot 1 of cls_105d786c, matching the standard C++ deleting destructor pattern.
 * @end */

void cls_105d786c_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d786c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10521650 @ 0x10521650
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d7b64 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   the object. This matches the C++ operator delete idiom where the vtable is stored
 *   before freeing a block whose flags indicate it should be deallocated.
 * @end */

void store_vtable_and_free_if_flagged_10521650(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d7b64/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_10521670 @ 0x10521670
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 280_settings_manager (address-natural: after store_vtable_and_free_if_flagged_10521650 0x10521650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10521670(void)

{
  return 0;
}

/* @k10d cls_105d7b7c_new @ 0x10521674
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105d7b7c; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7b7c (vtable 0x105d7b7c, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105d7b7c; returns param_1
 * @end */

cls_105d7b7c * cls_105d7b7c_new(cls_105d7b7c *param_1)

{
  if ((param_1 != (cls_105d7b7c *)0x0) ||
     (param_1 = (cls_105d7b7c *)heap_alloc((void *)0x30), param_1 != (cls_105d7b7c *)0x0)) {
    cls_105d8304_new((cls_105d8304 *)param_1);
    cls_105d786c_new((cls_105d786c *)&param_1->field_0x20);
    param_1->field_0xc = 0x105d7b7c/*ROM*/;
    param_1->field_0x10 = 0x105d7c44/*ROM*/;
    ((uint32_t *)&(param_1->field_0x20))[0] = 0x105d7c5c/*ROM*/;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
  }
  return param_1;
}

/* @k10d cls_105d7b7c_delete @ 0x105216da
 * name: verified (structural evidence: stores vtable 0x105d7b7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7b7c (vtable 0x105d7b7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7b7c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d7b7c_delete(cls_105d7b7c *param_1,uint param_2)

{
  if (param_1 != (cls_105d7b7c *)0x0) {
    param_1->field_0xc = 0x105d7b7c/*ROM*/;
    param_1->field_0x10 = 0x105d7c44/*ROM*/;
    ((uint32_t *)&(param_1->field_0x20))[0] = 0x105d7c5c/*ROM*/;
    cls_105d786c_delete(&param_1->field_0x20,0);
    cls_105d831c_delete((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d reset_field_at_offset_0x24_10521734 @ 0x10521734
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown function at 0x10521cba and zeroes the 4-byte field at offset 0x24 of
 *   the object.
 * summary:
 *   This is virtual slot 2 of cls_105d7b7c. It invokes a function pointer at 0x10521cba
 *   with no arguments, then writes 0 to the memory location param_1 + 0x24. The object is
 *   0x30 bytes, so this field is near the end of the structure. No other side effects are
 *   visible.
 * @end */

void reset_field_at_offset_0x24_10521734(cls_105d7b7c *param_1)

{
  FUN_10521cba((uint32_t *)(param_1));
  param_1->field_0x24 = 0;
  return;
}

/* @k10d invoke_virtual_slot_two_1052174e @ 0x1052174e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_two_1052174e(cls_105d7b7c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x2c;
  (((vtbl_entry*)(iVar1))[2].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[2].adj);
  return;
}

/* @k10d dispatch_virtual_method_on_two_objects @ 0x1052176a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_virtual_method_on_two_objects(cls_105d7b7c *param_1)

{
  int iVar1;
  
  if (param_1->field_0x24 == 0) {
    iVar1 = *(int *)param_1->field_0x2c;
    (((vtbl_entry*)(iVar1))[3].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[3].adj);
  }
  else {
    (((vtbl_entry*)(param_1->field_0xc))[20].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[20].adj,
               param_1->field_0x0);
    iVar1 = *(int *)param_1->field_0x2c;
    (((vtbl_entry*)(iVar1))[3].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[3].adj);
  }
  return;
}

/* @k10d FUN_105217c4 @ 0x105217c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_virtual_method_on_two_objects 0x1052176a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_105217c4(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 3) {
    uVar1 = 5;
  }
  else if (param_2 == 5) {
    uVar1 = 6;
  }
  else {
    if (param_2 != 1) {
      return 0;
    }
    uVar1 = 1;
  }
  *(uint32_t *)(param_1 + 0x24) = uVar1;
  return 1;
}

/* @k10d clear_flag_and_call_callback @ 0x105217e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t clear_flag_and_call_callback(cls_105d7b7c *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if ((param_1->field_0x24 == 1) && (param_2 == 1)) {
    param_1->field_0x24 = 0;
    FUN_10521608((int)(param_1->field_0x28));
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d dispatch_state_transition_event_10521812 @ 0x10521812
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if the state field matches specific values and
 *   the event ID is valid, then resets the state to zero.
 * summary:
 *   Checks the integer at offset 0x24 of param_1. If it is 5 and param_2 is 3, or if it is
 *   6 and param_2 is 5, it dereferences the pointer at offset 0x2c to get an object, then
 *   calls the virtual function at vtable offset 0x3c with a this-adjusted pointer. Finally,
 *   it sets the state field at offset 0x24 to 0.
 * @end */

void dispatch_state_transition_event_10521812(cls_105d7b7c *param_1,int param_2)

{
  int iVar1;
  
  if (param_1->field_0x24 == 5) {
    if (param_2 == 3) {
      iVar1 = *(int *)param_1->field_0x2c;
      (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[7].adj,param_2);
    }
  }
  else if ((param_1->field_0x24 == 6) && (param_2 == 5)) {
    iVar1 = *(int *)param_1->field_0x2c;
    (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[7].adj,param_2);
  }
  param_1->field_0x24 = 0;
  return;
}

/* @k10d call_virtual_slot_with_arg_three @ 0x1052186c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_virtual_slot_with_arg_three(cls_105d7b7c *param_1, uint32_t param_2, uint32_t param_3)

{
  call_helper_on_field_2c_10521922((uint32_t)param_1,param_2,param_3,(uint32_t)*(volatile uint32_t *)0x80013424);
  (((vtbl_entry*)(param_1->field_0xc))[16].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[16].adj,3);
  return 1;
}

/* @k10d call_virtual_slot_with_arg_five @ 0x1052189a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t call_virtual_slot_with_arg_five(cls_105d7b7c *param_1, uint32_t param_2, uint32_t param_3)

{
  call_helper_on_field_2c_10521922((uint32_t)param_1,param_2,param_3,(uint32_t)*(volatile uint32_t *)0x8001342c);
  (((vtbl_entry*)(param_1->field_0xc))[16].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[16].adj,5);
  return 1;
}

/* @k10d dispatch_state_transition_event_105218c8 @ 0x105218c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if the state field matches specific values and
 *   the event ID is valid, then resets the state to zero.
 * summary:
 *   The function checks the integer at offset 0x24 of param_1. If it is 5 and param_2 is 3,
 *   or if it is 6 and param_2 is 5, it dereferences the pointer at offset 0x2c to get an
 *   object, then calls the virtual method at vtable offset 0x44 with an adjusted this
 *   pointer. Finally, it sets the state field at offset 0x24 to 0. No specific camera
 *   subsystem is identifiable from the code alone.
 * @end */

void dispatch_state_transition_event_105218c8(cls_105d7b7c *param_1,int param_2)

{
  int iVar1;
  
  if (param_1->field_0x24 == 5) {
    if (param_2 == 3) {
      iVar1 = *(int *)param_1->field_0x2c;
      (((vtbl_entry*)(iVar1))[8].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[8].adj,param_2);
    }
  }
  else if ((param_1->field_0x24 == 6) && (param_2 == 5)) {
    iVar1 = *(int *)param_1->field_0x2c;
    (((vtbl_entry*)(iVar1))[8].fn)((int)param_1->field_0x2c + (int)((vtbl_entry*)(iVar1))[8].adj,param_2);
  }
  param_1->field_0x24 = 0;
  return;
}

/* @k10d empty_stub_10521934 @ 0x10521934
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_state_transition_event_105218c8 0x105218c8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10521934(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10521936 @ 0x10521936
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_state_transition_event_105218c8 0x105218c8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10521936(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105d7f58_new @ 0x10521938
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d7f58; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7f58 (vtable 0x105d7f58, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d7f58; returns param_1
 * @end */

int cls_105d7f58_new(cls_105d7f58 *param_1)

{
  if ((param_1 != (cls_105d7f58 *)0x0) ||
     (param_1 = (cls_105d7f58 *)heap_alloc((void *)0x10), param_1 != (cls_105d7f58 *)0x0)) {
    cls_105d86e0_new((cls_105d86e0 *)param_1);
    param_1->field_0xc = 0x105d7f58/*ROM*/;
  }
  return (int)param_1;
}

/* @k10d cls_105d7f58_delete @ 0x1052196e
 * name: verified (structural evidence: stores vtable 0x105d7f58 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7f58 (vtable 0x105d7f58): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7f58 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d7f58_delete(cls_105d7f58 *param_1,uint param_2)

{
  if (param_1 != (cls_105d7f58 *)0x0) {
    param_1->field_0xc = 0x105d7f58/*ROM*/;
    cls_105d86e0_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_0x10521cba @ 0x105219a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void call_0x10521cba(uint32_t param_1)

{
  FUN_10521cba((uint32_t *)param_1);
  return;
}

/* @k10d invoke_virtual_slot_16 @ 0x105219b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_16(cls_105d7f58 *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[16].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[16].adj);
  return;
}

/* @k10d return_1_stub_105219d0 @ 0x105219d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 280_settings_manager (address-natural: after invoke_virtual_slot_16 0x105219b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_105219d0(void)

{
  return 1;
}

/* @k10d call_virtual_slot_17 @ 0x105219d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void call_virtual_slot_17(cls_105d7f58 *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[17].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[17].adj);
  return;
}

/* @k10d invoke_virtual_slot_18_105219f0 @ 0x105219f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_18_105219f0(cls_105d7f58 *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[18].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[18].adj);
  return;
}

/* @k10d call_virtual_slot_19_10521a0c @ 0x10521a0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void call_virtual_slot_19_10521a0c(cls_105d7f58 *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[19].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[19].adj);
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10521a28 @ 0x10521a28
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d7ff8 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom of storing a vtable before freeing
 *   a heap block.
 * @end */

void store_vtable_and_free_if_flagged_10521a28(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d7ff8/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10521a48 @ 0x10521a48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d8010 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom where the vtable is restored before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_10521a48(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8010/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d destructor_free_if_flagged_10521a68 @ 0x10521a68
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets the object's vtable pointer to its class vtable and frees the heap block if the
 *   low bit of param_2 is set.
 * summary:
 *   This is virtual slot 1 of cls_105d8304, acting as a C++ deleting destructor. It first
 *   writes the class vtable address 0x105d8304 into the object header (param_1). If param_2
 *   has bit 0 set, it calls heap_free on the object, releasing the memory. If param_1 is
 *   NULL or the flag is clear, it returns without freeing.
 * @end */

void destructor_free_if_flagged_10521a68(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8304/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d8304_new @ 0x10521a88
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105d8304; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8304 (vtable 0x105d8304, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105d8304; returns param_1
 * @end */

int cls_105d8304_new(cls_105d8304 *param_1)

{
  if ((param_1 != (cls_105d8304 *)0x0) ||
     (param_1 = (cls_105d8304 *)heap_alloc((void *)0x20), (cls_105d86e0 *)param_1 != (cls_105d86e0 *)0x0)) {
    cls_105d86e0_new((cls_105d86e0 *)param_1);
    ((cls_105d86e0 *)param_1)->field_0x10 = 0x105d8304/*ROM*/;
    ((cls_105d86e0 *)param_1)->field_0xc = 0x105d831c/*ROM*/;
    ((cls_105d86e0 *)param_1)->field_0x10 = 0x105d83d4/*ROM*/;
    *(uint8_t *)&((cls_105d86e0 *)param_1)->field_0x14 = 0;
    ((cls_105d86e0 *)param_1)->field_0x18 = 0;
    ((cls_105d86e0 *)param_1)->field_0x1c = 0;
  }
  return (int)(cls_105d86e0 *)param_1;
}

/* @k10d cls_105d831c_delete @ 0x10521ae4
 * name: verified (structural evidence: stores vtable 0x105d831c to *this; heap_free((void *)(this)) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d831c (vtable 0x105d831c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d831c to *this; heap_free((void *)(this)) under (param_2 & 1)
 * @end */

void cls_105d831c_delete(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)(param_1 + 0xc) = 0x105d831c/*ROM*/;
    *(uint32_t *)(param_1 + 0x10) = 0x105d83d4/*ROM*/;
    *(uint32_t *)(param_1 + 0x10) = 0x105d8304/*ROM*/;
    cls_105d86e0_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)(param_1));
    }
  }
  return;
}

/* @k10d call_subroutine_and_clear_offset_0x14 @ 0x10521b32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void call_subroutine_and_clear_offset_0x14(int param_1)

{
  FUN_10521cba((uint32_t *)(param_1));
  *(uint8_t *)(param_1 + 0x14) = 0;
  return;
}

/* @k10d set_flag_and_invoke_virtual_slot_10521b4c @ 0x10521b4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void set_flag_and_invoke_virtual_slot_10521b4c(cls_105d7b7c *param_1)

{
  *(uint8_t *)&param_1->field_0x14 = 1;
  (((vtbl_entry*)(param_1->field_0xc))[21].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[21].adj);
  return;
}

/* @k10d reset_flag_and_call_virtual_slot @ 0x10521b6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void reset_flag_and_call_virtual_slot(cls_105d7b7c *param_1)

{
  *(uint8_t *)&param_1->field_0x14 = 0;
  (((vtbl_entry*)(param_1->field_0xc))[22].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[22].adj);
  return;
}

/* @k10d dispatch_virtual_slot_17 @ 0x10521b90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_virtual_slot_17(cls_105d7b7c *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[17].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[17].adj);
  return;
}

/* @k10d return_0_stub_10521bac @ 0x10521bac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 280_settings_manager (address-natural: after dispatch_virtual_slot_17 0x10521b90)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10521bac(void)

{
  return 0;
}

/* @k10d invoke_virtual_slot_18_10521bb0 @ 0x10521bb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_18_10521bb0(cls_105d7b7c *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[18].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[18].adj);
  return;
}

/* @k10d call_virtual_slot_19_10521bcc @ 0x10521bcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void call_virtual_slot_19_10521bcc(cls_105d7b7c *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[19].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[19].adj);
  return;
}

/* @k10d dispatch_virtual_slot_two_10521be8 @ 0x10521be8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t dispatch_virtual_slot_two_10521be8(cls_105d7b7c *param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if ((*(char *)&param_1->field_0x14 != '\0') && (param_1->field_0x4 == 1)) {
    param_1->field_0x4 = 2;
    piVar1 = (int *)param_1->field_0x18;
    if (piVar1 != (int *)0x0) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2);
    }
    param_1->field_0x0 = param_2;
  }
  return uVar2;
}

/* @k10d call_virtual_slot_16 @ 0x10521c2c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 16 on an object via its vtable pointer.
 * summary:
 *   The function dereferences the vtable pointer at offset 0xc of the object in param_1,
 *   then calls the function pointer at offset 0xa4 (slot 16) of that vtable. The 'this'
 *   pointer is adjusted by the short value at vtable offset 0xa0 before the call. No other
 *   operations or side effects are visible.
 * @end */

void call_virtual_slot_16(cls_105d7b7c *param_1)

{
  (((vtbl_entry*)(param_1->field_0xc))[20].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[20].adj);
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10521c48 @ 0x10521c48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d83ec (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom of storing a vtable before freeing
 *   a heap block.
 * @end */

void store_vtable_and_free_if_flagged_10521c48(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d83ec/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d86e0_new @ 0x10521c68
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d86e0; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d86e0 (vtable 0x105d86e0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d86e0; returns param_1
 * @end */

void cls_105d86e0_new(cls_105d86e0 *param_1)

{
  if ((param_1 != (cls_105d86e0 *)0x0) ||
     (param_1 = (cls_105d86e0 *)heap_alloc((void *)0x10), param_1 != (cls_105d86e0 *)0x0)) {
    param_1->field_0xc = 0x105d86e0/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 1;
    param_1->field_0x8 = 0;
  }
  return;
}

/* @k10d cls_105d86e0_delete @ 0x10521c98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105d86e0: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Takes an object pointer (param_1) and a flags word (param_2). If the pointer is non-
 *   NULL, it overwrites the vtable pointer at offset 0xc with 0x105d86e0 (the class's own
 *   vtable, a standard C++ deleting-destructor reset). If bit 0 of param_2 is set, it calls
 *   heap_free on the object. It is virtual slot 1 of cls_105d86e0 and is invoked by the
 *   deleting destructors of cls_105d7f58 and cls_105d831c, indicating it is a base-class
 *   destructor.
 * @end */

void cls_105d86e0_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0xc) = 0x105d86e0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d FUN_10521cba @ 0x10521cba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d86e0_delete 0x10521c98)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10521cba(uint32_t *param_1)

{
  param_1[1] = 1;
  *param_1 = 0;
  return;
}

/* @k10d empty_stub_10521cc6 @ 0x10521cc6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after FUN_10521cba 0x10521cba)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10521cc6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10521cc8 @ 0x10521cc8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 280_settings_manager (address-natural: after FUN_10521cba 0x10521cba)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10521cc8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d invoke_virtual_slot_10_on_state @ 0x10521cca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_10_on_state(cls_105d86e0 *param_1,int param_2)

{
  int iVar1;
  
  if ((((param_1->field_0x4 == 1) || (param_1->field_0x4 == 2)) &&
      (((int)param_1->field_0x0 == param_2 || (param_1->field_0x0 == 0)))) &&
     (iVar1 = (((vtbl_entry*)(param_1->field_0xc))[10].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[10].adj,
                         param_2), iVar1 != 0)) {
    param_1->field_0x0 = param_2;
    param_1->field_0x4 = 3;
  }
  return;
}

/* @k10d invoke_virtual_slot_11_if_flag_set @ 0x10521d10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_11_if_flag_set(cls_105d86e0 *param_1)

{
  uint32_t uVar1;
  
  if ((param_1->field_0x4 == 1) || (param_1->field_0x4 == 3)) {
    param_1->field_0x4 = 3;
    uVar1 = (((vtbl_entry*)(param_1->field_0xc))[11].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[11].adj);
    param_1->field_0x0 = uVar1;
  }
  return param_1->field_0x0;
}

/* @k10d transition_state_if_virtual_call_succeeds @ 0x10521d46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void transition_state_if_virtual_call_succeeds(cls_105d86e0 *param_1)

{
  int iVar1;
  
  if ((param_1->field_0x4 == 3) &&
     (iVar1 = (((vtbl_entry*)(param_1->field_0xc))[12].fn)
                        ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[12].adj),
     iVar1 == 0)) {
    param_1->field_0x4 = 1;
  }
  return;
}

/* @k10d advance_state_machine @ 0x10521d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

int advance_state_machine(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1[1] == 3) {
    if (*param_1 == param_2) {
      param_1[1] = 4;
      iVar1 = (((vtbl_entry*)(param_1[3]))[13].fn)((int)((vtbl_entry*)(param_1[3]))[13].adj + (int)param_1,param_2);
    }
  }
  else if ((param_1[1] == 2) &&
          (iVar1 = (((vtbl_entry*)(param_1[3]))[10].fn)
                             ((int)((vtbl_entry*)(param_1[3]))[10].adj + (int)param_1,param_2,0),
          iVar1 != 0)) {
    param_1[1] = 4;
  }
  return iVar1;
}

/* @k10d reset_state_and_invoke_virtual_10521dd6 @ 0x10521dd6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state field, resets it, invokes a virtual method on a sub-object, and clears
 *   the object header.
 * summary:
 *   The function checks if the second field (param_1[1]) equals 4. If so, it sets this
 *   field to 1, then performs a virtual call on the object pointed to by param_1[3] using
 *   slot 9 (offset 0x74 in the vtable). Finally, it sets the first field (param_1[0]) to 0.
 *   This appears to be a state transition or cleanup routine for a class object.
 * @end */

void reset_state_and_invoke_virtual_10521dd6(cls_105d86e0 *param_1)

{
  if (param_1->field_0x4 == 4) {
    param_1->field_0x4 = 1;
    (((vtbl_entry*)(param_1->field_0xc))[14].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[14].adj);
    param_1->field_0x0 = 0;
  }
  return;
}

/* @k10d reset_state_and_invoke_virtual_10521e08 @ 0x10521e08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void reset_state_and_invoke_virtual_10521e08(cls_105d86e0 *param_1)

{
  if (param_1->field_0x4 == 4) {
    param_1->field_0x4 = 1;
    (((vtbl_entry*)(param_1->field_0xc))[15].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[15].adj);
    param_1->field_0x0 = 0;
  }
  return;
}

/* @k10d FUN_10521e3a @ 0x10521e3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 280_settings_manager (address-natural: after reset_state_and_invoke_virtual_10521e08 0x10521e08)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10521e3a(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
    if (*param_1 != param_2) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d store_vtable_and_free_if_flagged_10521e4e @ 0x10521e4e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, writes the constant 0x105d8760 (a vtable pointer) into
 *   the first word of the object, and if bit 0 of param_2 is set, calls heap_free on the
 *   object. This matches the C++ operator delete idiom where the vtable is set before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_10521e4e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8760/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_10521e6e @ 0x10521e6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of param_2 is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d8778 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom where the vtable is set before
 *   freeing a heap block.
 * @end */

void store_vtable_and_free_if_flagged_10521e6e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8778/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d get_or_create_singleton_object_10521e8e @ 0x10521e8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_object_10521e8e(void)

{
  if (iRam8005a3d8 == 0) {
    iRam8005a3d8 = 1;
    cls_105d8830_new((cls_105d8830 *)0x8005a3c4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800134b8/*SDRAM*/);
  }
  return 0x8005a3c4/*SDRAM*/;
}

/* @k10d init_two_heap_objects_10521ec0 @ 0x10521ec0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t init_two_heap_objects_10521ec0(cls_105d8830 *param_1)

{
  cls_105d77cc *pcVar1;
  cls_105d7b7c *pcVar2;
  uint32_t uVar3;
  
  pcVar1 = (cls_105d77cc *)heap_alloc((void *)0x1c);
  if (pcVar1 == (cls_105d77cc *)0x0) {
    pcVar1 = (cls_105d77cc *)0x0;
  }
  else {
    cls_105d77cc_new(pcVar1);
  }
  param_1->field_0xc = (uintptr_t)((void *)pcVar1);
  pcVar2 = (cls_105d7b7c *)heap_alloc((void *)0x30);
  if (pcVar2 == (cls_105d7b7c *)0x0) {
    pcVar2 = (cls_105d7b7c *)0x0;
  }
  else {
    cls_105d7b7c_new(pcVar2);
  }
  param_1->field_0x10 = (uintptr_t)((void *)pcVar2);
  if (pcVar2 != (cls_105d7b7c *)0x0) {
    pcVar2->field_0x28 = param_1->field_0xc;
  }
  uVar3 = get_shared_sram_buffer();
  if (param_1->field_0x10 != 0) {
    *(uint32_t *)(param_1->field_0x10 + 0x1c) = uVar3;
  }
  return 1;
}

/* @k10d invoke_virtual_slot_two_on_two_members_10521f36 @ 0x10521f36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_two_on_two_members_10521f36(cls_105d8830 *param_1)

{
  void *puVar1;
  
  puVar1 = (void *)(param_1->field_0xc);
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[2].fn)((char*)puVar1 + ((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[2].adj)
    ;
  }
  puVar1 = (void *)(param_1->field_0x10);
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[2].fn)((char*)puVar1 + ((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[2].adj)
    ;
  }
  return 1;
}

/* @k10d invoke_virtual_slot_two_on_two_members_10521f7c @ 0x10521f7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_two_on_two_members_10521f7c(cls_105d8830 *param_1)

{
  void *puVar1;
  
  puVar1 = (void *)(param_1->field_0xc);
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[1].fn)((char*)puVar1 + *(short *)(*(int *)((char*)puVar1 + 0xc) + 8),3);
  }
  puVar1 = (void *)(param_1->field_0x10);
  if (puVar1 != 0) {
    (((vtbl_entry*)(*(int *)((char*)puVar1 + 0xc)))[1].fn)((char*)puVar1 + *(short *)(*(int *)((char*)puVar1 + 0xc) + 8),3);
  }
  return;
}

/* @k10d FUN_10521fd2 @ 0x10521fd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 280_settings_manager (address-natural: after invoke_virtual_slot_two_on_two_members_10521f7c 0x10521f7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10521fd2(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  if (*(int *)(param_1 + 0xc) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0xc) + 0x18) = param_2;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x10) + 0x2c) = param_2;
  }
  return;
}

/* @k10d cls_105d8830_new @ 0x1052200e
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105d8830; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8830 (vtable 0x105d8830, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105d8830; returns param_1
 * @end */

cls_1059e380 * cls_105d8830_new(cls_105d8830 *param_1)

{
  if ((param_1 != (cls_105d8830 *)0x0) ||
     (param_1 = (cls_105d8830 *)heap_alloc((void *)0x14), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105d8830/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field3_0xc = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field4_0x10 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105d8830_delete @ 0x10522054
 * name: verified (structural evidence: stores vtable 0x105d8830 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8830 (vtable 0x105d8830): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8830 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d8830_delete(cls_105d8830 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8830 *)0x0) {
    *(void **)(&param_1->field_0x0) = (void *)0x105d8830/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1052208a @ 0x1052208a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of param_2 is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x105d8818 (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   param_1. This matches the C++ operator delete idiom of storing a vtable before freeing
 *   a heap block.
 * @end */

void store_vtable_and_free_if_flagged_1052208a(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8818/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d8ab4_new @ 0x105220aa
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105d8ab4; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8ab4 (vtable 0x105d8ab4, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105d8ab4; returns param_1
 * @end */

cls_105bde1c * cls_105d8ab4_new(cls_105d8ab4 *param_1)

{
  if ((param_1 != (cls_105d8ab4 *)0x0) ||
     (param_1 = (cls_105d8ab4 *)heap_alloc((void *)0x24), param_1 != (cls_105d8ab4 *)0x0)) {
    cls_105bde1c_new((cls_105bde1c *)param_1);
    ((cls_105bde1c *)param_1)->field_0x8 = (uintptr_t)((void *)0x105d8ab4/*ROM*/);
  }
  return (cls_105bde1c *)param_1;
}

/* @k10d cls_105d8ab4_delete @ 0x105220e0
 * name: verified (structural evidence: stores vtable 0x105d8ab4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8ab4 (vtable 0x105d8ab4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8ab4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d8ab4_delete(cls_105d8ab4 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8ab4 *)0x0) {
    param_1->field_0x8 = (uintptr_t)((void *)0x105d8ab4/*ROM*/);
    cls_105bde1c_delete((cls_105bde1c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_10522118 @ 0x10522118
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 280_settings_manager (address-natural: after cls_105d8ab4_delete 0x105220e0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10522118(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  *(uint32_t *)(param_1 + 0x20) = 1;
  *(uint16_t *)(param_1 + 0xc) = 0x4009;
  return;
}

/* @k10d cls_105d8ae4_new @ 0x1052212e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105d8ae4; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8ae4 (vtable 0x105d8ae4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105d8ae4; returns param_1
 * @end */

void cls_105d8ae4_new(cls_105d8ae4 *param_1)

{
  if ((param_1 != (cls_105d8ae4 *)0x0) ||
     (param_1 = (cls_105d8ae4 *)heap_alloc((void *)4), param_1 != (cls_105d8ae4 *)0x0)) {
    param_1->field_0x0 = 0x105d8ae4/*ROM*/;
  }
  return;
}

/* @k10d cls_105d8ae4_delete @ 0x1052214e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105d8ae4: resets the vtable and frees the object when
 *   the heap flag bit0 is set.
 * summary:
 *   Sets the object's first word to its own vtable address 0x105d8ae4, then calls heap_free
 *   on the object if param_2 bit0 is set. This matches the standard Cfront deleting-
 *   destructor idiom (store vtable, free if heap-allocated). It is virtual slot 1 of
 *   cls_105d8ae4 and is invoked by the deleting destructor of cls_105b7994, indicating
 *   cls_105d8ae4 is a base class of cls_105b7994.
 * @end */

void cls_105d8ae4_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105d8ae4/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105d8b38_new @ 0x1052216e
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105d8b38; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8b38 (vtable 0x105d8b38, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105d8b38; returns param_1
 * @end */

uint32_t * cls_105d8b38_new(uint32_t *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1));
    cls_10621c28_new_10535dd4((cls_10621c28 *)(param_1 + 1));
    *param_1 = 0x105d8b38/*ROM*/;
    param_1[1] = 0x105d8b58/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    iVar1 = usb_buf_div_pow2(0xb,4,0);
    uVar2 = heap_alloc_2(iVar1 << 2);
    param_1[6] = uVar2;
    uVar2 = usb_buf_div_pow2(0xb,4,0);
    param_1[7] = uVar2;
    *(uint8_t *)(param_1 + 8) = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    clear_flag_and_call_two_helpers_1052226c(param_1);
  }
  return param_1;
}

/* @k10d cls_105d8b38_delete @ 0x1052220c
 * name: verified (structural evidence: stores vtable 0x105d8b38 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8b38 (vtable 0x105d8b38): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8b38 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d8b38_delete(cls_105d8b38 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8b38 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d8b38/*ROM*/);
    param_1->field_0x4 = 0x105d8b58/*ROM*/;
    heap_free_2((cls_105c0074 *)param_1->field_0x18);
    param_1->field_0x18 = 0;
    cls_10621c28_delete((cls_10621c28 *)&param_1->field_0x4,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d clear_flag_and_call_two_helpers_1052226c @ 0x1052226c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally clears a byte at offset 0x20 and calls a helper on the pointer at offset
 *   0x10, then unconditionally calls a second helper on the object.
 * summary:
 *   Checks if the int at offset 0x14 is 1 and the pointer at offset 0x10 is non-null. If
 *   so, it writes 0 to the byte at offset 0x20 and calls
 *   settings_dispatcher_reset_all with the pointer from offset 0x10. It then
 *   always calls zero_array_from_struct with the object pointer. The callees are not named,
 *   so the specific subsystem role is unknown.
 * @end */

void clear_flag_and_call_two_helpers_1052226c(void *param_1)

{
  if ((*(int *)((int)param_1 + 0x14) == 1) && (*(int *)((int)param_1 + 0x10) != 0)) {
    *(uint8_t *)((int)param_1 + 0x20) = 0;
    settings_dispatcher_reset_all((SettingsDispatcher *)(uintptr_t)(*(uint32_t *)((int)param_1 + 0x10)));
  }
  zero_array_from_struct((int)param_1);
  return;
}

/* @k10d update_buffer_size_and_dispatch @ 0x1052229e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calculates a combined size from two parameters, updates a size field in a struct if
 *   larger, and calls a dispatch function.
 * summary:
 *   The function checks if a byte at offset 0x20 in the struct pointed to by param_1 is
 *   zero and param_4 is non-zero. It calls extract_bitfield_with_offset twice to compute
 *   sizes, updates the integer at offset 0xc if the sum is larger, and then calls
 *   settings_snap_load_range with the struct field at offset 8 and the computed sizes.
 *   Returns 1 on success, 0 otherwise.
 * @end */

uint32_t update_buffer_size_and_dispatch(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x20) == '\0') && (param_4 != 0)) {
    iVar2 = usb_buf_div_pow2(param_3,4,0);
    iVar3 = usb_buf_div_pow2(param_4 + 3,4,0);
    if (*(uint *)(param_1 + 0xc) < (uint)(iVar2 + iVar3)) {
      *(int *)(param_1 + 0xc) = iVar2 + iVar3;
    }
    settings_snap_load_range((SettingsSnapshot *)(uintptr_t)(*(uint32_t *)(param_1 + 8)), (const uint32_t *)(uintptr_t)(param_2), iVar3, iVar2);
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d copy_if_flag_clear @ 0x10522300
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t copy_if_flag_clear(int param_1,void *param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x20) == '\0') && (param_4 != 0)) {
    iVar2 = usb_buf_div_pow2(param_3,4,0);
    iVar3 = usb_buf_div_pow2(param_4 + 3,4,0);
    settings_snap_store_range((SettingsSnapshot *)(uintptr_t)(*(int *)(param_1 + 8)), (uint32_t *)(uintptr_t)(param_2), iVar3, iVar2);
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d return_constant_eight_10522352 @ 0x10522352
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t return_constant_eight_10522352(void)

{
  return 8;
}

/* @k10d check_flag_and_dispatch_10522356 @ 0x10522356
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a byte flag at offset 8 of a struct and conditionally calls two helper
 *   functions.
 * summary:
 *   The function reads the byte at param_1 + 8. If it is zero, it calls
 *   zero_array_from_struct with param_1, then calls dispatch_by_type_id with param_1,
 *   param_2, and param_3, returning the result of the latter. If the flag is non-zero, it
 *   returns 3. The specific roles of the callees and the struct are unknown.
 * @end */

uint32_t check_flag_and_dispatch_10522356(int *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 3;
  if (*(char *)(param_1 + 8) == '\0') {
    zero_array_from_struct((int)param_1);
    uVar1 = dispatch_by_type_id(param_1,param_2,param_3);
  }
  return uVar1;
}

/* @k10d write_status_word_to_buffer @ 0x1052237c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

uint32_t write_status_word_to_buffer(cls_105d8b38 *param_1,int param_2,int param_3)

{
  uint8_t uVar1;
  int iVar2;
  uint8_t *puVar3;
  
  puVar3 = (uint8_t *)param_1->field_0x18;
  if (param_2 == 0x1000000) {
    iVar2 = settings_snap_get_header_b((SettingsSnapshot *)(uintptr_t)((int)(param_1->field_0x8)));
    iVar2 = iVar2 << 2;
    *puVar3 = (char)iVar2;
    puVar3[1] = (char)((uint)iVar2 >> 8);
    puVar3[2] = (char)((uint)iVar2 >> 0x10);
    puVar3[3] = (char)((uint)iVar2 >> 0x18);
    if ((param_3 != 0) || (uVar1 = 1, iVar2 == 0)) {
      uVar1 = 0;
    }
    puVar3[6] = uVar1;
  }
  puVar3[7] = (char)param_3;
  param_1->field_0x20 = 0;
  return 0;
}

/* @k10d FUN_105223ec @ 0x105223ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 280_settings_manager (address-natural: after write_status_word_to_buffer 0x1052237c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_105223ec(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}

/* @k10d dispatch_by_type_id @ 0x105223f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Routes a call to one of two handlers based on whether the second argument equals 6.
 * summary:
 *   The function checks if param_2 is 6. If true, it calls
 *   dispatch_mode_transition_10522484 with param_1 and param_3. Otherwise, it calls
 *   dispatch_event_to_object_10522406 with param_1, param_2 cast to char, and param_3 cast
 *   to char. It returns the result of the called function. The specific subsystem is not
 *   identifiable from the pseudocode alone.
 * @end */

uint32_t dispatch_by_type_id(int *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  if (param_2 == 6) {
    uVar1 = dispatch_mode_transition_10522484(param_1,param_3);
  }
  else {
    uVar1 = dispatch_event_to_object_10522406(param_1,(char)param_2,(char)param_3);
  }
  return uVar1;
}

/* @k10d dispatch_event_to_object_10522406 @ 0x10522406
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets flags in a control block and dispatches an event to a virtual method on a linked
 *   object.
 * summary:
 *   The function writes the value 1 to offset 8 of the first argument and stores
 *   param_2/param_3 at offsets 0x858/0x859 of the object pointed to by param_1[2]. It calls
 *   settings_snap_set_header_a with param_1[2] and param_1[3], then clears param_1[3]
 *   and sets a flag at offset 7 of param_1[6]. It performs a virtual call (slot 5) on the
 *   object at param_1[4], passing the event structure and the linked object. If the return
 *   value is 0x82, it calls virtual slot 2 on the first argument's vtable.
 * @end */

uint32_t dispatch_event_to_object_10522406(int *param_1,uint8_t param_2,uint8_t param_3)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 8) = 1;
  *(uint8_t *)(param_1[2] + 0x858) = param_2;
  *(uint8_t *)(param_1[2] + 0x859) = param_3;
  settings_snap_set_header_a((SettingsSnapshot *)(uintptr_t)((void*)(param_1[2])), param_1[3]);
  param_1[3] = 0;
  *(uint8_t *)(param_1[6] + 7) = 1;
  iVar1 = *(int *)param_1[4];
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)(param_1[4] + (int)((vtbl_entry*)(iVar1))[5].adj,param_1,param_1[2])
  ;
  if (iVar1 == 0x82) {
    (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0,0);
  }
  return 0;
}

/* @k10d dispatch_mode_transition_10522484 @ 0x10522484
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual call and updates state fields based on a mode parameter.
 * summary:
 *   The function takes a pointer to an object (param_1) and a mode integer (param_2). If
 *   param_2 is 0 or 1, it calls settings_snap_store_range twice with specific offsets and then
 *   invokes a virtual method (slot 2) with arguments 0x1000000 and 0. If param_2 is 2 and
 *   param_1[10] is non-zero, it invokes the same virtual method. It clears param_1[3] and
 *   returns a status code (0, 1, or 3).
 * @end */

uint32_t dispatch_mode_transition_10522484(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 3;
  if ((param_2 == 0) || (param_2 == 1)) {
    settings_snap_store_range((SettingsSnapshot *)(uintptr_t)(param_1[2]), (uint32_t *)(uintptr_t)(param_1 + 9), 1, 0);
    settings_snap_store_range((SettingsSnapshot *)(uintptr_t)(param_1[2]), (uint32_t *)(uintptr_t)(param_1 + 10), 1, 1);
    (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0x1000000,0);
    uVar1 = 0;
  }
  else if ((param_2 == 2) && (param_1[10] != 0)) {
    (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0x1000000,0);
    uVar1 = 1;
  }
  param_1[3] = 0;
  return uVar1;
}

/* @k10d zero_array_from_struct @ 0x10522512
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void zero_array_from_struct(int param_1)

{
  uint32_t *puVar1;
  uint uVar2;
  
  puVar1 = *(uint32_t **)(param_1 + 0x18);
  uVar2 = 0;
  if (*(int *)(param_1 + 0x1c) != 0) {
    do {
      *puVar1 = 0;
      uVar2 = uVar2 + 1;
      puVar1 = puVar1 + 1;
    } while (uVar2 < *(uint *)(param_1 + 0x1c));
  }
  return;
}

/* @k10d cls_105d8bc8_new @ 0x10522532
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105d8bc8; returns param_1)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d8bc8 (vtable 0x105d8bc8, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105d8bc8; returns param_1
 * @end */

cls_105b7748 * cls_105d8bc8_new(cls_105d8bc8 *param_1,uint32_t *param_2)

{
  if ((param_1 != (cls_105d8bc8 *)0x0) ||
     (param_1 = (cls_105d8bc8 *)heap_alloc((void *)0x34), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105d8bc8/*ROM*/;
    *(uint32_t *)&((cls_105b7748 *)param_1)->field_0x20 = 0;
    *(uint16_t *)&((cls_105b7748 *)param_1)->field_0x24 = 0;
    ((cls_105b7748 *)param_1)->field16_0x28 = 0;
    ((cls_105b7748 *)param_1)->field17_0x2c = (uint32_t)param_2;
    *(uint8_t *)&((cls_105b7748 *)param_1)->field18_0x30 = 0;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105d8bc8_delete @ 0x10522584
 * name: verified (structural evidence: stores vtable 0x105d8bc8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8bc8 (vtable 0x105d8bc8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8bc8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d8bc8_delete(cls_105d8bc8 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8bc8 *)0x0) {
    param_1->field_0x18 = 0x105d8bc8/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_slot_two_105225bc @ 0x105225bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 280_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_virtual_slot_two_105225bc(cls_105d8bc8 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  code *pcVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  vtbl_entry *psVar5;
  
  uVar3 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),1,1);
  iVar4 = find_index_in_byte_table((int)param_1,uVar3);
  param_1->field_0x30 = (char)iVar4;
  iVar4 = iVar4 * 8;
  iVar2 = (int)&param_1->field_0x0 + (int)*(short *)(iVar4 + 0x105d8b78/*ROM*/);
  if (*(short *)(iVar4 + 0x105d8b7a/*ROM*/) < 0) {
    pcVar1 = *(code **)((uint)(byte)param_1->field_0x30 * 8 + 0x105d8b7c/*ROM*/);
  }
  else {
    psVar5 = (vtbl_entry *)(*(int *)((short)*(uint32_t *)(iVar4 + 0x105d8b7c/*ROM*/) + iVar2) +
                      *(short *)(iVar4 + 0x105d8b7a/*ROM*/) * 8);
    iVar2 = psVar5->adj + iVar2;
    pcVar1 = (code *)psVar5->fn;
  }
  (*pcVar1)(iVar2,param_2,param_3,param_4);
  return;
}

/* @k10d dispatch_virtual_slot_three_10522630 @ 0x10522630
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves and invokes a virtual method from a vtable based on an object field, then
 *   clears state fields.
 * summary:
 *   The function reads a byte at offset 0x30 of the object (param_1) to index into a table
 *   at 0x105d8ba0. It performs a two-level pointer dereference to find a function pointer
 *   and calls it with a computed 'this' pointer. After the call, it resets the byte at 0x30
 *   and the 4-byte field at 0x28 to zero. This is virtual method slot 3 of class
 *   cls_105d8bc8.
 * @end */

void dispatch_virtual_slot_three_10522630(cls_105d8bc8 *param_1)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  vtbl_entry *psVar4;
  
  iVar3 = (uint)(byte)param_1->field_0x30 * 8;
  iVar2 = (int)&param_1->field_0x0 + (int)*(short *)(0x105d8ba0/*ROM*/ + iVar3);
  pcVar1 = *(code **)(0x105d8ba4/*ROM*/ + iVar3);
  if (-1 < *(short *)(0x105d8ba2/*ROM*/ + iVar3)) {
    psVar4 = (vtbl_entry *)(*(int *)((short)(intptr_t)pcVar1 + iVar2) + *(short *)(0x105d8ba2/*ROM*/ + iVar3) * 8);
    iVar2 = psVar4->adj + iVar2;
    pcVar1 = (code *)psVar4->fn;
  }
  (*pcVar1)(iVar2);
  param_1->field_0x30 = 0;
  *(uint16_t *)&param_1->field_0x24 = 0;
  param_1->field_0x28 = 0;
  return;
}

/* @k10d release_object_at_offset_0x20 @ 0x10522684
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a flag at offset 0x30 and frees the object pointer stored at offset 0x20 if non-
 *   null.
 * summary:
 *   This is virtual slot 4 of cls_105d8bc8. It writes zero to the byte at param_1+0x30,
 *   then checks the pointer at param_1+0x20. If that pointer is not null, it calls
 *   clear_flag_and_call_two_helpers_1052226c with that pointer as an argument, likely
 *   releasing or destroying the referenced object. The function acts as a cleanup or
 *   destructor-like routine for the object's internal state.
 * @end */

void release_object_at_offset_0x20(cls_105d8bc8 *param_1)

{
  param_1->field_0x30 = 0;
  if (*(void **)&param_1->field_0x20 != 0) {
    clear_flag_and_call_two_helpers_1052226c(*(void **)&param_1->field_0x20);
  }
  return;
}
