/* @k10d compute_and_send_two_offsets_103aa31a @ 0x103aa31a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 047_debug_scaling_menu (unit names are model-proposed)
 * purpose:
 *   Retrieves two object pointers, invokes virtual methods to populate local buffers,
 *   calculates size differences, and sends the results via virtual calls.
 * summary:
 *   The function calls menu_item_register twice with param_1 + 8 to obtain two object
 *   pointers. It then invokes virtual slot 5 (offset 0x2c) on each object's vtable to fill
 *   local stack buffers. It calls return_first_word_1045c514 on these buffers to get
 *   integer values, computes differences from 0x260, and passes them to
 *   alloc_two_word_pair_1045bc2e. Finally, it copies 8 bytes from the results into a
 *   temporary buffer and sends them via virtual slot 2 (offset 0x14) on the original
 *   objects, followed by cleanup calls to free_heap_block_if_flagged_1045bc54 and
 *   free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_offsets_103aa31a(void *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  /* stock frame offsets 0x3c..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* puStack_3c;
    uint8_t auStack_38[8];
    uint32_t auStack_30[2];
  } frame_;
  struct {   /* stock frame layout: SP-0x28 .. SP-0x8 (0x20 bytes) */
    uint32_t uStack_28;  /* +0x00 */
    uint32_t auStack_24[7];  /* +0x04 */
  } _cfg_28;
  
  iVar2 = menu_item_register((int)param_1 + 8,0x2000048);
  iVar3 = menu_item_register((int)param_1 + 8,0x2000049);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[5].fn)
            (frame_.auStack_30,((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[5].adj + iVar2);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (&_cfg_28.uStack_28,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  iVar4 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  frame_.puStack_3c = frame_.auStack_30;
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)frame_.puStack_3c);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), (0x260 - iVar4) - iVar5, 0x198);
  iVar4 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 0x260 - iVar4, 0x198);
  iVar5 = *(int *)(iVar2 + 0xc);
  sVar1 = *(short *)(iVar5 + 0x10);
  iVar4 = 8;
  do {
    iVar6 = iVar4 + -4;
    *(uint32_t *)(frame_.auStack_38 + iVar4 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar4);
    iVar4 = iVar6;
  } while (iVar6 != 0);
  (((vtbl_entry*)(iVar5))[2].fn)(iVar2 + sVar1,frame_.auStack_38);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
  iVar5 = *(int *)(iVar3 + 0xc);
  sVar1 = *(short *)(iVar5 + 0x10);
  iVar4 = 8;
  do {
    iVar2 = iVar4 + -4;
    *(uint32_t *)(frame_.auStack_38 + iVar4 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar4 + 8);
    iVar4 = iVar2;
  } while (iVar2 != 0);
  (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,frame_.auStack_38);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_38, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), 2);
  gui_size_delete((GuiSize *)(void *)&_cfg_28.uStack_28, 2);
  gui_size_delete((GuiSize *)(void *)frame_.puStack_3c, 2);
  return;
}
