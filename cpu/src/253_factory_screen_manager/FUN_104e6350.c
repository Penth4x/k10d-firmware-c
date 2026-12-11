/* @k10d FUN_104e6350 @ 0x104e6350
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 253_factory_screen_manager (address-natural: after append_char_to_buffer 0x104e630a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e6350(uint32_t *param_1,uint32_t param_2,uint8_t param_3)

{
  *param_1 = param_2;
  *(uint8_t *)(param_1 + 1) = param_3;
  return;
}
