/* @k10d build_object_hierarchy_103dac34 @ 0x103dac34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 079_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Creates a set of sub-objects, links them into a parent-child tree, and registers them
 *   with a manager.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with specific IDs and sizes to create
 *   multiple sub-objects. It uses gui_item_add_sub_item to attach some
 *   sub-objects as children of others and iterate_and_remove_list_entry to register all
 *   created objects with a manager object. Finally, it establishes bidirectional links
 *   between two main container objects using graph_link_nextprev and associates the root
 *   object with the parent via ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_object_hierarchy_103dac34(cls_10596724 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10554bfc/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0008,(void *)0x20,(void *)0x124);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000a,(void *)0x80,(void *)0x60);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000d,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa000f,(void *)0x80,(void *)0x90);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0012,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  pvVar16 = (void *)0x0;
  pvVar17 = (void *)0x0;
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1aa0014,0x0,0x0);
  iterate_and_remove_list_entry(pvVar15,pvVar1,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar2,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar3,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar4,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar5,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar6,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar7,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar8,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar9,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar10,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar11,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar12,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar15,pvVar14,pvVar16,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar14,0xf,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar14,0x10,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar12,0xf,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar12,0x10,pvVar17);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar15));
  return;
}
