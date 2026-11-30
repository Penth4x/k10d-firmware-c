/* @k10d store_value_at_dat_800482d4_offset_0x34 @ 0x100f1f74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_value_at_dat_800482d4_offset_0x34(uint16_t value)

{
  /* _DAT_800482d4 holds a base pointer in SDRAM; store value at offset 0x34 from it */
  *(uint16_t *)(_DAT_800482d4 + 0x34) = value;
  return;
}
