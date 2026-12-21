/* @k10d init_six_buffer_channels @ 0x103880a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates and configures six buffer objects with IDs 0x30f0001-0x30f0006 and links them
 *   to a parent object.
 * summary:
 *   The function initializes a parent object at offset 0x24, then creates a primary object
 *   (ID 0x30f0000) and six secondary objects (IDs 0x30f0001-0x30f0006). Each secondary
 *   object is configured with size 0x240 and offset 0x90 via helper functions. Finally, it
 *   links each of the six secondary objects to the primary object and associates the
 *   primary object with the parent.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_six_buffer_channels(cls_10559678 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  uint8_t *puVar9;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055fab8/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0001,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar2),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar2),0x90,1);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0002,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x90,1);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0003,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x90,1);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0004,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0005,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x90,1);
  puVar9 = (uint8_t *)0x78;
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30f0006,(void *)0x20,(void *)(0x78));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x240,1);
  pvVar8 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x90,0x1);
  gui_container_add_child(pvVar1,pvVar2,pvVar8,puVar9);
  gui_container_add_child(pvVar1,pvVar3,pvVar8,puVar9);
  gui_container_add_child(pvVar1,pvVar4,pvVar8,puVar9);
  gui_container_add_child(pvVar1,pvVar5,pvVar8,puVar9);
  gui_container_add_child(pvVar1,pvVar6,pvVar8,puVar9);
  gui_container_add_child(pvVar1,pvVar7,pvVar8,puVar9);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
