/* @k10d release_object_at_offset_0x18_10506c0c @ 0x10506c0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void release_object_at_offset_0x18_10506c0c(int param_1)

{
  cpucom_poll_timeout_req_high((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}
