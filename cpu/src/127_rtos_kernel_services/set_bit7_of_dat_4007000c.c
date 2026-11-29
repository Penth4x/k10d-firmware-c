/* @k10d set_bit7_of_dat_4007000c @ 0x104529de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_bit7_of_dat_4007000c(uint32_t unused_arg)

{
  /* Set bit 7 (0x80) of the 16-bit hardware register at 0x4007000c.
   * The caller-supplied argument is ignored (the address is hardcoded). */
  _DAT_4007000c |= 0x80;
}
