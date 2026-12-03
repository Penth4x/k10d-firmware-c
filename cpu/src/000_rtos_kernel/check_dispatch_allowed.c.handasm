/* @k10d check_dispatch_allowed @ 0x1000d3a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_dispatch_allowed(void)

{
  if ((*(char *)(_DAT_6a003774 + 0x4d) == '\x1f') &&
     ((*(byte *)(_DAT_6a003774 + 0x4f) & 0x30) == 0x30)) {
    return 0;
  }
  return 1;
}
