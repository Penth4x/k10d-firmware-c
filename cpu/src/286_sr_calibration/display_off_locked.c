/* @k10d display_off_locked @ 0x1052b940
 * name: verified (structural evidence: decomp: lock; if FUN_1048f948 -> FUN_1048f8ac; unlock; emulator: runs when a screen closes into display-off)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Under the display lock, turns the display output off if it is on.
 * summary:
 *   VERIFIED: decomp: lock; if osd_display_driver_is_on -> osd_display_driver_disable; unlock;
 *   emulator: runs when a screen closes into display-off
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"

void display_off_locked(uint32_t *param_1)

{
  int iVar1;
  
  call_kernel_with_short_id(param_1 + 1);
  iVar1 = osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
  if (iVar1 != 0) {
    osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)(*param_1));
  }
  check_kernel_call_success_10459d88(param_1 + 1);
  return;
}
