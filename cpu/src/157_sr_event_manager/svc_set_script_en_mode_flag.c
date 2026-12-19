/* @k10d svc_set_script_en_mode_flag @ 0x1046d78e
 * ServiceCtrl: MODSET[3] SCRIPT_EN_MODE — writes SRAM +0x10, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_set_script_en_mode_flag(int param_1, int param_2)

{
  int iVar1;
  
  write_pattern_to_offset_0x10(*(int *)(param_1 + 0x1c),param_2);
  iVar1 = **(int **)(param_1 + 0x18);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar1))[4].adj,1);
  return;
}
