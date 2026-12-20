/* @k10d release_object_at_offset_four_105017ac @ 0x105017ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 265_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void release_object_at_offset_four_105017ac(int param_1)

{
  cpucom_poll_timeout_rst_high((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 4)));
  return;
}
