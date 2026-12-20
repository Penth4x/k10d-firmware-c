/* @k10d compute_and_write_scaled_offset @ 0x1048ec14
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Computes a scaled index based on a counter and writes it via a helper, then calls a
 *   second helper.
 * summary:
 *   The function reads several fields from a structure pointed to by param_1. It first
 *   calls 0x1048cc66 with initial values, then performs a virtual call on an object found
 *   at param_1+0x14. It then calculates a new value (uVar3) based on param_1[0x12] and
 *   param_1[0x13], applying a scaling factor if the index is within bounds. This calculated
 *   value is passed to 0x1048cc66 again. Finally, it calls
 *   gui_filled_rect_draw_clipped with the value at param_1+0x16 and the constant
 *   1. The logic suggests updating a position or offset within a range defined by
 *   param_1[0x13].
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_filled_rect.h"
#include "gui_drawable.h"

void compute_and_write_scaled_offset(ushort *param_1)

{
  ushort uVar1;
  uint8_t uVar2;
  uint uVar3;
  uint32_t uVar4;
  short sVar5;
  int iVar6;
  uVar1 = param_1[0x13];
  gui_drawable_set_geom((GuiDrawable *)(uintptr_t)((uint16_t *)(*(uint32_t *)(param_1 + 0x14))), (int)(param_1 + 2), (uint16_t)(*param_1), (uint16_t)(param_1[1]), (uint8_t)(*(uint8_t *)((int)param_1 + 0x18)), (uint8_t)(*(uint8_t *)((int)param_1 + 0x19)));   /* stack args: stock stb @(r15+3/+7) */
  iVar6 = *(int *)(*(int *)(param_1 + 0x14) + 0x20);
  (((vtbl_entry*)(iVar6))[2].fn)(*(int *)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar6))[2].adj);
  uVar3 = (uint)param_1[0x12];
  if (uVar3 == 0) {
    uVar4 = *(uint32_t *)(param_1 + 0x16);
    sVar5 = param_1[1] + 0x14;
    uVar3 = (uint)*param_1;
  }
  else if (uVar3 == (uint)(param_1[0x13] - 1)) {
    uVar4 = *(uint32_t *)(param_1 + 0x16);
    sVar5 = param_1[1] + 0x14;
    uVar3 = (uint)(ushort)(*param_1 + 0xe8);
  }
  else {
    if ((uVar3 == 0) || ((int)(param_1[0x13] - 1) <= (int)uVar3)) goto LAB_1048ed26;
    uVar4 = *(uint32_t *)(param_1 + 0x16);
    uVar3 = ((0xf0 / (int)(uVar1 - 1) & 0xffffU) * uVar3 + (uint)*param_1) - 4 & 0xffff;
    sVar5 = param_1[1] + 0x14;
  }
  uVar2 = *(uint8_t *)((int)param_1 + 0x19);
  gui_drawable_set_geom((GuiDrawable *)(uintptr_t)((uint16_t *)(uVar4)), (int)(param_1 + 2), (uint16_t)(uVar3), (uint16_t)(sVar5), (uint8_t)(*(uint8_t *)(param_1 + 0xc)), (uint8_t)(uVar2));   /* stack args: stock stores them at @(r15+3/+7) */
LAB_1048ed26:
  gui_filled_rect_draw_clipped((GuiFilledRect *)(uintptr_t)(*(uint32_t *)(param_1 + 0x16)),1);
  return;
}
