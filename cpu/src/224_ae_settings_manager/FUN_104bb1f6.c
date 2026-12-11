/* @k10d FUN_104bb1f6 @ 0x104bb1f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after free_if_flag_set_104bb1c2 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104bb1f6(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 7) = param_2;
  return;
}
