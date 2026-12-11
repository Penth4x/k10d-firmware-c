/* @k10d FUN_1047f46a @ 0x1047f46a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 170_settings_manager (address-natural: after copy_or_zero_buffer 0x1047f3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1047f46a(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  *(uint8_t *)(iVar1 + 0x1fe) = 0x55;
  *(uint8_t *)(iVar1 + 0x1ff) = 0xaa;
  return;
}
