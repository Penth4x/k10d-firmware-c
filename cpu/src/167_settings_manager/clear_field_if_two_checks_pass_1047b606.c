/* @k10d clear_field_if_two_checks_pass_1047b606 @ 0x1047b606
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two derived values from an object and clears a 4-byte field if both are non-
 *   zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at offset 0x48 of the object
 *   passed in param_1. If that result is non-zero, it calls
 *   call_with_offset_c_field_10477e7a with the value at offset 0x50. If the second call
 *   also returns non-zero, it writes 0 to the 4-byte field at offset 0x34 of the object.
 *   The specific roles of the object and the two callee functions are not determinable from
 *   the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_d.h"

void clear_field_if_two_checks_pass_1047b606(int param_1)

{
  int iVar1;
  uint *puVar3;
  
  /* the current request's payload (stock: ld @(0x70,p1); ld @(0xc,..)), its two words are the arguments */
  puVar3 = *(uint **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = call_with_offset_c_field_10477e7a(*(int *)(param_1 + 0x50),*puVar3,puVar3[1]), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}
