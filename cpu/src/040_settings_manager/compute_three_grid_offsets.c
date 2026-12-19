/* @k10d compute_three_grid_offsets @ 0x1039cc06
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes three 2D grid coordinates based on a mode parameter and passes them to a
 *   helper function.
 * summary:
 *   The function takes a mode selector (param_8) and two indices (param_6, param_7). It
 *   calculates three distinct offsets using a stride of 0x18 (24) and calls gui_factory_create_component
 *   three times with these offsets and different data pointers (param_3, param_4, param_5).
 *   The results are then passed to gui_item_add_sub_item along with
 *   param_2. The specific offsets vary depending on whether param_8 is 1, 2, or 3,
 *   suggesting a selection of different grid positions or patterns.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"

void compute_three_grid_offsets(int param_1,int param_2,void *param_3,void *param_4,void *param_5,short param_6, short param_7,int param_8)

{
  void *iVar1;
  short sVar2;
  short sVar3;
  void *uStack_18;
  void *uStack_14;
  iVar1 = (void *)0;
  uStack_14 = (void *)0;
  uStack_18 = (void *)0;
  if (param_8 == 1) {
    sVar2 = (param_6 + -1) * 0x18 + 0x20;
    uStack_14 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_3),(void *)(intptr_t)(sVar2), (char *)((param_7 + -1) * 0x18 + 0x18));
    uStack_18 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_4),(void *)(intptr_t)(sVar2), (char *)((param_7 + 1) * 0x18 + 0x18));
    sVar3 = param_7 + 3;
  }
  else if (param_8 == 2) {
    sVar2 = (param_6 + -1) * 0x18 + 0x20;
    uStack_14 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_3),(void *)(intptr_t)(sVar2), (char *)((param_7 + -1) * 0x18 + 0x18));
    uStack_18 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_4),(void *)(intptr_t)(sVar2), (char *)((param_7 + -3) * 0x18 + 0x18));
    sVar3 = param_7 + 1;
  }
  else {
    if (param_8 != 3) goto LAB_1039cd2e;
    sVar2 = (param_6 + -1) * 0x18 + 0x20;
    uStack_14 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_3),(void *)(intptr_t)(sVar2), (char *)((param_7 + -1) * 0x18 + 0x18));
    uStack_18 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_4),(void *)(intptr_t)(sVar2), (char *)((param_7 + -5) * 0x18 + 0x18));
    sVar3 = param_7 + -3;
  }
  iVar1 = gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_5),(void *)(intptr_t)(sVar2),(char *)(sVar3 * 0x18 + 0x18));
LAB_1039cd2e:
  gui_item_add_sub_item((GuiItem *)(uintptr_t)(param_2), uStack_14);
  gui_item_add_sub_item((GuiItem *)(uintptr_t)(param_2), uStack_18);
  gui_item_add_sub_item((GuiItem *)(uintptr_t)(param_2), iVar1);
  return;
}
