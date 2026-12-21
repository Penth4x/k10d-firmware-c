/* @k10d compute_and_store_two_offsets @ 0x1045c1f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

void compute_and_store_two_offsets(uint32_t param_1,uint32_t *param_2,uint32_t param_3,uint32_t param_4,
                 int param_5)

{
  struct {   /* the stock frame: SP-0x1c .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_14[3];
    uint8_t _pad_14[8];
  } _frm;
  int iVar1;
  uint uVar2;
  uint32_t *puVar3;
  int iVar4;
  
  puVar3 = _frm.auStack_14 + 1;
  gui_point_new_default((GuiPoint *)(void *)puVar3);
  iVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_2);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(param_2 + 2));
  gui_point_set_x((GuiPoint *)(void *)puVar3, iVar1 + (uVar2 >> 1));
  iVar1 = gui_point_get_y((const GuiPoint *)(const void *)param_2);
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)(uintptr_t)(param_2 + 2));
  gui_point_set_y((GuiPoint *)(void *)puVar3, iVar1 + (uVar2 >> 1));
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1) = *(uint32_t *)((int)_frm.auStack_14 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  gui_point_delete((GuiPoint *)(void *)puVar3, 2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + param_5) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}
