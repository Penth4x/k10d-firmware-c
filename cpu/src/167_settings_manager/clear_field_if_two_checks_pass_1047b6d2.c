/* @k10d clear_field_if_two_checks_pass_1047b6d2 @ 0x1047b6d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two values derived from param_1 and clears a 4-byte field at offset 0x34 if both
 *   are non-zero.
 * summary:
 *   Calls fat_drive_desc_is_valid with param_1+0x48 and call_helper_on_field_c with the
 *   value at param_1+0x50. If both return non-zero, writes 0 to the 4-byte field at
 *   param_1+0x34. No other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_d.h"

void clear_field_if_two_checks_pass_1047b6d2(int param_1)

{
  int iVar1;
  uint *puVar3;
  
  /* the current request's payload (stock: ld @(0x70,p1); ld @(0xc,..)), its two words are the arguments */
  puVar3 = *(uint **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_helper_on_field_c(*(int *)(param_1 + 0x50),*puVar3 & 0xffff,puVar3[1]), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}
