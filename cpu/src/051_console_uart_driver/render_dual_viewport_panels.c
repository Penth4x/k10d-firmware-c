/* @k10d render_dual_viewport_panels @ 0x103b7272
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Builds and submits two sets of 2D graphics primitives (rectangles and text) to two
 *   separate display contexts.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and uses virtual
 *   calls to populate local buffers with drawing commands (likely text or shapes) from each
 *   object. It then calculates dimensions using return_first_word_1045c514 and submits the
 *   resulting primitives to the display pipeline via alloc_two_word_pair_1045bc2e and
 *   free_heap_block_if_flagged_1045bc54, followed by cleanup calls to
 *   free_heap_if_flagged_1045c402. The structure suggests updating two distinct UI regions
 *   or viewports, possibly for a split-screen or dual-status display.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void render_dual_viewport_panels(void *param_1)

{
  short sVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  /* stock frame offsets 0x5c..0x28: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* puStack_5c;
    uint8_t auStack_58[4];
    uint32_t auStack_54[11];
  } frame_;
  struct {   /* stock frame layout: SP-0x28 .. SP-0x8 (0x20 bytes) */
    uint32_t uStack_28;  /* +0x00 */
    uint32_t auStack_24[5];  /* +0x04 */
    uint8_t auStack_10[8];  /* +0x18 */
  } _cfg_28;
  
  iVar3 = (int)param_1 + 8;
  iVar4 = menu_item_register(iVar3,0x2030058);
  iVar5 = menu_item_register(iVar3,0x203005a);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (_cfg_28.auStack_10,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)((int)frame_.auStack_54 + iVar6) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 0x10);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (_cfg_28.auStack_10,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 8) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 0x10);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  puVar2 = frame_.auStack_54 + 3;
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
  frame_.puStack_5c = frame_.auStack_54 + 1;
  iVar7 = gui_size_get_width((const GuiSize *)(const void *)frame_.puStack_5c);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 5), (0x260 - iVar6) - iVar7, 0x198);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)puVar2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 7), 0x260 - iVar6, 0x198);
  iVar7 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar7 + 0x10);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 0x10);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(iVar7))[2].fn)(sVar1 + iVar4,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar4 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)frame_.auStack_54 + iVar6 + 0x18);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar5,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar4 = menu_item_register(iVar3,0x2030059);
  iVar5 = menu_item_register(iVar3,0x203005b);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (frame_.auStack_54 + 9,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (&_cfg_28.uStack_28,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  iVar3 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_54 + 9));
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), (0x260 - iVar6) - iVar3, 0x168);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_28.uStack_28);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 0x260 - iVar6, 0x168);
  iVar3 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar7 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6);
    iVar6 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(iVar4 + sVar1,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  iVar3 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar4 = iVar6 + -4;
    *(uint32_t *)(frame_.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_cfg_28.auStack_24 + iVar6 + 8);
    iVar6 = iVar4;
  } while (iVar4 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar5,frame_.auStack_58);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_58, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_cfg_28.auStack_24 + 1), 2);
  gui_size_delete((GuiSize *)(void *)&_cfg_28.uStack_28, 2);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_54 + 9), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 7), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_54 + 5), 2);
  gui_size_delete((GuiSize *)(void *)puVar2, 2);
  gui_size_delete((GuiSize *)(void *)frame_.puStack_5c, 2);
  return;
}
