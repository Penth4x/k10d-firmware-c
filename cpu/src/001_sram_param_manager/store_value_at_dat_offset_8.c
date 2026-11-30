/* @k10d store_value_at_dat_offset_8 @ 0x100f1f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_value_at_dat_offset_8(uint32_t value)

{
  /* _DAT_800482d4 holds a base pointer; write the value at byte offset 8 of it. */
  uint32_t *base = (uint32_t *)_DAT_800482d4;
  base[2] = value;
  return;
}
