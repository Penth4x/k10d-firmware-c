/* @k10d FUN_10493056 @ 0x10493056
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 196_settings_event_handler (address-natural: after copy_four_words_and_set_flag 0x10493040)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10493056(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(iVar1 + param_2 + 0x10);
  } while (iVar1 != 0);
  return;
}
