/* @k10d build_linked_object_tree @ 0x103d0fde
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 070_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a hierarchy of objects via a factory and links them into a tree structure.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x18b0001-0x18b0030)
 *   to create numerous objects. It then uses gui_item_add_sub_item,
 *   iterate_and_remove_list_entry, and graph_link_nextprev to establish parent-child
 *   relationships and sibling links between these objects, forming a structured tree.
 *   Finally, it registers the root object with the parent via
 *   ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_linked_object_tree(cls_10595f9c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *iVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  uint8_t *puVar20;
  void *pvVar21;
  void *pvVar22;
  void *pvVar23;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_1054d820/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0002,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0003,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0006,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0008,(void *)0x20,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0009,(void *)0x80,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b000d,(void *)0x38,(void *)0x18);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b000e,(void *)0x20,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar11);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b000f,(void *)0x1b8,(void *)0x18);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0010,(void *)0x200,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar11);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0011,(void *)0x1a0,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar11);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b000c,(void *)0x110,(void *)0x48);
  gui_item_add_sub_item((GuiItem *)pvVar10, iVar11);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0012,(void *)0x20,(void *)0x60);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0013,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar11);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0015,(void *)0x1e8,(void *)0x60);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0014,(void *)0x1e8,(void *)0x60);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0016,(void *)0x230,(void *)0x60);
  pvVar17 = (void *)0x1b8;
  puVar20 = (uint8_t *)0x60;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0017,(void *)0x1b8,(void *)0x60);
  iterate_and_remove_list_entry(pvVar13,pvVar14,pvVar17,puVar20);
  iterate_and_remove_list_entry(pvVar13,pvVar15,pvVar17,puVar20);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar11);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar16);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0xd,puVar20);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0xe,puVar20);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar14,0xd,puVar20);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar14,0xe,puVar20);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0018,(void *)0x20,(void *)0x90);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0019,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar11);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001b,(void *)0x1e8,(void *)0x90);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001a,(void *)0x1e8,(void *)0x90);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001c,(void *)0x230,(void *)0x90);
  pvVar18 = (void *)0x1b8;
  puVar20 = (uint8_t *)0x90;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001d,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar14,pvVar15,pvVar18,puVar20);
  iterate_and_remove_list_entry(pvVar14,pvVar17,pvVar18,puVar20);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar11);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar16);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar17,0xd,puVar20);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar17,0xe,puVar20);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar15,0xd,puVar20);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar15,0xe,puVar20);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001e,(void *)0x20,(void *)0xc0);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b001f,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar11);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0021,(void *)0x1e8,(void *)0xc0);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0020,(void *)0x1e8,(void *)0xc0);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0022,(void *)0x230,(void *)0xc0);
  pvVar19 = (void *)0x1b8;
  pvVar21 = (void *)0xc0;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0023,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar15,pvVar17,pvVar19,pvVar21);
  iterate_and_remove_list_entry(pvVar15,pvVar18,pvVar19,pvVar21);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar11);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar16);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar18,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar18,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar17,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar17,0xe,pvVar21);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0024,(void *)0x20,(void *)0xf0);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0025,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar11);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0027,(void *)0x1e8,(void *)0xf0);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0026,(void *)0x1e8,(void *)0xf0);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0028,(void *)0x230,(void *)0xf0);
  pvVar21 = (void *)0x1b8;
  pvVar22 = (void *)0xf0;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0029,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar17,pvVar18,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar17,pvVar19,pvVar21,pvVar22);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar11);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar16);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar19,0xd,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar19,0xe,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar18,0xd,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar18,0xe,pvVar22);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002a,(void *)0x20,(void *)0x120);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002b,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar11);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002d,(void *)0x1e8,(void *)0x120);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002c,(void *)0x1e8,(void *)0x120);
  iVar11 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002e,(void *)0x230,(void *)0x120);
  pvVar22 = (void *)0x1b8;
  pvVar23 = (void *)0x120;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b002f,(void *)0x1b8,(void *)0x120);
  iterate_and_remove_list_entry(pvVar18,pvVar19,pvVar22,pvVar23);
  iterate_and_remove_list_entry(pvVar18,pvVar21,pvVar22,pvVar23);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar11);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar16);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar21,0xd,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar19,(int)pvVar21,0xe,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar19,0xd,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar19,0xe,pvVar23);
  pvVar21 = (void *)0x0;
  pvVar22 = (void *)0x0;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x18b0030,0x0,0x0);
  iterate_and_remove_list_entry(pvVar19,pvVar1,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar2,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar3,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar4,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar5,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar6,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar7,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar8,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar9,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar10,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar12,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar13,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar14,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar15,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar17,pvVar21,pvVar22);
  iterate_and_remove_list_entry(pvVar19,pvVar18,pvVar21,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar13,0xf,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar10,(int)pvVar18,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar10,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0xf,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar13,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar15,0xf,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar14,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar17,0xf,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar15,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar18,0xf,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar17,0x10,pvVar22);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar10,0xf,pvVar22);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar19));
  return;
}
