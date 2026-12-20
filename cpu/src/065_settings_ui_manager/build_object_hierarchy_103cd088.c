/* @k10d build_object_hierarchy_103cd088 @ 0x103cd088
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 065_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Creates a set of sub-objects via a factory call and links them into a tree structure.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x19e0001-0x19e0019)
 *   to instantiate multiple sub-objects. It then uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish parent-
 *   child or sibling relationships between these objects, forming a tree. Finally, it
 *   registers the root object (pvVar17) with the parent context via
 *   ui_screen_set_event_ctx. The pattern of creating many small objects and linking
 *   them suggests a generic object hierarchy initialization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_object_hierarchy_103cd088(cls_10595af8 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x1055357c/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0008,(void *)0x20,(void *)0x124);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0016,(void *)0x38,(void *)0xc0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000a,(void *)0x80,(void *)0x60);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000d,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e000f,(void *)0x80,(void *)0x90);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0012,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0014,(void *)0x80,(void *)0xc0);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0015,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0017,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar14);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0018,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar16, iVar14);
  pvVar18 = (void *)0x0;
  pvVar19 = (void *)0x0;
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19e0019,0x0,0x0);
  iterate_and_remove_list_entry(pvVar17,pvVar1,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar2,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar3,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar4,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar5,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar6,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar7,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar8,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar9,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar10,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar11,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar12,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar13,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar15,pvVar18,pvVar19);
  iterate_and_remove_list_entry(pvVar17,pvVar16,pvVar18,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar15,0xf,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar16,0x10,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar16,0xf,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar13,0x10,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar13,0xf,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar15,0x10,pvVar19);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar17));
  return;
}
