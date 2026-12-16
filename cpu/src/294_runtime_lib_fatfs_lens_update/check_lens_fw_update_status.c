/* @k10d check_lens_fw_update_status @ 0x1053e63c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after free_linked_list_nodes 0x1053e5a2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_lens_fw_update_status(int param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  iVar1 = 0;
  while ((*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) != 1 || (((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1))[2] != param_1)))
  {
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 0x1c;
    if (0x13 < uVar2) {
      uVar2 = 0;
      iVar1 = 0;
      do {
        if (*(int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) == 1) {
          free_lens_fw_update_context((int *)((int)_DAT_800149fc/*SDRAM*/ + iVar1) + (uint)*(ushort *)(param_1 + 10) * 2 + 3);
        }
        uVar2 = uVar2 + 1;
        iVar1 = iVar1 + 0x1c;
      } while (uVar2 < 0x14);
      return 0;
    }
  }
  return 0xfffffff0;
}
