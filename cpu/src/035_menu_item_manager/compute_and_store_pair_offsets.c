/* @k10d compute_and_store_pair_offsets @ 0x1038d05a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts data from two virtual objects, computes offsets relative to a 0x260 base, and
 *   stores the results back into the objects.
 * summary:
 *   The function calls menu_item_register twice to obtain two object pointers. It invokes
 *   virtual methods on these objects to retrieve data into local buffers. It then calls
 *   return_first_word_1045c514 and get_second_word_of_struct to process this data, passing
 *   the results to alloc_two_word_pair_1045bc2e with a base value of 0x260. Finally, it
 *   copies the computed 8-byte results into two separate 4-word arrays and calls virtual
 *   methods on the original objects to store these arrays, followed by cleanup calls to
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_store_pair_offsets(cls_10559dac *param_1)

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
  iVar3 = menu_item_register((int)param_1,0x3120007);
  iVar4 = menu_item_register((int)param_1,0x3120008);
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
