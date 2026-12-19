/* @k10d svc_set_debug_mode_flag @ 0x1046d6c8
 * ServiceCtrl: MODSET[0] DEBUG_MODE — writes SRAM +0x1c, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_set_debug_mode_flag(int param_1, int param_2)

{
  int iVar1;
  
  debug_flag_writer_0x1c(*(int *)(param_1 + 0x1c),param_2);
  iVar1 = **(int **)(param_1 + 0x18);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar1))[4].adj,1);
  return;
}
