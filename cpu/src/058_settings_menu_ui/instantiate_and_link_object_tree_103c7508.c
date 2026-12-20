/* @k10d instantiate_and_link_object_tree_103c7508 @ 0x103c7508
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 058_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Allocates a hierarchy of objects via a factory and links them into a parent-child tree.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1030001-0x1030029)
 *   to allocate numerous object instances. It then uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish parent-
 *   child relationships between these objects, and iterate_and_remove_list_entry to attach
 *   them to a container object. Finally, it registers the root container with the parent
 *   object via ui_screen_set_event_ctx. The pattern of creating many small objects
 *   and linking them suggests the construction of a complex data structure or component
 *   hierarchy.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void instantiate_and_link_object_tree_103c7508(cls_10595788 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  uint8_t *puVar22;
  void *pvVar23;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_10548588/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030002,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030003,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030004,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030005,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030006,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030007,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030001,(void *)0x20,(void *)0x198);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030008,(void *)0x80,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030009,(void *)0x20,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030027,(void *)0x230,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar10 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar10 + 0xc) + 8) + (int)pvVar10,0);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030028,(void *)0x278,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar11 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar11 + 0xc) + 8) + (int)pvVar11,0);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000a,(void *)0x68,(void *)0x18);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000b,(void *)0x98,(void *)0x18);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000c,(void *)0x50,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000d,(void *)0x1e8,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000e,(void *)0x128,(void *)0x48);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103000f,(void *)0x50,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030010,(void *)0x20,(void *)0x60);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030011,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030012,(void *)0x248,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030013,(void *)0x20,(void *)0x90);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030014,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030015,(void *)0x248,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar14);
  pvVar20 = (void *)0x1b8;
  puVar22 = (uint8_t *)0x90;
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030016,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar16,pvVar17,pvVar20,puVar22);
  pvVar20 = (void *)0x1b8;
  puVar22 = (uint8_t *)0x90;
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030017,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar16,pvVar17,pvVar20,puVar22);
  pvVar20 = (void *)0x1b8;
  puVar22 = (uint8_t *)0x90;
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030018,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar16,pvVar17,pvVar20,puVar22);
  pvVar20 = (void *)0x1b8;
  puVar22 = (uint8_t *)0x90;
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030019,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar16,pvVar17,pvVar20,puVar22);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001a,(void *)0x20,(void *)0xc0);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001b,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001c,(void *)0x248,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar14);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001d,(void *)0x20,(void *)0xf0);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001e,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar20, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x103001f,(void *)0x248,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar20, iVar14);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030020,(void *)0x20,(void *)0x120);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030021,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030022,(void *)0x248,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar14);
  pvVar21 = (void *)0x1b8;
  pvVar23 = (void *)0x120;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030023,(void *)0x1b8,(void *)0x120);
  iterate_and_remove_list_entry(pvVar18,pvVar19,pvVar21,pvVar23);
  pvVar21 = (void *)0x1b8;
  pvVar23 = (void *)0x120;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030024,(void *)0x1b8,(void *)0x120);
  iterate_and_remove_list_entry(pvVar18,pvVar19,pvVar21,pvVar23);
  pvVar21 = (void *)0x1b8;
  pvVar23 = (void *)0x120;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030025,(void *)0x1b8,(void *)0x120);
  iterate_and_remove_list_entry(pvVar18,pvVar19,pvVar21,pvVar23);
  pvVar21 = (void *)0x1b8;
  pvVar23 = (void *)0x120;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030026,(void *)0x1b8,(void *)0x120);
  iterate_and_remove_list_entry(pvVar18,pvVar19,pvVar21,pvVar23);
  pvVar21 = (void *)0x0;
  pvVar23 = (void *)0x0;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1030029,0x0,0x0);
  iterate_and_remove_list_entry(pvVar19,pvVar1,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar2,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar3,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar4,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar5,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar6,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar7,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar8,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar9,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar13,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar12,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar10,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar11,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar15,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar16,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar17,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar20,pvVar21,pvVar23);
  iterate_and_remove_list_entry(pvVar19,pvVar18,pvVar21,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar18,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar15,0xf,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar13,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar16,0xf,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar15,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar17,0xf,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar16,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar20,0xf,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar20,(int)pvVar17,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar20,(int)pvVar18,0xf,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar20,0x10,pvVar23);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar13,0xf,pvVar23);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar19));
  return;
}
