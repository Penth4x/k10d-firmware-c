/* @k10d FUN_10429916 @ 0x10429916
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 107_settings_manager (address-natural: after validate_settings_block 0x10429902)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10429916(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x344;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(&DAT_8001ded8/*SDRAM*/ + iVar2) = *(uint32_t *)((char *)0x1000bfc5/*ROM*/ + iVar2 + 3);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
