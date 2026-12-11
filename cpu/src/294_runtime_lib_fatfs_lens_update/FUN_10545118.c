/* @k10d FUN_10545118 @ 0x10545118
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compare_byte_arrays 0x10545108)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10545118(int param_1,int param_2,int param_3)

{
  bool bVar1;
  int r0_in;
  int iVar2;
  int r13_in;
  char in_ZF;
  
  do {
    r13_in = r13_in + 1;
    iVar2 = param_3 + -1;
    if (in_ZF != '\x01') {
      return r0_in;
    }
    bVar1 = 0 < param_3;
    r0_in = (uint)*(byte *)(r13_in + param_1) - (uint)*(byte *)(r13_in + param_2);
    in_ZF = r0_in == 0;
    param_3 = iVar2;
  } while (bVar1 && iVar2 != 0);
  return r0_in;
}
