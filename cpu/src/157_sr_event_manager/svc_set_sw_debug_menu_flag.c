/* @k10d svc_set_sw_debug_menu_flag @ 0x1046d7d0
 * ServiceCtrl: MODSET[0x16] SW_DEBUG_MENU — writes SRAM +0x18 via debug_flag_writer_0x14, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_set_sw_debug_menu_flag(int param_1, int param_2)

{
  int iVar1;
  
  debug_flag_writer_0x14(*(int *)(param_1 + 0x1c),param_2);
  iVar1 = **(int **)(param_1 + 0x18);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar1))[4].adj,1);
  return;
}
