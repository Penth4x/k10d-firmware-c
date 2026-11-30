/* @k10d store_value_at_dat_offset_100f1f4a @ 0x100f1f4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_value_at_dat_offset_100f1f4a(uint16_t value)

{
  /* store halfword at offset 0xc of the object pointed to by the global pointer at 0x800482d4 */
  *(uint16_t *)(_DAT_800482d4/*SDRAM*/ + 0xc) = value;
  return;
}
