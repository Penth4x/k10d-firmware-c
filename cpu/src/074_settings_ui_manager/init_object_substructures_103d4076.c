/* @k10d init_object_substructures_103d4076 @ 0x103d4076
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 074_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Initializes internal sub-objects and links them into a hierarchy for the cls_1059630c
 *   instance.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1960001-0x1960015)
 *   to allocate or retrieve internal components. It then uses
 *   gui_item_add_sub_item and iterate_and_remove_list_entry to link
 *   these components into a tree structure, and finally calls
 *   ui_screen_set_event_ctx to register the root component with the parent object.
 *   This appears to be the initialization logic for a complex object graph.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void init_object_substructures_103d4076(cls_1059630c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  void *iVar16;
  uint8_t *puVar17;
  uint8_t *puVar18;
  void *pvVar19;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_105526b8/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960001,(void *)0x20,(void *)0x198);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960002,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960003,(void *)(0),(void *)0x44);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960004,(void *)(0),(void *)0x196);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960005,(void *)(0),(void *)0x44);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960006,(void *)(0),(void *)0x2c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960007,(void *)(0),(void *)0x19c);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960008,(void *)0x80,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960009,(void *)0x20,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000a,(void *)200,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000b,(void *)0xf8,(void *)0x18);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000c,(void *)0xb0,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar12);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000d,(void *)0x128,(void *)0x48);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar12);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000e,(void *)0xb0,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar12);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x196000f,(void *)0x20,(void *)0x60);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960010,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar12);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960011,(void *)0x218,(void *)0x60);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960012,(void *)0x20,(void *)0xc0);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960013,(void *)0x248,(void *)0x60);
  puVar17 = (uint8_t *)0x200;
  puVar18 = (uint8_t *)0x60;
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960014,(void *)0x200,(void *)0x60);
  iterate_and_remove_list_entry(pvVar13,pvVar14,puVar17,puVar18);
  iterate_and_remove_list_entry(pvVar13,pvVar15,puVar17,puVar18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar12);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar16);
  pvVar15 = (void *)0x0;
  pvVar19 = (void *)0x0;
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1960015,0x0,0x0);
  iterate_and_remove_list_entry(pvVar14,pvVar1,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar2,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar8,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar3,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar4,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar5,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar6,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar7,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar9,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar11,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar10,pvVar15,pvVar19);
  iterate_and_remove_list_entry(pvVar14,pvVar13,pvVar15,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar13,0xf,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar13,0x10,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar11,0x10,pvVar19);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar11,0xf,pvVar19);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar14));
  return;
}
