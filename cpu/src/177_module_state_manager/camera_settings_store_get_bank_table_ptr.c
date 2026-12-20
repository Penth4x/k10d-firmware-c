/* @k10d camera_settings_store_get_bank_table_ptr @ 0x10484e58
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single function pointer at 0x104288bc with param_1 plus 0x14 as the argument.
 * summary:
 *   The function performs a single indirect call through the code pointer at 0x104288bc,
 *   passing the first argument incremented by 0x14. No other operations, memory accesses,
 *   or side effects are visible in the pseudocode. The target of the indirect call is
 *   unknown, so the specific subsystem role cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_get_bank_table_ptr(int param_1,int param_2,int param_3)

{
  FUN_104288bc((int)(param_1 + 0x14), param_2, param_3);
  return;
}
