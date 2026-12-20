/* @k10d fat_formatter_compute_total_steps @ 0x1047ee14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls five helpers, sums their results, stores the total at param_1+0x2c, then calls a
 *   sixth helper.
 * summary:
 *   The function takes a pointer param_1 and invokes five small helper functions
 *   (fat_formatter_steps_mbr, fat_formatter_steps_boot,
 *   fat_formatter_steps_fsinfo, fat_formatter_root_dir_sectors, fat_formatter_steps_fats),
 *   most of which receive param_1 as an argument. It adds the integer results together
 *   (zero-extending the byte result from fat_formatter_root_dir_sectors) and writes the 32-bit
 *   sum to the field at offset 0x2c of the object pointed to by param_1. Finally it calls
 *   fat_formatter_progress_begin with param_1, likely to finalize or notify. No camera-
 *   specific subsystem is identifiable from the pseudocode or callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_formatter_compute_total_steps(void *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte bVar5;
  int iVar4;
  
  iVar1 = fat_formatter_steps_mbr();
  iVar2 = fat_formatter_steps_boot((int)param_1);
  iVar3 = fat_formatter_steps_fsinfo((int)param_1);
  bVar5 = fat_formatter_root_dir_sectors((int)param_1);
  iVar4 = fat_formatter_steps_fats((int)param_1);
  *(uint *)((int)param_1 + 0x2c) = iVar1 + iVar2 + iVar3 + (uint)bVar5 + iVar4;
  fat_formatter_progress_begin(param_1);
  return;
}
