/* @k10d copy_two_words_from_param2 @ 0x104c3f08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 231_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

void copy_two_words_from_param2(int param_1,int param_2)

{
  struct {   /* the stock frame: SP-0x20 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_18[3];
    uint8_t _pad_14[12];
  } _frm;
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
  gui_size_new((GuiSize *)(void *)(uintptr_t)(_frm.auStack_18 + 1), uVar1 & 0xffff, uVar2 & 0xffff);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4) = *(uint32_t *)((int)_frm.auStack_18 + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(_frm.auStack_18 + 1), 2);
  iVar4 = 8;
  do {
    iVar3 = iVar4 + -4;
    *(uint32_t *)(iVar3 + param_1) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar4);
    iVar4 = iVar3;
  } while (iVar3 != 0);
  return;
}
