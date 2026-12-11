/* @k10d FUN_105309aa @ 0x105309aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 290_display_settings_init (address-natural: after get_or_init_singleton_10530978 0x10530978)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105309aa(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == -1) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_2 * 4 + -0x7ffeb7c4);
  }
  return uVar1;
}
