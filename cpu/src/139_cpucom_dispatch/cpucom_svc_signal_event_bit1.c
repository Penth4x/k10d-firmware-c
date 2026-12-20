/* @k10d cpucom_svc_signal_event_bit1 @ 0x10462b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_svc_signal_event_bit1(int param_1)

{
  set_flg_obj((uint32_t *)(param_1 + 0x34), 0x2);
  return 0;
}
