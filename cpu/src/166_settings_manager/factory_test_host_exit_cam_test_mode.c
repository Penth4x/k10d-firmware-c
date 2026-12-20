/* @k10d factory_test_host_exit_cam_test_mode @ 0x104730cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t factory_test_host_exit_cam_test_mode(uint32_t param_1)

{
  factory_test_host_set_cam_test_mode(param_1,0);
  return 0;
}
