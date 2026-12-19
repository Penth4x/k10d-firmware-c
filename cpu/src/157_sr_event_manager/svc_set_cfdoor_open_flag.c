/* @k10d svc_set_cfdoor_open_flag @ 0x1046d70a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — writes SRAM +0x08, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_set_cfdoor_open_flag(int param_1, int param_2)

{
  int iVar1;
  
  debug_flag_writer_0x08(*(int *)(param_1 + 0x1c),param_2);
  iVar1 = **(int **)(param_1 + 0x18);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar1))[4].adj,1);
  return;
}
