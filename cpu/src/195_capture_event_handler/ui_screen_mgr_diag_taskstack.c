/* @k10d ui_screen_mgr_diag_taskstack @ 0x10492a5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Calls ui_event_task_get_instance and passes its result plus 4 to
 *   kernel_diag_taskstack.
 * summary:
 *   The function invokes ui_event_task_get_instance to obtain an integer
 *   value, adds 4 to it, and passes the sum as the sole argument to kernel_diag_taskstack.
 *   It is virtual method slot 5 of class cls_105b42fc. No other side effects or global
 *   accesses are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ui_screen_mgr_diag_taskstack(void)

{
  int iVar1;
  
  iVar1 = ui_event_task_get_instance();
  kernel_diag_taskstack((cls_105a2c1c *)((iVar1 + 4)));
  return;
}
