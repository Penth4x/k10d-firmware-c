/* @k10d register_menu_item_pair_10379ee8 @ 0x10379ee8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves two object pointers, invokes virtual methods on each, and passes results to
 *   helper functions.
 * summary:
 *   The function calls menu_item_register twice to obtain two object pointers. It then
 *   performs virtual calls on both objects using offsets 0x1c, 0x2c, and 0x14, passing
 *   stack-allocated buffers as arguments. The results are processed by
 *   return_first_word_1045c514, get_second_word_of_struct, and
 *   alloc_two_word_pair_1045bc2e, followed by cleanup calls to
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402. The specific
 *   subsystem is not identifiable from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void register_menu_item_pair_10379ee8(cls_10558830 *param_1)

{
  short sVar1;
  vtbl_entry *psVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint32_t uVar7;
  int iVar8;
  /* stock frame offsets 0x54..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_54;
    uint8_t auStack_50[8];
    uint32_t auStack_48[2];
    uint32_t auStack_40[2];
    uint32_t auStack_38[2];
    uint32_t auStack_30[1];
    uint32_t auStack_2c[9];
  } frame_;
  iVar3 = menu_item_register((int)param_1,0x301009f);
  iVar4 = menu_item_register((int)param_1,0x30100a0);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (frame_.auStack_48,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (frame_.auStack_40,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  frame_.iStack_54 = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (frame_.auStack_38,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  psVar2 = (vtbl_entry *)(*(int *)(iVar4 + 0xc) + frame_.iStack_54);
  (psVar2->fn)(frame_.auStack_30,psVar2->adj + iVar4);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_40);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_48);
  uVar7 = gui_point_get_y((const GuiPoint *)(const void *)frame_.auStack_38);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), (0x260 - iVar5) - iVar6, uVar7);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_40);
  uVar7 = gui_point_get_y((const GuiPoint *)(const void *)frame_.auStack_30);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 0x260 - iVar5, uVar7);
  iVar6 = *(int *)(iVar3 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)(frame_.auStack_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(iVar3 + sVar1,frame_.auStack_50);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_50, 2);
  iVar6 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(frame_.auStack_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar4,frame_.auStack_50);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_50, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_30, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
  gui_size_delete((GuiSize *)(void *)frame_.auStack_40, 2);
  gui_size_delete((GuiSize *)(void *)frame_.auStack_48, 2);
  return;
}
