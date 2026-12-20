/* @k10d init_fifteen_subobjects @ 0x10387aba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates and registers fifteen sub-objects with a parent object using a common
 *   configuration.
 * summary:
 *   The function first calls gui_factory_register_info_table to initialize a field at offset
 *   0x24 of param_1. It then calls gui_factory_create_component fifteen times with incrementing IDs
 *   (0x30e0000-0x30e000f) and varying size/offset parameters to create sub-objects. Each
 *   created object is then passed to iterate_and_remove_list_entry along with a pointer to
 *   DAT_00000200 and the value 0x198. Finally, it calls ui_screen_set_event_ctx
 *   with the original param_1 and the first created object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"

void init_fifteen_subobjects(cls_105595a8 *menu_mgr, uint32_t unused_param2, void *match_lo, void *match_hi)

{
  void *subobj_0;
  void *subobj_1;
  void *subobj_2;
  void *subobj_3;
  void *subobj_4;
  void *subobj_5;
  void *subobj_6;
  void *subobj_7;
  void *subobj_8;
  void *subobj_9;
  void *subobj_10;
  void *subobj_11;
  void *subobj_12;
  void *subobj_13;
  void *subobj_14;
  void *subobj_15;
  void *match_table;
  void *match_table_size;

  gui_factory_register_info_table((GuiComponentFactory *)menu_mgr->field_0x24, (uint *)0x1055f964 /* ROM */, match_lo, match_hi);

  subobj_0  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0000, (void *)0,     (void *)0);
  subobj_1  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0001, (void *)0,     (void *)0);
  subobj_2  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0002, (void *)0xe0,  (void *)0x78);
  subobj_3  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0003, (void *)0x20,  (void *)0x18);
  subobj_4  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0004, (void *)0x110, (void *)0x30);
  subobj_5  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0005, (void *)0x1b8, (void *)0xb4);
  subobj_6  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0006, (void *)0x68,  (void *)0xb4);
  subobj_7  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0007, (void *)0xc8,  (void *)0x138);
  subobj_8  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0008, (void *)0x128, (void *)0x138);
  subobj_9  = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e0009, (void *)0x158, (void *)0x138);
  subobj_10 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000a, (void *)0x128, (void *)0x78);
  subobj_11 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000b, (void *)0x170, (void *)0xc0);
  subobj_12 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000c, (void *)0xe0,  (void *)0xc0);
  subobj_13 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000d, (void *)0x128, (void *)0x108);
  subobj_14 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000e, (void *)0x1b8, (void *)0x198);
  subobj_15 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x30e000f, (void *)0x200, (void *)0x198);

  match_table      = (void *)0x200;
  match_table_size = (void *)0x198;

  iterate_and_remove_list_entry(subobj_0,  subobj_1,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_2,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_3,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_4,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_5,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_6,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_7,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_8,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_9,  match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_10, match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_11, match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_12, match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_13, match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_14, match_table, match_table_size);
  iterate_and_remove_list_entry(subobj_0,  subobj_15, match_table, match_table_size);

  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)menu_mgr, subobj_0);
  return;
}
