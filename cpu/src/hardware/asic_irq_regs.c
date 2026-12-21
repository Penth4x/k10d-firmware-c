#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "asic_irq_regs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* @k10d set_mmio_flag_bit15 @ 0x1045299e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes 0x8000 or 0 to the MMIO location 0x4007000c based on a boolean parameter.
 * summary:
 *   The function takes a boolean-like integer parameter and sets the global variable at
 *   0x4007000c to either 0x8000 (bit 15 set) or 0. The address 0x4007000c is not listed in
 *   the verified memory regions of the project brief, so its specific hardware role is
 *   unknown. It likely acts as a simple control or status flag setter for a peripheral in
 *   the 0x4007xxxx range.
 * @end */
void asic_irq_4007_set_enable(uint32_t param_1, int param_2)

{
  if (param_2 == 0) {
    _DAT_4007000c = 0;
  }
  else {
    _DAT_4007000c = 0x8000;
  }
  return;
}

/* @k10d check_bit15_of_0x4007000c @ 0x104529b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
bool asic_irq_4007_is_enabled(uint32_t irq_status_reg)

{
  /* Reads the 16-bit IRQ status register at 0x4007000c and tests bit 15.
   * The caller-supplied argument is not used by the original machine code. */
  return (_DAT_4007000c & 0x8000) != 0;
}

/* @k10d check_bit7_of_0x4007000c @ 0x104529ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
bool asic_irq_4007_is_pending(uint32_t irq_arg_unused)
{
  /* Read the halfword at 0x4007000c and test bit 7 (0x80).
   * The first argument is passed by the caller but never read here. */
  return (_DAT_4007000c & 0x80) != 0;
}

/* @k10d set_bit7_of_dat_4007000c @ 0x104529de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void asic_irq_4007_ack_pending(uint32_t unused_arg)

{
  /* Set bit 7 (0x80) of the 16-bit hardware register at 0x4007000c.
   * The caller-supplied argument is ignored (the address is hardcoded). */
  _DAT_4007000c |= 0x80;
}

/* @k10d write_masked_value_to_mmio_104529f0 @ 0x104529f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 16-bit value to the MMIO address 0x40050008.
 * summary:
 *   The function takes a 16-bit parameter, masks it with 0x8800, and stores the result to
 *   the global address 0x40050008. It has no callees and performs a single memory write.
 *   The specific role of the register at 0x40050008 is not determinable from the provided
 *   context.
 * @end */
void asic_irq_4005_set_mask(uint32_t param_1, ushort param_2)

{
  _DAT_40050008 = param_2 & 0x8800;
  return;
}

/* @k10d read_mmio_word_and_mask_bits_10452a00 @ 0x10452a00
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from MMIO address 0x40050008 and returns it masked with 0x8800.
 * summary:
 *   The function performs a single 16-bit read from the memory-mapped I/O address
 *   0x40050008 and applies a bitwise AND with the mask 0x8800. It has no callees and no
 *   side effects other than the MMIO read. The role of the specific bits selected by the
 *   mask is not determinable from the provided context.
 * @end */
uint16_t asic_irq_4005_get_mask(uint32_t irq_status_word)
{
  /* IRQ control/status register at MMIO 0x40050008; mask 0x8800 selects bits 11 and 15 */
  return _DAT_40050008 & 0x8800;
}

/* @k10d read_mmio_word_and_mask_bits_10452a12 @ 0x10452a12
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit value from MMIO address 0x4005000a and returns it masked with 0x8800.
 * summary:
 *   The function performs a single memory-mapped I/O read from 0x4005000a and applies a
 *   bitmask of 0x8800 to the result. It has no callees and no side effects other than the
 *   MMIO read. The specific role of the register at 0x4005000a is not determinable from the
 *   pseudocode alone.
 * @end */
uint16_t asic_irq_4005_get_status(uint32_t irq_status_addr)

{
  /* 0x8800 isolates bits 11 and 15 of the MMIO status register */
  return _DAT_4005000a & 0x8800;
}

/* @k10d write_masked_value_to_mmio_10452a24 @ 0x10452a24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void asic_irq_4005_ack_status(uint32_t irq_ctx_base, ushort raw_irq_status)

{
  /* Keep only IRQ status bits 11 and 15 (mask 0x8800) and write to MMIO reg 0x4005000a */
  _DAT_4005000a = raw_irq_status & 0x8800;
  return;
}

/* @k10d write_masked_value_to_mmio_10452a34 @ 0x10452a34
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 16-bit value to the MMIO location at 0x400403f4.
 * summary:
 *   The function takes param_2, applies a bitmask of 0xb802, and stores the result to the
 *   global address 0x400403f4. It does not call any other functions. The address 0x400403f4
 *   is not listed in the Tier 1 memory regions, so its specific hardware role is unknown.
 * @end */
void asic_irq_4004_set_mask(uint32_t param_1, ushort param_2)

{
  _DAT_400403f4 = param_2 & 0xb802;
  return;
}

/* @k10d read_mmio_status_bits_10452a44 @ 0x10452a44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
uint16_t asic_irq_4004_get_mask(uint32_t unused)
{
  /* Read the IRQ status halfword at MMIO 0x400403f4;
   * mask 0xb802 keeps only bits 1, 11, 12. */
  return _DAT_400403f4 & 0xb802;
}

/* @k10d read_mmio_status_bits_10452a56 @ 0x10452a56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
uint16_t asic_irq_4004_get_status(uint32_t ignored_irq_id)

{
  /* Reads the 16-bit MMIO status register at 0x400403f6 and masks it
   * with 0xb802 (bits 1, 3, 11, 12).  The incoming register argument
   * is not used by this routine. */
  return _DAT_400403f6 & 0xb802;
}

/* @k10d write_masked_value_to_400403f6 @ 0x10452a68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void asic_irq_4004_ack_status(uint32_t irq_base, ushort irq_status)
{
  /* Mask IRQ status with 0xb802 (selects bits 1, 11-13, 15) and write to HW reg 0x400403f6. */
  _DAT_400403f6 = irq_status & 0xb802;
  return;
}
