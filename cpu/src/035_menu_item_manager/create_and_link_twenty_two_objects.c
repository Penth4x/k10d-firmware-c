/* @k10d create_and_link_twenty_two_objects @ 0x1038d43c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates 22 objects with specific IDs and sizes, links them to a parent, and registers
 *   the first as a child.
 * summary:
 *   The function initializes a parent object at param_1+0x24 using
 *   gui_factory_register_info_table. It then calls gui_factory_create_component 22 times to create child
 *   objects with IDs ranging from 0x3130000 to 0x3130016, passing varying size and
 *   alignment parameters. One specific object (ID 0x3130016) is further configured with
 *   call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744. Finally, it
 *   links all 22 created objects to the first created object (pvVar1) using
 *   iterate_and_remove_list_entry and registers pvVar1 with param_1 using
 *   ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"

void create_and_link_twenty_two_objects(cls_10559e7c *menu_mgr, uint32_t unused_param_2, void *init_ctx, void *init_flags)

{
  void *obj_0x3130000;
  void *obj_0x3130001;
  void *obj_0x3130002;
  void *obj_0x3130003;
  void *obj_0x3130004;
  void *obj_0x3130005;
  void *obj_0x3130006;
  void *obj_0x3130007;
  void *obj_0x3130008;
  void *obj_0x3130009;
  void *obj_0x313000a;
  void *obj_0x313000b;
  void *obj_0x313000c;
  void *obj_0x313000d;
  void *obj_0x313000e;
  void *obj_0x313000f;
  void *obj_0x3130010;
  void *obj_0x3130011;
  void *obj_0x3130012;
  void *obj_0x3130013;
  void *obj_0x3130014;
  void *obj_0x3130015;
  void *obj_0x3130016;
  void *link_flag;
  void *link_target;

  gui_factory_register_info_table((GuiComponentFactory *)menu_mgr->field_0x24, (uint *)0x10560594, init_ctx, init_flags);

  obj_0x3130000 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130000, (void *)0, (void *)0);
  obj_0x3130001 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130001, (void *)0, (void *)0);
  obj_0x3130002 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130002, (void *)0x20, (void *)0x18);
  obj_0x3130003 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130003, (void *)0x20, (void *)0x18);
  obj_0x3130004 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130004, (void *)0x20, (void *)0x18);
  obj_0x3130005 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130005, (void *)0x20, (void *)0x18);
  obj_0x3130006 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130006, (void *)0x20, (void *)0x18);
  obj_0x3130007 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130007, (void *)0x1a0, (void *)0x18);
  obj_0x3130008 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130008, (void *)0x1e8, (void *)0x18);
  obj_0x3130009 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130009, (void *)0x200, (void *)0x18);
  obj_0x313000a = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000a, (void *)0x20, (void *)0x48);
  obj_0x313000b = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000b, (void *)0x20, (void *)0x48);
  obj_0x313000c = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000c, (void *)0x20, (void *)0x48);
  obj_0x313000d = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000d, (void *)0x218, (void *)0x48);
  obj_0x313000e = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000e, (void *)0x218, (void *)0x78);
  obj_0x313000f = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x313000f, (void *)0x200, (void *)0x168);
  obj_0x3130010 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130010, (void *)0x200, (void *)0x168);
  obj_0x3130011 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130011, (void *)0x20, (void *)0x168);
  obj_0x3130012 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130012, (void *)0x20, (void *)0x198);
  obj_0x3130013 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130013, (void *)0x80, (void *)0x120);
  obj_0x3130014 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130014, (void *)0x20, (void *)0x198);
  obj_0x3130015 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130015, (void *)0x38, (void *)0x198);
  link_target = (void *)0x78;
  obj_0x3130016 = gui_factory_create_component((GuiComponentFactory *)menu_mgr->field_0x24, (void *)0x3130016, (void *)0x20, (void *)0x78);

  call_helper_and_set_flag_104b7726(obj_0x3130016, 0x240, 1);
  link_flag = (void *)0x1;
  call_helper_and_set_flag_104b7744(obj_0x3130016, 0x90, 1);

  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130001, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130002, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130003, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130004, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130005, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130006, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130007, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130008, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130009, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000a, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000b, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000c, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000d, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000e, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x313000f, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130010, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130011, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130012, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130013, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130014, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130015, link_flag, link_target);
  iterate_and_remove_list_entry(obj_0x3130000, obj_0x3130016, link_flag, link_target);

  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)menu_mgr, obj_0x3130000);
  return;
}
