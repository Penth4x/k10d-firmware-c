/* Target #105 Phase A: SerialDev2Driver (cls_105a0a84) verbatim consolidation (64 -> 1).
 * 0x1043fb06..0x10440ca5 (FR30 Serial Channel 2 / dev2 UART bus driver)
 * consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"

/* @k10d cls_105a0a84_new @ 0x1043fb06
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105a0a84; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0a84 (vtable 0x105a0a84, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105a0a84; returns param_1
 * @end */

int cls_105a0a84_new(cls_105a0a84 *param_1,uint32_t *param_2)

{
  int iVar2;
  
  if ((param_1 != (cls_105a0a84 *)0x0) ||
     (param_1 = (cls_105a0a84 *)heap_alloc((void *)0x44), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0a84/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0ab4/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    /* field5_0x18 holds a full 32-bit object pointer (read back below via *(int*)&field5_0x18
       and used for a vtable call). The decompiler split the single word store into two 16-bit
       halves (field5_0x18 high, field6_0x1a low); fcc's short field types then truncate it, so
       the pointer is written as a byte and corrupted. Store the whole word as the original does
       (stock writes a 32-bit W4 here). */
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = param_2[2];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x1c = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x20 = param_2[4];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x24 = param_2[5];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x28 = param_2[6];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x2c = param_2[7];
    ((cls_1059e2e0 *)param_1)->field27_0x30 = param_2[8];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x34 = param_2[9];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x38 = param_2[10];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x3c = param_2[0xc];
    *(uint8_t *)&((cls_1059e2e0 *)param_1)->field_0x40 = 0x1f;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[0xb]);
    iVar2 = *(int *)(*(int *)&((cls_1059e2e0 *)param_1)->field5_0x18 + 8);
    (((vtbl_entry*)(iVar2))[3].fn)
              (*(int *)&((cls_1059e2e0 *)param_1)->field5_0x18 + 8 + (int)((vtbl_entry*)(iVar2))[3].adj,
               &((cls_1059e2e0 *)param_1)->field_0x8,
               *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x3c);
  }
  return (int)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0a84_delete @ 0x1043fbdc
 * name: verified (structural evidence: stores vtable 0x105a0a84 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0a84 (vtable 0x105a0a84): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0a84 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0a84_delete(cls_105a0a84 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0a84 *)0x0) {
    param_1->field_0x4 = 0x105a0a84/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a0ab4/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_virtual_slot_two_and_two_helpers @ 0x1043fc1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object field, then calls two unnamed helpers with the same
 *   object pointer.
 * summary:
 *   The function takes an object pointer in param_1, reads the vtable entry at offset 8
 *   (virtual slot 2) via irq_source_slot_dispatch and stores the result. It then calls
 *   serdev_clear_ready and clear_high_bit_at_offset_0x1c, both passing the original object
 *   pointer. The return value is the result of the virtual call. Without names for the two
 *   helper functions, the specific subsystem role cannot be determined.
 * @end */

uint32_t call_virtual_slot_two_and_two_helpers(cls_105a0a84 *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  serdev_clear_ready((uint32_t)param_1);
  clear_high_bit_at_offset_0x1c((uint32_t)param_1);
  return uVar1;
}

/* @k10d initialize_struct_defaults_1043fc40 @ 0x1043fc40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of default values into a structure at offsets 0x1c through 0x40.
 * summary:
 *   The function takes a pointer to a data structure and initializes several fields with
 *   specific constants. It sets 16-bit fields at 0x28 to 0x3fff and 8-bit fields at 0x30,
 *   0x38, and 0x40 to 0x7f or 0x1f, while zeroing other fields. No callees are invoked, and
 *   the specific subsystem or meaning of these fields is not determinable from the code
 *   alone.
 * @end */

void initialize_struct_defaults_1043fc40(int param_1)

{
  **(uint8_t **)(param_1 + 0x1c) = 0;
  **(uint16_t **)(param_1 + 0x24) = 0;
  **(uint16_t **)(param_1 + 0x28) = 0x3fff;
  **(uint8_t **)(param_1 + 0x2c) = 0;
  **(uint8_t **)(param_1 + 0x30) = 0x7f;
  **(uint8_t **)(param_1 + 0x34) = 0;
  **(uint8_t **)(param_1 + 0x38) = 0x1f;
  *(uint8_t *)(param_1 + 0x40) = 0x1f;
  return;
}

/* @k10d set_object_field_and_pointer @ 0x1043fc7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two initializers on an object, then stores a masked 5-bit value in a field and a
 *   dereferenced pointer field.
 * summary:
 *   The function takes an object pointer (param_1) and a byte (param_2). It calls
 *   call_subobject_method_1043fff2 and call_subobject_at_offset_0x14_10440082 with the
 *   object pointer. It then writes the lower 5 bits of param_2 to offset 0x40 of the object
 *   and to the memory location pointed to by the pointer stored at offset 0x38. The callees
 *   are not named, so their specific roles are unknown.
 * @end */

void set_object_field_and_pointer(int param_1,byte param_2)

{
  call_subobject_method_1043fff2(param_1);
  call_subobject_at_offset_0x14_10440082(param_1);
  *(byte *)(param_1 + 0x40) = param_2 & 0x1f;
  **(byte **)(param_1 + 0x38) = param_2 & 0x1f;
  return;
}

/* @k10d clear_bit_3_at_offset_0x38 @ 0x1043fca4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 3 of the byte located at offset 0x38 in the structure pointed to by param_1.
 * summary:
 *   The function performs a read-modify-write operation on a single byte within a memory
 *   structure. It masks out bit 3 (value 0x20) using the constant 0xdf. No other side
 *   effects or callees are present.
 * @end */

void clear_bit_3_at_offset_0x38(int param_1)

{
  **(byte **)(param_1 + 0x38) = **(byte **)(param_1 + 0x38) & 0xdf;
  return;
}

/* @k10d set_bit5_in_object_field @ 0x1043fcb4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets bit 5 (0x20) of the byte at offset 0x38 in the object pointed to by param_1.
 * summary:
 *   The function performs a read-modify-write on a single byte located at offset 0x38
 *   within the structure passed in param_1. It ORs the value 0x20 into that byte,
 *   effectively setting bit 5. No other memory locations are accessed and no callees are
 *   invoked.
 * @end */

void set_bit5_in_object_field(int param_1)

{
  **(volatile byte **)(param_1 + 0x38) = **(volatile byte **)(param_1 + 0x38) | 0x20;
  return;
}

/* @k10d dev2_send @ 0x1043fcd4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_byte_at_offset_0x34)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to the memory location at offset 0x34 of the object pointed
 *   to by the first argument.
 * summary:
 *   The function performs a single 8-bit store to param_1 + 0x34 using param_2. No other
 *   memory accesses, calculations, or function calls are present. The role of the object
 *   and the specific meaning of the byte at offset 0x34 cannot be determined from the
 *   pseudocode alone.
 * @end */

void dev2_send(int param_1,uint8_t param_2)

{
  **(volatile uint8_t **)(param_1 + 0x34) = param_2;
  return;
}

/* @k10d serdev_clear_ready @ 0x1043fd14
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clear_bit0_of_byte_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 0 of the byte stored at offset 0x1c in the object pointed to by param_1.
 * summary:
 *   The function performs a single in-place bitwise AND with 0xfe on the byte located at
 *   param_1 + 0x1c, effectively clearing the least significant bit. It has no callees and
 *   no other side effects. The role of the object and the specific meaning of this bit are
 *   not determinable from the provided pseudocode and caller addresses alone.
 * @end */

void serdev_clear_ready(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) & 0xfe;
  return;
}

/* @k10d dev2_ready @ 0x1043fd24
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed test_bit0_of_ptr_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 0 of the byte pointed to by *(param_1 + 0x1c) is set.
 * summary:
 *   The function dereferences the pointer stored at offset 0x1c of the object passed in
 *   param_1 and tests bit 0 of the resulting byte. It has no callees and performs no
 *   writes. The prior note suggesting this is an EEPROM ready poll at 0x5c005000 is not
 *   supported by the pseudocode, which uses an indirect pointer rather than a fixed MMIO
 *   address.
 * @end */

bool dev2_ready(int param_1)

{
  return (**(volatile byte **)(param_1 + 0x1c) & 1) != 0;
}

/* @k10d clear_high_bit_at_offset_0x1c @ 0x1043fd66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_high_bit_at_offset_0x1c(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) & 0x7f;
  return;
}

/* @k10d test_bit7_of_offset_0x1c @ 0x1043fd78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool test_bit7_of_offset_0x1c(int param_1)

{
  return (**(byte **)(param_1 + 0x1c) & 0x80) != 0;
}

/* @k10d FUN_1043fd8a @ 0x1043fd8a
 * unit: 126_companion_spi_driver (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void FUN_1043fd8a(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) | 0x20;
  return;
}

/* @k10d set_bit4_in_object_field @ 0x1043fd98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit4_in_object_field(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) | 0x10;
  return;
}

/* @k10d clear_bit_at_offset_0x1c @ 0x1043fda6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears the second least significant bit of the byte at offset 0x1c in the object
 *   pointed to by param_1.
 * summary:
 *   The function performs a bitwise AND with 0xef on the byte located at param_1 + 0x1c.
 *   This operation specifically clears bit 1 (value 0x02) of that byte while leaving all
 *   other bits unchanged. No other memory locations are accessed and no functions are
 *   called.
 * @end */

void clear_bit_at_offset_0x1c(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) & 0xef;
  return;
}

/* @k10d set_bit3_in_object_field @ 0x1043fddc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit3_in_object_field(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) | 8;
  return;
}

/* @k10d FUN_1043fdea @ 0x1043fdea
 * unit: 126_companion_spi_driver (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void FUN_1043fdea(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) & 0xf7;
  return;
}

/* @k10d check_flag_bit7_at_offset_0x20 @ 0x1043fe3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_flag_bit7_at_offset_0x20(int param_1)

{
  return (**(byte **)(param_1 + 0x20) & 0x80) != 0;
}

/* @k10d check_flag_bit5_at_offset_0x20 @ 0x1043fe60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool check_flag_bit5_at_offset_0x20(int param_1)

{
  return (**(byte **)(param_1 + 0x20) & 0x20) != 0;
}

/* @k10d check_flag_at_offset_0x20 @ 0x1043fe72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 4 of the byte at offset 0x20 in the object pointed to by param_1 is
 *   set.
 * summary:
 *   The function performs a single memory read from param_1 + 0x20 and tests bit 4 (mask
 *   0x10). It has no callees and no side effects. The specific meaning of the flag is not
 *   determinable from the pseudocode alone.
 * @end */

bool check_flag_at_offset_0x20(int param_1)

{
  return (**(byte **)(param_1 + 0x20) & 0x10) != 0;
}

/* @k10d call_helper_on_field_0x10_1043ffe0 @ 0x1043ffe0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag3_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void call_helper_on_field_0x10_1043ffe0(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subobject_method_1043fff2 @ 0x1043fff2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single function on the object pointer stored at offset 0x10 of the given
 *   structure.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that pointer as the sole argument
 *   to set_flag3_with_notify. It acts as a thin wrapper or thunk around the callee. No
 *   other side effects, flags, or memory writes are visible in the pseudocode.
 * @end */

void call_subobject_method_1043fff2(int param_1)

{
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_with_offset_0x10_10440004 @ 0x10440004
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x10 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x10 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_mmio_register. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */

void call_helper_with_offset_0x10_10440004(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_at_offset_0x10 @ 0x10440016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from param_1+0x10 and passes it to clear_flag_with_notify.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x10 of the object pointed to by
 *   param_1 and forwards it as the sole argument to clear_flag_with_notify. No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   clear_flag_with_notify is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_at_offset_0x10(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subroutine_on_field_16_10440028 @ 0x10440028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x10 of the object in param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function dereferences the 4-byte value at param_1 + 0x10 and forwards it as the
 *   sole argument to set_flag_with_notify. No other operations, side effects, or state
 *   changes are visible in the pseudocode. The role of set_flag_with_notify is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_16_10440028(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_with_field_at_offset_0x10_1044003a @ 0x1044003a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+0x10 to set_bit_in_pointer_target and returns.
 * summary:
 *   A one-line wrapper that dereferences the field at offset 0x10 of the object pointed to
 *   by param_1 and forwards it as the sole argument to set_bit_in_pointer_target. No other
 *   side effects are visible in this function. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */

void call_helper_with_field_at_offset_0x10_1044003a(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_subroutine_on_field_16_1044004c @ 0x1044004c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag2_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void call_subroutine_on_field_16_1044004c(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_subroutine_on_field_16_1044005e @ 0x1044005e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   set_flag2_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void call_subroutine_on_field_16_1044005e(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_0x14_10440070 @ 0x10440070
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   clear_flag3_with_notify. It performs no other operations, checks, or state
 *   modifications. The role of the helper and the object field is not determinable from the
 *   provided information.
 * @end */

void call_helper_on_field_0x14_10440070(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_10440082 @ 0x10440082
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a function on the pointer stored at offset 0x14 of the object passed in
 *   param_1.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x14 and passes it as the sole
 *   argument to set_flag3_with_notify. It acts as a thin wrapper or accessor that forwards
 *   a sub-object reference to a callee. No other state is modified or inspected within this
 *   function.
 * @end */

void call_subobject_at_offset_0x14_10440082(int param_1)

{
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_helper_with_offset_0x14_10440094 @ 0x10440094
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x14 of the object pointed to by param_1 to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that 32-bit value as the sole
 *   argument to set_bit_in_mmio_register. It performs no other operations, has no visible
 *   side effects beyond the callee, and returns void. The role of the callee and the
 *   meaning of the offset are not determinable from the provided information.
 * @end */

void call_helper_with_offset_0x14_10440094(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_offset_0x14_104400a6 @ 0x104400a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at param_1+0x14 and passes it to clear_flag_with_notify.
 * summary:
 *   The function reads a pointer from offset 0x14 of the object pointed to by param_1 and
 *   forwards it as the sole argument to clear_flag_with_notify. No other operations, side
 *   effects, or state changes are visible in the pseudocode. The role of
 *   clear_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_on_offset_0x14_104400a6(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_104400b8 @ 0x104400b8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function reads a pointer from offset 0x14 of the object pointed to by param_1 and
 *   forwards it as the sole argument to set_flag_with_notify. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of
 *   set_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_104400b8(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_helper_with_offset_0x14_104400ca @ 0x104400ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x14 of param_1 to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that 32-bit value as the sole
 *   argument to set_bit_in_pointer_target. It performs no other operations and returns
 *   void. The role of the callee and the meaning of the offset are unknown.
 * @end */

void call_helper_with_offset_0x14_104400ca(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d call_subobject_at_offset_0x14_104400dc @ 0x104400dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   clear_flag2_with_notify.
 * summary:
 *   The function reads a pointer from the object at param_1 + 0x14 and invokes
 *   clear_flag2_with_notify with that pointer as its sole argument. No other operations or
 *   side effects are visible in the pseudocode. The role of clear_flag2_with_notify is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_104400dc(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_104400ee @ 0x104400ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag2_with_notify.
 * summary:
 *   The function extracts a sub-object pointer from the structure at param_1 + 0x14 and
 *   forwards it as the sole argument to set_flag2_with_notify. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of
 *   set_flag2_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_subobject_at_offset_0x14_104400ee(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d alloc_and_zero_struct_10440100 @ 0x10440100
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x34-byte heap block (or uses a provided pointer) and zeroes all 13 words.
 * summary:
 *   Takes an optional pointer; if NULL it calls heap_alloc(0x34). On success it writes zero
 *   to the first 13 uint32 slots of the block. The caller is virtual method slot 2 of
 *   cls_105a0adc, suggesting this is a constructor or reset routine for a 52-byte object,
 *   but the specific camera subsystem is not identifiable from the code alone.
 * @end */

void alloc_and_zero_struct_10440100(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x34), param_1 != (uint32_t *)0x0)) {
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
    param_1[0xc] = 0;
  }
  return;
}

/* @k10d free_if_heap_flag_set_1044014c @ 0x1044014c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_if_heap_flag_set_1044014c(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d invoke_object_method_at_offset_0x10_10440712 @ 0x10440712
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x10 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x10 to obtain a function pointer and invokes it
 *   with no arguments. The callee set_flag2_with_notify is not named, so the specific
 *   behavior is unknown. This is a simple trampoline or virtual-call wrapper.
 * @end */

void invoke_object_method_at_offset_0x10_10440712(void *sub_obj)

{
  /* flag-object pointer stored at sub_obj + 0x10 (struct type not yet recovered) */
  void *flag_obj = *(void **)((int)sub_obj + 0x10);
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)flag_obj);
  return;
}

/* @k10d call_subobject_method_at_offset_0x14_10440724 @ 0x10440724
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_subobject_method_at_offset_0x14_10440724(void *subobj)

{
  // pointer member at offset 0x14 of the subobject, forwarded as the callee's 1st arg
  void *flag3_target = *(void **)((int)subobj + 0x14);
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)flag3_target);
  return;
}

/* @k10d call_subobject_method_at_offset_0x14_10440736 @ 0x10440736
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 0x14 of param_1 and passes it to
 *   set_flag3_with_notify.
 * summary:
 *   The function extracts a pointer from offset 0x14 of the input structure and passes it
 *   as the sole argument to set_flag3_with_notify. It acts as a thin wrapper or accessor
 *   that forwards a specific member of the object to another routine. No other side effects
 *   or state modifications are visible in the pseudocode.
 * @end */

void call_subobject_method_at_offset_0x14_10440736(void *subobject)

{
  void *spi_block = *(void **)((int)subobject + 0x14);
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)spi_block);
  return;
}

/* @k10d call_subroutine_on_field_0x14_10440748 @ 0x10440748
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x14 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x14, and forwards it as
 *   the sole argument to set_bit_in_mmio_register. No other operations, side effects, or
 *   state modifications are visible in the pseudocode. The role of set_bit_in_mmio_register
 *   is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_subroutine_on_field_0x14_10440748(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_object_field_1044075a @ 0x1044075a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the given object to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations, so its behavior is entirely
 *   delegated to the callee. The role of the field at offset 0x14 and the callee are
 *   unknown.
 * @end */

void call_helper_on_object_field_1044075a(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subobject_at_offset_0x14_1044076c @ 0x1044076c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 0x14 of the input object and passes it to a single-
 *   argument helper.
 * summary:
 *   The function reads the pointer stored at param_1 + 0x14 and forwards it as the sole
 *   argument to set_flag_with_notify. No other state is read or modified. The role of the
 *   sub-object and the callee is unknown, so the behavior is described mechanically.
 * @end */

void call_subobject_at_offset_0x14_1044076c(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_object_method_at_offset_0x14 @ 0x1044077e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_object_method_at_offset_0x14(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subroutine_on_object_field @ 0x10440790
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single callee using the pointer stored at offset 0x14 of the object passed in
 *   param_1.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   test_flag_set. It performs no other operations, so it acts as a thin wrapper around
 *   that one call. The role of test_flag_set is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */

bool call_subroutine_on_object_field(int param_1)

{
  return gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
}

/* @k10d call_helper_with_offset_0x14_104407a2 @ 0x104407a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x14 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte field at offset 0x14 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_pointer_target. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */

void call_helper_with_offset_0x14_104407a2(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}

/* @k10d invoke_object_method_at_offset_0x14 @ 0x104407b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x14 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x14 to obtain a function pointer and invokes it
 *   with no arguments. It acts as a thin wrapper or thunk around the callee at 0x10439938.
 *   The specific role of the object or the callee is not determinable from the provided
 *   pseudocode and unknown callee name.
 * @end */

void invoke_object_method_at_offset_0x14(void *parent)

{
  /* extract the sub-object pointer stored at parent+0x14 and dispatch clear_flag2 on it */
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)parent + 0x14)));
}

/* @k10d call_subobject_at_offset_0x14_104407c6 @ 0x104407c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of the object in param_1 and passes it to
 *   set_flag2_with_notify.
 * summary:
 *   The function performs a single indirect call. It loads the pointer stored at param_1 +
 *   0x14 and passes it as the sole argument to the callee set_flag2_with_notify. No other
 *   operations, side effects, or state modifications are visible in the pseudocode.
 * @end */

void call_subobject_at_offset_0x14_104407c6(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}

/* @k10d call_subroutine_on_field_0x18_104407d8 @ 0x104407d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x18 of the input object and passes it to a single
 *   callee.
 * summary:
 *   The function takes a single object pointer, loads the pointer stored at offset 0x18,
 *   and passes that value as the sole argument to clear_flag3_with_notify. It performs no
 *   other operations and returns void. The role of the callee and the object layout are not
 *   known from the provided information.
 * @end */

void call_subroutine_on_field_0x18_104407d8(void *obj)

{
  void *target = *(void **)((int)obj + 0x18);
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)target);
  return;
}

/* @k10d call_helper_on_field_0x18_104407ea @ 0x104407ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at offset 0x18 of param_1 to set_flag3_with_notify.
 * summary:
 *   This function dereferences param_1 at offset 0x18 and passes the resulting pointer as
 *   the sole argument to set_flag3_with_notify. It acts as a thin wrapper or thunk that
 *   forwards a specific member of a structure to a callee. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

void call_helper_on_field_0x18_104407ea(void *obj)

{
  void *spi_block = *(void **)((int)obj + 0x18);
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)spi_block);
  return;
}

/* @k10d call_helper_on_field_0x18_104407fc @ 0x104407fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset 0x18,
 *   and forwards it as the sole argument to set_bit_in_mmio_register. No other side effects
 *   or state changes are visible in this function. The role of set_bit_in_mmio_register is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_104407fc(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_0x18_1044080e @ 0x1044080e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations and returns void. The role of
 *   clear_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_1044080e(void *obj)

{
  void *field_0x18 = *(void **)((int)obj + 0x18);
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)field_0x18);
  return;
}

/* @k10d invoke_object_method_at_offset_0x18_10440820 @ 0x10440820
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void invoke_object_method_at_offset_0x18_10440820(void *param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x18)));
  return;
}

/* @k10d call_subroutine_on_field_0x18_10440832 @ 0x10440832
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to test_flag_clear.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   test_flag_clear. It performs no other operations, local variable manipulation, or
 *   return value handling. The role of the object and the callee is not determinable from
 *   the provided pseudocode and unknown callee name.
 * @end */

void call_subroutine_on_field_0x18_10440832(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_10440844 @ 0x10440844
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

void call_helper_on_field_0x18_10440844(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d call_helper_on_field_0x18_10440856 @ 0x10440856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   set_bit_in_pointer_target.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x18, and forwards it as
 *   the sole argument to set_bit_in_pointer_target. No other operations, side effects, or
 *   state changes are visible in the pseudocode. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_10440856(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_0x18_10440868 @ 0x10440868
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to
 *   clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x18_10440868(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}

/* @k10d invoke_object_method_at_offset_0x18_1044087a @ 0x1044087a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x18 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as an argument to
 *   set_flag2_with_notify. It acts as a thin wrapper or thunk around set_flag2_with_notify,
 *   specifically targeting a field at offset 0x18 of the input structure. No other side
 *   effects or register manipulations are visible.
 * @end */

void invoke_object_method_at_offset_0x18_1044087a(void *obj)

{
    void *flag_obj = *(void **)((int)obj + 0x18);
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)flag_obj);
}

/* @k10d alloc_and_zero_struct_1044088c @ 0x1044088c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1044088c(uint32_t *param_1)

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

/* @k10d free_heap_block_if_flagged_104408c8 @ 0x104408c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_block_if_flagged_104408c8(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_true_stub_10440c9c @ 0x10440c9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that unconditionally returns 1. It is virtual method
 *   slot 2 of class cls_105a0b94, which derives from cls_1059e2e0. No side effects, memory
 *   accesses, or callees are present.
 * @end */

uint32_t return_true_stub_10440c9c(void)

{
  return 1;
}

/* @k10d return_constant_one_10440ca0 @ 0x10440ca0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10440ca0(void)

{
  return 1;
}

/* @k10d empty_stub_10440ca4 @ 0x10440ca4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_one_10440ca0 0x10440ca0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10440ca4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

