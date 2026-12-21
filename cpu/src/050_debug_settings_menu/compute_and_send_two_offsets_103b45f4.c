/* @k10d compute_and_send_two_offsets_103b45f4 @ 0x103b45f4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 050_debug_settings_menu (unit names are model-proposed)
 * purpose:
 *   Computes two 32-bit values from object state and sends them via virtual calls to two
 *   objects.
 * summary:
 *   The function retrieves two object pointers from param_1+8, calls a virtual method (slot
 *   5) on each to populate local buffers, and then calls return_first_word_1045c514 on
 *   those buffers to get integer values. It uses alloc_two_word_pair_1045bc2e to compute
 *   two results (0x260 - val1 - val2 and 0x260 - val1) and stores them in a local array.
 *   Finally, it copies these computed values into a temporary buffer and sends them via
 *   virtual method (slot 2) calls to the two objects, followed by cleanup calls to
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402. The specific
 *   camera subsystem is not identifiable from the provided callees or code structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_offsets_103b45f4(void *param_1)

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
  
  iVar2 = menu_item_register((int)param_1 + 8,0x2040037);
  iVar3 = menu_item_register((int)param_1 + 8,0x2040039);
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
