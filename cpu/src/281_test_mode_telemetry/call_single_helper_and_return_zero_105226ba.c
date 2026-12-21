/* @k10d call_single_helper_and_return_zero_105226ba @ 0x105226ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 281_test_mode_telemetry (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the given pointer argument and returns zero.
 * summary:
 *   The function takes one pointer parameter, passes it to
 *   invoke_virtual_slot_two_104ae2e4, and returns 0. No other operations, globals, or side
 *   effects are visible in the pseudocode. The role of the callee is unknown, so the
 *   wrapper's specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_base.h"

uint32_t call_single_helper_and_return_zero_105226ba(void *param_1)

{
  scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
  return 0;
}
