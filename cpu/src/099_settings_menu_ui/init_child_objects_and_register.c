/* @k10d init_child_objects_and_register @ 0x10422dd8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Initializes four child objects via a factory, configures them, and registers them with
 *   a parent container.
 * summary:
 *   The function calls gui_factory_register_info_table to initialize a base structure, then
 *   uses gui_factory_create_component to create four distinct child objects (IDs 0x1bd0001-0x1bd0005).
 *   It invokes virtual methods on two of these objects (slots 2) and calls configuration
 *   helpers call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744 on a
 *   fourth. Finally, it registers all four children with a fifth object (ID 0x1bd0005)
 *   using gui_container_add_child and links the result to the parent object via
 *   ui_screen_set_event_ctx. This appears to be a setup routine for a subsystem
 *   with multiple components.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_child_objects_and_register(cls_1059dc64 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10552640/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0003,(void *)0x1a0,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,0);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0004,(void *)0x1e8,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8) + (int)pvVar3,0);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0002,(void *)0x20,(void *)0x60);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x90,1);
  pvVar6 = (void *)0x0;
  pvVar7 = (void *)0x0;
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1bd0005,0x0,0x0);
  gui_container_add_child(pvVar5,pvVar1,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar2,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar3,pvVar6,pvVar7);
  gui_container_add_child(pvVar5,pvVar4,pvVar6,pvVar7);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar5));
  return;
}
