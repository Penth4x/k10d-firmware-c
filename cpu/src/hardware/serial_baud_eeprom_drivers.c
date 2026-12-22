/* Target #137 Phase A: SerialBaudEepromDrivers (cls_105a0c1c/0d5c/13c8/1648) verbatim consolidation (38 -> 1).
 * 0x10441686..0x10444f92 consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "serial_dev2_driver.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "service_registry.h"
#include "calendar_date.h"

/* @k10d cls_105a0c1c_new @ 0x10441686
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a0c1c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0c1c (vtable 0x105a0c1c, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a0c1c; returns param_1
 * @end */

/* WARNING: Struct "cls_105a0c1c": ignoring multiple overlapping fields */

int cls_105a0c1c_new(cls_105a0c1c *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105a0c1c *)0x0) ||
     (param_1 = (cls_105a0c1c *)heap_alloc((void *)0x1c), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0c1c/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0c4c/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    uVar1 = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = uVar1;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[2]);
    uVar1 = *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18;   /* ld @(r13,r8),r5 with r13=0x18: ONE big-endian word */
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,uVar1);
  }
  return (int)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0c1c_delete @ 0x104416fa
 * name: verified (structural evidence: stores vtable 0x105a0c1c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0c1c (vtable 0x105a0c1c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0c1c to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105a0c1c": ignoring multiple overlapping fields */

void cls_105a0c1c_delete(cls_105a0c1c *param_1,uint param_2)

{
  if (param_1 != (cls_105a0c1c *)0x0) {
    param_1->field_0x4 = 0x105a0c1c/*ROM*/;
    *(uint32_t *)((char *)&(param_1->field_0x8) + 0x0) = (uint32_t)((void *)0x105a0c4c/*ROM*/);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_virtual_slot_two_then_helper_1044173c @ 0x1044173c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object at param_1+8, then calls a helper with param_1,
 *   returning the virtual call's result.
 * summary:
 *   The function reads a virtual method pointer from the object at param_1+8 (slot 2 of
 *   class cls_1059e408) and calls it, capturing the return value in r4. It then calls
 *   clear_bit_3_of_word_at_offset_0x10 with the original param_1 argument. The return value
 *   of the virtual call is returned to the caller. No camera-specific subsystem is evident
 *   from the pseudocode or callees.
 * @end */

/* WARNING: Struct "cls_105a0c1c": ignoring multiple overlapping fields */

uint32_t call_virtual_slot_two_then_helper_1044173c(cls_105a0c1c *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch((void *)&param_1->field_0x8,param_2);
  clear_bit_3_of_word_at_offset_0x10((uint32_t)param_1);
  return uVar1;
}

/* @k10d FUN_1044175a @ 0x1044175a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044175a(int param_1)

{
  **(uint8_t **)(param_1 + 0x10) = 0;
  return;
}

/* @k10d FUN_10441774 @ 0x10441774
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10441774(int param_1)

{
  **(byte **)(param_1 + 0x10) = **(byte **)(param_1 + 0x10) | 2;
  return;
}

/* @k10d FUN_104417d4 @ 0x104417d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104417d4(int param_1,uint16_t param_2)

{
  **(uint16_t **)(param_1 + 0x14) = param_2;
  return;
}

/* @k10d FUN_10441824 @ 0x10441824
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10441824(int param_1)

{
  **(byte **)(param_1 + 0x10) = **(byte **)(param_1 + 0x10) & 0x7f;
  return;
}

/* @k10d FUN_10441836 @ 0x10441836
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_then_helper_1044173c 0x1044173c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10441836(int param_1)

{
  **(byte **)(param_1 + 0x10) = **(byte **)(param_1 + 0x10) | 0x80;
  return;
}

/* @k10d clear_bit_3_of_word_at_offset_0x10 @ 0x10441886
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_bit_3_of_word_at_offset_0x10(int param_1)

{
  **(byte **)(param_1 + 0x10) = **(byte **)(param_1 + 0x10) & 0xf7;
  return;
}

/* @k10d alloc_and_zero_16_bytes_104418b8 @ 0x104418b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_and_zero_16_bytes_104418b8(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_block_if_flagged_104418e0 @ 0x104418e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_block_if_flagged_104418e0(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105a0d5c_new @ 0x10442712
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105a0d5c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0d5c (vtable 0x105a0d5c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105a0d5c; returns param_1
 * @end */

int cls_105a0d5c_new(cls_105a0d5c *param_1,int *param_2)

{
  int iVar1;
  
  if ((param_1 != (cls_105a0d5c *)0x0) ||
     (param_1 = (cls_105a0d5c *)heap_alloc((void *)0x28), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0d5c/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0d8c/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = param_2[1];
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[2];
    iVar1 = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = iVar1;
    *(int *)&((cls_1059e2e0 *)param_1)->field_0x1c = param_2[4];
    *(int *)&((cls_1059e2e0 *)param_1)->field_0x20 = param_2[5];
    *(int *)&((cls_1059e2e0 *)param_1)->field_0x24 = param_2[6];
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[7]);
    iVar1 = *(int *)(*param_2 + 8);
    (((vtbl_entry*)(iVar1))[3].fn)
              (*param_2 + 8 + (int)((vtbl_entry*)(iVar1))[3].adj,&((cls_1059e2e0 *)param_1)->field_0x8,
               param_2[8]);
  }
  return (int)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0d5c_delete @ 0x104427b0
 * name: verified (structural evidence: stores vtable 0x105a0d5c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0d5c (vtable 0x105a0d5c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0d5c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0d5c_delete(cls_105a0d5c *param_1,uint param_2)

{
  if (param_1 != (cls_105a0d5c *)0x0) {
    param_1->field_0x4 = 0x105a0d5c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a0d8c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_true_stub_104427f2 @ 0x104427f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 2
 *   of class cls_105a0d5c. No other code or side effects are present.
 * @end */

uint32_t return_true_stub_104427f2(void)

{
  return 1;
}

/* @k10d return_constant_one_104427f6 @ 0x104427f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_104427f6(void)

{
  return 1;
}

/* @k10d empty_stub_104427fa @ 0x104427fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_one_104427f6 0x104427f6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104427fa(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_three_flagged_actions @ 0x104427fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks three bit-pair conditions on object fields and calls a virtual method plus a
 *   specific handler for each matched pair.
 * summary:
 *   The function reads two 16-bit fields from an object at offsets 0x14 and 0x18. It tests
 *   three distinct combinations of bits in these fields. For each matching combination, it
 *   invokes virtual slot 2 of the object (via irq_source_slot_dispatch) and then calls one of
 *   three distinct handlers (set_field_at_offset_0x18_to_six,
 *   set_field_at_offset_0x18_to_10, or set_field_at_offset_0x18_to_0xc). The return value
 *   is the result of the last virtual call made, or 0 if no conditions matched.
 * @end */

uint32_t dispatch_three_flagged_actions(cls_105a0d5c *param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  uVar1 = *(ushort *)param_1->field_0x18;
  uVar2 = *(ushort *)param_1->field_0x14;
  if (((uVar2 & 0x1000) != 0) && ((uVar1 & 8) != 0)) {
    uVar3 = irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,0x490000);
    set_field_at_offset_0x18_to_six((int)(param_1));
  }
  if (((uVar2 & 0x800) != 0) && ((uVar1 & 4) != 0)) {
    uVar3 = irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,0x490001);
    set_field_at_offset_0x18_to_10((int)(param_1));
  }
  if (((uVar2 & 0x400) != 0) && ((uVar1 & 2) != 0)) {
    uVar3 = irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,0x490002);
    set_field_at_offset_0x18_to_0xc((int)(param_1));
  }
  return uVar3;
}

/* @k10d set_field_at_offset_0x18_to_six @ 0x10442a78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_field_at_offset_0x18_to_six(int param_1)

{
  **(uint16_t **)(param_1 + 0x18) = 6;
  return;
}

/* @k10d set_field_at_offset_0x18_to_0xc @ 0x10442a9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_field_at_offset_0x18_to_0xc(int param_1)

{
  **(uint16_t **)(param_1 + 0x18) = 0xc;
  return;
}

/* @k10d set_field_at_offset_0x18_to_10 @ 0x10442abc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_field_at_offset_0x18_to_10(int param_1)

{
  **(uint16_t **)(param_1 + 0x18) = 10;
  return;
}

/* @k10d alloc_and_zero_struct_10442b44 @ 0x10442b44
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x24-byte structure on the heap (or uses a provided pointer) and zeroes all
 *   nine 32-bit fields.
 * summary:
 *   Takes an optional pointer in r4; if NULL, calls heap_alloc for 0x24 bytes. If
 *   allocation succeeds (or a valid pointer was passed), it writes zero to the first nine
 *   words of the structure. The caller is a virtual method slot, suggesting this is a
 *   constructor or initialization routine for a 36-byte object. No camera-specific
 *   registers or subsystems are touched.
 * @end */

void alloc_and_zero_struct_10442b44(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_10442b80 @ 0x10442b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_10442b80(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105a13c8_new @ 0x1044411c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a13c8; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a13c8 (vtable 0x105a13c8, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a13c8; returns param_1
 * @end */

cls_1059e2e0 * cls_105a13c8_new(cls_105a13c8 *param_1)

{
  if ((param_1 != (cls_105a13c8 *)0x0) ||
     (param_1 = (cls_105a13c8 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a13c8/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a13f0/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a13c8_delete @ 0x1044415c
 * name: verified (structural evidence: stores vtable 0x105a13c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a13c8 (vtable 0x105a13c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a13c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a13c8_delete(cls_105a13c8 *param_1,uint param_2)

{
  if (param_1 != (cls_105a13c8 *)0x0) {
    param_1->field_0x4 = 0x105a13c8/*ROM*/;
    ((uint32_t *)&((param_1->field_0x8)))[0] = 0x105a13f0/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_true_constant_104448fa @ 0x104448fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_true_constant_104448fa(void)

{
  return 1;
}

/* @k10d call_subroutine_and_return_one_104448fe @ 0x104448fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes zero_struct_array_fields with the given pointer and returns 1.
 * summary:
 *   This is a thin wrapper that forwards its single argument to zero_struct_array_fields
 *   and unconditionally returns 1. It is virtual slot 3 of cls_105a1648. No other side
 *   effects or state changes are visible in the pseudocode.
 * @end */

/* WARNING: Struct "cls_105a1648": ignoring overlapping field "field_0x10" */

uint32_t call_subroutine_and_return_one_104448fe(cls_105a1648 *param_1)

{
  zero_struct_array_fields(param_1);
  return 1;
}

/* @k10d empty_stub_10444908 @ 0x10444908
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_subroutine_and_return_one_104448fe 0x104448fe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10444908(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105a1648_new @ 0x1044490a
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105a1648; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1648 (vtable 0x105a1648, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105a1648; returns param_1
 * @end */

/* WARNING: Struct "cls_105a1648": ignoring overlapping field "field_0x10" */

int cls_105a1648_new(cls_105a1648 *param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  
  if ((param_1 != (cls_105a1648 *)0x0) ||
     (param_1 = (cls_105a1648 *)heap_alloc((void *)0x38), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a1648/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a1670/*ROM*/;
    iVar1 = 0;
    ((cls_1059e2e0 *)param_1)->field_0x34 = 0;
    ((cls_1059e2e0 *)param_1)->field_0x35 = 0;
    iVar2 = 3;
    do {
      *(uint8_t *)((int)&((cls_1059e2e0 *)param_1)->field4_0x14 + iVar1) = 0;
      (&((cls_1059e2e0 *)param_1)->field_0x24)[iVar1] = 0;
      *(uint8_t *)((int)&((cls_1059e2e0 *)param_1)->field4_0x14 + iVar1 + 1) = 0;
      (&((cls_1059e2e0 *)param_1)->field_0x25)[iVar1] = 0;
      *(uint8_t *)((int)&((cls_1059e2e0 *)param_1)->field4_0x14 + iVar1 + 2) = 0;
      (&((cls_1059e2e0 *)param_1)->field_0x26)[iVar1] = 0;
      *(uint8_t *)((int)&((cls_1059e2e0 *)param_1)->field4_0x14 + iVar1 + 3) = 0;
      (&((cls_1059e2e0 *)param_1)->field_0x27)[iVar1] = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 4;
    } while (-1 < iVar2);
    pvVar3 = (void *)service_registry_get_instance();
    uVar4 = service_registry_lookup(pvVar3,0xb0);
    ((cls_1059e2e0 *)param_1)->field3_0x10 = uVar4;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),0xb1);
  }
  return (int)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a1648_delete @ 0x104449a8
 * name: verified (structural evidence: stores vtable 0x105a1648 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1648 (vtable 0x105a1648): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1648 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105a1648": ignoring overlapping field "field_0x10" */

void cls_105a1648_delete(cls_105a1648 *param_1,uint param_2)

{
  if (param_1 != (cls_105a1648 *)0x0) {
    param_1->field_0x4 = 0x105a1648/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a1670/*ROM*/);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d build_message_from_param2 @ 0x104449ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Populates a message buffer at param_1 with fields derived from param_2 via lookup
 *   tables.
 * summary:
 *   Initializes a header at param_1+0x14 with 0x00 and 0x28. Calls seven helper functions
 *   on param_2, using their return values as indices into two lookup tables (DAT_105a1448
 *   and DAT_105a0c78) to fill bytes at offsets 0x16 through 0x1c. Sets a byte at 0x1d to 4
 *   and zeros the remaining bytes up to 0x23. Finally calls transmit_bytes_with_retry with
 *   the buffer and a pointer to the header.
 * @end */

void build_message_from_param2(int param_1,void *param_2)

{
  byte bVar2;
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x14) = 0;
  *(uint8_t *)(param_1 + 0x15) = 0x28;
  bVar2 = read_byte_at_offset_seven(param_2);
  *(uint8_t *)(param_1 + 0x16) = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_six(param_2);
  *(uint8_t *)(param_1 + 0x17) = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_5(param_2);
  *(uint8_t *)(param_1 + 0x18) = DAT_105a1448[bVar2];
  iVar1 = compute_checksum_byte(param_2);
  *(uint8_t *)(param_1 + 0x19) = DAT_105a1448[iVar1];
  bVar2 = read_byte_at_offset_three(param_2);
  *(uint8_t *)(param_1 + 0x1a) = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_two(param_2);
  *(uint8_t *)(param_1 + 0x1b) = DAT_105a1448[bVar2];
  iVar1 = read_first_word_1045c66c(param_2);
  *(uint8_t *)(param_1 + 0x1c) = DAT_105a0c78[iVar1];
  *(uint8_t *)(param_1 + 0x1d) = 4;
  *(uint8_t *)(param_1 + 0x1e) = 0;
  *(uint8_t *)(param_1 + 0x1f) = 0;
  *(uint8_t *)(param_1 + 0x20) = 0;
  *(uint8_t *)(param_1 + 0x21) = 0;
  *(uint8_t *)(param_1 + 0x22) = 0;
  *(uint8_t *)(param_1 + 0x23) = 0;
  transmit_bytes_with_retry(param_1,(uint8_t *)(param_1 + 0x14));
  return;
}

/* @k10d apply_param_table_to_target @ 0x10444ab8
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Validates a parameter block and, if a flag is clear, writes six table-indexed values
 *   into a target object.
 * summary:
 *   Calls read_eeprom_bytes_via_bitbang on param_1 and param_1+0x24 to validate/prepare the
 *   block. If the result is non-zero and bit 4 of the byte at param_1+0x25 is clear, it
 *   reads six 1-byte indices from param_1+0x26..0x2c, looks them up in the byte table at
 *   DAT_105a1548, and passes the resulting values (one with a +2000 offset, one with a 0
 *   second arg) to six small setter-like callees
 *   (store_clamped_byte_at_offset_7/638/62a/5ca/5b6/5b2) that all take param_2 as their
 *   first argument. If the flag bit is set, it returns 0. The specific camera subsystem is
 *   not identifiable from the callees.
 * @end */

int apply_param_table_to_target(int param_1,uint16_t *param_2)

{
  int iVar1;
  
  iVar1 = read_eeprom_bytes_via_bitbang((int)(param_1),(uint8_t *)(param_1 + 0x24));
  if (iVar1 != 0) {
    if ((*(byte *)(param_1 + 0x25) & 0x10) == 0) {
      calendar_date_set_second(param_2,(uint)DAT_105a1548[*(byte *)(param_1 + 0x26)]);
      calendar_date_set_minute(param_2,(uint)DAT_105a1548[*(byte *)(param_1 + 0x27)]);
      calendar_date_set_hour(param_2,(uint)DAT_105a1548[*(byte *)(param_1 + 0x28)]);
      calendar_date_set_day(param_2,DAT_105a1548[*(byte *)(param_1 + 0x2a)],0);
      calendar_date_set_month(param_2,(uint)DAT_105a1548[*(byte *)(param_1 + 0x2b)]);
      calendar_date_set_year(param_2,DAT_105a1548[*(byte *)(param_1 + 0x2c)] + 2000);
    }
    else {
      iVar1 = 0;
    }
  }
  return iVar1;
}

/* @k10d call_two_helpers_on_field_10444b5e @ 0x10444b5e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using the value stored at offset 0x10 of the object passed
 *   in param_1.
 * summary:
 *   Reads the 32-bit value at param_1 + 0x10 and passes it as the first argument to
 *   initialize_struct_defaults_1043fc40. It then passes the same value plus param_2 to
 *   set_object_field_and_pointer. No other side effects or global accesses are visible in
 *   this function.
 * @end */

void call_two_helpers_on_field_10444b5e(int param_1,uint32_t param_2)

{
  serial_dev2_reset_regs((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_clock_div((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),param_2);
  return;
}

/* @k10d call_helper_on_field_0x10_10444b86 @ 0x10444b86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x10 of the object pointed to by param_1 to
 *   initialize_struct_defaults_1043fc40.
 * summary:
 *   A one-line wrapper that dereferences param_1 + 0x10 and forwards that value as the sole
 *   argument to initialize_struct_defaults_1043fc40. No other side effects or state changes
 *   are visible in this function. The role of initialize_struct_defaults_1043fc40 is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */

void call_helper_on_field_0x10_10444b86(int param_1)

{
  serial_dev2_reset_regs((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  return;
}

/* @k10d transmit_bytes_with_retry @ 0x10444b98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of bytes to a channel object with polling and up to 16 retries per
 *   byte.
 * summary:
 *   The function initializes a channel object (param_1) via several setup calls, then
 *   checks a status flag (check_two_conditions_on_field). If the channel is not ready, it
 *   attempts to transmit bytes from param_2 using a write (dev2_send), trigger
 *   (serdev_clear_ready), and poll (dev2_ready) pattern. It retries each byte up to 16
 *   times (0x10) if the status check (serdev_status_err) fails. On total failure, it
 *   performs cleanup and returns 1; otherwise, it stores the first two bytes of param_2
 *   into the object at offsets 0x34 and 0x35 and returns 0.
 * @end */

int transmit_bytes_with_retry(int param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  volatile int iStack_c;
  
  iVar3 = 0;
  call_two_helpers_on_field_10444b5e(param_1,0x1b);
  serial_dev2_clear_ctrl_bit7((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_enable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),100);
  serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  iStack_c = 0;
  do {
    iStack_c = iStack_c + 1;
  } while (iStack_c < 0x14);
  iVar1 = check_two_conditions_on_field(param_1);
  if (iVar1 == 0) {
    iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    while (iVar1 == 0) {
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    }
    iVar1 = serdev_status_err(param_1);
    if (iVar1 == 0) {
      serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0xe0);
      serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      while (iVar1 == 0) {
        iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      }
      iVar1 = serdev_status_err(param_1);
      if (iVar1 == 0) {
        iVar1 = 0;
        iVar3 = 1;
        do {
          serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),param_2[iVar1]);
          serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          while (iVar2 == 0) {
            iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
          }
          iVar2 = serdev_status_err(param_1);
          if (iVar2 != 0) {
            iVar3 = 0;
            break;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < 0x10);
      }
    }
    if (iVar3 == 1) {
      serial_dev2_clear_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      while (iVar1 != 0) {
        iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      }
    }
  }
  serial_dev2_disable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  call_helper_on_field_0x10_10444b86(param_1);
  *(uint8_t *)(param_1 + 0x34) = *param_2;
  *(uint8_t *)(param_1 + 0x35) = param_2[1];
  return iVar3;
}

/* @k10d read_eeprom_bytes_via_bitbang @ 0x10444d1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads 16 bytes from an EEPROM-like device using bit-banged SPI-like transactions and
 *   stores them in param_2.
 * summary:
 *   The function initializes a device handle (param_1 + 0x10) with a series of setup calls,
 *   then enters a loop to read 16 bytes (0x10) into the buffer pointed to by param_2. It
 *   uses helper functions (serdev_clear_ready, dev2_ready, dev2_recv) to perform the bit-
 *   banged read operations, checking for data readiness and handling potential retries. The
 *   final two bytes of the buffer are copied to offsets 0x34 and 0x35 of the object. The
 *   return value indicates success (0) or failure (1).
 * @end */

/* WARNING: Instruction at (ram,0x10444da2) overlaps instruction at (ram,0x10444da0)
    */

uint32_t read_eeprom_bytes_via_bitbang(int param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  volatile int iStack_c;
  
  uVar4 = 0;
  call_two_helpers_on_field_10444b5e(param_1,0x1b);
  serial_dev2_clear_ctrl_bit7((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_enable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),100);
  serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  serial_dev2_set_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  iStack_c = 0;
  do {
    iStack_c = iStack_c + 1;
  } while (iStack_c < 0x14);
  iVar1 = check_two_conditions_on_field(param_1);
  if (iVar1 == 0) {
    iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    while (iVar1 == 0) {
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    }
    iVar1 = serdev_status_err(param_1);
    if (iVar1 == 0) {
      serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0xe0);
      serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      while (iVar1 == 0) {
        iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
      }
      iVar1 = serdev_status_err(param_1);
      if (iVar1 == 0) {
        serial_dev2_send((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0x65);
        serial_dev2_set_ctrl_bit5((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        while (iVar1 == 0) {
          iVar1 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        }
        serial_dev2_set_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
        iVar1 = serdev_status_err(param_1);
        if (iVar1 == 0) {
          iVar1 = 0;
          uVar4 = 1;
          do {
            serial_dev2_clear_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            while (iVar2 == 0) {
              iVar2 = serial_dev2_ready((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            }
            iVar2 = serial_dev2_is_ctrl_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            if (iVar2 != 0) goto code_r0x10444ec6;
            uVar3 = dev2_recv(*(uint32_t *)(param_1 + 0x10));
            param_2[iVar1] = uVar3;
            if (iVar1 == 0xe) {
              serial_dev2_clear_ctrl_bit3((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < 0x10);
        }
        else {
code_r0x10444ec6:
          uVar4 = 0;
        }
      }
    }
    serial_dev2_clear_ctrl_bit4((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    while (iVar1 != 0) {
      iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
    }
  }
  serial_dev2_disable_bus((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  call_helper_on_field_0x10_10444b86(param_1);
  *(uint8_t *)(param_1 + 0x34) = *param_2;
  *(uint8_t *)(param_1 + 0x35) = param_2[1];
  return uVar4;
}

/* @k10d zero_struct_array_fields @ 0x10444f1a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears two 4-byte fields at offsets 0x14 and 0x24 in each of three consecutive 4-byte-
 *   aligned elements of a struct array.
 * summary:
 *   The function iterates three times, zeroing bytes at param_1+0x14..0x17 and
 *   param_1+0x24..0x27 for each element, advancing the base pointer by 4 bytes each
 *   iteration. It has no callees and performs only direct memory writes to the structure
 *   pointed to by param_1. The caller is a virtual method slot 3 of class cls_105a1648, but
 *   the specific camera subsystem role cannot be determined from the pseudocode alone.
 * @end */

void zero_struct_array_fields(void *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 3;
  do {
    *(uint8_t *)((int)param_1 + iVar1 + 0x14) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x24) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x25) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x16) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x26) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x17) = 0;
    *(uint8_t *)((int)param_1 + iVar1 + 0x27) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar2);
  return;
}

/* @k10d serdev_status_err @ 0x10444f50
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_device_idle_state)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 1 if three status queries on the object at offset 0x10 all return zero, else 0.
 * summary:
 *   The function takes a pointer in param_1 and reads the pointer at offset 0x10. It calls
 *   test_bit7_of_offset_0x1c, check_flag_bit5_at_offset_0x20, and check_flag_at_offset_0x20
 *   sequentially with that value. If all three return 0, it returns 1; otherwise it returns
 *   0. The specific meaning of the status bits is not determinable from the pseudocode
 *   alone.
 * @end */

uint32_t serdev_status_err(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = serial_dev2_is_ctrl_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  uVar2 = 1;
  if (((iVar1 == 0) && (iVar1 = serial_dev2_is_status_bit5_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10))), iVar1 == 0)) &&
     (iVar1 = serial_dev2_is_status_bit4_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10))), iVar1 == 0)) {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d check_two_conditions_on_field @ 0x10444f92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 1 if the first callee fails and the second callee succeeds on the object's
 *   field at offset 0x10.
 * summary:
 *   Reads the pointer at offset 0x10 of the input object. Calls
 *   check_flag_bit7_at_offset_0x20 with that value; if it returns 0, calls
 *   check_flag_bit5_at_offset_0x20 with the same value. Returns 1 only if the first call
 *   returns 0 and the second returns non-zero, otherwise returns 0.
 * @end */

uint32_t check_two_conditions_on_field(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = serial_dev2_is_status_bit7_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)));
  uVar2 = 0;
  if ((iVar1 == 0) && (iVar1 = serial_dev2_is_status_bit5_set((SerialDev2Driver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10))), iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

