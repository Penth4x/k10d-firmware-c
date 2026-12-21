/* @k10d FUN_104ae85c @ 0x104ae85c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 213_settings_manager (address-natural: after destroy_object_and_free_members 0x104ae782)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void scsi_cmd_mgr_set_transport(int param_1,uint32_t param_2)

{
  uint uVar1;
  int iVar2;
  
  **(uint32_t **)(param_1 + 0xc) = param_2;
  uVar1 = 0;
  **(uint32_t **)(param_1 + 0x10) = param_2;
  do {
    iVar2 = uVar1 * 4;
    uVar1 = uVar1 + 1 & 0xff;
    **(uint32_t **)(*(int *)(param_1 + 8) + iVar2) = param_2;
  } while (uVar1 < 0xd);
  return;
}
