/* @k10d dispatch_mode_parameter_update_10405fc2 @ 0x10405fc2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Selects one of seven parameter-update paths based on param_2 and invokes a virtual
 *   method to apply the change.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and performs a
 *   virtual call to slot 1 with argument 1. It then switches on param_2 (0-6) to select a
 *   specific virtual method offset (ranging from 0xec to 0x7e) and a corresponding data
 *   offset. Each case copies 8 bytes of data, calls a virtual method to process it, and
 *   invokes free_heap_block_if_flagged_1045bc54. The function cleans up local objects
 *   before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void dispatch_mode_parameter_update_10405fc2(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  struct {   /* stock frame layout: SP-0x58 .. SP-0x8 (0x50 bytes, merged) */
    uint32_t uStack_58;  /* +0x00 */
    uint32_t auStack_54[4];  /* +0x04 */
    uint32_t uStack_44;  /* +0x14 */
    uint8_t local_40[4];  /* +0x18 */
    uint32_t uStack_3c;  /* +0x1c */
    uint8_t local_38[4];  /* +0x20 */
    uint32_t uStack_34;  /* +0x24 */
    uint8_t local_30[4];  /* +0x28 */
    uint32_t uStack_2c;  /* +0x2c */
    uint8_t local_28[4];  /* +0x30 */
    uint32_t uStack_24;  /* +0x34 */
    uint8_t local_20[4];  /* +0x38 */
    uint32_t uStack_1c;  /* +0x3c */
    uint8_t local_18[4];  /* +0x40 */
    uint32_t uStack_14;  /* +0x44 */
    uint8_t local_10[8];  /* +0x48 */
  } _cfg_58;
  
  iVar3 = menu_item_register(param_1,0x316004e);
  iVar4 = menu_item_register(param_1,0x316004f);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (&_cfg_58.uStack_58,iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj);
  puVar2 = _cfg_58.auStack_54 + 1;
  gui_point_new((GuiPoint *)(void *)puVar2, 0, 0);
  switch(param_2) {
  case 0:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x36, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_44 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_40);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_40, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 1:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x42, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_3c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_38);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_38, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 2:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x4e, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_34 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_30);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_30, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 3:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,2);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x5a, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_2c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_28);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_28, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 4:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x66, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_24 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_20);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_20, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 5:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x72, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_1c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_18);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_18, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 6:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = gui_point_get_x((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    iVar5 = gui_point_get_y((const GuiPoint *)(const void *)&_cfg_58.uStack_58);
    gui_point_set((GuiPoint *)(void *)puVar2, iVar3 + 0x7e, iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_58.uStack_14 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_58.local_10);
    gui_point_delete((GuiPoint *)(void *)_cfg_58.local_10, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  default:
  }
  gui_point_delete((GuiPoint *)(void *)puVar2, 2);
  gui_point_delete((GuiPoint *)(void *)&_cfg_58.uStack_58, 2);
  return;
}
