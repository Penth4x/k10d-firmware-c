/* @k10d fw_updater_is_ready_stub @ 0x104678de
 * name: verified (ROM-verified: FW updater vtable slot 3 — returns true, no side effects)
 * unit: 146_firmware_update
 * purpose:
 *   Returns the constant value 1 (true) with no side effects. Virtual method slot 3 of cls_105a8040.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t fw_updater_is_ready_stub(void)

{
  return 1;
}
