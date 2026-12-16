/* @k10d call_lens_update_helper_1054705e @ 0x1054705e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after lens_fw_update_teardown 0x10547044)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void call_lens_update_helper_1054705e(int param_1,int param_2,int param_3,void *param_4,uint32_t param_5,
                 uint32_t param_6)

{
  iterate_lens_fw_blocks(param_1,param_2,param_3,param_4,1,param_5,param_6);
  return;
}
