#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a2388_new @ 0x10451ff2
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a2388; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2388 (vtable 0x105a2388, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a2388; returns param_1
 * @end */

cls_1059e2e0 * cls_105a2388_new(cls_105a2388 *param_1)

{
  if ((param_1 != (cls_105a2388 *)0x0) ||
     (param_1 = (cls_105a2388 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a2388/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a23b8/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a2388_delete @ 0x10452032
 * name: verified (structural evidence: stores vtable 0x105a2388 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2388 (vtable 0x105a2388): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2388 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a2388_delete(cls_105a2388 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2388 *)0x0) {
    param_1->field_0x4 = 0x105a2388/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a23b8/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_10452074 @ 0x10452074
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10452074(void)

{
  return 1;
}

/* @k10d return_constant_one_10452078 @ 0x10452078
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10452078(void)

{
  return 1;
}

/* @k10d empty_stub_1045207c @ 0x1045207c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after return_constant_one_10452078 0x10452078)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1045207c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_1045207e @ 0x1045207e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 in param_1.
 * summary:
 *   This is a one-line wrapper that forwards param_1+8 to irq_source_slot_dispatch, which is
 *   verified as virtual method slot 2 of class cls_1059e408. It likely acts as a virtual
 *   method slot 4 of class cls_105a2388 (given its position between slot 3 at 0x10452078
 *   and the next function), delegating to a member object of type cls_1059e408. No other
 *   side effects or globals are touched.
 * @end */

void call_virtual_slot_two_on_member_1045207e(cls_105a2388 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d write_mmio_40128002 @ 0x1045208e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 10 bits of param_2 (masked with 0x301) to the MMIO address 0x40128002.
 * summary:
 *   The function stores a masked value from its second argument into the global
 *   DAT_40128002, which corresponds to the MMIO address 0x40128002. The mask 0x301
 *   preserves bits 0, 8, and 9. The first parameter is unused. No other side effects or
 *   kernel calls are observed.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_mmio_40128002(uint32_t param_1,ushort param_2)

{
  _DAT_40128002 = param_2 & 0x301;
  return;
}

/* @k10d read_mmio_word_masked_1045209e @ 0x1045209e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from MMIO address 0x40128002 and masks it with 0x301.
 * summary:
 *   The function performs a single 16-bit load from the global address 0x40128002 and
 *   applies a bitwise AND with the constant 0x301. It returns the resulting masked value.
 *   The specific hardware register or status field at 0x40128002 is not identified in the
 *   provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_word_masked_1045209e(uint32_t param_x0)

{
  return _DAT_40128002 & 0x301;
}

/* @k10d read_mmio_word_masked_104520b0 @ 0x104520b0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from MMIO address 0x40128004 and masks it with 0x301.
 * summary:
 *   The function performs a single 16-bit read from the global DAT_40128004 (address
 *   0x40128004) and returns the result ANDed with 0x301. It has no callees and no side
 *   effects. The specific role of the register at 0x40128004 is not determinable from the
 *   provided context, as it is not listed in the verified memory regions or neighboring
 *   function descriptions.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_word_masked_104520b0(uint32_t param_x0)

{
  return _DAT_40128004 & 0x301;
}

/* @k10d write_gpio_key_port @ 0x104520c2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 16-bit value to the byte-addressed GPIO/key port at 0x40060004.
 * summary:
 *   Stores param_2 & 0x301 into the global DAT_40128004, which maps to the GPIO/key port
 *   region (0x40060000..0x4006003f) described in the brief. The mask 0x301 selects bits 0,
 *   8, and 9 of the input. No kernel entry or other side effects are visible.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_gpio_key_port(uint32_t param_1,ushort param_2)

{
  _DAT_40128004 = param_2 & 0x301;
  return;
}

/* @k10d imgp_irq_enable_set @ 0x104520d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the masked image-processor interrupt enable bits to 0x40060030.
 * summary:
 *   Takes a 16-bit value, masks it with 0x2c (bits 2, 3, 5), and stores the result to the
 *   MMIO register at 0x40060030. This register is the image-processor interrupt enable
 *   mask, as confirmed by the neighbouring verified function imgp_irq_enable which reads
 *   the same address. The function has no callees and performs a single MMIO write.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_irq_enable_set(uint32_t param_1,ushort param_2)

{
  _DAT_40060030/*KEYPAD*/ = param_2 & 0x2c;
  return;
}

/* @k10d imgp_irq_enable @ 0x104520e0
 * name: verified (structural evidence: d313: register read)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read the image processor's interrupt enable mask 0x40060030.
 * summary:
 *   VERIFIED: d313: register read
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort imgp_irq_enable(uint32_t param_x0)

{
  return _DAT_40060030/*KEYPAD*/ & 0x2c;
}

/* @k10d imgp_irq_status @ 0x104520f0
 * name: verified (structural evidence: d313: register read; status is write-1-to-clear (0x10452100))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read the image processor's interrupt status 0x40060032 (bits 0x04/0x08/0x20 = engine
 *   B/C/A done).
 * summary:
 *   VERIFIED: d313: register read; status is write-1-to-clear (0x10452100)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort imgp_irq_status(uint32_t param_x0)

{
  return _DAT_40060032/*KEYPAD*/ & 0x2c;
}

/* @k10d imgp_irq_clear @ 0x10452100
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Clear image-processor interrupt status bits (write them back to 0x40060032).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_irq_clear(uint32_t param_1,ushort param_2)

{
  _DAT_40060032/*KEYPAD*/ = param_2 & 0x2c;
  return;
}

/* @k10d imgp_irq_mask_write @ 0x1045210e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_irq_mask_write(uint32_t param_1,ushort param_2)

{
  _DAT_4000c210 = param_2 & 0x9800;
  return;
}

/* @k10d read_gpio_key_port_bits_1045211e @ 0x1045211e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads the byte-addressed GPIO/key port and masks out bits 11 and 15.
 * summary:
 *   The function reads the 16-bit value at 0x4000c210 and returns it masked with 0x9800.
 *   This address is not listed in the project brief's verified memory regions, so its
 *   specific hardware role is unknown. It is located in the rtos_wrappers_and_heap module
 *   near image-processor interrupt handlers.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_gpio_key_port_bits_1045211e(uint32_t param_x0)

{
  return _DAT_4000c210 & 0x9800;
}

/* @k10d write_mmio_4000c310_masked @ 0x10452130
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 16 bits of param_2 masked with 0x9800 to the MMIO address 0x4000c310.
 * summary:
 *   The function takes a 16-bit parameter, applies a bitmask (0x9800), and stores the
 *   result to the global DAT_4000c310. The address 0x4000c310 is not listed in the Tier 1
 *   memory map, so its specific hardware role is unknown. It is located in the
 *   rtos_wrappers_and_heap module, but the operation is a direct MMIO write rather than a
 *   kernel call.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_mmio_4000c310_masked(uint32_t param_1,ushort param_2)

{
  _DAT_4000c310 = param_2 & 0x9800;
  return;
}

/* @k10d read_mmio_word_and_mask_10452140 @ 0x10452140
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from memory address 0x4000c310 and returns it masked with 0x9800.
 * summary:
 *   The function performs a single memory read from 0x4000c310 and applies a bitmask to
 *   extract bits 11, 12, and 15. The address 0x4000c310 is not listed in the verified
 *   memory regions of the project brief, so its specific hardware role is unknown. It is
 *   located in the rtos_wrappers_and_heap module near image processor interrupt handlers.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_word_and_mask_10452140(uint32_t param_x0)

{
  return _DAT_4000c310 & 0x9800;
}

/* @k10d write_masked_value_to_mmio_10452152 @ 0x10452152
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 16 bits of param_2 masked with 0x9800 to the MMIO address 0x4000c410.
 * summary:
 *   The function performs a single 16-bit store to the memory-mapped I/O location
 *   0x4000c410. It masks the input parameter param_2 with 0x9800 before writing,
 *   effectively preserving only bits 11, 12, and 15. No other side effects or kernel calls
 *   are observed.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10452152(uint32_t param_1,ushort param_2)

{
  _DAT_4000c410 = param_2 & 0x9800;
  return;
}

/* @k10d read_mmio_status_bits_10452162 @ 0x10452162
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit MMIO register and returns a masked subset of its bits.
 * summary:
 *   The function loads the value from global DAT_4000c410 and applies a bitmask of 0x9800
 *   (bits 11, 12, and 15). It returns the result as a 16-bit value. The specific role of
 *   DAT_4000c410 is not determinable from the provided context, and no camera-specific
 *   subsystem is clearly indicated by the code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_status_bits_10452162(uint32_t param_x0)

{
  return _DAT_4000c410 & 0x9800;
}

/* @k10d write_masked_value_to_dat_4000c510 @ 0x10452174
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Stores the lower 16 bits of param_2 masked with 0x9800 into global DAT_4000c510.
 * summary:
 *   The function performs a single store operation, writing (param_2 & 0x9800) to the
 *   global variable DAT_4000c510. It has no callees and no other side effects. The role of
 *   DAT_4000c510 is not determinable from the provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_4000c510(uint32_t param_1,ushort param_2)

{
  _DAT_4000c510 = param_2 & 0x9800;
  return;
}

/* @k10d read_status_bits_15_14_11_10_10452184 @ 0x10452184
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_status_bits_15_14_11_10_10452184(uint32_t param_x0)

{
  return _DAT_4000c510 & 0x9800;
}

/* @k10d read_mmio_word_masked_10452196 @ 0x10452196
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from memory address 0x4000c212 and returns it masked with 0x9800.
 * summary:
 *   The function performs a single memory load from 0x4000c212 and applies a bitwise AND
 *   with 0x9800. The address 0x4000c212 is not listed in the verified memory regions of the
 *   project brief, so its specific hardware role is unknown. No kernel calls or other
 *   functions are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_word_masked_10452196(uint32_t param_x0)

{
  return _DAT_4000c212 & 0x9800;
}

/* @k10d write_masked_value_to_dat_4000c212 @ 0x104521a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 16 bits of param_2 masked with 0x9800 to the global DAT_4000c212.
 * summary:
 *   The function takes a 16-bit parameter, applies a bitmask of 0x9800 (bits 11, 12, and
 *   15), and stores the result in the global variable DAT_4000c212. It has no callees and
 *   performs no other operations. The role of DAT_4000c212 is not determinable from the
 *   provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_4000c212(uint32_t param_1,ushort param_2)

{
  _DAT_4000c212 = param_2 & 0x9800;
  return;
}

/* @k10d read_status_bits_15_14_11_10_104521b8 @ 0x104521b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_status_bits_15_14_11_10_104521b8(uint32_t param_x0)

{
  return _DAT_4000c312 & 0x9800;
}

/* @k10d write_masked_value_to_dat_4000c312 @ 0x104521ca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Stores the lower 16 bits of param_2 masked with 0x9800 into the global DAT_4000c312.
 * summary:
 *   The function ignores param_1 and writes a masked subset of param_2 to the global
 *   variable DAT_4000c312. The mask 0x9800 isolates bits 11, 12, and 15 of the input. No
 *   kernel calls or other side effects are visible in the pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_4000c312(uint32_t param_1,ushort param_2)

{
  _DAT_4000c312 = param_2 & 0x9800;
  return;
}

/* @k10d read_mmio_word_and_mask_104521da @ 0x104521da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from MMIO address 0x4000c412 and returns it masked with 0x9800.
 * summary:
 *   The function performs a single memory-mapped I/O read from 0x4000c412 and applies a
 *   bitmask of 0x9800 to the result. It has no callees and no side effects other than the
 *   MMIO read. The specific hardware register at 0x4000c412 is not identified in the
 *   project brief, so its role cannot be determined.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_word_and_mask_104521da(uint32_t param_x0)

{
  return _DAT_4000c412 & 0x9800;
}

/* @k10d write_masked_value_to_mmio_104521ec @ 0x104521ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 16 bits of param_2 masked with 0x9800 to the MMIO address 0x4000c412.
 * summary:
 *   The function performs a single 16-bit store to the memory-mapped I/O location
 *   0x4000c412. It masks the input parameter param_2 with 0x9800 before writing,
 *   effectively isolating bits 11, 12, and 15. No other side effects or kernel calls are
 *   present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_104521ec(uint32_t param_1,ushort param_2)

{
  _DAT_4000c412 = param_2 & 0x9800;
  return;
}

/* @k10d read_status_bits_0x9800 @ 0x104521fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_status_bits_0x9800(uint32_t param_x0)

{
  return _DAT_4000c512 & 0x9800;
}

/* @k10d write_masked_value_to_dat_4000c512 @ 0x1045220e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 16 bits of param_2 masked with 0x9800 to the global DAT_4000c512.
 * summary:
 *   The function takes a 16-bit parameter, applies a bitmask of 0x9800 (bits 11, 12, and
 *   15), and stores the result in the global variable DAT_4000c512. It is part of the
 *   rtos_wrappers_and_heap module but does not perform any kernel entry or heap operation.
 *   The role of DAT_4000c512 is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_4000c512(uint32_t param_1,ushort param_2)

{
  _DAT_4000c512 = param_2 & 0x9800;
  return;
}

/* @k10d write_two_mmio_registers_1045221e @ 0x1045221e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two derived 16-bit values from param_2 to MMIO addresses 0x4000c610 and
 *   0x4000c618.
 * summary:
 *   The function extracts bit 10 of param_2 and stores it at 0x4000c610. It also extracts
 *   bits 0-2 of param_2, shifts them left by 8, and stores the result at 0x4000c618. No
 *   kernel calls or other functions are invoked. The specific hardware role of these
 *   registers is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_registers_1045221e(uint32_t param_1,ushort param_2)

{
  _DAT_4000c610 = param_2 & 0x400;
  _DAT_4000c618 = (param_2 & 5) << 8;
  return;
}

/* @k10d read_two_bit_status_field @ 0x10452240
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit memory locations.
 * summary:
 *   The function reads a 16-bit value from DAT_4000c610 and masks bit 10 (0x400). It then
 *   reads a 16-bit value from DAT_4000c618, shifts it right by 8 bits, and masks the lower
 *   2 bits. The results are combined using a bitwise OR to form a 2-bit return value. The
 *   memory addresses 0x4000c610 and 0x4000c618 are not listed in the project brief's
 *   verified memory regions, so their specific hardware role is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_status_field(uint32_t param_x0)

{
  return _DAT_4000c610 & 0x400 | _DAT_4000c618 >> 8 & 5;
}

/* @k10d write_dsp_ram_control_bits @ 0x1045227c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two masked bit fields from param_2 into DSPRAM locations 0x4000c710 and
 *   0x4000c718.
 * summary:
 *   The function extracts bit 10 (0x400) of param_2 and stores it in _DAT_4000c710. It
 *   extracts bits 0-1 (mask 5) of param_2, shifts them left by 8, and stores the result in
 *   _DAT_4000c718. The addresses 0x4000c710 and 0x4000c718 are not listed in the Tier 1
 *   memory map, but the prior analysis notes identify them as DSPRAM. No callees are
 *   present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_dsp_ram_control_bits(uint32_t param_1,ushort param_2)

{
  _DAT_4000c710 = param_2 & 0x400;
  _DAT_4000c718 = (param_2 & 5) << 8;
  return;
}

/* @k10d read_two_bit_field_from_registers_1045229e @ 0x1045229e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit register words.
 * summary:
 *   Reads bit 10 (0x400) of the 16-bit value at 0x4000c710 and the lower 2 bits of the
 *   16-bit value at 0x4000c718. Combines them into a single 2-bit result. The addresses are
 *   not in the verified MMIO map, so the specific hardware block is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_field_from_registers_1045229e(uint32_t param_x0)

{
  return _DAT_4000c710 & 0x400 | _DAT_4000c718 >> 8 & 5;
}

/* @k10d write_two_mmio_registers_104522da @ 0x104522da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two derived 16-bit values from param_2 to MMIO addresses 0x4000c810 and
 *   0x4000c818.
 * summary:
 *   The function extracts bit 10 of param_2 and stores it at 0x4000c810. It also extracts
 *   the lower 3 bits of param_2, shifts them left by 8, and stores the result at
 *   0x4000c818. No kernel calls or other functions are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_registers_104522da(uint32_t param_1,ushort param_2)

{
  _DAT_4000c810 = param_2 & 0x400;
  _DAT_4000c818 = (param_2 & 5) << 8;
  return;
}

/* @k10d read_two_bit_field_from_registers_104522fc @ 0x104522fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit register words.
 * summary:
 *   Reads bit 10 (0x400) from the 16-bit value at 0x4000c810 and the lower 2 bits of the
 *   value at 0x4000c818. It combines these into a single 2-bit result returned in r4. The
 *   addresses are not in the verified MMIO map, so the specific hardware block is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_field_from_registers_104522fc(uint32_t param_x0)

{
  return _DAT_4000c810 & 0x400 | _DAT_4000c818 >> 8 & 5;
}

/* @k10d read_two_bit_field_from_mmio_10452338 @ 0x10452338
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit MMIO registers at 0x4000c612 and
 *   0x4000c61a.
 * summary:
 *   The function reads a 16-bit value from 0x4000c612, masks bit 10 (0x400), and ORs it
 *   with the lower 2 bits of the value at 0x4000c61a (shifted right by 8). This constructs
 *   a 2-bit field spanning the two registers. The addresses are in the 0x4000xxxx range,
 *   which is not explicitly listed in the Tier 1 memory map but is likely an MMIO region.
 *   No callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_field_from_mmio_10452338(uint32_t param_x0)

{
  return _DAT_4000c612 & 0x400 | _DAT_4000c61a >> 8 & 5;
}

/* @k10d write_two_mmio_registers_10452374 @ 0x10452374
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two derived values from param_2 to MMIO addresses 0x4000c612 and 0x4000c61a.
 * summary:
 *   The function extracts bit 10 of param_2 and stores it in the 16-bit register at
 *   0x4000c612. It also extracts the lower 3 bits of param_2, shifts them left by 8, and
 *   stores the result in the 16-bit register at 0x4000c61a. No other side effects or kernel
 *   calls are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_registers_10452374(uint32_t param_1,ushort param_2)

{
  _DAT_4000c612 = param_2 & 0x400;
  _DAT_4000c61a = (param_2 & 5) << 8;
  return;
}

/* @k10d read_two_bit_field_from_mmio_10452396 @ 0x10452396
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit MMIO registers at 0x4000c712 and
 *   0x4000c71a.
 * summary:
 *   The function reads a 16-bit value from 0x4000c712 and masks bit 10 (0x400). It then
 *   reads a 16-bit value from 0x4000c71a, shifts it right by 8, and masks the lower 2 bits.
 *   These two values are ORed together to form a 2-bit result. The addresses 0x4000c712 and
 *   0x4000c71a are not listed in the project brief's verified memory regions, so their
 *   specific hardware role is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_field_from_mmio_10452396(uint32_t param_x0)

{
  return _DAT_4000c712 & 0x400 | _DAT_4000c71a >> 8 & 5;
}

/* @k10d write_two_mmio_config_bytes @ 0x104523d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two derived byte values from param_2 to MMIO addresses 0x4000c712 and
 *   0x4000c71a.
 * summary:
 *   The function extracts bit 10 (0x400) from param_2 and stores it at 0x4000c712. It also
 *   extracts the lower 2 bits of param_2, shifts them left by 8, and stores the result at
 *   0x4000c71a. No kernel calls or camera-specific subsystems are evident from the code
 *   alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_config_bytes(uint32_t param_1,ushort param_2)

{
  _DAT_4000c712 = param_2 & 0x400;
  _DAT_4000c71a = (param_2 & 5) << 8;
  return;
}

/* @k10d read_two_bit_field_from_mmio_104523f4 @ 0x104523f4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from two adjacent 16-bit MMIO registers.
 * summary:
 *   Reads bit 10 (0x400) from the 16-bit value at 0x4000c812 and the lower 2 bits of the
 *   16-bit value at 0x4000c81a. Combines them into a single 2-bit result. The addresses
 *   0x4000c812 and 0x4000c81a are not listed in the verified memory regions of the project
 *   brief, so their specific hardware role is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_two_bit_field_from_mmio_104523f4(uint32_t param_x0)

{
  return _DAT_4000c812 & 0x400 | _DAT_4000c81a >> 8 & 5;
}

/* @k10d write_two_mmio_registers_10452430 @ 0x10452430
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes two derived 16-bit values from param_2 to MMIO addresses 0x4000c812 and
 *   0x4000c81a.
 * summary:
 *   The function extracts bit 10 of param_2 and stores it at 0x4000c812. It also extracts
 *   the lower 3 bits of param_2, shifts them left by 8, and stores the result at
 *   0x4000c81a. No kernel calls or other functions are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_registers_10452430(uint32_t param_1,ushort param_2)

{
  _DAT_4000c812 = param_2 & 0x400;
  _DAT_4000c81a = (param_2 & 5) << 8;
  return;
}

/* @k10d write_shifted_value_to_mmio_10452452 @ 0x10452452
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_shifted_value_to_mmio_10452452(uint32_t param_1,ushort param_2)

{
  _DAT_40000006 = (param_2 & 0xfc) << 8;
  return;
}

/* @k10d read_bits_8_11_from_40000006 @ 0x10452464
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns bits 8-11 of the 32-bit value at 0x40000006.
 * summary:
 *   Reads the 32-bit word at 0x40000006, masks out bits 8 through 11 (0xfc00), and right-
 *   shifts by 8 to return the 4-bit field as an integer. No callees are invoked. The role
 *   of the 0x40000006 global is not established by the pseudocode or the brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int read_bits_8_11_from_40000006(uint32_t param_x0)

{
  return (int)(_DAT_40000006 & 0xfc00) >> 8;
}

/* @k10d write_shifted_value_to_mmio_10452478 @ 0x10452478
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_shifted_value_to_mmio_10452478(uint32_t param_1,ushort param_2)

{
  _DAT_40004006 = (param_2 & 0xfc) << 8;
  return;
}

/* @k10d read_gpio_key_port_bits_1045248a @ 0x1045248a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads the byte-addressed GPIO/key port and returns bits 8-11 of the value.
 * summary:
 *   The function reads the 32-bit value at 0x40004006, masks out bits 8 through 11
 *   (0xfc00), and right-shifts the result by 8 to return those four bits as a 0-15 value.
 *   The address 0x40004006 is not listed in the project brief's verified memory regions, so
 *   its specific hardware role is unknown. It has no callees and performs a single MMIO
 *   read.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int read_gpio_key_port_bits_1045248a(uint32_t param_x0)

{
  return (int)(_DAT_40004006 & 0xfc00) >> 8;
}

/* @k10d write_shifted_value_to_mmio_1045249e @ 0x1045249e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked and left-shifted portion of param_2 to the MMIO address 0x40008006.
 * summary:
 *   The function takes the upper 12 bits of the 16-bit parameter param_2 (mask 0xfc),
 *   shifts them left by 8 bits, and stores the result in the global variable _DAT_40008006.
 *   This address falls within the 0x40000000-0x4000ffff range, which is not explicitly
 *   listed in the Tier 1 memory map but is likely an MMIO register. The function has no
 *   callees and performs a single store operation.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_shifted_value_to_mmio_1045249e(uint32_t param_1,ushort param_2)

{
  _DAT_40008006 = (param_2 & 0xfc) << 8;
  return;
}

/* @k10d read_status_bits_10_15 @ 0x104524b0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Extracts bits 10 through 15 from the 32-bit value at DAT_40008006.
 * summary:
 *   The function performs a bitwise AND with 0xfc00 on the global DAT_40008006 and right-
 *   shifts the result by 8 bits to isolate bits 10-15. It has no callees and no side
 *   effects. The role of DAT_40008006 is not determinable from the provided context, so the
 *   specific hardware or status meaning is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int read_status_bits_10_15(uint32_t param_x0)

{
  return (int)(_DAT_40008006 & 0xfc00) >> 8;
}

/* @k10d read_mmio_byte_masked @ 0x104524c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a byte from MMIO address 0x40000006 and returns it masked with 0xfc.
 * summary:
 *   The function performs a single memory read from the global DAT_40000006 (address
 *   0x40000006) and applies a bitwise AND with 0xfc to isolate bits 2-5. It returns the
 *   resulting 16-bit value. No kernel calls or other functions are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_byte_masked(uint32_t param_x0)

{
  return _DAT_40000006 & 0xfc;
}

/* @k10d write_low_byte_to_mmio @ 0x104524d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_byte_to_mmio(uint32_t param_1,ushort param_2)

{
  _DAT_40000006 = _DAT_40000006 & 0xfc00 | param_2;
  return;
}

/* @k10d read_gpio_key_port_masked @ 0x104524ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads the byte-addressed GPIO/key port and returns the upper six bits masked out.
 * summary:
 *   The function performs a single 16-bit read from the MMIO address 0x40004006, which
 *   falls within the 0x40060000..0x4006003f GPIO/key port region described in the brief. It
 *   applies a 0xfc mask to the result, zeroing the lower two bits before returning the
 *   value in r4. No kernel calls or other side effects are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_gpio_key_port_masked(uint32_t param_x0)

{
  return _DAT_40004006 & 0xfc;
}

/* @k10d write_low_byte_to_40004006 @ 0x104524fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the low 8 bits of param_2 into the byte-addressed register at 0x40004006,
 *   preserving the upper bits.
 * summary:
 *   The function performs a read-modify-write on the global _DAT_40004006, masking out the
 *   lower 8 bits and replacing them with the value of param_2. It does not call any other
 *   functions and has no other side effects. The specific role of the register at
 *   0x40004006 is not determinable from the provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_byte_to_40004006(uint32_t param_1,ushort param_2)

{
  _DAT_40004006 = _DAT_40004006 & 0xfc00 | param_2;
  return;
}

/* @k10d read_mmio_status_bits_10452514 @ 0x10452514
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit MMIO register and returns the value masked to bits 2-7.
 * summary:
 *   The function loads the 16-bit value at address 0x40008006 and applies a 0xfc mask
 *   before returning. The address 0x40008006 is not listed in the verified memory regions
 *   of the project brief, so its specific hardware role is unknown. It is a simple one-
 *   instruction accessor with no side effects.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_status_bits_10452514(uint32_t param_x0)

{
  return _DAT_40008006 & 0xfc;
}

/* @k10d set_low_byte_of_dat_40008006 @ 0x10452524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_low_byte_of_dat_40008006(uint32_t param_1,ushort param_2)

{
  _DAT_40008006 = _DAT_40008006 & 0xfc00 | param_2;
  return;
}

/* @k10d set_mmio_bit15_flag @ 0x1045253e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes 0x8000 or 0 to the MMIO location at 0x400a0030 based on a boolean parameter.
 * summary:
 *   The function takes a boolean-like integer parameter and writes either 0x8000 (bit 15
 *   set) or 0 to the global variable _DAT_400a0030, which resides in the 0x400a0000 MMIO
 *   region. It has no callees and performs a simple conditional store. The specific
 *   hardware function of this register is not identified in the provided brief or callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_mmio_bit15_flag(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_400a0030 = 0;
  }
  else {
    _DAT_400a0030 = 0x8000;
  }
  return;
}

/* @k10d test_bit15_of_dat_400a0030 @ 0x10452554
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool test_bit15_of_dat_400a0030(uint32_t param_x0)

{
  return (_DAT_400a0030 & 0x8000) != 0;
}

/* @k10d test_bit15_of_dat_400a0032 @ 0x1045256a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool test_bit15_of_dat_400a0032(uint32_t param_x0)

{
  return (_DAT_400a0032 & 0x8000) != 0;
}

/* @k10d write_constant_to_mmio @ 0x10452580
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_constant_to_mmio(uint32_t param_x0)

{
  _DAT_400a0032 = 0x8000;
  return;
}

/* @k10d store_masked_param_to_dat_1045258e @ 0x1045258e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the upper 5 bits of param_2 to global DAT_40030ff4.
 * summary:
 *   The function masks the second argument with 0xe000 and stores the result in the global
 *   variable DAT_40030ff4. It ignores the first argument. The role of DAT_40030ff4 is not
 *   determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_masked_param_to_dat_1045258e(uint32_t param_1,ushort param_2)

{
  _DAT_40030ff4 = param_2 & 0xe000;
  return;
}

/* @k10d read_mmio_bits_13_15 @ 0x1045259e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns bits 13-15 of the 16-bit value at memory address 0x40030ff4.
 * summary:
 *   The function performs a single 16-bit read from the MMIO address 0x40030ff4 and masks
 *   it with 0xe000 to isolate bits 13, 14, and 15. It returns this masked value as a
 *   ushort. The address 0x40030ff4 is not listed in the verified memory regions of the
 *   project brief, and the specific role of these bits is not determinable from the
 *   provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_bits_13_15(uint32_t param_x0)

{
  return _DAT_40030ff4 & 0xe000;
}

/* @k10d read_status_bits_13_15 @ 0x104525b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns bits 13-15 of the 16-bit value at 0x40030ff6.
 * summary:
 *   Reads a 16-bit value from memory address 0x40030ff6 and masks it with 0xe000 to extract
 *   bits 13, 14, and 15. The address 0x40030ff6 is not listed in the verified memory
 *   regions of the project brief, so its specific hardware role is unknown. The function is
 *   a simple one-instruction wrapper with no side effects.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_status_bits_13_15(uint32_t param_x0)

{
  return _DAT_40030ff6 & 0xe000;
}

/* @k10d store_masked_param_to_dat_104525c2 @ 0x104525c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the upper 5 bits of param_2 to global DAT_40030ff6.
 * summary:
 *   The function masks the second argument with 0xe000 and stores the result in the global
 *   variable DAT_40030ff6. It does not call any other functions and has no other side
 *   effects. The role of DAT_40030ff6 is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_masked_param_to_dat_104525c2(uint32_t param_1,ushort param_2)

{
  _DAT_40030ff6 = param_2 & 0xe000;
  return;
}

/* @k10d write_masked_value_to_mmio_104525d2 @ 0x104525d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked subset of param_2 into the MMIO byte at 0x40030402.
 * summary:
 *   The function takes the second argument, masks it with 0xbc (bits 2, 3, and 6), shifts
 *   the result left by 8, and stores it into the global DAT_40030402. It does not call any
 *   other functions. The target address 0x40030402 is not listed in the verified memory
 *   regions of the project brief, so its specific hardware role is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_104525d2(uint32_t param_1,ushort param_2)

{
  _DAT_40030402 = (param_2 & 0xbc) << 8;
  return;
}

/* @k10d read_bits_8_11_from_40030402 @ 0x104525e4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns bits 8-11 of the 32-bit value at 0x40030402.
 * summary:
 *   Reads the global at 0x40030402, masks with 0xbc00 (bits 8,9,10,11), and right-shifts by
 *   8 to return those four bits as a 0-15 value. No callees are invoked. The role of the
 *   0x40030402 global is not established by the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int read_bits_8_11_from_40030402(uint32_t param_x0)

{
  return (int)(_DAT_40030402 & 0xbc00) >> 8;
}

/* @k10d read_mmio_status_bits_104525f8 @ 0x104525f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_mmio_status_bits_104525f8(uint32_t param_x0)

{
  return _DAT_40030402 & 0xbc;
}

/* @k10d merge_bits_into_mmio_word @ 0x10452608
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void merge_bits_into_mmio_word(uint32_t param_1,ushort param_2)

{
  _DAT_40030402 = _DAT_40030402 & 0xbc00 | param_2 & 0xbc;
  return;
}

/* @k10d write_byte_to_mmio_4003000e @ 0x10452630
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_byte_to_mmio_4003000e(uint32_t param_1,uint8_t param_2)

{
  DAT_4003000e = param_2;
  return;
}

/* @k10d read_byte_at_0x4003000e @ 0x1045263a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the byte value stored at memory address 0x4003000e.
 * summary:
 *   The function performs a single byte read from the fixed address 0x4003000e and returns
 *   it. It has no callees and no side effects. The address 0x4003000e is not listed in the
 *   verified memory regions of the project brief, so its specific hardware role is unknown.
 * @end */

uint8_t read_byte_at_0x4003000e(uint32_t param_x0)

{
  return DAT_4003000e;
}

/* @k10d read_byte_at_0x4003000f @ 0x10452644
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint8_t read_byte_at_0x4003000f(uint32_t param_x0)

{
  return DAT_4003000f;
}

/* @k10d clear_mmio_byte_at_4003000f @ 0x1045264e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void clear_mmio_byte_at_4003000f(uint32_t param_x0, uint32_t param_x1)

{
  DAT_4003000f = 0;
  return;
}

/* @k10d rescon0_irq_set_enable @ 0x1045265a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sets the resolution converter 0 interrupt enable bits in two MMIO registers based on
 *   param_2.
 * summary:
 *   Writes bit 0x8000 of param_2 to _DAT_40021ffc and bit 8 of param_2 to _DAT_40020010.
 *   This is the write counterpart to the verified rescon0_irq_enable function, which reads
 *   these same two registers. The function takes a mask parameter and selectively enables
 *   or disables the corresponding interrupt bits.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rescon0_irq_set_enable(uint32_t param_1,uint param_2)

{
  if ((param_2 & 0x8000) == 0) {
    _DAT_40021ffc = 0;
  }
  else {
    _DAT_40021ffc = 0x8000;
  }
  if ((param_2 & 8) == 0) {
    _DAT_40020010 = 0;
  }
  else {
    _DAT_40020010 = 8;
  }
  return;
}

/* @k10d rescon0_irq_enable @ 0x10452690
 * name: verified (structural evidence: d313: register read)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read resolution converter 0 interrupt enables (0x40021ffc bit 0x8000 | 0x40020010 bit
 *   8).
 * summary:
 *   VERIFIED: d313: register read
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rescon0_irq_enable(uint32_t param_x0)

{
  return _DAT_40021ffc & 0x8000 | _DAT_40020010 & 8;
}

/* @k10d rescon1_irq_enable_set @ 0x104526ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sets or clears resolution converter 1 interrupt enable bits based on param_2 flags.
 * summary:
 *   Writes 0x8000 or 0 to DAT_400f1ffc depending on bit 15 of param_2, and writes 8 or 0 to
 *   DAT_400f0010 depending on bit 3 of param_2. These addresses match the registers read by
 *   the verified rescon1_irq_enable function, indicating this function configures the
 *   interrupt enable state for resolution converter 1. No callees are invoked; the function
 *   performs direct MMIO writes.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rescon1_irq_enable_set(uint32_t param_1,uint param_2)

{
  if ((param_2 & 0x8000) == 0) {
    _DAT_400f1ffc = 0;
  }
  else {
    _DAT_400f1ffc = 0x8000;
  }
  if ((param_2 & 8) == 0) {
    _DAT_400f0010 = 0;
  }
  else {
    _DAT_400f0010 = 8;
  }
  return;
}

/* @k10d rescon1_irq_enable @ 0x10452704
 * name: verified (structural evidence: d313: register read)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read resolution converter 1 interrupt enables (0x400f1ffc bit 0x8000 | 0x400f0010 bit
 *   8).
 * summary:
 *   VERIFIED: d313: register read
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rescon1_irq_enable(uint32_t param_x0)

{
  return _DAT_400f1ffc & 0x8000 | _DAT_400f0010 & 8;
}

/* @k10d rescon0_irq_status @ 0x10452742
 * name: verified (structural evidence: d313: register read; Nikon Hacker emulator has resolution converters at the same base 0x40020000)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read resolution converter 0 interrupt status (0x40021ffe bit 0x8000 | 0x4002000e bit
 *   8).
 * summary:
 *   VERIFIED: d313: register read; Nikon Hacker emulator has resolution converters at the
 *   same base 0x40020000
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rescon0_irq_status(uint32_t param_x0)

{
  return _DAT_40021ffe & 0x8000 | _DAT_4002000e & 8;
}

/* @k10d rescon0_irq_clear @ 0x10452780
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Clear resolution converter 0 interrupt status bits (0x40021ffe / 0x4002000e).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rescon0_irq_clear(uint32_t param_1,ushort param_2)

{
  _DAT_40021ffe = param_2 & 0x8000;
  _DAT_4002000e = param_2 & 8;
  return;
}

/* @k10d rescon1_irq_status @ 0x104527a4
 * name: verified (structural evidence: d313: register read; Nikon Hacker emulator has resolution converters at the same base 0x400F0000)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Read resolution converter 1 interrupt status (0x400f1ffe bit 0x8000 | 0x400f000e bit
 *   8).
 * summary:
 *   VERIFIED: d313: register read; Nikon Hacker emulator has resolution converters at the
 *   same base 0x400F0000
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rescon1_irq_status(uint32_t param_x0)

{
  return _DAT_400f1ffe & 0x8000 | _DAT_400f000e & 8;
}

/* @k10d rescon1_irq_clear @ 0x104527e2
 * name: verified (structural evidence: d313: register write)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Clear resolution converter 1 interrupt status bits (0x400f1ffe / 0x400f000e).
 * summary:
 *   VERIFIED: d313: register write
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rescon1_irq_clear(uint32_t param_1,ushort param_2)

{
  _DAT_400f1ffe = param_2 & 0x8000;
  _DAT_400f000e = param_2 & 8;
  return;
}

/* @k10d set_watch_counter_enable @ 0x10452806
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Enables or disables the watch-counter/RTC I/O block by writing 0x8000 or 0 to
 *   0x40090004.
 * summary:
 *   Writes a single 16-bit value to the MMIO region 0x40090000..0x400900ff, which the brief
 *   identifies as Watch-counter / RTC I/O. The value 0x8000 is written when param_2 is non-
 *   zero, and 0 when param_2 is zero, acting as an enable/disable control. No other side
 *   effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_watch_counter_enable(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40090004/*RTC*/ = 0;
  }
  else {
    _DAT_40090004/*RTC*/ = 0x8000;
  }
  return;
}

/* @k10d clock_set_check @ 0x1045281c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed test_watch_counter_bit15)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the 32-bit MMIO register at 0x40090004 is set.
 * summary:
 *   Reads the 32-bit value at MMIO address 0x40090004 and tests bit 15 (0x8000). The
 *   address falls within the 0x40090000..0x400900ff region identified in the brief as
 *   Watch-counter / RTC I/O. No callees are invoked. The specific meaning of bit 15 is not
 *   determinable from the code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool clock_set_check(uint32_t unused)

{
  /* 16-bit MMIO read of the RTC/watch-counter status register; test bit 15 */
  return (_DAT_40090004/*RTC*/ & 0x8000) != 0;
}

/* @k10d read_watch_counter_bit15 @ 0x10452832
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the byte at 0x40090006 is set.
 * summary:
 *   Reads the MMIO byte at 0x40090006, which lies within the 0x40090000..0x400900ff watch-
 *   counter/RTC I/O region, and tests bit 15 (0x8000). The function has no callees and
 *   performs no writes. The specific meaning of this bit in the watch-counter/RTC block is
 *   not determinable from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool read_watch_counter_bit15(uint32_t ignored_counter_snapshot)

{
  /* lduh @0x40090006 (16-bit watch-counter status), test bit 15 (0x8000) */
  return (_DAT_40090006 & 0x8000) != 0;
}

/* @k10d write_watch_counter_register @ 0x10452848
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void write_watch_counter_register(uint32_t unused_value)

{
  /* Write the halfword 0x8000 to the RTC watch-counter register at 0x40090006.
   * The incoming value is not used; the register is always set to 0x8000. */
  _DAT_40090006 = 0x8000;
  return;
}

/* @k10d set_dat_400d0004_flag @ 0x10452856
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes 0x8000 or 0 to the global DAT_400d0004 based on a boolean parameter.
 * summary:
 *   The function takes two parameters and writes either 0x8000 or 0 to the global variable
 *   DAT_400d0004 depending on whether param_2 is zero. It does not call any other functions
 *   and has no other side effects. The role of DAT_400d0004 is not determinable from the
 *   provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_dat_400d0004_flag(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_400d0004 = 0;
  }
  else {
    _DAT_400d0004 = 0x8000;
  }
  return;
}

/* @k10d check_bit15_of_dat_400d0004 @ 0x1045286c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the global variable at 0x400d0004 is set.
 * summary:
 *   The function performs a single bitwise AND operation on the global variable
 *   _DAT_400d0004 with the mask 0x8000. It returns a boolean result indicating whether bit
 *   15 is set. The role of the global variable is not determinable from the provided
 *   pseudocode or context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit15_of_dat_400d0004(uint32_t param_x0)

{
  return (_DAT_400d0004 & 0x8000) != 0;
}

/* @k10d check_bit15_of_dat_400d0006 @ 0x10452882
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the global variable at 0x400d0006 is set.
 * summary:
 *   The function performs a single bitwise AND operation between the 32-bit value at
 *   0x400d0006 and the mask 0x8000. It returns a boolean result indicating whether bit 15
 *   is set. No other side effects or kernel calls are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit15_of_dat_400d0006(uint32_t param_x0)

{
  return (_DAT_400d0006 & 0x8000) != 0;
}

/* @k10d write_value_to_dat_400d0006 @ 0x10452898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_value_to_dat_400d0006(uint32_t param_x0)

{
  _DAT_400d0006 = 0x8000;
  return;
}

/* @k10d write_two_mmio_bits @ 0x104528a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_mmio_bits(uint32_t param_1,uint32_t param_2)

{
  _DAT_401c0106 = (ushort)((uint)param_2 >> 8) & 3;
  _DAT_401c0126 = (ushort)param_2 & 3;
  return;
}

/* @k10d rtc_read_reg_pair_0106 @ 0x104528c4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_two_byte_status_from_mmio)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from MMIO addresses 0x401c0106 and 0x401c0126, masks the lower 2 bits
 *   of each, and combines them into a 16-bit value.
 * summary:
 *   The function performs two direct memory reads from the 0x401c0000 region. It extracts
 *   the least significant 2 bits from the byte at 0x401c0106 and shifts them left by 8
 *   bits. It then ORs this with the least significant 2 bits of the byte at 0x401c0126. The
 *   result is returned as a 16-bit unsigned integer. No other side effects or kernel calls
 *   are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rtc_read_reg_pair_0106(uint32_t rtc_obj)

{
  return (_DAT_401c0106 & 3) << 8 | _DAT_401c0126 & 3;
}

/* @k10d rtc_read_reg_pair_0104 @ 0x104528fa
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_two_bit_status_pair)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads the lower two bits from two MMIO registers and combines them into a 16-bit value.
 * summary:
 *   The function reads a byte from 0x401c0104 and another from 0x401c0124. It masks each
 *   with 0x3 to extract the two least significant bits. The first value is shifted left by
 *   8 bits and ORed with the second value to form the return value. The memory addresses
 *   are outside the documented K10D MMIO regions in the project brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort rtc_read_reg_pair_0104(uint32_t unused_rtc_field)
{
  /* (reg_0104 & 0x3) in upper byte, (reg_0124 & 0x3) in lower byte */
  return ((_DAT_401c0104 & 3) << 8) | (_DAT_401c0124 & 3);
}

/* @k10d store_two_bit_fields_to_globals @ 0x10452930
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_two_bit_fields_to_globals(uint32_t unused_rtc_obj_field, uint32_t rtc_status_word)
{
  _DAT_401c0104 = (ushort)(rtc_status_word >> 8) & 3;
  _DAT_401c0124 = (ushort)rtc_status_word & 3;
}

/* @k10d set_dat_400e0014_flag @ 0x1045294e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes 0x8000 or 0 to the global DAT_400e0014 based on whether param_2 is zero.
 * summary:
 *   The function performs a simple conditional assignment to the global variable
 *   DAT_400e0014. If param_2 is 0, it sets the value to 0; otherwise, it sets it to 0x8000.
 *   No other side effects or kernel calls are observed in the pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_dat_400e0014_flag(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_400e0014 = 0;
  }
  else {
    _DAT_400e0014 = 0x8000;
  }
  return;
}

/* @k10d test_bit15_of_dat_400e0014 @ 0x10452964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool test_bit15_of_dat_400e0014(uint32_t param_x0)

{
  return (_DAT_400e0014 & 0x8000) != 0;
}

/* @k10d check_bit_15_of_dat_400e0016 @ 0x1045297a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the global variable at 0x400e0016 is set.
 * summary:
 *   The function performs a single bitwise AND operation between the 32-bit value at
 *   0x400e0016 and the mask 0x8000. It returns a boolean result indicating whether bit 15
 *   is set. The role of the global variable 0x400e0016 is not determinable from the
 *   provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool check_bit_15_of_dat_400e0016(uint32_t param_x0)

{
  return (_DAT_400e0016 & 0x8000) != 0;
}

/* @k10d set_dat_400e0016_to_8000 @ 0x10452990
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the constant 0x8000 to the global DAT_400e0016.
 * summary:
 *   The function performs a single store of 0x8000 to DAT_400e0016 and returns. It has no
 *   callees and no other side effects. The role of DAT_400e0016 is not determinable from
 *   the provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_dat_400e0016_to_8000(uint32_t param_x0)

{
  _DAT_400e0016 = 0x8000;
  return;
}
