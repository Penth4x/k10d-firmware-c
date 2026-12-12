/* @k10d FUN_10540680 @ 0x10540680
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 116 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_blocks_to_device 0x10540342)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_10540680(uint32_t param_1,int param_2)

{
  int iVar1;
  uintptr_t sp;
  int *piStack_10;
  
  if (param_2 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = FUN_10538c70((uint32_t)(param_1), (int *)(&piStack_10));
    if (iVar1 == 0) {
      if (*(int *)(*piStack_10 + 8) == 1) {
        iVar1 = *(int *)(*piStack_10 + 0xc);
        if (*(short *)(*(int *)(iVar1 + 100) + 0xe) == 0) {
          iVar1 = FUN_10539a62((void *)(iVar1), (int)(piStack_10), (uint32_t)(param_2));
          if ((iVar1 != 0) && (iVar1 == -2)) {
            iVar1 = 1;
          }
        }
        else {
          iVar1 = -6;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}
