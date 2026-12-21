/* @k10d compute_exposure_timing_params @ 0x103a3558
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calculates shutter and aperture timing values based on exposure mode and sensor data.
 * summary:
 *   The function reads exposure mode and sensor parameters from the object at param_1. It
 *   performs arithmetic to derive timing values (likely shutter duration and aperture
 *   steps) using a base value of 0x150 (336) and offsets. It then constructs two data
 *   structures via alloc_two_word_pair_1045bc2e and alloc_two_word_pair_1045c3dc and passes
 *   them to a virtual method and gui_rect_set_size, likely to configure the exposure
 *   mechanism.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_rect.h"
#include "ui_screen_base.h"

void compute_exposure_timing_params(int param_1)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  void *uVar5;
  uint uVar6;
  int iVar7;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;
  iVar4 = menu_item_register(param_1 + 8,0x2010025);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,0);
  uVar3 = (uint)*(byte *)(param_1 + 0x42);
  if (((uVar3 == 0) || (*(char *)(param_1 + 0x41) == '\x01')) ||
     (*(char *)(param_1 + 0x41) == '\x02')) {
    iVar2 = 0x60;
    if (*(char *)(param_1 + 0x4e) == '\0') {
      iVar2 = 0x90;
    }
    uVar6 = (uint)*(ushort *)(param_1 + 0x4a);
    iVar7 = ((0x150 - iVar2) * 100) / (int)(*(ushort *)(param_1 + 0x48) - uVar6);
    if (uVar3 == 0) {
      uVar3 = (uint)*(ushort *)(param_1 + 0x50 + (uint)*(byte *)(param_1 + 0x45) * 2);
      uVar6 = ((iVar7 * (uVar3 - uVar6)) / 100 + iVar2) - 4 & 0xffff;
      uVar3 = (iVar7 * (*(ushort *)(param_1 + 0x50 + (uint)*(byte *)(param_1 + 0x44) * 2) - uVar3))
              / 100 + 8 & 0xffff;
    }
    else {
      uVar6 = ((iVar7 * (*(ushort *)(param_1 + 0x50 + uVar3 * 2) - uVar6)) / 100 + iVar2) - 8;
      uVar3 = 0x10;
    }
    iVar2 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar2 + 0x10);
    uVar5 = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, 0x248, uVar6);
    (((vtbl_entry*)(iVar2))[2].fn)(sVar1 + iVar4,uVar5);
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
    uVar5 = (void *)gui_size_new((GuiSize *)(void *)frame_.auStack_10, 0x18, uVar3);
    gui_rect_set_size((GuiRect *)(void *)((iVar4)),(uint32_t *)(uVar5));
    gui_size_delete((GuiSize *)(void *)frame_.auStack_10, 2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
  }
  return;
}
