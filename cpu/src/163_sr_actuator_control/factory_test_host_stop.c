/* @k10d factory_test_host_stop @ 0x1047110e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function and returns.
 * summary:
 *   This function is a virtual method (slot 4) of class cls_105a9ac8. It contains no local
 *   logic other than calling factory_test_host_free_osd. The role of the callee is
 *   unknown, so the specific subsystem behavior cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void factory_test_host_stop(uint32_t param_x0)
{
  factory_test_host_free_osd((uint32_t)param_x0);
  return;
}
