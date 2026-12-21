/* Target #96 Phase B: SdScrReg typed consolidation (8 -> 1).
 * 0x1044be2e..0x1044bef0 from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_scr_reg.h"

/* @k10d zero_init_eight_byte_struct @ 0x1044be2e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Zero-initializes an 8-byte structure, allocating it from the heap if the input pointer
 *   is NULL.
 * summary:
 *   The function accepts a pointer to an 8-byte region. If the pointer is NULL, it calls
 *   heap_alloc to obtain 8 bytes. It then writes zero to all 8 bytes of the structure. The
 *   caller cls_105a1a84_new uses this to initialize a newly allocated object.
 * @end */

void sd_scr_new(void *self_ptr)

{
  SdScrReg *self = (SdScrReg *)self_ptr;
  if ((self != (SdScrReg *)0x0) ||
     (self = (SdScrReg *)heap_alloc((void *)8), self != (SdScrReg *)0x0)) {
    self->bytes[0] = 0;
    self->bytes[1] = 0;
    self->bytes[2] = 0;
    self->bytes[3] = 0;
    self->bytes[4] = 0;
    self->bytes[5] = 0;
    self->bytes[6] = 0;
    self->bytes[7] = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_1044be66 @ 0x1044be66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sd_scr_delete(void *param_1,uint32_t param_2)

{
  if ((param_1 != (void *)0x0) && ((param_2 & 1) != 0)) {
    heap_free(param_1);
  }
  return;
}

/* @k10d descriptor8_zero @ 0x1044be7e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed zero_eight_byte_struct)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears the first 8 bytes of a memory region pointed to by param_1.
 * summary:
 *   The function writes zero to the first 8 bytes of the memory location provided in
 *   param_1. It performs no other operations and has no callees. The specific role of the
 *   8-byte structure is not determinable from the pseudocode alone.
 * @end */

void sd_scr_clear(void *self_ptr)

{
  SdScrReg *self = (SdScrReg *)self_ptr;
  self->bytes[0] = 0;
  self->bytes[1] = 0;
  self->bytes[2] = 0;
  self->bytes[3] = 0;
  self->bytes[4] = 0;
  self->bytes[5] = 0;
  self->bytes[6] = 0;
  self->bytes[7] = 0;
  return;
}

/* @k10d module_method_beac_stub @ 0x1044beac
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed return_input_r4)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the value in register r4 unchanged.
 * summary:
 *   The function consists solely of a return statement that passes through the value in r4.
 *   No memory accesses, MMIO operations, or kernel calls are present. The caller at
 *   0x1044a1e2 invokes this function, likely as a placeholder or no-op stub in a dispatch
 *   table.
 * @end */

uint32_t sd_scr_raw_ptr(uint32_t r4_in)

{
  
  return r4_in;
}

/* @k10d module_rd_byte0_nib @ 0x1044beb6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_low_nibble)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the lower 4 bits of the byte pointed to by the input pointer.
 * summary:
 *   The function dereferences the input pointer and masks the result with 0xf to extract
 *   the low nibble. It has no callees and performs no side effects. The specific meaning of
 *   the byte is not determinable from the code alone.
 * @end */

uint8_t sd_scr_get_sd_spec(const void *self_ptr)

{
  const SdScrReg *self = (const SdScrReg *)self_ptr;
  return self->bytes[0] & 0xf;
}

/* @k10d gate176_getter @ 0x1044bed4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_low_nibble_at_offset_one)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the low 4 bits of the byte at offset 1 from the given pointer.
 * summary:
 *   The function takes a pointer, reads the byte at offset +1, and masks it with 0xf to
 *   extract the lower nibble. It has no callees and performs no side effects. The specific
 *   meaning of the data is not determinable from this function alone.
 * @end */

uint8_t sd_scr_get_bus_widths(const void *self_ptr)

{
  const SdScrReg *self = (const SdScrReg *)self_ptr;
  return self->bytes[1] & 0xf;
}

/* @k10d gate176_bit2 @ 0x1044bede
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_bit2_of_byte)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 2 (value 4) is set in the byte returned by gate176_getter.
 * summary:
 *   Calls gate176_getter with param_1 and tests whether the result has bit 2 set. The
 *   callee's role is unknown, so the specific meaning of the bit cannot be determined from
 *   this function alone. The caller sd_select_bus_width uses this to check a capability
 *   bit, but that context is not visible here.
 * @end */

bool sd_scr_supports_4bit(const void *param_1)

{
  byte bVar1;
  
  bVar1 = sd_scr_get_bus_widths(param_1);
  return (bVar1 & 4) != 0;
}

/* @k10d gate176_bit0 @ 0x1044bef0
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_bit0_of_gate176)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 0 of the value returned by gate176_getter is set.
 * summary:
 *   Calls gate176_getter with param_1 and tests the least significant bit of the returned
 *   byte. The caller sd_select_bus_width uses this result as a branch condition during SD
 *   card initialization. The role of gate176_getter is unknown, so the specific meaning of
 *   bit 0 cannot be determined from this function alone.
 * @end */

bool sd_scr_supports_1bit(const void *param_1)

{
  byte bVar1;
  
  bVar1 = sd_scr_get_bus_widths(param_1);
  return (bVar1 & 1) != 0;
}
