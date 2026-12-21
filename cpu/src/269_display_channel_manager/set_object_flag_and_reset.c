/* @k10d set_object_flag_and_reset @ 0x1050b07e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_cyclic.h"

void set_object_flag_and_reset(int *param_1,int param_2)

{
  if (param_2 == 0) {
    rtos_cyclic_stop((RtosCyclic *)(param_1));
  }
  else {
    param_1[5] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    rtos_cyclic_start((RtosCyclic *)param_1,0);
  }
  *(char *)(param_1 + 3) = (char)param_2;
  return;
}
