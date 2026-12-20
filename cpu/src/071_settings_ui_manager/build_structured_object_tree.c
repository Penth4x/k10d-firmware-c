/* @k10d build_structured_object_tree @ 0x103d1d0c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 071_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Creates a hierarchy of sub-objects with specific IDs and sizes, links them into parent-
 *   child and sibling relationships, and registers them with a manager.
 * summary:
 *   The function initializes a base object via gui_factory_register_info_table, then creates
 *   numerous child objects using gui_factory_create_component with distinct IDs (0x1ab0001-0x1ab001e)
 *   and size parameters. It establishes parent-child links using
 *   gui_item_add_sub_item and sibling/neighbor relationships using
 *   graph_link_nextprev. Finally, it registers all created objects with a manager via
 *   iterate_and_remove_list_entry and links the root object to the structure via
 *   ui_screen_set_event_ctx. The specific subsystem (UI, data structure, etc.) is
 *   not determinable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_structured_object_tree(cls_10596030 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10554da0/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0008,(void *)0x20,(void *)0x124);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0016,(void *)0x38,(void *)0xc0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab001b,(void *)0x38,(void *)0xf0);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000a,(void *)0x80,(void *)0x60);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000d,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab000f,(void *)0x80,(void *)0x90);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0012,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0014,(void *)0x80,(void *)0xc0);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0015,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0017,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0018,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab0019,(void *)0x80,(void *)0xf0);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab001a,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab001c,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab001d,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  pvVar20 = (void *)0x0;
  pvVar21 = (void *)0x0;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1ab001e,0x0,0x0);
  iterate_and_remove_list_entry(pvVar19,pvVar1,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar2,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar3,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar4,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar5,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar6,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar7,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar8,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar9,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar10,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar11,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar12,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar13,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar14,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar16,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar17,pvVar20,pvVar21);
  iterate_and_remove_list_entry(pvVar19,pvVar18,pvVar20,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar16,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar18,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar17,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar14,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar18,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar16,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar14,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)pvVar18,(int)pvVar17,0x10,pvVar21);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar19));
  return;
}
