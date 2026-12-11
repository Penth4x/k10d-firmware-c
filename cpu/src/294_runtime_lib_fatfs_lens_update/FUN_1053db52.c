/* @k10d FUN_1053db52 @ 0x1053db52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after lens_fw_update_step_1053db22 0x1053db22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1053db52(int param_1,uint32_t *param_2)

{
  *param_2 = *(uint32_t *)(*(int *)(param_1 + 0x68) + 0x18);
  return 0;
}
