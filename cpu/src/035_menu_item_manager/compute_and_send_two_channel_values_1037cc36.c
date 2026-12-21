/* @k10d compute_and_send_two_channel_values_1037cc36 @ 0x1037cc36
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from objects, computes derived metrics, and sends 8-byte payloads
 *   to both.
 * summary:
 *   The function retrieves two object pointers via menu_item_register. It invokes virtual
 *   methods on these objects to populate local buffers, then uses
 *   return_first_word_1045c514 and get_second_word_of_struct to calculate values stored in
 *   auStack_2c. It constructs two 8-byte messages from these calculated values and sends
 *   them via virtual calls (slot 2) on the original objects. Finally, it releases the local
 *   resources using free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_channel_values_1037cc36(cls_10558c04 *menu_ctx)

{
  short sVar1;
  vtbl_entry *vtbl_slot3;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint32_t second_word;
  int copy_idx2;
  /* stock frame offsets 0x54..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_54;
    uint8_t pad_0_[8];
    uint32_t auStack_48[2];
    uint32_t auStack_40[2];
    uint32_t auStack_38[2];
    uint32_t auStack_30[1];
    uint32_t auStack_2c[9];
  } frame_;
  uint8_t local_50 [8];
  iVar3 = menu_item_register((int)menu_ctx,0x306002c);
  iVar4 = menu_item_register((int)menu_ctx,0x306002d);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (frame_.auStack_48,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (frame_.auStack_40,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  frame_.iStack_54 = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (frame_.auStack_38,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  vtbl_slot3 = (vtbl_entry *)(*(int *)(iVar4 + 0xc) + frame_.iStack_54);
  (vtbl_slot3->fn)(frame_.auStack_30,vtbl_slot3->adj + iVar4);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_40);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_48);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)frame_.auStack_38);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), (0x260 - iVar5) - iVar6, second_word);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_40);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)frame_.auStack_30);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 0x260 - iVar5, second_word);
  iVar6 = *(int *)(iVar3 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    copy_idx2 = iVar5 + -4;
    *(uint32_t *)(local_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5);
    iVar5 = copy_idx2;
  } while (copy_idx2 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(iVar3 + sVar1,local_50);
  gui_point_delete((GuiPoint *)(void *)local_50, 2);
  iVar6 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(local_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar4,local_50);
  gui_point_delete((GuiPoint *)(void *)local_50, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_30, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
  gui_size_delete((GuiSize *)(void *)frame_.auStack_40, 2);
  gui_size_delete((GuiSize *)(void *)frame_.auStack_48, 2);
  return;
}
