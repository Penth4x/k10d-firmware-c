/* @k10d build_object_subtree_103dd484 @ 0x103dd484
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 080_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a set of sub-objects by ID and size, links them into a tree, and registers
 *   them with a parent container.
 * summary:
 *   The function calls gui_factory_create_component repeatedly to allocate sub-objects with specific IDs
 *   (0x1990001-0x1990023) and sizes. It uses gui_item_add_sub_item and
 *   graph_link_nextprev to establish parent-child and sibling links between these objects.
 *   iterate_and_remove_list_entry registers each allocated object with a container object
 *   (pvVar19), and ui_screen_set_event_ctx associates the final structure with the
 *   parent object passed in param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_object_subtree_103dd484(cls_105968d4 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10552bb8/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990008,(void *)0x20,(void *)0x154);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990016,(void *)0x38,(void *)0xc0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199001b,(void *)0x38,(void *)0xf0);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000a,(void *)0x80,(void *)0x60);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000d,(void *)0x20,(void *)0x168);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar15);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199000f,(void *)0x80,(void *)0x90);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990012,(void *)0x20,(void *)0x168);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar15);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990014,(void *)0x80,(void *)0xc0);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990015,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990017,(void *)0x20,(void *)0x168);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990018,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar15);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990019,(void *)0x80,(void *)0xf0);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199001a,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199001c,(void *)0x20,(void *)0x168);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x199001d,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar18, iVar15);
  pvVar20 = (void *)0x0;
  pvVar21 = (void *)0x0;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1990023,0x0,0x0);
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
