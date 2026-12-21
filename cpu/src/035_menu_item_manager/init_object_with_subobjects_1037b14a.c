/* @k10d init_object_with_subobjects_1037b14a @ 0x1037b14a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a parent object by creating and linking multiple sub-objects with specific
 *   offsets and sizes.
 * summary:
 *   The function takes a parent object pointer (param_1) and initializes its internal state
 *   at offset 0x24. It calls gui_factory_create_component repeatedly to create sub-objects with IDs
 *   ranging from 0x3040000 to 0x304000c, specifying various offsets and sizes. It then
 *   links these sub-objects together using gui_decorator_set_wrapped and
 *   gui_item_add_sub_item, and registers them with the parent using
 *   gui_container_add_child. Finally, it calls ui_screen_set_event_ctx to
 *   complete the initialization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_object_with_subobjects_1037b14a(cls_10558a60 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  uint32_t uVar8;
  void *pvVar9;
  void *iVar10;
  uint32_t uVar11;
  void *pvVar12;
  void *iVar13;
  void *pvVar14;
  void *pvVar15;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055ce6c/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040001,(void *)0x20,(void *)0x18);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040002,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x90,1);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040003,(void *)0x20,(void *)0x198);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040004,(void *)0x80,(void *)0x198);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040005,(void *)0x1b8,(void *)0x198);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040006,(void *)0x200,(void *)0x198);
  uVar8 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040007,(void *)0x50,(void *)0x120));
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040009,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar8)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x304000b,(void *)0x50,(void *)0x120);
  uVar11 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3040008,(void *)0x50,(void *)0x150));
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x304000a,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar11)),(uint16_t)(0x1e0),(uint16_t)(1));
  pvVar15 = (void *)0x150;
  pvVar14 = (void *)0x50;
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x304000c,(void *)0x50,(void *)0x150);
  gui_decorator_set_wrapped(pvVar9,uVar8);
  gui_decorator_set_wrapped(pvVar12,uVar11);
  gui_item_add_sub_item((GuiItem *)pvVar9, iVar10);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  gui_container_add_child(pvVar1,pvVar2,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar3,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar4,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar5,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar6,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar7,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar9,pvVar14,pvVar15);
  gui_container_add_child(pvVar1,pvVar12,pvVar14,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar9,(int)pvVar12,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar9,0x10,pvVar15);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
