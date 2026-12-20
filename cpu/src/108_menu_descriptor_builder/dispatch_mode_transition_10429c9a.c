/* @k10d dispatch_mode_transition_10429c9a @ 0x10429c9a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Checks a state value and dispatches to one of two handlers based on a flag byte,
 *   returning status codes.
 * summary:
 *   Reads a flag byte at offset 0x859 of param_3 and calls settings_snap_set_header_b to
 *   reset it. Calls cpucom_status_ctx_get_field with a pointer from param_1+0x14 to get a
 *   state value. If the state is 2 or 3, it branches on the flag: if 0, calls
 *   populate_eight_entry_array; if 1, calls extract_three_values_from_object. Both branches
 *   pass the result of settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3)) to the handler and write the result back
 *   via settings_snap_set_header_b. Returns 0 on success, 0x83 if flag is invalid, or
 *   0x84 if state is not 2/3.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"

uint32_t dispatch_mode_transition_10429c9a(int param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\0') {
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = populate_eight_entry_array((int)(param_1),(int *)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
      uVar4 = 0;
    }
    else if (cVar1 == '\x01') {
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = extract_three_values_from_object((int)(param_1),(int *)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
      uVar4 = 0;
    }
    else {
      uVar4 = 0x83;
    }
  }
  else {
    uVar4 = 0x84;
  }
  return uVar4;
}
