/* @k10d dispatch_virtual_method_on_object_1047ce52 @ 0x1047ce52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object pointer using a vtable offset of 0x5c.
 * summary:
 *   The function calls three helper functions (settings_snap_set_header_b,
 *   map_mode_index_to_flag_1047cfd6, settings_snap_set_word) with the input parameters.
 *   It then dereferences a pointer at offset 0x28 of param_1 to obtain a vtable pointer and
 *   invokes the virtual method at offset 0x5c (slot 11) with param_2 and param_3 as
 *   arguments. The return value of the virtual call is returned to the caller.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

uint32_t dispatch_virtual_method_on_object_1047ce52(int param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
  uVar1 = map_mode_index_to_flag_1047cfd6(param_1);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar1, 0);
  iVar2 = **(int **)(param_1 + 0x28);
  uVar1 = (((vtbl_entry*)(iVar2))[11].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[11].adj,param_2,param_3)
  ;
  return uVar1;
}
