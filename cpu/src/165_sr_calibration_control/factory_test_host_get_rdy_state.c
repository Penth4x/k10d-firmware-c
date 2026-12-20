/* @k10d factory_test_host_get_rdy_state @ 0x10471b52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t factory_test_host_get_rdy_state(int param_1)

{
  return *(uint32_t *)(param_1 + 0x48);
}
