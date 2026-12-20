/* @k10d check_division_result_within_limit @ 0x10478bb6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value via a helper and checks if a related value is within a limit derived
 *   from that value.
 * summary:
 *   Calls sd_dir_find_new to initialize a local array. Calls
 *   sdfs_locked_get_free_space with fields from param_1 and the local array, storing the result
 *   in iVar1. If iVar1 is non-zero, it checks if uStack_c is less than or equal to 150000
 *   divided by the first element of the local array plus 1. Returns 1 if the condition
 *   holds, 0 otherwise. Calls sd_dir_find_delete before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_dir_find.h"
#include "sdfs_locked.h"

uint32_t check_division_result_within_limit(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint auStack_14[2];
    uint uStack_c;
  } frame_;
  sd_dir_find_new((SdDirFind *)frame_.auStack_14);
  iVar1 = sdfs_locked_get_free_space((SdFsLocked *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint32_t *)(param_1 + 4), frame_.auStack_14);
  uVar2 = 0;
  if ((iVar1 != 0) && (uVar2 = 1, frame_.uStack_c <= 150000 / frame_.auStack_14[0] + 1)) {
    uVar2 = 0;
  }
  sd_dir_find_delete((SdDirFind *)frame_.auStack_14,2);
  return uVar2;
}
