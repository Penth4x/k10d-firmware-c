/* @k10d cpucom_timeout_stop @ 0x10466fb4
 * CpucomPollTimeout: stop — if armed, release timer + disarm.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_stop(void *param_1)

{
  int o = (int)(uintptr_t)param_1;

  if (cpucom_timeout_read_armed(o) != '\0') {
    check_kernel_object_id_valid((int *)cpucom_timeout_get_timer_obj(o));
    cpucom_timeout_write_armed(o, 0);
  }
}
