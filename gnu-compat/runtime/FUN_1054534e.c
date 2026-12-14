/* @k10d FUN_1054534e @ 0x1054534e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compare_buffer_bytes 0x1054532e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */
/* WARNING: Instruction at (ram,0x10545360) overlaps instruction at (ram,0x1054535e)
    */

void FUN_1054534e(int param_1,int param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = -1;
  do {
    iVar3 = iVar3 + 1;
    if (param_3 < 1) {
      return;
    }
    cVar1 = *(char *)(iVar3 + param_2);
    *(char *)(iVar3 + param_1) = cVar1;
    iVar2 = param_3 + -1;
    param_3 = param_3 + -1;
  } while (cVar1 != '\0');
  while( true ) {
    iVar3 = iVar3 + 1;
    if (iVar2 < 1) break;
    *(uint8_t *)(iVar3 + param_1) = 0;
    iVar2 = iVar2 + -1;
  }
  return;
}
