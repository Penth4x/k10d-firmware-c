/* @k10d build_object_graph_with_links @ 0x103a07a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void build_object_graph_with_links(cls_1056482c *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *iVar16;
  void *iVar17;
  void *iVar18;
  void *iVar19;
  void *iVar20;
  void *iVar21;
  void *iVar22;
  void *pvVar23;
  void *iVar24;
  void *iVar25;
  void *iVar26;
  void *iVar27;
  void *iVar28;
  void *pvVar29;
  void *pvVar30;
  void *pvVar31;
  
  param_1->field_0x4 = 1;
  sVar1 = 0x68 - sRam105668ac;
  sVar2 = 0xb0 - sRam105668ac;
  sVar3 = 0xf8 - sRam105668ac;
  sVar4 = 0x140 - sRam105668ac;
  sVar5 = 0x188 - sRam105668ac;
  sVar6 = 0x1d0 - sRam105668ac;
  sVar7 = 0x18 - sRam105668ac;
  pvVar8 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table(pvVar8,(uint *)0x105668b4/*ROM*/,param_3,param_4);
  pvVar9 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020000,0,0);
  pvVar10 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020001,(void *)0x68,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020002,(void *)0xb0,(void *)0x18);
  pvVar12 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020003,(void *)0xf8,(void *)0x18);
  pvVar13 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020004,(void *)0x140,(void *)0x18);
  pvVar14 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020005,(void *)0x188,(void *)0x18);
  pvVar15 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020006,(void *)0x1d0,(void *)0x18);
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x2020007,(void *)(intptr_t)(sVar1),(void *)(intptr_t)(sVar7));
  iVar17 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x2020008,(void *)(intptr_t)(sVar2),(void *)(intptr_t)(sVar7));
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x2020009,(void *)(intptr_t)(sVar3),(void *)(intptr_t)(sVar7));
  iVar19 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x202000a,(void *)(intptr_t)(sVar4),(void *)(intptr_t)(sVar7));
  iVar20 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x202000b,(void *)(intptr_t)(sVar5),(void *)(intptr_t)(sVar7));
  iVar21 = gui_factory_create_component((GuiComponentFactory *)(pvVar8),(void *)0x202000c,(void *)(intptr_t)(sVar6),(void *)(intptr_t)(sVar7));
  iVar22 = gui_factory_create_component(pvVar8,(void *)0x202000e,(void *)0x20,(void *)0x108);
  pvVar23 = (void *)gui_factory_create_component(pvVar8,(void *)0x202000d,(void *)0x20,(void *)0xd8);
  iVar24 = gui_factory_create_component(pvVar8,(void *)0x202000f,(void *)0x20,(void *)0x108);
  iVar25 = gui_factory_create_component(pvVar8,(void *)0x2020010,(void *)0x20,(void *)0x108);
  iVar26 = gui_factory_create_component(pvVar8,(void *)0x2020011,(void *)0x20,(void *)0x108);
  iVar27 = gui_factory_create_component(pvVar8,(void *)0x2020012,(void *)0x20,(void *)0x108);
  iVar28 = gui_factory_create_component(pvVar8,(void *)0x2020013,(void *)0x20,(void *)0x108);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar22)),(uint16_t)(0x240),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar23),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar24)),(uint16_t)(0x240),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar25)),(uint16_t)(0x240),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar26)),(uint16_t)(0x240),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar27)),(uint16_t)(0x240),(uint16_t)(1));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(iVar28)),(uint16_t)(0x240),(uint16_t)(1));
  pvVar29 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020014,0,0);
  pvVar31 = (void *)0x198;
  pvVar30 = (void *)0x20;
  pvVar8 = (void *)gui_factory_create_component(pvVar8,(void *)0x2020015,(void *)0x20,(void *)0x198);
  gui_container_add_child(pvVar9,pvVar10,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar11,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar12,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar13,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar14,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar15,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar23,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar29,pvVar30,pvVar31);
  gui_container_add_child(pvVar9,pvVar8,pvVar30,pvVar31);
  (((vtbl_entry*)(*(int *)((int)pvVar10 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar10 + 0xc) + 8) + (int)pvVar10,1);
  (((vtbl_entry*)(*(int *)((int)pvVar11 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar11 + 0xc) + 8) + (int)pvVar11,1);
  (((vtbl_entry*)(*(int *)((int)pvVar12 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar12 + 0xc) + 8) + (int)pvVar12,1);
  (((vtbl_entry*)(*(int *)((int)pvVar13 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar13 + 0xc) + 8) + (int)pvVar13,1);
  (((vtbl_entry*)(*(int *)((int)pvVar14 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar14 + 0xc) + 8) + (int)pvVar14,1);
  (((vtbl_entry*)(*(int *)((int)pvVar15 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar15 + 0xc) + 8) + (int)pvVar15,1);
  (((vtbl_entry*)(*(int *)((int)pvVar23 + 0xc)))[1].fn)
            ((int)pvVar23 + (int)*(short *)(*(int *)((int)pvVar23 + 0xc) + 8),1);
  (((vtbl_entry*)(*(int *)((int)pvVar29 + 0xc)))[1].fn)
            ((int)pvVar29 + (int)*(short *)(*(int *)((int)pvVar29 + 0xc) + 8),1);
  (((vtbl_entry*)(*(int *)((int)pvVar8 + 0xc)))[1].fn)
            ((int)pvVar8 + (int)*(short *)(*(int *)((int)pvVar8 + 0xc) + 8),1);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar16);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar17);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar19);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar20);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar21);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar24);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar25);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar27);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar28);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar11,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar11,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar15,0xe,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar12,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar12,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar10,0xe,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar13,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar13,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar11,0xe,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar12,0xe,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar13,0xe,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar10,0xd,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar10,0x10,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar14,0xe,pvVar31);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)&param_1->field5_0x8,pvVar9);
  return;
}
