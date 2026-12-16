/* @k10d get_lens_fw_update_offset @ 0x10538c70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_and_link_lens_fw_record 0x10538b88)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int get_lens_fw_update_offset(uint32_t param_1,int *param_2)

{
  int iVar1;
  uintptr_t sp;
  int iStack_10;
  
  iVar1 = check_lens_fw_id_in_list(param_1,&iStack_10);
  if (iVar1 == 0) {
    iVar1 = 0;
    *param_2 = iStack_10 + 8;
  }
  return iVar1;
}
