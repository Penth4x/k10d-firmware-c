/* @k10d write_masked_value_to_40040320 @ 0x104454ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040320(uint32_t layer,ushort value)

{
  // 0xc107 keeps only the writable bits of the 0x40040320 register
  _DAT_40040320 = value & 0xc107;
  return;
}
