/* @k10d release_object_at_offset_0x18_10506bda @ 0x10506bda
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 268_spi_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions in sequence on the pointer stored at offset 0x18 of the
 *   input object.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a sub-object pointer and passes it
 *   to three callees: cpucom_poll_timeout_rdy_set_edge ((CpucomPollTimeout *)(uintptr_t)(with an additional argument of 2)),
 *   cpucom_poll_timeout_req_low, and cpucom_poll_timeout_rst_low. The sequence suggests a
 *   cleanup or deinitialization routine for a component embedded within a larger structure.
 *   No camera-specific subsystem is identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void release_object_at_offset_0x18_10506bda(int param_1)

{
  cpucom_poll_timeout_rdy_set_edge((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), 2);
  cpucom_poll_timeout_req_low((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)));
  cpucom_poll_timeout_rst_low((CpucomPollTimeout *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}
