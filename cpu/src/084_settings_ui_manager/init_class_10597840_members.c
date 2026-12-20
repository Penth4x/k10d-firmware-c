/* @k10d init_class_10597840_members @ 0x103ea460
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 084_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Initializes the member objects of cls_10597840 by allocating and linking sub-objects
 *   via helper functions.
 * summary:
 *   The function takes a pointer to a cls_10597840 object (param_1) and initializes its
 *   internal state. It calls gui_factory_register_info_table and gui_factory_create_component multiple
 *   times with specific IDs (0x19f0001-0x19f0014) to create or retrieve sub-objects,
 *   storing their pointers in the object's memory. It then links these sub-objects using
 *   gui_item_add_sub_item and graph_link_nextprev, and finally registers
 *   the initialized structure with ui_screen_set_event_ctx. This appears to be the
 *   initialization routine for the class, likely called after construction.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void init_class_10597840_members(cls_10597840 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10553784/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0002,(void *)(0),(void *)0x48);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0003,(void *)(0),(void *)0x1dc);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0006,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0008,(void *)0x20,(void *)0x124);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0009,(void *)0x68,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000c,(void *)0x38,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0011,(void *)0x38,(void *)0x90);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000a,(void *)0x80,(void *)0x60);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000d,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar12, iVar13);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f000f,(void *)0x80,(void *)0x90);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0012,(void *)0x20,(void *)0x138);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0013,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar14, iVar13);
  pvVar16 = (void *)0x0;
  pvVar17 = (void *)0x0;
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x19f0014,0x0,0x0);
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
