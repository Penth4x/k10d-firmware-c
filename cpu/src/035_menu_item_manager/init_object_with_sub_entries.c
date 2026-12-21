/* @k10d init_object_with_sub_entries @ 0x1037b62a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates and links a set of sub-objects under a parent object using sequential IDs and
 *   offsets.
 * summary:
 *   The function takes a parent object pointer and initializes its sub-structures. It calls
 *   gui_factory_create_component repeatedly to create numerous sub-objects with IDs ranging from
 *   0x3050000 to 0x3050021, specifying offsets and sizes for each. It then links these
 *   objects using gui_decorator_set_wrapped and gui_item_add_sub_item,
 *   and registers them with the parent via gui_container_add_child. Finally, it calls
 *   ui_screen_set_event_ctx to finalize the initialization. The pattern of creating
 *   multiple similar objects with sequential IDs and linking them suggests a generic object
 *   initialization routine.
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

void init_object_with_sub_entries(cls_10558b34 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  uint32_t uVar15;
  void *pvVar16;
  void *iVar17;
  uint32_t uVar18;
  void *pvVar19;
  void *iVar20;
  uint32_t uVar21;
  void *pvVar22;
  void *iVar23;
  uint32_t uVar24;
  void *pvVar25;
  void *iVar26;
  void *pvVar27;
  void *pvVar28;
  void *pvVar29;
  void *pvVar30;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055cf84/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050001,(void *)0x20,(void *)0x18);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050002,(void *)(0),(void *)(0));
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050003,(void *)0x1a0,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050004,(void *)0x1e8,(void *)0x18);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050005,(void *)0x200,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050006,(void *)0x20,(void *)0x198);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050007,(void *)0x68,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050008,(void *)0x1b8,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050009,(void *)0x200,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050016,(void *)0x50,(void *)0xc0);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050017,(void *)0x50,(void *)0xf0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050018,(void *)0x50,(void *)0x120);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050019,(void *)0x50,(void *)0x150);
  uVar15 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000a,(void *)0x50,(void *)0xc0));
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000e,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar15)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar17 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050012,(void *)0x50,(void *)0xc0);
  uVar18 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000b,(void *)0x50,(void *)0xf0));
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000f,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar18)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar20 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050013,(void *)0x50,(void *)0xf0);
  uVar21 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000c,(void *)0x50,(void *)0x120));
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050010,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar21)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar23 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050014,(void *)0x50,(void *)0x120);
  uVar24 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305000d,(void *)0x50,(void *)0x150));
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050011,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar24)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050015,(void *)0x50,(void *)0x150);
  gui_decorator_set_wrapped(pvVar16,uVar15);
  gui_decorator_set_wrapped(pvVar19,uVar18);
  gui_decorator_set_wrapped(pvVar22,uVar21);
  gui_decorator_set_wrapped(pvVar25,uVar24);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar17);
  gui_item_add_sub_item((GuiItem *)pvVar19, iVar20);
  gui_item_add_sub_item((GuiItem *)pvVar22, iVar23);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar26);
  uVar15 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001a,(void *)0x50,(void *)0x120));
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001c,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar15)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar17 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001e,(void *)0x50,(void *)0x120);
  iVar20 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050020,(void *)0x50,(void *)0x120);
  uVar18 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001b,(void *)0x50,(void *)0x150));
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001d,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar18)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar23 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x305001f,(void *)0x50,(void *)0x150);
  pvVar29 = (void *)0x50;
  pvVar30 = (void *)0x150;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3050021,(void *)0x50,(void *)0x150);
  gui_decorator_set_wrapped(pvVar27,uVar15);
  gui_decorator_set_wrapped(pvVar28,uVar18);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar17);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar23);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar20);
  gui_container_add_child(pvVar1,pvVar2,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar3,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar4,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar5,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar6,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar7,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar8,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar9,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar10,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar11,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar12,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar13,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar14,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar16,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar19,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar22,pvVar29,pvVar30);
  gui_container_add_child(pvVar1,pvVar25,pvVar29,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar19,0xf,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar22,0xf,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar16,0x10,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar22,(int)pvVar25,0xf,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar22,(int)pvVar19,0x10,pvVar30);
  pvVar2 = (void *)0x10;
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar22,0x10,pvVar30);
  gui_container_add_child(pvVar1,pvVar27,pvVar2,pvVar30);
  gui_container_add_child(pvVar1,pvVar28,pvVar2,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar28,0xf,pvVar30);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar27,0x10,pvVar30);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
