/* @k10d display_on_locked @ 0x1052b904
 * name: verified (structural evidence: decomp: lock; if !FUN_1048f948 -> FUN_1048f826; unlock)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Under the display lock, turns the display output on (osd_display_driver_enable) unless
 *   already on (obj+0x37).
 * summary:
 *   VERIFIED: decomp: lock; if !osd_display_driver_is_on -> osd_display_driver_enable; unlock
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "osd_display_driver.h"

void display_on_locked(uint32_t *param_1)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  iVar1 = osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
  if (iVar1 == 0) {
    osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)(*param_1));
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}
