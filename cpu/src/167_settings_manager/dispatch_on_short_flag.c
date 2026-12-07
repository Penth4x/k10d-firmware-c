/* @k10d dispatch_on_short_flag @ 0x10478d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dispatch_on_short_flag(uint32_t param_1,short *param_2)

{
  uint32_t uVar1;
  
  if (*param_2 == 0) {
    uVar1 = check_and_init_object_field((uint32_t)param_1,(uint)param_2);
  }
  else {
    uVar1 = initialize_sensor_readout_state((uint32_t)param_1,(uint16_t *)(uint32_t)param_2);
  }
  return uVar1;
}
