/* @k10d call_three_helpers_on_struct_1052b9e4 @ 0x1052b9e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and its second field.
 * summary:
 *   The function takes a pointer to a structure, passes the second field (param_1 + 1) to
 *   call_kernel_with_short_id, passes the first field (*param_1) to
 *   osd_display_driver_set_layer_b_fb, and then passes the second field again to
 *   check_kernel_call_success_10459d88. The specific roles of the helpers and the structure
 *   are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "osd_display_driver.h"

void call_three_helpers_on_struct_1052b9e4(int *param_1, uint32_t param_x1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_layer_b_fb((OsdDisplayDriver *)(uintptr_t)(*param_1),param_x1);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}
