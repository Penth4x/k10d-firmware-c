/* @k10d set_bit14_in_dat_40128100 @ 0x1044d670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_bit14_in_dat_40128100(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40128100 & 0x30;
  if (param_2 != 0) {
    uMmio = uMmio | 0x4000;
  }
  _DAT_40128100 = uMmio;
  return;
}
