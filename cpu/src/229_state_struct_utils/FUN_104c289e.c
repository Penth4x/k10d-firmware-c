/* @k10d FUN_104c289e @ 0x104c289e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 229_state_struct_utils (address-natural: after read_struct_field_at_index_104c2890 0x104c2890)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104c289e(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2 + 0x1cc);
  } while (iVar1 != 0);
  return;
}
