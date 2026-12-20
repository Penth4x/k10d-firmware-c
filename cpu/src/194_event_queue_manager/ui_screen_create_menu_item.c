/* @k10d ui_screen_create_menu_item @ 0x10492012
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_event_mgr.h"

uint32_t ui_screen_create_menu_item(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = get_ui_root_object();
  uVar1 = FUN_1052affe((int *)(uVar1), (int)(param_2), (int)(param_3), (int)(param_4));
  iVar2 = (uintptr_t)(osd_event_entry_new((OsdEventEntry *)0x0));
  (((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].fn)(((vtbl_entry*)(*(int *)(iVar2 + 8)))[2].adj + iVar2,uVar1);
  iVar3 = *(int *)(*(int *)(param_1 + 0xc) + 8);
  (((vtbl_entry*)(iVar3))[8].fn)(*(int *)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar3))[8].adj,iVar2);
  return uVar1;
}
