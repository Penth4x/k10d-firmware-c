/* @k10d write_watch_counter_register @ 0x10452848
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_watch_counter_register(uint32_t unused_value)

{
  /* Write the halfword 0x8000 to the RTC watch-counter register at 0x40090006.
   * The incoming value is not used; the register is always set to 0x8000. */
  _DAT_40090006 = 0x8000;
  return;
}
