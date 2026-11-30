/* @k10d test_bit_in_dat_800482d4 @ 0x100f1e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool test_bit_in_dat_800482d4(void)

{
  uint16_t status_word = *(uint16_t *)(_DAT_800482d4 + 0x42);
  return (int)((uint)status_word << 0x16) < 0; /* bit 9 of the status halfword */
}
