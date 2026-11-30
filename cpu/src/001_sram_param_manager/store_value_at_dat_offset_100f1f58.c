/* @k10d store_value_at_dat_offset_100f1f58 @ 0x100f1f58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_value_at_dat_offset_100f1f58(uint16_t event_code)

{
  /* _DAT_800482d4 holds the base of the SDRAM param block; write the
   * 16-bit event code at byte offset 0xe within it. */
  uint32_t sram_param_base = _DAT_800482d4/*SDRAM*/;
  *(uint16_t *)(sram_param_base + 0xe) = event_code;
  return;
}
