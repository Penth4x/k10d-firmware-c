/* @k10d find_and_activate_lens_fw_entry @ 0x1053e4f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_lens_update_slot 0x1053e45e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t find_and_activate_lens_fw_entry(void)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  uintptr_t sp;
  int iStack_10;
  
  if (_DAT_800149fc/*SDRAM*/ == 0) {
    uVar1 = 0xfffffda7;
  }
  else {
    store_result_of_helper_call_1047f986(&iStack_10);
    uVar2 = 0;
    iVar3 = 0;
    do {
      piVar4 = (int *)((int)_DAT_800149fc/*SDRAM*/ + iVar3);
      if ((*piVar4 == 1) && (piVar4[1] == iStack_10)) {
        reset_lens_update_context(piVar4);
        break;
      }
      uVar2 = uVar2 + 1;
      iVar3 = iVar3 + 0x1c;
    } while (uVar2 < 0x14);
    uVar1 = 0;
  }
  return uVar1;
}
