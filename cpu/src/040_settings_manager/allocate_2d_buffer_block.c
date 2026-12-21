/* @k10d allocate_2d_buffer_block @ 0x1039c53c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 2D block of memory sized by param_4 and param_5 and registers it with a
 *   manager.
 * summary:
 *   Calculates two offsets based on param_4 and param_5 using a 0x18 stride. Calls
 *   gui_factory_create_component to obtain a pointer, then passes it and the offsets to
 *   gui_container_add_child and gui_popup_set_preview_pos. Finally calls
 *   free_heap_block_if_flagged_1045bc54 with a flag of 2 and returns the pointer from
 *   gui_factory_create_component. The specific subsystem (e.g., framebuffer, sensor buffer) is not
 *   identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "gui_factory.h"
#include "gui_popup.h"
#include "gui_container.h"

int allocate_2d_buffer_block(int param_1,int param_2,void *param_3,int param_4,int param_5)

{
  void *pvVar1;
  void *iVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  uint32_t auStack_10 [2];
  
  pvVar6 = (void *)((param_4 + -1) * 0x18 + 0x20U & 0xffff);
  pvVar5 = (void *)((param_5 + -1) * 0x18 + 0x18U & 0xffff);
  pvVar3 = pvVar6;
  pvVar4 = pvVar5;
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(*(uint32_t *)(param_1 + 0x20)),(void *)(param_3),pvVar6,pvVar5);
  gui_container_add_child((void *)param_2,pvVar1,pvVar3,pvVar4);
  iVar2 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, (uint32_t)(pvVar6), (uint32_t)(pvVar5));
  gui_popup_set_preview_pos(pvVar1, iVar2);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  return (int)pvVar1;
}
