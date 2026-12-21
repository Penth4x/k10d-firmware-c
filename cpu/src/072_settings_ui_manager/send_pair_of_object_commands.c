/* @k10d send_pair_of_object_commands @ 0x103d28fe
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 072_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Sends two sequential command payloads to a sub-object via virtual calls, selecting
 *   command IDs based on a setting value.
 * summary:
 *   Gates on param_2 == 0x1930014. Reads setting 0xa9 via setting_get; if <10 uses command
 *   IDs 0x1e8/0x230, else 0x1b8/0x200. For each, retrieves an object via
 *   menu_item_register, builds a payload with alloc_two_word_pair_1045bc2e, invokes virtual
 *   slot 2 on a sub-object, cleans up with free_heap_block_if_flagged_1045bc54, and
 *   triggers virtual slot 1. Returns 0x1930011.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "camera_settings_store.h"
#include "ui_screen_base.h"

/* WARNING: Instruction at (ram,0x103d2916) overlaps instruction at (ram,0x103d2914)
    */

uint32_t send_pair_of_object_commands(cls_105960c0 *param_1,int param_2)

{
  short sVar1;
  int iVar2;
  void *uVar3;
  int iVar4;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  if (param_2 == 0x1930014) {
    iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(param_1->field_0x8),0xa9);
    if (iVar2 < 10) {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x193000a);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x1e8, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x193000b);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x230, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
    else {
      iVar2 = menu_item_register((int)param_1->field_0x0,0x193000a);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x1b8, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
      iVar2 = menu_item_register((int)param_1->field_0x0,0x193000b);
      iVar4 = *(int *)(iVar2 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar3 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, 0x200, 0x198);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar2,uVar3);
      gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
    }
  }
  return 0x1930011;
}
