/* @k10d FUN_104dfdfe @ 0x104dfdfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 250_param_node_manager (address-natural: after process_buffer_state_transition_104dfc94 0x104dfc94)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104dfdfe(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x48) = param_2;
  return;
}
