/* @k10d camera_settings_store_set_slot_state @ 0x10484aac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a fixed function pointer at 0x104283aa twice with different argument sets.
 * summary:
 *   The function calls the code at 0x104283aa first with param_1 + 0x14, then again with
 *   the value at param_1 + 0xc, param_2, and param_3. No other operations or side effects
 *   are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_set_slot_state(int param_1,uint32_t param_2,uint32_t param_3)

{
  FUN_104283aa((int)(param_1 + 0x14), (uint16_t)(param_2), (int)(param_3));
  FUN_104283aa((int)(*(uint32_t *)(param_1 + 0xc)), (uint16_t)(param_2), (int)(param_3));
  return;
}
