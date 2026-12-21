/* Target #96 Phase B: SdOcrReg typed consolidation (10 -> 1).
 * 0x1044b870..0x1044b956 from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_ocr_reg.h"

/* @k10d init_four_byte_struct @ 0x1044b870
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a 4-byte structure to zero, allocating it from the heap if the input
 *   pointer is NULL.
 * summary:
 *   The function accepts a pointer to a 4-byte object. If the pointer is NULL, it allocates
 *   4 bytes using heap_alloc. If the pointer is valid or allocation succeeds, it sets all
 *   four bytes of the structure to 0. It is called by the constructor of cls_105a1a84 and
 *   two other functions to initialize a small data field.
 * @end */

void sd_ocr_new(void *self_ptr)

{
  SdOcrReg *self = (SdOcrReg *)self_ptr;
  if ((self != (SdOcrReg *)0x0) ||
     (self = (SdOcrReg *)heap_alloc((void *)4), self != (SdOcrReg *)0x0)) {
    self->bytes[0] = 0;
    self->bytes[1] = 0;
    self->bytes[2] = 0;
    self->bytes[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_1044b898 @ 0x1044b898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sd_ocr_delete(void *param_1,uint32_t param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d clear_four_bytes @ 0x1044b8b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sd_ocr_clear(void *self_ptr)

{
  SdOcrReg *self = (SdOcrReg *)self_ptr;
  self->bytes[0] = 0;
  self->bytes[1] = 0;
  self->bytes[2] = 0;
  self->bytes[3] = 0;
  return;
}

/* @k10d copy_four_bytes @ 0x1044b8c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sd_ocr_copy(void *dst_ptr,const void *src_ptr)

{
  SdOcrReg *dst = (SdOcrReg *)dst_ptr;
  const SdOcrReg *src = (const SdOcrReg *)src_ptr;
  int iVar1;
  
  iVar1 = 4;
  do {
    iVar1 = iVar1 + -1;
    dst->bytes[iVar1] = src->bytes[iVar1];
  } while (iVar1 != 0);
  return;
}

/* @k10d return_r4_passthrough_1044b8ce @ 0x1044b8ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sd_ocr_raw_ptr(uint32_t r4_in)

{
  
  return r4_in;
}

/* @k10d test_bit_7_of_byte @ 0x1044b8d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool sd_ocr_is_ready(const void *self_ptr)

{
  const SdOcrReg *self = (const SdOcrReg *)self_ptr;
  return (int)(uint)self->bytes[0] >> 7 == 1;
}

/* @k10d test_bit_6_of_byte @ 0x1044b8e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool sd_ocr_is_sdhc(const void *self_ptr)

{
  const SdOcrReg *self = (const SdOcrReg *)self_ptr;
  return ((int)(uint)self->bytes[0] >> 6 & 1U) != 0;
}

/* @k10d set_byte_bit6 @ 0x1044b916
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sd_ocr_set_hcs(void *self_ptr,int32_t param_2)

{
  SdOcrReg *self = (SdOcrReg *)self_ptr;
  byte bVar1;
  
  if (param_2 == 0) {
    bVar1 = self->bytes[0] & 0xbf;
  }
  else {
    bVar1 = self->bytes[0] | 0x40;
  }
  self->bytes[0] = bVar1;
  return;
}

/* @k10d set_two_byte_flags @ 0x1044b92c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes 0xff to offset 1 and 0x80 to offset 2 of the structure pointed to by param_1.
 * summary:
 *   The function performs two simple byte stores into the memory region referenced by the
 *   first argument. It sets the byte at offset 1 to 0xff and the byte at offset 2 to 0x80.
 *   No other operations, memory accesses, or function calls are present.
 * @end */

void sd_ocr_set_vdd_2v7_3v6(void *self_ptr)

{
  SdOcrReg *self = (SdOcrReg *)self_ptr;
  self->bytes[1] = 0xff;
  self->bytes[2] = 0x80;
  return;
}

/* @k10d FUN_1044b956 @ 0x1044b956
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_two_byte_flags 0x1044b92c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void sd_ocr_set_low_voltage(void *self_ptr,int32_t param_2)

{
  SdOcrReg *self = (SdOcrReg *)self_ptr;
  uint8_t uVar1;
  
  uVar1 = 0x80;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  self->bytes[3] = uVar1;
  return;
}
