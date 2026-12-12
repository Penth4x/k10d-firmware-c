/* @k10d FUN_10520a94 @ 0x10520a94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 279_settings_handle_manager (address-natural: after call_helper_with_0x10005000 0x10520a80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10520a94(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x108;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffa5d48) = *(uint32_t *)(iVar2 + 0x1000c30c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
