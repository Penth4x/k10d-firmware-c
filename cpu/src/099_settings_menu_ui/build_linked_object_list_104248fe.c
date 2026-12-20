/* @k10d build_linked_object_list_104248fe @ 0x104248fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 099_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Allocates a sequence of objects by ID and links them into a doubly-linked list.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x10e0001-0x10e0012)
 *   and varying size/offset parameters to create objects. It then uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish forward
 *   and backward links between these objects, forming a list structure. Finally, it
 *   registers the objects with a container via iterate_and_remove_list_entry and associates
 *   the list head with the class instance via ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void build_linked_object_list_104248fe(cls_1059de3c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar10;
  void *pvVar11;
  void *pvVar12;
  void *pvVar13;
  void *pvVar14;
  void *pvVar15;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_1054b33c/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0001,(void *)0x20,(void *)0x198);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0002,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0003,(void *)(0),(void *)0x44);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0004,(void *)(0),(void *)0x196);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0005,(void *)(0),(void *)0x44);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0006,(void *)0x80,(void *)0x198);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0008,(void *)200,(void *)0x18);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0009,(void *)0x20,(void *)0x60);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000a,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar9, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000b,(void *)0x248,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar9, iVar10);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000c,(void *)0x20,(void *)0x90);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000d,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000e,(void *)0x248,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar10);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e000f,(void *)0x20,(void *)0xc0);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0010,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar10);
  iVar10 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0011,(void *)0x248,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar10);
  pvVar14 = (void *)0x0;
  pvVar15 = (void *)0x0;
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x10e0012,0x0,0x0);
  iterate_and_remove_list_entry(pvVar13,pvVar1,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar2,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar3,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar4,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar5,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar6,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar7,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar8,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar9,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar11,pvVar14,pvVar15);
  iterate_and_remove_list_entry(pvVar13,pvVar12,pvVar14,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar9,(int)pvVar11,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar9,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar12,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)pvVar12,(int)pvVar11,0x10,pvVar15);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar13));
  return;
}
