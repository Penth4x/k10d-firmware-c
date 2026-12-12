/* @k10d FUN_1038202a @ 0x1038202a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 035_menu_item_manager (address-natural: after set_index_and_dispatch_event 0x10381fc0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10382042) overlaps instruction at (ram,0x10382040)
    */

int FUN_1038202a(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0x308001a;
  iVar4 = 0x3080038;
  iVar1 = 0;
  while ((param_2 != iVar3 && (iVar2 = iVar1 + 1, param_2 != iVar4))) {
    iVar4 = iVar4 + 1;
    iVar3 = iVar3 + 1;
    iVar1 = iVar2;
    if (5 < iVar2) {
      return 0;
    }
  }
  return iVar1 + 1;
}
