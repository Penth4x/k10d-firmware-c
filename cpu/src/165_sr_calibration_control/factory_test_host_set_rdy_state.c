/* @k10d factory_test_host_set_rdy_state @ 0x10471b4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void factory_test_host_set_rdy_state(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x48) = param_2;
  return;
}
