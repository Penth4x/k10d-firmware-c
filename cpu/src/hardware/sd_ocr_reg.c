/* Target #96 Phase A: SdOcrReg verbatim consolidation (10 -> 1).
 * 0x1044b870..0x1044b956 from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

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

void init_four_byte_struct(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)4), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_1044b898 @ 0x1044b898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flagged_1044b898(void *param_1,uint param_2)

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

void clear_four_bytes(uint8_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  return;
}

/* @k10d copy_four_bytes @ 0x1044b8c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_four_bytes(void *param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = 4;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + (int)param_1) = *(uint8_t *)(iVar1 + (int)param_2);
  } while (iVar1 != 0);
  return;
}

/* @k10d return_r4_passthrough_1044b8ce @ 0x1044b8ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_r4_passthrough_1044b8ce(uint32_t r4_in)

{
  
  return r4_in;
}

/* @k10d test_bit_7_of_byte @ 0x1044b8d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool test_bit_7_of_byte(byte *param_1)

{
  return (int)(uint)*param_1 >> 7 == 1;
}

/* @k10d test_bit_6_of_byte @ 0x1044b8e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool test_bit_6_of_byte(byte *param_1)

{
  return ((int)(uint)*param_1 >> 6 & 1U) != 0;
}

/* @k10d set_byte_bit6 @ 0x1044b916
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void set_byte_bit6(byte *param_1,int param_2)

{
  byte bVar1;
  
  if (param_2 == 0) {
    bVar1 = *param_1 & 0xbf;
  }
  else {
    bVar1 = *param_1 | 0x40;
  }
  *param_1 = bVar1;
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

void set_two_byte_flags(void *param_1)

{
  *(uint8_t *)((int)param_1 + 1) = 0xff;
  *(uint8_t *)((int)param_1 + 2) = 0x80;
  return;
}

/* @k10d FUN_1044b956 @ 0x1044b956
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_two_byte_flags 0x1044b92c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044b956(int param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = 0x80;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  *(uint8_t *)(param_1 + 3) = uVar1;
  return;
}
