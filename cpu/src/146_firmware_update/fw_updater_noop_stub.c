/* @k10d fw_updater_noop_stub @ 0x104678e2
 * name: verified (ROM-verified: FW updater vtable slot — bare ret, returns raw_self unchanged)
 * unit: 146_firmware_update
 * purpose:
 *   A bare ret stub: r4 (the first argument) comes back unchanged, and stock callers may read it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t fw_updater_noop_stub(uint32_t raw_self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)raw_self;
}
