/* Target #106 Phase A: SerialChB94Driver (cls_105a0b94) verbatim consolidation (47 -> 1).
 * 0x10440ca6..0x10441684 (FR30 Serial/SPI channel driver) consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"

/* @k10d cls_105a0b94_new @ 0x10440ca6
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105a0b94; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0b94 (vtable 0x105a0b94, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105a0b94; returns param_1
 * @end */

/* WARNING: Struct "cls_105a0b94": ignoring multiple overlapping fields */

int cls_105a0b94_new(cls_105a0b94 *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105a0b94 *)0x0) ||
     (param_1 = (cls_105a0b94 *)heap_alloc((void *)0x40), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0b94/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0bc4/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    uVar1 = param_2[2];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = uVar1;
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x1c = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x20 = param_2[4];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x24 = param_2[5];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x28 = param_2[6];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x2c = param_2[7];
    ((cls_1059e2e0 *)param_1)->field27_0x30 = param_2[8];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x34 = param_2[9];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x38 = param_2[10];
    *(uint16_t *)&((cls_1059e2e0 *)param_1)->field_0x3c = 0;
    ((cls_1059e2e0 *)param_1)->field_0x3e = 0;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[0xb]);
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,*(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x34);
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,*(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x38);
  }
  return (int)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0b94_delete @ 0x10440d72
 * name: verified (structural evidence: stores vtable 0x105a0b94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0b94 (vtable 0x105a0b94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0b94 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105a0b94": ignoring multiple overlapping fields */

void cls_105a0b94_delete(cls_105a0b94 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0b94 *)0x0) {
    param_1->field_0x4 = 0x105a0b94/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0bc4/*ROM*/);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_object_state_flags @ 0x10440db4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks flag bits in an object field and conditionally invokes virtual method slot 2 and
 *   a helper function.
 * summary:
 *   The function reads a byte from offset 0x2c of the object pointed to by param_1. It
 *   tests specific bit patterns (bit 1, bits 5-7, bit 0, bit 3) to determine control flow.
 *   If bit 1 is set, it calls irq_source_slot_dispatch ((IrqSourceSlot *)(virtual slot 2)) with param_1+8. If
 *   bits 5-7 are also set, it calls clear_bit_2_of_flag_at_offset_0x24. If bit 0 and bit 3
 *   are set, it calls irq_source_slot_dispatch again. The return value is the result of the
 *   last virtual call or 0.
 * @end */

/* WARNING: Struct "cls_105a0b94": ignoring multiple overlapping fields */

uint32_t dispatch_object_state_flags(cls_105a0b94 *param_1,uint32_t param_2)

{
  byte bVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  bVar1 = *(byte *)param_1->field_0x2c;
  if (((bVar1 & 2) != 0) && (uVar2 = irq_source_slot_dispatch((IrqSourceSlot *)(&param_1->sub_1059e408),param_2), (bVar1 & 0xe0) != 0)) {
    clear_bit_2_of_flag_at_offset_0x24((int)(param_1));
  }
  if (((bVar1 & 1) != 0) && ((bVar1 & 8) != 0)) {
    uVar2 = irq_source_slot_dispatch((IrqSourceSlot *)(&param_1->sub_1059e408),param_2);
  }
  return uVar2;
}

/* @k10d init_struct_with_zeroed_fields @ 0x10440e42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void init_struct_with_zeroed_fields(int param_1)

{
  **(uint8_t **)(param_1 + 0x24) = 0;
  **(uint8_t **)(param_1 + 0x2c) = 0;
  *(uint8_t *)(param_1 + 0x3e) = **(uint8_t **)(param_1 + 0x28);
  **(uint8_t **)(param_1 + 0x30) = 0;
  **(uint8_t **)(param_1 + 0x20) = 0x30;
  *(uint16_t *)(param_1 + 0x3c) = 0;
  FUN_1044175a((int)(*(uint32_t *)(param_1 + 0x1c)));
  return;
}

/* @k10d FUN_10440eb0 @ 0x10440eb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_struct_with_zeroed_fields 0x10440e42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10440eb0(int param_1)

{
  **(byte **)(param_1 + 0x24) = **(byte **)(param_1 + 0x24) & 0xfd;
  return;
}

/* @k10d FUN_10440ec0 @ 0x10440ec0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_struct_with_zeroed_fields 0x10440e42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10440ec0(int param_1)

{
  **(byte **)(param_1 + 0x24) = **(byte **)(param_1 + 0x24) | 2;
  return;
}

/* @k10d FUN_10440f06 @ 0x10440f06
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_struct_with_zeroed_fields 0x10440e42)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_10440f06(int param_1)

{
  return **(uint8_t **)(param_1 + 0x28);
}

/* @k10d clear_bit_2_of_flag_at_offset_0x24 @ 0x10440f9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_bit_2_of_flag_at_offset_0x24(int param_1)

{
  **(byte **)(param_1 + 0x24) = **(byte **)(param_1 + 0x24) & 0xfb;
  return;
}

/* @k10d init_object_with_mode_dispatch @ 0x10440ffe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes object fields and dispatches to mode-specific helper functions based on
 *   param_2.
 * summary:
 *   Writes specific constants to offsets 0x24, 0x2c, 0x30, and 0x3e of the object pointed
 *   to by param_1. Calls a helper at 0x1044175a with the value at offset 0x1c. Stores
 *   param_2 at offset 0x3c. If param_2 is 1, sets offset 0x20 to 0xb8; otherwise,
 *   calculates a derived value and calls a sequence of helpers (0x10441824, 0x10441836,
 *   0x104417d4, 0x10441774) before setting offset 0x20 to 0xb0.
 * @end */

void init_object_with_mode_dispatch(int param_1,uint param_2)

{
  uint uVar1;
  
  **(uint8_t **)(param_1 + 0x24) = 0x10;
  **(uint8_t **)(param_1 + 0x2c) = 0;
  *(uint8_t *)(param_1 + 0x3e) = **(uint8_t **)(param_1 + 0x28);
  **(uint8_t **)(param_1 + 0x30) = 0;
  FUN_1044175a((int)(*(uint32_t *)(param_1 + 0x1c)));
  *(short *)(param_1 + 0x3c) = (short)param_2;
  if (param_2 == 1) {
    **(uint8_t **)(param_1 + 0x20) = 0xb8;
  }
  else {
    if (param_2 < 2) {
      uVar1 = 0;
    }
    else {
      uVar1 = param_2 - 2 & 0xffff;
    }
    if ((uVar1 & 1) == 0) {
      FUN_10441824(*(int *)(param_1 + 0x1c));
    }
    else {
      FUN_10441836((int)(*(uint32_t *)(param_1 + 0x1c)));
    }
    FUN_104417d4((int)(*(uint32_t *)(param_1 + 0x1c)), (uint16_t)(uVar1 >> 1));
    FUN_10441774((int)(*(uint32_t *)(param_1 + 0x1c)));
    **(uint8_t **)(param_1 + 0x20) = 0xb0;
  }
  return;
}

/* @k10d init_object_with_mode_and_flags @ 0x104410a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void init_object_with_mode_and_flags(int param_1,uint param_2,byte param_3,byte param_4,byte param_5)

{
  uint uVar1;
  
  **(uint8_t **)(param_1 + 0x24) = 0;
  **(uint8_t **)(param_1 + 0x2c) = 0;
  *(uint8_t *)(param_1 + 0x3e) = **(uint8_t **)(param_1 + 0x28);
  **(uint8_t **)(param_1 + 0x30) = 0;
  FUN_1044175a((int)(*(uint32_t *)(param_1 + 0x1c)));
  *(short *)(param_1 + 0x3c) = (short)param_2;
  if (param_2 < 2) {
    uVar1 = 0;
  }
  else {
    uVar1 = param_2 - 2 & 0xffff;
  }
  if ((uVar1 & 1) == 0) {
    FUN_10441824(*(int *)(param_1 + 0x1c));
  }
  else {
    FUN_10441836((int)(*(uint32_t *)(param_1 + 0x1c)));
  }
  FUN_104417d4((int)(*(uint32_t *)(param_1 + 0x1c)), (uint16_t)(uVar1 >> 1));
  FUN_10441774((int)(*(uint32_t *)(param_1 + 0x1c)));
  **(uint8_t **)(param_1 + 0x20) = 0x30;
  **(byte **)(param_1 + 0x24) = param_5 & 0xc0 | param_4 & 0x20 | param_3 & 0x10;
  return;
}

/* @k10d FUN_104411bc @ 0x104411bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_object_with_mode_and_flags 0x104410a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104411bc(int param_1)

{
  **(byte **)(param_1 + 0x2c) = **(byte **)(param_1 + 0x2c) & 0xfd;
  return;
}

/* @k10d FUN_104411cc @ 0x104411cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after init_object_with_mode_and_flags 0x104410a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104411cc(int param_1)

{
  **(byte **)(param_1 + 0x2c) = **(byte **)(param_1 + 0x2c) | 2;
  return;
}

/* @k10d call_helper_on_field_at_offset_16 @ 0x10441226
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at param_1+0x10 to clear_flag3_with_notify and returns.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x10 of the object pointed to by
 *   param_1 and passes it as the sole argument to clear_flag3_with_notify. No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   clear_flag3_with_notify is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_at_offset_16(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subroutine_on_field_16_10441238 @ 0x10441238
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of param_1 to set_flag3_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   set_flag3_with_notify. No other operations, loops, or side effects are visible. The
 *   role of set_flag3_with_notify is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_16_10441238(int param_1)

{
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subroutine_on_field_16_1044124a @ 0x1044124a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x10 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x10, and forwards it as
 *   the sole argument to set_bit_in_mmio_register. No other operations, side effects, or
 *   state changes are visible in the pseudocode. The role of set_bit_in_mmio_register is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_16_1044124a(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_16_1044125c @ 0x1044125c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations, checks, or state
 *   modifications. The role of the helper and the object field are unknown.
 * @end */

void call_helper_on_field_16_1044125c(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_16_1044126e @ 0x1044126e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes the resulting pointer as the sole
 *   argument to set_flag_with_notify. It performs no other operations, local variable
 *   manipulation, or return value handling. The specific role of the object field and the
 *   callee is unknown.
 * @end */

void call_helper_on_field_16_1044126e(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_0x10_10441280 @ 0x10441280
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object in param_1 to test_flag_clear.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   test_flag_clear. No other operations, loops, or side effects are visible. The role of
 *   test_flag_clear is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x10_10441280(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_16_10441292 @ 0x10441292
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   test_flag_set. It performs no other operations, checks, or state modifications. The
 *   role of the helper and the object field are unknown.
 * @end */

void call_helper_on_field_16_10441292(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_with_field_at_offset_0x10_104412a4 @ 0x104412a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts the 32-bit value at offset 0x10 of the object pointed to by param_1 and passes
 *   it to set_bit_in_pointer_target.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset 0x10,
 *   and forwards it as the sole argument to set_bit_in_pointer_target. No other side
 *   effects, loops, or state changes are visible. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */

void call_helper_with_field_at_offset_0x10_104412a4(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_16_104412b6 @ 0x104412b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of the callee and the meaning of the field at
 *   offset 0x10 are unknown.
 * @end */

void call_helper_on_field_16_104412b6(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_16_104412c8 @ 0x104412c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   set_flag2_with_notify. It performs no other operations, checks, or state modifications.
 *   The role of the helper and the object field are unknown.
 * @end */

void call_helper_on_field_16_104412c8(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_104412da @ 0x104412da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_subobject_at_offset_0x14_104412da(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_104412ec @ 0x104412ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of param_1 to set_flag3_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x14 to obtain a pointer and forwards it as the
 *   sole argument to set_flag3_with_notify. No other operations, side effects, or state
 *   modifications are visible in the pseudocode. The role of set_flag3_with_notify is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_104412ec(int param_1)

{
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subroutine_on_field_0x14_104412fe @ 0x104412fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x14 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   The function dereferences param_1, reads the 32-bit field at offset 0x14, and passes it
 *   as the sole argument to the callee set_bit_in_mmio_register. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of the callee
 *   and the specific field are unknown.
 * @end */

void call_subroutine_on_field_0x14_104412fe(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d call_subroutine_on_field_0x14_10441310 @ 0x10441310
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of the object in param_1 and passes it to
 *   clear_flag_with_notify.
 * summary:
 *   The function takes a single object pointer, reads the pointer stored at offset 0x14,
 *   and forwards it as the sole argument to the callee clear_flag_with_notify. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the meaning of the 0x14 field are not provided, so the specific
 *   subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_0x14_10441310(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_10441322 @ 0x10441322
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function reads a pointer from the object at param_1 + 0x14 and forwards it as the
 *   sole argument to set_flag_with_notify. No other operations, side effects, or state
 *   changes are visible in the pseudocode. The role of set_flag_with_notify is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_10441322(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_10441334 @ 0x10441334
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_subobject_at_offset_0x14_10441334(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_helper_on_field_0x14_10441346 @ 0x10441346
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the object in param_1 to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   test_flag_set. No other operations, loops, or side effects are visible. The role of the
 *   callee and the object field are unknown.
 * @end */

void call_helper_on_field_0x14_10441346(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_helper_with_offset_0x14_10441358 @ 0x10441358
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at param_1+0x14 and passes it as the sole argument to
 *   set_bit_in_pointer_target.
 * summary:
 *   A one-line wrapper that dereferences the field at offset 0x14 of the object pointed to
 *   by param_1 and forwards it to the callee set_bit_in_pointer_target. No other side
 *   effects, flags, or globals are touched. The role of the callee and the field is
 *   unknown, so no camera-subsystem term is applied.
 * @end */

void call_helper_with_offset_0x14_10441358(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_object_field_1044136a @ 0x1044136a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void call_helper_on_object_field_1044136a(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_1044137c @ 0x1044137c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag2_with_notify.
 * summary:
 *   The function loads the value at param_1 + 0x14, treating it as a pointer, and forwards
 *   it as the sole argument to set_flag2_with_notify. It performs no other operations and
 *   returns void. The role of set_flag2_with_notify is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_1044137c(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d release_object_at_offset_0x18_1044138e @ 0x1044138e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x18 of the given object.
 * summary:
 *   Dereferences the pointer at param_1 + 0x18 and passes it to clear_flag3_with_notify.
 *   The callee's role is unknown, so the operation is described mechanically as invoking a
 *   function on a sub-object pointer. No other side effects are visible.
 * @end */

void release_object_at_offset_0x18_1044138e(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_subroutine_on_field_0x18_104413a0 @ 0x104413a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   set_flag3_with_notify. It performs no other operations, so its role is entirely defined
 *   by the unknown callee. The meaning of the 0x18 field and the callee's behavior are not
 *   established.
 * @end */

void call_subroutine_on_field_0x18_104413a0(int param_1)

{
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_with_offset_0x18_104413b2 @ 0x104413b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at param_1+0x18 and passes it as the sole argument to
 *   set_bit_in_mmio_register.
 * summary:
 *   This is a one-line wrapper that dereferences a field at offset 0x18 of the object
 *   pointed to by param_1 and forwards it to the callee set_bit_in_mmio_register. No other
 *   side effects, loops, or state changes are visible. The role of the callee and the
 *   meaning of the 0x18 field are unknown, so no camera-subsystem term is applied.
 * @end */

void call_helper_with_offset_0x18_104413b2(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_0x18_104413c4 @ 0x104413c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x18 of the object in param_1 and passes it to
 *   clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a pointer and forwards it as the
 *   sole argument to clear_flag_with_notify. No other operations, side effects, or flags
 *   are visible in the pseudocode. The role of clear_flag_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_104413c4(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_104413d6 @ 0x104413d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x18 of the object in param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function takes a single object pointer, loads the pointer stored at offset 0x18,
 *   and forwards it as the sole argument to set_flag_with_notify. No other operations,
 *   flags, or side effects are visible in the pseudocode. The role of set_flag_with_notify
 *   is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_104413d6(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_104413e8 @ 0x104413e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   test_flag_clear. It performs no other operations, loops, or state modifications. The
 *   role of the helper and the object field is not determinable from the provided
 *   information.
 * @end */

void call_helper_on_field_0x18_104413e8(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_104413fa @ 0x104413fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to test_flag_set.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   test_flag_set. No other operations, side effects, or state changes are visible in the
 *   pseudocode. The role of test_flag_set is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void call_helper_on_field_0x18_104413fa(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_with_field_0x18 @ 0x1044140c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to a single
 *   callee.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x18, and forwards it as
 *   the sole argument to set_bit_in_pointer_target. No other operations, side effects, or
 *   state changes are visible in the pseudocode. The role of the callee and the object
 *   layout are unknown.
 * @end */

void call_helper_with_field_0x18(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_0x18_1044141e @ 0x1044141e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_1044141e(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_subroutine_on_field_0x18_10441430 @ 0x10441430
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to set_flag2_with_notify and
 *   returns.
 * summary:
 *   The function dereferences param_1 + 0x18 and forwards that value as the sole argument
 *   to set_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of set_flag2_with_notify is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_0x18_10441430(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d initialize_48_byte_struct @ 0x10441442
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Zero-initializes a 48-byte structure, allocating it from the heap if the input pointer
 *   is null.
 * summary:
 *   The function accepts a pointer to a 48-byte object. If the pointer is null, it
 *   allocates 0x30 bytes using heap_alloc. It then sets all 12 32-bit words of the
 *   structure to zero. It is called as virtual method slot 2 of class cls_105a0bec.
 * @end */

void initialize_48_byte_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x30), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1044148a @ 0x1044148a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_if_flag_set_1044148a(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_constant_one_1044167c @ 0x1044167c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1044167c(void)

{
  return 1;
}

/* @k10d return_constant_one_10441680 @ 0x10441680
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10441680(void)

{
  return 1;
}

/* @k10d empty_stub_10441684 @ 0x10441684
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_one_10441680 0x10441680)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10441684(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

