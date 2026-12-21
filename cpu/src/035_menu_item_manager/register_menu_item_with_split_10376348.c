/* @k10d register_menu_item_with_split_10376348 @ 0x10376348
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves an object, invokes three virtual methods on it, and conditionally calls a
 *   fourth virtual method based on 16-bit fields in param_1.
 * summary:
 *   The function calls menu_item_register to obtain a base pointer, then uses Cfront
 *   virtual call idioms to invoke methods at vtable offsets 0xc, 0x1c, and 0x2c. It reads
 *   two 16-bit values from param_1 (at offsets 0x28 and 0x2c) and, if non-zero, calls a
 *   virtual method at offset 0xf4 with specific arguments derived from the initial calls
 *   and the field values. Finally, it calls two cleanup functions on the stack-allocated
 *   structures.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void register_menu_item_with_split_10376348(int param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint16_t uVar4;
  vfn_menu_rect_t pcVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint32_t uVar9;
  int iVar10;
  /* stock frame offsets 0x60..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_60[8];
    uint8_t pad_0_[48];
    uint32_t auStack_28[2];
    uint32_t auStack_20[6];
  } frame_;
  iVar6 = menu_item_register(param_1,0x30200f2);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar6 + 0xc) + 8) + iVar6,1);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[3].fn)
            (frame_.auStack_28,((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[3].adj + iVar6);
  (((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[5].fn)
            (frame_.auStack_20,iVar6 + ((vtbl_entry*)(*(int *)(iVar6 + 0xc)))[5].adj);
  uVar7 = gui_point_get_x((const GuiPoint *)(const void *)frame_.auStack_28);
  uVar8 = gui_point_get_y((const GuiPoint *)(const void *)frame_.auStack_28);
  uVar9 = gui_size_get_width((const GuiSize *)(const void *)frame_.auStack_20);
  iVar6 = gui_size_get_height((const GuiSize *)(const void *)frame_.auStack_20);
  compute_window_split_offsets((uint32_t *)(param_1),iVar6,*(uint16_t *)(param_1 + 0x44),*(uint16_t *)(param_1 + 0x46));
  uVar2 = *(uint *)(param_1 + 0x28);
  uVar3 = *(uint *)(param_1 + 0x2c);
  iVar10 = menu_item_register(param_1,0x30200f3);
  uVar7 = uVar7 & 0xffff;
  uVar4 = (uint16_t)uVar9;
  if ((uVar2 & 0xffff) != 0) {
    pcVar5 = *(vfn_menu_rect_t *)(*(int *)(iVar10 + 0xc) + 0xf4);
    sVar1 = *(short *)(*(int *)(iVar10 + 0xc) + 0xf0);
    pcVar5(sVar1 + iVar10,0,uVar7,uVar8 & 0xffff,(uint16_t)(uVar4),(uint16_t)((short)uVar2));
    (((vtbl_entry*)(*(int *)(iVar10 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar10 + 0xc) + 8) + iVar10,1);
  }
  iVar10 = menu_item_register(param_1,0x30200f4);
  uVar8 = (uVar8 & 0xffff) + (uVar2 & 0xffff) & 0xffff;
  if ((uVar3 & 0xffff) != 0) {
    pcVar5 = *(vfn_menu_rect_t *)(*(int *)(iVar10 + 0xc) + 0xf4);
    sVar1 = *(short *)(*(int *)(iVar10 + 0xc) + 0xf0);
    pcVar5(sVar1 + iVar10,0x19,uVar7,uVar8,(uint16_t)(uVar4),(uint16_t)((short)uVar3));
    (((vtbl_entry*)(*(int *)(iVar10 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar10 + 0xc) + 8) + iVar10,1);
  }
  iVar10 = menu_item_register(param_1,0x30200f5);
  uVar2 = iVar6 - (uVar2 + uVar3);
  if ((uVar2 & 0xffff) != 0) {
    sVar1 = *(short *)(*(int *)(iVar10 + 0xc) + 0xf0);
    pcVar5 = *(vfn_menu_rect_t *)(*(int *)(iVar10 + 0xc) + 0xf4);
    pcVar5(sVar1 + iVar10,0,uVar7,uVar8 + (uVar3 & 0xffff) & 0xffff,(uint16_t)(uVar4),(uint16_t)((short)uVar2));
    (((vtbl_entry*)(*(int *)(iVar10 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar10 + 0xc) + 8) + iVar10,1);
  }
  gui_size_delete((GuiSize *)(void *)frame_.auStack_20, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_28, 2);
  return;
}
