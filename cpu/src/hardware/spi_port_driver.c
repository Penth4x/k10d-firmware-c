/* Target #91 Phase A: SpiPortDriver (cls_105a0b0c) verbatim consolidation (30 -> 1).
 * 0x1044035e..0x10440700 from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"

/* @k10d return_one_stub_1044035e @ 0x1044035e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t return_one_stub_1044035e(void)

{
  return 1;
}

/* @k10d return_one_stub_10440362 @ 0x10440362
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t return_one_stub_10440362(void)

{
  return 1;
}

/* @k10d empty_stub_10440366 @ 0x10440366
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_one_stub_10440362 0x10440362)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10440366(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105a0b0c_new @ 0x10440368
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105a0b0c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0b0c (vtable 0x105a0b0c, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105a0b0c; returns param_1
 * @end */
void * cls_105a0b0c_new(cls_105a0b0c *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if ((param_1 != (cls_105a0b0c *)0x0) ||
     (param_1 = (cls_105a0b0c *)heap_alloc((void *)0x34), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a0b0c/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a0b3c/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = *param_2;
    ((cls_1059e2e0 *)param_1)->field4_0x14 = param_2[1];
    uVar1 = param_2[2];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field5_0x18 = uVar1;
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x1c = param_2[3];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x20 = param_2[4];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x24 = param_2[5];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x28 = param_2[6];
    *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x2c = param_2[8];
    *(uint16_t *)&((cls_1059e2e0 *)param_1)->field27_0x30 = 0;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[7]);
    iVar2 = *(int *)(*(int *)&((cls_1059e2e0 *)param_1)->field_0x1c + 8);
    (((vtbl_entry*)(iVar2))[3].fn)
              (*(int *)&((cls_1059e2e0 *)param_1)->field_0x1c + 8 + (int)((vtbl_entry*)(iVar2))[3].adj,
               &((cls_1059e2e0 *)param_1)->field_0x8,
               *(uint32_t *)&((cls_1059e2e0 *)param_1)->field_0x2c);
  }
  return (void *)(cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a0b0c_delete @ 0x1044041e
 * name: verified (structural evidence: stores vtable 0x105a0b0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0b0c (vtable 0x105a0b0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0b0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cls_105a0b0c_delete(cls_105a0b0c *param_1,uint param_2)

{
  if (param_1 != (cls_105a0b0c *)0x0) {
    param_1->field_0x4 = 0x105a0b0c/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a0b3c/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_virtual_slot_two_then_helper_10440460 @ 0x10440460
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object at param_1+8, then calls a helper with param_1,
 *   returning the virtual call's result.
 * summary:
 *   The function takes a single pointer argument. It first calls irq_source_slot_dispatch
 *   with param_1 + 8, which is a verified virtual method slot 2 of class cls_1059e408. It
 *   then calls clear_bit_10_of_word_at_offset_0x20 with the original param_1. The return
 *   value is the result of the virtual call. The specific camera subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */
uint32_t call_virtual_slot_two_then_helper_10440460(cls_105a0b0c *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  clear_bit_10_of_word_at_offset_0x20((uint32_t)param_1);
  return uVar1;
}

/* @k10d write_three_words_to_param @ 0x1044047e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes three fixed 16-bit values (0x0204, 0x0088, 0x0000) to consecutive offsets in a
 *   memory block pointed to by param_1.
 * summary:
 *   The function performs three direct memory writes to the address provided in param_1:
 *   0x0204 at offset 0x20, 0x0088 at offset 0x28, and 0x0000 at offset 0x30. The target
 *   address is not hardcoded in the function body, so the specific hardware block (e.g.,
 *   SPI, GPIO, or SDRAM) cannot be determined from this code alone. No callees are present.
 * @end */
void write_three_words_to_param(void *hw_ctrl)

{
  uint16_t *reg16;
  uint8_t *reg8;

  reg16 = *(uint16_t **)((int)hw_ctrl + 0x20);
  *reg16 = 0x204;

  reg8 = *(uint8_t **)((int)hw_ctrl + 0x28);
  *reg8 = 0x88;

  *(uint16_t *)((int)hw_ctrl + 0x30) = 0;
  return;
}

/* @k10d update_status_word_bits_10440498 @ 0x10440498
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a value to an object field and sets specific bits in two dereferenced
 *   status/control words.
 * summary:
 *   The function stores param_2 into the object at offset 0x30. It then modifies two 16-bit
 *   values pointed to by pointers at offsets 0x20 and 0x28, setting bits 0x200, 1, and
 *   0x80, and copying specific bit ranges from param_2 into the target words. No callees
 *   are invoked.
 * @end */
void update_status_word_bits_10440498(void *spi_desc, int mode)

{
  *(ushort *)((int)spi_desc + 0x30) = (ushort)mode;

  /* keep bit 2, force bit 9 (0x200) in the status word */
  **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) & 4 | 0x200;

  /* copy bits 13-15 from mode into the status word */
  **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) | (ushort)mode & 0xe000;

  /* set bit 0 unless mode is exactly 0xa000 */
  if (mode != 0xa000) {
    **(ushort **)((int)spi_desc + 0x20) = **(ushort **)((int)spi_desc + 0x20) | 1;
  }

  /* copy bits 0-3 from mode into the status byte */
  **(byte **)((int)spi_desc + 0x28) = **(byte **)((int)spi_desc + 0x28) | (byte)mode & 0xf;

  /* force bit 7 (0x80) in the status byte */
  **(byte **)((int)spi_desc + 0x28) = **(byte **)((int)spi_desc + 0x28) | 0x80;
}

/* @k10d spi_write_byte @ 0x104404f0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_byte_to_channel_data_register)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a single byte to the data register at offset 0x24 of a channel control block.
 * summary:
 *   The function takes a pointer to a channel structure and a byte value, then stores the
 *   byte at offset 0x24 of that structure. Callers include ch2_buffer_xfer and
 *   cpucom_spi_xfer, which use this to write bytes to serial channel data ports (0x5c004023
 *   and 0x5c004043 respectively). The offset 0x24 corresponds to the data register in the
 *   channel's MMIO mapping.
 * @end */
void spi_write_byte(void *param_1,uint8_t param_2)

{
  **(uint8_t **)((int)param_1 + 0x24) = param_2;
  return;
}

/* @k10d spi_read_byte @ 0x104404f8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_spi_rx_byte)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the received byte from the SPI data register at offset 0x24 of the companion chip
 *   interface.
 * summary:
 *   The function takes a base pointer (param_1) and returns the byte stored at offset 0x24.
 *   It is called by verified SPI transfer functions (cpucom_spi_xfer, ch2_buffer_xfer) that
 *   manage command/response exchanges with the companion chip over the 0x5c004040 SPI-like
 *   block. The offset 0x24 corresponds to the data register used for receiving bytes from
 *   the companion DSP/chip.
 * @end */
uint8_t spi_read_byte(void *param_1)

{
  return **(uint8_t **)((int)param_1 + 0x24);
}

/* @k10d clear_bit_10_of_word_at_offset_0x20 @ 0x10440536
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void clear_bit_10_of_word_at_offset_0x20(int param_1)

{
  **(ushort **)(param_1 + 0x20) = **(ushort **)(param_1 + 0x20) & 0xf7ff;
  return;
}

/* @k10d check_status_bit_0x800 @ 0x10440548
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 0x800 is set in the status word at offset 0x20 of the provided
 *   object.
 * summary:
 *   The function dereferences the pointer at offset 0x20 of param_1 to access a 16-bit
 *   status word. It performs a bitwise AND with 0x800 to test a specific flag. The result
 *   is returned as a boolean. No other side effects or callees are present.
 * @end */
bool check_status_bit_0x800(int param_1)

{
  return (**(ushort **)(param_1 + 0x20) & 0x800) != 0;
}

/* @k10d gpio_dsp_ack_check @ 0x1044055c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_bit_10_of_word_at_offset_0x20)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 10 is set in the 16-bit word at offset 0x20 of the given structure.
 * summary:
 *   The function dereferences the pointer param_1, adds offset 0x20, and reads a 16-bit
 *   value. It then checks if bit 10 (mask 0x400) is set in that value. No other side
 *   effects or callees are present. The specific meaning of the bit or the structure is not
 *   determinable from the code alone.
 * @end */
bool gpio_dsp_ack_check(void *param_1)

{
  return (**(ushort **)((int)param_1 + 0x20) & 0x400) != 0;
}

/* @k10d spi_start_xfer @ 0x10440570
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_status_bit_8)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 9 and sets bit 8 of the 16-bit status word at offset 0x20 of the passed
 *   structure.
 * summary:
 *   The function takes a pointer to a structure and modifies the 16-bit value at offset
 *   0x20. It first clears bit 9 (mask 0xfdff) and then sets bit 8 (mask 0x100). Given the
 *   callers (cpucom_spi_xfer, ch2_buffer_xfer), this likely manipulates a control/status
 *   register for the SPI or serial channel, but the specific register role is not
 *   explicitly defined in the pseudocode.
 * @end */
void spi_start_xfer(void *param_1)

{
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) & 0xfdff;
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) | 0x100;
  return;
}

/* @k10d set_bit_9_in_word_at_offset_0x20 @ 0x1044058e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit_9_in_word_at_offset_0x20(void *param_1)

{
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) & 0xfeff;
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) | 0x200;
  return;
}

/* @k10d set_bit3_of_word_at_offset_0x20 @ 0x104405ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit3_of_word_at_offset_0x20(void *ctrl, int op)
{
  ushort *reg_ptr;

  /* 16-bit register address stored at ctrl+0x20 */
  reg_ptr = *(ushort **)((int)ctrl + 0x20);
  if (op == 0x20) {
    *reg_ptr &= 0xFFF7; /* clear bit 3 */
  }
  else {
    *reg_ptr |= 0x8;    /* set bit 3 */
  }
}

/* @k10d set_bit0_at_offset_0x20 @ 0x104405de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit0_at_offset_0x20(void *param_1)

{
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) | 1;
  return;
}

/* @k10d clear_low_bit_at_offset_0x20 @ 0x104405ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void clear_low_bit_at_offset_0x20(void *dev)

{
  ushort *reg_ptr = *(ushort **)((int)dev + 0x20);
  *reg_ptr &= 0xfffe;
}

/* @k10d clear_bit_2_of_word_at_offset_0x20 @ 0x104405fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void clear_bit_2_of_word_at_offset_0x20(void *param_1)

{
  **(ushort **)((int)param_1 + 0x20) = **(ushort **)((int)param_1 + 0x20) & 0xfffb;
  return;
}

/* @k10d set_bit_2_in_word_at_offset_0x20 @ 0x1044060c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit_2_in_word_at_offset_0x20(void *obj)

{
  ushort *word_ptr = *(ushort **)((int)obj + 0x20);
  *word_ptr = *word_ptr | 4;
  return;
}

/* @k10d set_bit7_at_offset_0x28 @ 0x1044063e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit7_at_offset_0x28(void *param_1)

{
  **(byte **)((int)param_1 + 0x28) = **(byte **)((int)param_1 + 0x28) | 0x80;
  return;
}

/* @k10d call_subroutine_on_field_0x10 @ 0x10440670
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x10 of param_1 and passes it to
 *   clear_flag3_with_notify.
 * summary:
 *   This is a one-line wrapper that extracts a pointer from offset 0x10 of the input
 *   structure and forwards it to the callee clear_flag3_with_notify. No other operations,
 *   loops, or state changes are visible in the pseudocode. The specific role of
 *   clear_flag3_with_notify is unknown, so the camera subsystem cannot be determined.
 * @end */
void call_subroutine_on_field_0x10(void *subobj)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)subobj + 0x10)));
  return;
}

/* @k10d invoke_callback_at_offset_0x10 @ 0x10440682
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls the function pointer stored at offset 0x10 of the object passed in param_1.
 * summary:
 *   This is a one-line trampoline that dereferences the pointer at offset 0x10 of the input
 *   object and calls it with no arguments. The callee set_flag3_with_notify is not named,
 *   so the specific subsystem or behavior cannot be determined from the available
 *   information.
 * @end */
void invoke_callback_at_offset_0x10(void *subobj)

{
  void *callback = *(void **)((int)subobj + 0x10);
  gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)callback);
  return;
}

/* @k10d call_helper_on_field_16_10440694 @ 0x10440694
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 0x10 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   The function dereferences param_1, reads the 32-bit field at offset 0x10, and forwards
 *   it as the sole argument to set_bit_in_mmio_register. No other operations or side
 *   effects are visible in this function. The role of the field and the callee is unknown.
 * @end */
void call_helper_on_field_16_10440694(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_field_0x10_104406a6 @ 0x104406a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of param_1 to clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag_with_notify. No other operations, side effects, or state modifications are
 *   visible in the pseudocode. The role of clear_flag_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */
void call_helper_on_field_0x10_104406a6(int param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d invoke_object_method_at_offset_0x10_104406b8 @ 0x104406b8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x10 of param_1 and calls the function stored there.
 * summary:
 *   The function takes a single pointer argument, loads the pointer located at offset 0x10
 *   within that structure, and passes it as the sole argument to set_flag_with_notify. It
 *   acts as a thin wrapper or thunk around set_flag_with_notify, likely used to dispatch a
 *   specific operation on an object whose method table or function pointer is stored at
 *   that offset. No other side effects or state modifications are visible in the
 *   pseudocode.
 * @end */
void invoke_object_method_at_offset_0x10_104406b8(void *obj)

{
  void *field_0x10 = *(void **)((int)obj + 0x10);
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)field_0x10);
  return;
}

/* @k10d call_subroutine_on_field_16_104406ca @ 0x104406ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   test_flag_clear. It performs no other operations, so its role is entirely defined by
 *   the unknown callee. No camera-specific behavior is evident from this wrapper alone.
 * @end */
void call_subroutine_on_field_16_104406ca(int param_1)

{
  gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_16_104406dc @ 0x104406dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   test_flag_set. It performs no other operations, checks, or state modifications. The
 *   role of the helper and the object field is not determinable from the provided
 *   information.
 * @end */
void call_helper_on_field_16_104406dc(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}

/* @k10d call_helper_with_offset_0x10_104406ee @ 0x104406ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x10 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte field at offset 0x10 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_pointer_target. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */
void call_helper_with_offset_0x10_104406ee(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}

/* @k10d call_helper_on_offset_0x10 @ 0x10440700
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at offset 0x10 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag2_with_notify. It acts as a thin wrapper or thunk around the callee. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */
void call_helper_on_offset_0x10(void *sub_obj)

{
  void *target = *(void **)((int)sub_obj + 0x10);
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)target);
}

