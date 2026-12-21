/* @k10d FUN_104ae880 @ 0x104ae880
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 213_settings_manager (address-natural: after destroy_object_and_free_members 0x104ae782)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void scsi_cmd_mgr_set_ext_arg(int param_1,uint32_t param_2)

{
  *(uint32_t *)(*(int *)(*(int *)(param_1 + 8) + 0x30) + 0x20) = param_2;
  return;
}
