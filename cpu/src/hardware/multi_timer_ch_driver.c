/* Target #107 Phase A: MultiTimerChDriver (cls_105a09fc) verbatim consolidation (39 -> 1).
 * 0x1043ea20..0x1043fb05 (FR30 multi-channel timer/PWM driver) consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "multi_timer_irq_mux.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"
#include "rtos_mutex.h"

/* @k10d cls_105a09fc_new @ 0x1043ea20
 * name: verified (structural evidence: heap_alloc(0x60) when NULL; stores vtable 0x105a09fc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a09fc (vtable 0x105a09fc, 0x60 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x60) when NULL; stores vtable 0x105a09fc; returns param_1
 * @end */

void * cls_105a09fc_new(cls_105a09fc *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if ((param_1 != (cls_105a09fc *)0x0) ||
     (param_1 = (cls_105a09fc *)heap_alloc((void *)0x60), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a09fc/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0a2c/*ROM*/;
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
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x3c = param_2[0xb];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x40 = param_2[0xc];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x44 = param_2[0xd];
    iVar2 = param_2[0xe];
    *(int *)&((cls_1059e2e0 *)param_1)->field_0x48 = iVar2;
    ((cls_1059e2e0 *)param_1)->field52_0x4c = 0;
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x50 = 0;
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x54 = param_2[0xf];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x58 = param_2[0x12];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x5c = param_2[0x13];
    ((cls_1059e2e0 *)param_1)->field52_0x4c = iVar2 << 1;
    *(int *)&((cls_1059e2e0 *)param_1)->field_0x50 = iVar2 << 2;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[0x10]);
    iVar2 = *(int *)(*(int *)&((cls_1059e2e0 *)param_1)->field_0x5c + 8);
    (((vtbl_entry*)(iVar2))[3].fn)
              (*(int *)&((cls_1059e2e0 *)param_1)->field_0x5c + 8 + (int)((vtbl_entry*)(iVar2))[3].adj,
               &((cls_1059e2e0 *)param_1)->field_0x8,param_2[0x11]);
  }
  return (void *)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a09fc_delete @ 0x1043eb36
 * name: verified (structural evidence: stores vtable 0x105a09fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a09fc (vtable 0x105a09fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a09fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a09fc_delete(cls_105a09fc *param_1,uint param_2)

{
  if (param_1 != (cls_105a09fc *)0x0) {
    param_1->field_0x4 = 0x105a09fc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a0a2c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_1043eb78 @ 0x1043eb78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1043eb78(void)

{
  return 1;
}

/* @k10d dispatch_mode_handler_1043eb7c @ 0x1043eb7c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a setup routine then dispatches to one of three handlers based on a mode field at
 *   offset 0x54.
 * summary:
 *   The function first calls clear_gpio_pin_bits with the object pointer. It then reads an
 *   integer at offset 0x54 of the object and uses it as a switch index (0, 1, or 2) to call
 *   one of three distinct functions (set_bit24_in_6b000014, set_bit29_in_6b000014,
 *   set_bit26_in_6b000014), passing the pointer at offset 0x5c and the constant 1. The
 *   specific subsystem (e.g., exposure mode, flash mode) is not identifiable from the
 *   provided callees or brief.
 * @end */

uint32_t dispatch_mode_handler_1043eb7c(cls_105a09fc *param_1)

{
  int iVar1;
  
  clear_gpio_pin_bits(param_1);
  iVar1 = param_1->field_0x54;
  if (iVar1 == 0) {
    multi_timer_irq_mux_set_group0_mask((MultiTimerIrqMux *)(uintptr_t)param_1->field_0x5c, 1);
  }
  else if (iVar1 == 1) {
    multi_timer_irq_mux_set_group1_mask((MultiTimerIrqMux *)(uintptr_t)param_1->field_0x5c, 1);
  }
  else if (iVar1 == 2) {
    multi_timer_irq_mux_set_group2_mask((MultiTimerIrqMux *)(uintptr_t)param_1->field_0x5c, 1);
  }
  return 1;
}

/* @k10d empty_stub_1043ebd2 @ 0x1043ebd2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after dispatch_mode_handler_1043eb7c 0x1043eb7c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043ebd2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_two_helpers_with_offset @ 0x1043ebd4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper then invokes virtual slot 2 on an object at param_1+8.
 * summary:
 *   The function takes a single pointer argument, first calls
 *   clear_bit_5_of_word_at_offset_0x2c with no arguments, then calls irq_source_slot_dispatch
 *   (virtual method slot 2 of class cls_1059e408) passing param_1 + 8. No local state is
 *   modified and no return value is produced.
 * @end */

void call_two_helpers_with_offset(cls_105a09fc *param_1,uint32_t param_2)

{
  clear_bit_5_of_word_at_offset_0x2c((int)(param_1)/* B-3: stock r4 = param_1 */);
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d apply_range_swap_if_inverted @ 0x1043ebf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool apply_range_swap_if_inverted(void *param_1,uint32_t param_2,int param_3,int param_4)

{
  if (param_4 < param_3) {
    call_helper_with_0xc00(param_1, (uint32_t)param_2);
    write_word_at_offset_0x24(param_1,(short)param_3);
    write_word_at_offset_0x28(param_1,(short)param_4);
    call_helper_with_two_twos(param_1);
    call_helper_with_0xc000_args(param_1);
  }
  return param_4 < param_3;
}

/* @k10d clear_gpio_pin_bits @ 0x1043ec28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears specific bit fields in several 16/8-bit register words of a device structure
 *   based on a shift index.
 * summary:
 *   The function reads a shift index from param_1+0x50 and a value from param_1+0x48. It
 *   then performs a series of read-modify-write operations on fields at offsets 0x18, 0x1c,
 *   0x30, and 0x44, clearing bits determined by the shift index. It calls
 *   call_helper_on_field_0x58_1043ef36 and call_helper_on_field_0x58_1043ef48 before and
 *   after each write, likely to handle bus access or synchronization. The specific hardware
 *   role of the structure is not determinable from the pseudocode alone.
 * @end */

void clear_gpio_pin_bits(void *param_1)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  uint32_t uVar4;
  
  *(volatile ushort *)*(ushort **)((int)param_1 + 0x2c) = *(volatile ushort *)*(ushort **)((int)param_1 + 0x2c) & 0x100;
  uVar3 = *(uint *)((int)param_1 + 0x48);
  bVar1 = (byte)*(uint32_t *)((int)param_1 + 0x50);
  uVar2 = (ushort)(0xf << (bVar1 & 0xf));
  call_helper_on_field_0x58_1043ef36(param_1);
  *(volatile ushort *)*(ushort **)((int)param_1 + 0x18) =
       *(volatile ushort *)*(ushort **)((int)param_1 + 0x18) & (uVar2 ^ 0xffff) |
       (ushort)((uVar3 & 0xf) << (bVar1 & 0xf)) & uVar2;
  call_helper_on_field_0x58_1043ef48(param_1);
  uVar4 = *(uint32_t *)((int)param_1 + 0x48);
  call_helper_on_field_0x58_1043ef36(param_1);
  *(volatile ushort *)*(ushort **)((int)param_1 + 0x1c) =
       *(volatile ushort *)*(ushort **)((int)param_1 + 0x1c) & ((ushort)(0x1101 << ((byte)uVar4 & 0xf)) ^ 0xffff);
  call_helper_on_field_0x58_1043ef48(param_1);
  uVar4 = *(uint32_t *)((int)param_1 + 0x4c);
  call_helper_on_field_0x58_1043ef36(param_1);
  *(volatile byte *)*(byte **)((int)param_1 + 0x30) =
       *(volatile byte *)*(byte **)((int)param_1 + 0x30) & ((byte)(3 << ((byte)uVar4 & 0xf)) ^ 0xff);
  call_helper_on_field_0x58_1043ef48(param_1);
  uVar4 = *(uint32_t *)((int)param_1 + 0x48);
  call_helper_on_field_0x58_1043ef36(param_1);
  *(volatile ushort *)*(ushort **)((int)param_1 + 0x44) =
       *(volatile ushort *)*(ushort **)((int)param_1 + 0x44) & ((ushort)(0x100 << ((byte)uVar4 & 0xf)) ^ 0xffff);
  call_helper_on_field_0x58_1043ef48(param_1);
  return;
}

/* @k10d call_helper_with_zero_and_0x8000 @ 0x1043ecd6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards param_1 to update_flag_bits_in_word with second argument 0 and third argument
 *   0x8000.
 * summary:
 *   Single-statement wrapper that invokes update_flag_bits_in_word(param_1, 0, 0x8000) and
 *   returns. No local state, no side effects beyond the callee. The meaning of the 0x8000
 *   constant and the callee's role are not established from the provided information.
 * @end */

void call_helper_with_zero_and_0x8000(void *param_1)

{
  update_flag_bits_in_word(param_1,0,0x8000);
  return;
}

/* @k10d clear_flag_in_object_field_1043ece4 @ 0x1043ece4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears a specific bit in a 16-bit field of an object, sandwiched between two helper
 *   calls.
 * summary:
 *   The function reads a 32-bit value from offset 0x48 of the object pointed to by param_1.
 *   It calls call_helper_on_field_0x58_1043ef36, then clears a bit in the 16-bit value at
 *   offset 0x1c. The bit to clear is determined by the lower 4 bits of the value read from
 *   offset 0x48 (bit index 0-15). It then calls call_helper_on_field_0x58_1043ef48 and
 *   update_flag_bits_in_word with the object and two 0x8000 arguments. The specific
 *   subsystem is not identifiable from the available information.
 * @end */

void clear_flag_in_object_field_1043ece4(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)((int)param_1 + 0x48);
  call_helper_on_field_0x58_1043ef36(param_1);
  **(ushort **)((int)param_1 + 0x1c) =
       **(ushort **)((int)param_1 + 0x1c) & ((ushort)(0x1000 << ((byte)uVar1 & 0xf)) ^ 0xffff);
  call_helper_on_field_0x58_1043ef48(param_1);
  update_flag_bits_in_word(param_1,0x8000,0x8000);
  return;
}

/* @k10d call_single_helper_1043ed1e @ 0x1043ed1e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   This function is a one-line wrapper that calls call_helper_with_zero_and_0x8000 and
 *   returns immediately. No arguments are passed, and no local state is modified. The
 *   specific role of the callee is unknown, so the wrapper's behavior is purely mechanical
 *   delegation.
 * @end */

void call_single_helper_1043ed1e(uint32_t param_x0)

{
  call_helper_with_zero_and_0x8000((void *)param_x0);
  return;
}

/* @k10d call_helper_with_0xc000_args @ 0x1043ed26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1 and the constant 0xc000 twice.
 * summary:
 *   The function is a thin wrapper that forwards its first argument to
 *   update_flag_bits_in_word along with two identical 0xc000 constants. No other
 *   operations, globals, or side effects are visible in the pseudocode. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_0xc000_args(void *param_1)

{
  update_flag_bits_in_word(param_1,0xc000,0xc000);
  return;
}

/* @k10d write_word_at_offset_0x24 @ 0x1043ed36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_word_at_offset_0x24(void *param_1,uint16_t param_2)

{
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r5, r0; sth r0, @r1) on MMIO 0x5c00301e.
   * Ghidra simplified `(*reg & 0) | param_2` to a plain store, dropping both volatile
   * and the bus read. Preserve the read+write transaction. */
  volatile uint16_t *reg = *(volatile uint16_t **)((int)param_1 + 0x24);
  (void)*reg;
  *reg = param_2;
  return;
}

/* @k10d write_word_at_offset_0x28 @ 0x1043ed4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_word_at_offset_0x28(void *param_1,uint16_t param_2)

{
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r5, r0; sth r0, @r1) on MMIO 0x5c003020.
   * Ghidra simplified `(*reg & 0) | param_2` to a plain store, dropping both volatile
   * and the bus read. Preserve the read+write transaction. */
  volatile uint16_t *reg = *(volatile uint16_t **)((int)param_1 + 0x28);
  (void)*reg;
  *reg = param_2;
  return;
}

/* @k10d call_helper_with_zero_and_4096 @ 0x1043ed5e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the input pointer, 0, and 0x1000.
 * summary:
 *   The function takes one pointer argument and immediately forwards it to
 *   update_flag_bits_in_word along with the constants 0 and 0x1000 (4096). It performs no
 *   other operations and returns void. The role of the callee is unknown, so the subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_zero_and_4096(void *param_1)

{
  update_flag_bits_in_word(param_1,0,0x1000);
  return;
}

/* @k10d call_helper_with_two_size_args @ 0x1043ed6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the input pointer and two 0x1000 constants.
 * summary:
 *   The function takes one pointer argument and forwards it to update_flag_bits_in_word
 *   along with two identical 0x1000 (4096) constants. No other operations, loops, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_two_size_args(void *param_1)

{
  update_flag_bits_in_word(param_1,0x1000,0x1000);
  return;
}

/* @k10d call_helper_with_zero_and_two_1043ed7c @ 0x1043ed7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls update_flag_bits_in_word with param_1, 0, and 2 as arguments.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   update_flag_bits_in_word along with the constants 0 and 2. It has no other logic or
 *   side effects. The specific role of update_flag_bits_in_word is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_zero_and_two_1043ed7c(void *param_1)

{
  update_flag_bits_in_word(param_1,0,2);
  return;
}

/* @k10d call_helper_with_two_twos @ 0x1043ed88
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its single argument to update_flag_bits_in_word with two constant arguments of
 *   2.
 * summary:
 *   A one-line wrapper that calls update_flag_bits_in_word(param_1, 2, 2) and returns. No
 *   local state, no side effects beyond the callee. The role of update_flag_bits_in_word is
 *   unknown, so the subsystem cannot be inferred.
 * @end */

void call_helper_with_two_twos(void *param_1)

{
  update_flag_bits_in_word(param_1,2,2);
  return;
}

/* @k10d call_helper_with_flag_mask_1043ed94 @ 0x1043ed94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit mask (0x20 or 0) based on param_2 and passes it to a helper.
 * summary:
 *   The function sets a local ushort to 0x20, or to 0 if param_2 is zero. It then calls
 *   update_flag_bits_in_word with param_1, the selected mask, and the constant 0x20. The
 *   specific role of the mask and the helper is unknown.
 * @end */

void call_helper_with_flag_mask_1043ed94(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x20;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  update_flag_bits_in_word(param_1,uVar1,0x20);
  return;
}

/* @k10d clear_bit_5_of_word_at_offset_0x2c @ 0x1043eda8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_bit_5_of_word_at_offset_0x2c(int param_1)

{
  **(ushort **)(param_1 + 0x2c) = **(ushort **)(param_1 + 0x2c) & 0xffef;
  return;
}

/* @k10d call_helper_if_flag_set_1043ee1a @ 0x1043ee1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a helper function when a specific field in the passed structure is non-zero.
 * summary:
 *   The function checks if the integer at offset 0x10 of the object pointed to by param_1
 *   is non-zero. If the condition is met, it calls set_bit_in_mmio_register. Otherwise, it
 *   returns immediately without performing any action.
 * @end */

void call_helper_if_flag_set_1043ee1a(int param_1, uint32_t param_2)
{
  if (*(int *)(param_1 + 0x10) != 0) {
    gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x10))), (uint32_t)param_2);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee30 @ 0x1043ee30
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls set_bit_in_pointer_target if the integer at offset 0x10 of the object is non-
 *   zero.
 * summary:
 *   Checks the 4-byte field at param_1 + 0x10. If it is non-zero, invokes the single callee
 *   set_bit_in_pointer_target with no arguments. No other side effects are visible in the
 *   pseudocode.
 * @end */

void call_helper_if_flag_set_1043ee30(int param_1, uint32_t param_2)
{
  if (*(int *)(param_1 + 0x10) != 0) {
    gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x10))), (uint32_t)param_2);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee46 @ 0x1043ee46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function if a specific field in the passed structure is non-zero.
 * summary:
 *   Checks if the integer at offset 0x10 of the object pointed to by param_1 is non-zero.
 *   If it is, it calls set_bit_in_pointered_byte. The function returns void.
 * @end */

void call_helper_if_flag_set_1043ee46(int param_1, uint32_t param_2)
{
  if (*(int *)(param_1 + 0x10) != 0) {
    gpio_pin_driver_write_func((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x10))), (uint32_t)param_2);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee5c @ 0x1043ee5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_if_flag_set_1043ee5c(int param_1, uint32_t param_x1)
{
  if (*(int *)(param_1 + 0x14) != 0) {
    gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x14))), (uint32_t)param_x1);
  }
  return;
}

/* @k10d call_helper_if_offset_0x14_set @ 0x1043ee72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls set_bit_in_pointer_target only when the integer at param_1+0x14 is non-zero.
 * summary:
 *   Reads the 32-bit value at offset 0x14 of the object pointed to by param_1. If that
 *   value is non-zero, it invokes the single callee set_bit_in_pointer_target with no
 *   arguments. No other side effects or globals are touched. The caller is
 *   release_subobject_triplets.
 * @end */

void call_helper_if_offset_0x14_set(int param_1, uint32_t param_x1)
{
  if (*(int *)(param_1 + 0x14) != 0) {
    gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x14))), (uint32_t)param_x1);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee88 @ 0x1043ee88
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls set_bit_in_pointered_byte if the integer at offset 0x14 of the object is non-
 *   zero.
 * summary:
 *   Checks the 4-byte field at param_1 + 0x14. If it is non-zero, invokes the single callee
 *   set_bit_in_pointered_byte with no arguments. No other side effects are visible in the
 *   pseudocode.
 * @end */

void call_helper_if_flag_set_1043ee88(int param_1, uint32_t param_x1)
{
  if (*(int *)(param_1 + 0x14) != 0) {
    gpio_pin_driver_write_func((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x14))), (uint32_t)param_x1);
  }
  return;
}

/* @k10d call_helper_with_0xc00 @ 0x1043ee9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_flag_bits_in_word, appending a third constant
 *   0xc00.
 * summary:
 *   A thin wrapper that invokes update_flag_bits_in_word with param_1, param_2, and the
 *   fixed value 0xc00 (3072). No other logic, state, or side effects are visible in this
 *   function itself. The caller is apply_range_swap_if_inverted.
 * @end */

void call_helper_with_0xc00(void *param_1,ushort param_2)

{
  update_flag_bits_in_word(param_1,param_2,0xc00);
  return;
}

/* @k10d call_helper_with_192 @ 0x1043eeac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_flag_bits_in_word with a third constant argument
 *   of 0xc0.
 * summary:
 *   This function is a thin wrapper that calls update_flag_bits_in_word, passing param_1
 *   and param_2 unchanged and supplying the constant 0xc0 as the third parameter. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of update_flag_bits_in_word is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_192(void *param_1,ushort param_2)

{
  update_flag_bits_in_word(param_1,param_2,0xc0);
  return;
}

/* @k10d set_bitfield_in_word @ 0x1043eeb8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a 4-bit field within a 16-bit word at an offset determined by a byte in the
 *   object.
 * summary:
 *   Reads a nibble from offset 0x50 of the object to determine the bit position. Calls
 *   call_helper_on_field_0x58_1043ef36, then updates the 16-bit value at offset 0x18 by
 *   clearing the target 4-bit field and setting it to the lower 4 bits of param_2. Finally
 *   calls call_helper_on_field_0x58_1043ef48. The callees likely handle locking or
 *   synchronization around the modification.
 * @end */

void set_bitfield_in_word(void *param_1,uint param_2)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = (byte)*(uint32_t *)((int)param_1 + 0x50);
  uVar2 = (ushort)(0xf << (bVar1 & 0xf));
  call_helper_on_field_0x58_1043ef36(param_1);
  **(ushort **)((int)param_1 + 0x18) =
       **(ushort **)((int)param_1 + 0x18) & (uVar2 ^ 0xffff) |
       (ushort)((param_2 & 0xf) << (bVar1 & 0xf)) & uVar2;
  call_helper_on_field_0x58_1043ef48(param_1);
  return;
}

/* @k10d set_bit_in_byte_field @ 0x1043eef2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_bit_in_byte_field(void *param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = (byte)*(uint32_t *)((int)param_1 + 0x4c);
  bVar2 = (byte)(3 << (bVar1 & 0xf));
  call_helper_on_field_0x58_1043ef36(param_1);
  **(byte **)((int)param_1 + 0x30) =
       **(byte **)((int)param_1 + 0x30) & (bVar2 ^ 0xff) |
       (byte)((param_2 & 3) << (bVar1 & 0xf)) & bVar2;
  call_helper_on_field_0x58_1043ef48(param_1);
  return;
}

/* @k10d call_helper_with_constant_twelve @ 0x1043ef2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to update_flag_bits_in_word, appending the constant 0xc as a
 *   third parameter.
 * summary:
 *   A thin wrapper that takes a pointer and an unsigned short, then calls
 *   update_flag_bits_in_word with those values plus the literal 0xc. No other logic, state
 *   changes, or side effects are visible in this function itself.
 * @end */

void call_helper_with_constant_twelve(void *param_1,ushort param_2)

{
  update_flag_bits_in_word(param_1,param_2,0xc);
  return;
}

/* @k10d call_helper_on_field_0x58_1043ef36 @ 0x1043ef36
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x58 of param_1 and passes it to call_kernel_with_short_id.
 * summary:
 *   The function dereferences param_1 at offset 0x58 to obtain a 32-bit value and forwards
 *   it as the sole argument to call_kernel_with_short_id. No other operations, loops, or
 *   state modifications are visible. The role of call_kernel_with_short_id is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x58_1043ef36(void *param_1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(*(uint32_t **)((int)param_1 + 0x58)));
  return;
}

/* @k10d call_helper_on_field_0x58_1043ef48 @ 0x1043ef48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x58 of the object in param_1 and passes it to
 *   check_kernel_call_success_10459d88.
 * summary:
 *   The function dereferences param_1 at offset 0x58 to obtain a 32-bit value and forwards
 *   it as the sole argument to check_kernel_call_success_10459d88. It performs no other
 *   operations and returns void. The role of check_kernel_call_success_10459d88 is unknown,
 *   so the specific subsystem effect cannot be determined.
 * @end */

void call_helper_on_field_0x58_1043ef48(void *param_1)

{
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(*(uint32_t **)((int)param_1 + 0x58)));
  return;
}

/* @k10d update_flag_bits_in_word @ 0x1043ef5a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void update_flag_bits_in_word(void *param_1,ushort param_2,ushort param_3)

{
  **(ushort **)((int)param_1 + 0x2c) =
       **(ushort **)((int)param_1 + 0x2c) & ((param_3 | 0x10) ^ 0xffff) |
       (param_2 | 0x10) & (param_3 | 0x10);
  return;
}

/* @k10d alloc_and_zero_struct_1043ef7a @ 0x1043ef7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_and_zero_struct_1043ef7a(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x50), param_1 != (uint32_t *)0x0)) {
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
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
    param_1[0x13] = 0;
  }
  return;
}

/* @k10d free_heap_block_if_flagged_1043efe4 @ 0x1043efe4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_block_if_flagged_1043efe4(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_true_stub_1043fafc @ 0x1043fafc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105a0a84 that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */

uint32_t return_true_stub_1043fafc(void)

{
  return 1;
}

/* @k10d return_one_stub_1043fb00 @ 0x1043fb00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_one_stub_1043fb00(void)

{
  return 1;
}

/* @k10d empty_stub_1043fb04 @ 0x1043fb04
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_one_stub_1043fb00 0x1043fb00)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043fb04(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

