/* @k10d FUN_1047796e @ 0x1047796e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 167_settings_manager (address-natural: after format_integer_as_four_digits_10477702 0x10477702)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
char * FUN_1047796e(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 1;
  iVar2 = 0;
  do {
    iVar1 = iVar2;
    iVar3 = param_1 + 0x1e;
    *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + param_1);
    *(uint8_t *)(iVar1 + 1 + iVar3) = *(uint8_t *)(iVar1 + 1 + param_1);
    iVar2 = iVar1 + 3;
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar1 + 2 + iVar3) = *(uint8_t *)(iVar1 + 2 + param_1);
  } while (-1 < iVar4);
  *(uint8_t *)(iVar2 + param_1 + 0x1e) = *(uint8_t *)(iVar2 + param_1);
  *(uint8_t *)(param_1 + 0x1e + iVar1 + 4) = 0;
  /* stock 0x10477996/98: r4 = param_1 + 0x1e at the return -- the copied, terminated name */
  return (char *)(param_1 + 0x1e);
}
