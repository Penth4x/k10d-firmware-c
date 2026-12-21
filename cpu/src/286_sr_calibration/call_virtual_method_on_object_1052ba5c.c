/* @k10d call_virtual_method_on_object_1052ba5c @ 0x1052ba5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "osd_display_driver.h"

uint32_t call_virtual_method_on_object_1052ba5c(uint32_t *param_1)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  uVar1 = osd_display_driver_is_lcd_mode((OsdDisplayDriver *)(uintptr_t)((int)(*param_1)));
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return uVar1;
}
