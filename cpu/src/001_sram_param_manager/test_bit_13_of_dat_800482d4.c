/* @k10d test_bit_13_of_dat_800482d4 @ 0x100f1e5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool test_bit_13_of_dat_800482d4(void)

{
  int *base = (int *)_DAT_800482d4;
  return (base[9] << 14) < 0; /* bit 17 of the word at offset 0x24 */
}
