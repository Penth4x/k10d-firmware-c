/* @k10d factory_test_host_clear_ack_pin @ 0x104717e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void factory_test_host_clear_ack_pin(int param_1)

{
  clear_flag_with_notify(*(void **)(param_1 + 0x24));
  return;
}
