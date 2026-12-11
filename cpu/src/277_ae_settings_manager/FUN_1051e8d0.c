/* @k10d FUN_1051e8d0 @ 0x1051e8d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 277_ae_settings_manager (address-natural: after set_second_byte_of_struct 0x1051e8ca)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1051e8d0(int param_1,uint8_t param_2,uint8_t param_3)

{
  *(uint8_t *)(param_1 + 2) = param_2;
  *(uint8_t *)(param_1 + 3) = param_3;
  return;
}
