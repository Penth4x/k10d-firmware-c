/* @k10d initialize_subsystem_with_four_channels @ 0x104cf096
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Allocates and configures a subsystem object with four child channel objects linked to a
 *   parent.
 * summary:
 *   The function allocates a 0x20-byte object via heap_alloc and stores it at offset 0x38
 *   of the parent structure. It creates a parent object
 *   (gui_factory_get_instance) and four child objects (gui_factory_create_component) with IDs
 *   0x4000000 through 0x4000003, configuring them with parameters like 0x240 and 0x20. The
 *   children are linked to the parent via gui_container_add_child, and the parent is
 *   associated with the 0x20-byte object via ui_screen_set_event_ctx. The specific
 *   subsystem (display, sensor, etc.) is not determinable from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "gui_glyph_text.h"

uint32_t initialize_subsystem_with_four_channels(cls_105b979c *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  int *piVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  uint8_t *puVar7;
  int iVar8;
  
  piVar1 = (int *)heap_alloc((void *)0x20);
  param_1->field_0x38 = (uintptr_t)(piVar1);
  if (piVar1 != (int *)0x0) {
    ui_screen_new((UiScreenBase *)(uintptr_t)piVar1);
    (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1,0);
    iVar8 = *(int *)param_1->field_0x38;
    (((vtbl_entry*)(iVar8))[8].fn)((int)param_1->field_0x38 + (int)((vtbl_entry*)(iVar8))[8].adj,0);
  }
  pvVar2 = (void *)gui_factory_get_instance();
  param_1->field_0x3c = (uintptr_t)(pvVar2);
  gui_factory_register_info_table(pvVar2,(uint *)0x105b9838/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000000,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000001,(void *)0x20,(void *)0xc0);
  gui_glyph_text_set_mode_and_flag(pvVar3,0x240,1);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000002,(void *)0x20,(void *)0xf0);
  gui_glyph_text_set_mode_and_flag(pvVar4,0x240,1);
  puVar7 = (uint8_t *)0x78;
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x3c),(void *)0x4000003,(void *)0x20,(void *)0x78);   /* stock: ldi #0x78,r7 */
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  pvVar6 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);   /* stock: ldi #1,r6 in the delay slot */
  gui_container_add_child(pvVar2,pvVar3,pvVar6,puVar7);
  gui_container_add_child(pvVar2,pvVar4,pvVar6,puVar7);
  gui_container_add_child(pvVar2,pvVar5,pvVar6,puVar7);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  (((vtbl_entry*)(*(int *)((int)pvVar4 + 0xc)))[1].fn)
            ((int)pvVar4 + (int)*(short *)(*(int *)((int)pvVar4 + 0xc) + 8),0);
  (((vtbl_entry*)(*(int *)((int)pvVar5 + 0xc)))[1].fn)
            ((int)pvVar5 + (int)*(short *)(*(int *)((int)pvVar5 + 0xc) + 8),0);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x38),(void *)(pvVar2));
  return 1;
}
