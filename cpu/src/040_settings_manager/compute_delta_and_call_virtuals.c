/* @k10d compute_delta_and_call_virtuals @ 0x1039cf04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

/* WARNING: Type propagation algorithm not settling */

int compute_delta_and_call_virtuals(uint32_t param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* puStack_34;
    uint8_t auStack_30[8];
    uint32_t auStack_28[2];
    uint8_t auStack_20[24];
  } frame_;
  int iVar5;
  
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[5].fn)
            (&frame_.auStack_28[0],((vtbl_entry*)(*(int *)(param_2 + 0xc)))[5].adj + param_2);
  frame_.puStack_34 = &frame_.auStack_28[0];
  iVar3 = gui_size_get_width((const GuiSize *)(const void *)frame_.puStack_34);
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[3].fn)
            (frame_.auStack_20,((vtbl_entry*)(*(int *)(param_2 + 0xc)))[3].adj + param_2);
  gui_point_set_x((GuiPoint *)(void *)frame_.auStack_20, param_3 - iVar3);
  iVar2 = *(int *)(param_2 + 0xc);
  sVar1 = *(short *)(iVar2 + 0x10);
  iVar5 = 8;
  do {
    iVar4 = iVar5 + -4;
    *(uint32_t *)(frame_.auStack_30 + iVar5 + -4) = *(uint32_t *)((int)&frame_.auStack_28[1] + iVar5);
    iVar5 = iVar4;
  } while (iVar4 != 0);
  (((vtbl_entry*)(iVar2))[2].fn)(sVar1 + param_2,frame_.auStack_30);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_30, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_size_delete((GuiSize *)(void *)frame_.puStack_34, 2);
  return param_3 - iVar3;
}
