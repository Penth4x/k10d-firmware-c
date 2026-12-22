/* @k10d clear_field_if_two_checks_pass_1047b55e @ 0x1047b55e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks two derived values from an object and clears a 4-byte field at offset 0x34 if
 *   both are non-zero.
 * summary:
 *   The function calls fat_drive_desc_is_valid with the value at param_1+0x48. If that
 *   result is non-zero, it calls decrement_counter_on_success with the value at
 *   param_1+0x50. If the second call also returns non-zero, it writes 0 to the 4-byte field
 *   at param_1+0x34. The specific roles of the callees and the object fields are not
 *   determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_d.h"

void clear_field_if_two_checks_pass_1047b55e(int param_1)

{
  int iVar1;
  
  iVar1 = fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48)));
  if ((iVar1 != 0) && (iVar1 = decrement_counter_on_success(*(int *)(param_1 + 0x50),**(uint **)(*(int *)(param_1 + 0x70) + 0xc)), iVar1 != 0)) {
    *(uint32_t *)(param_1 + 0x34) = 0;
  }
  return;
}
