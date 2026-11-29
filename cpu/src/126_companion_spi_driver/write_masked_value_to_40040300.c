/* @k10d write_masked_value_to_40040300 @ 0x10445432
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040300(uint32_t base,ushort value)

{
  /* mask 0xcd87 keeps the writable bits of the 0x40040300 layer register */
  _DAT_40040300 = value & 0xcd87;
  return;
}
