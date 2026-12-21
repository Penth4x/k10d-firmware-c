/* @k10d compute_and_send_two_offsets_103778fa @ 0x103778fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from objects, computes offsets relative to 0x260, and sends the
 *   results via virtual calls.
 * summary:
 *   The function retrieves two object pointers using menu_item_register. It invokes virtual
 *   methods on these objects to populate local buffers, then uses
 *   return_first_word_1045c514 and get_second_word_of_struct to extract numeric values. It
 *   calculates offsets (0x260 - value) and stores them in a local array. Finally, it copies
 *   these computed values into a temporary buffer and sends them to the objects via virtual
 *   calls at offset 0x14, followed by cleanup calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_offsets_103778fa(cls_105586cc *param_1)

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
  iVar3 = menu_item_register((int)param_1,0x3000054);
  iVar4 = menu_item_register((int)param_1,0x3000055);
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
