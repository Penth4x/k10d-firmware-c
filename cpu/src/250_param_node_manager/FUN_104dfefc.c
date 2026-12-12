/* @k10d FUN_104dfefc @ 0x104dfefc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 250_param_node_manager (address-natural: after initialize_exposure_params 0x104dfe04)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104dfefc(int param_1)

{
  *(uint16_t *)(param_1 + 4) = 0;
  *(uint32_t *)(param_1 + 0x44) = 0;
  *(uint32_t *)(param_1 + 0x48) = 0;
  return;
}
