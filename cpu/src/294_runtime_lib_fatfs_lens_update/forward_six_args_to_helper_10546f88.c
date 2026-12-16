/* @k10d forward_six_args_to_helper_10546f88 @ 0x10546f88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after alloc_and_init_lens_fw_buffer 0x10546eea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int forward_six_args_to_helper_10546f88(int param_1, int param_2, void *param_3, uint32_t param_4, void *param_5)

{
  return alloc_and_init_lens_fw_buffer(0,param_1,param_2,param_3,param_5,0);
}
