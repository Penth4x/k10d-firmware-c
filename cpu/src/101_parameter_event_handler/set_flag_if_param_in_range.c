/* @k10d set_flag_if_param_in_range @ 0x10426602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void set_flag_if_param_in_range(int param_1,int param_2)
{
  /* stock: param_2 0..3 raises bit 1 << param_2 (each case sets r5 in its branch delay slot) */
  if ((uint)param_2 <= 3) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1u << param_2);
  }
  return;
}
