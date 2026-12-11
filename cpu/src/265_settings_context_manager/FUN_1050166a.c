/* @k10d FUN_1050166a @ 0x1050166a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 265_settings_context_manager (address-natural: after clamp_index_to_fifteen_105015dc 0x105015dc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050166a(int param_1,uint16_t *param_2,uint16_t *param_3,uint32_t *param_4)

{
  *param_3 = *(uint16_t *)(param_1 + 0x36);
  *param_2 = *(uint16_t *)(param_1 + 0x34);
  *param_4 = *(uint32_t *)(param_1 + 0x38);
  return;
}
