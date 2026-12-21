/* @k10d init_event_queue_structure @ 0x1038ed32
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a complex event queue or message buffer structure by allocating sub-objects
 *   and linking them.
 * summary:
 *   The function takes a parent object (param_1) and initializes a sub-object at offset
 *   0x24. It calls gui_factory_create_component repeatedly with sequential IDs (0x3150000-0x3150012) to
 *   create or configure multiple sub-components, some with specific sizes (0x18, 0x48,
 *   0x198, 0x120, 0x150). It then links these components using gui_decorator_set_wrapped,
 *   gui_item_add_sub_item, and gui_container_add_child, and sets
 *   up bidirectional links between two specific sub-objects (pvVar13 and pvVar17) using
 *   graph_link_nextprev. Finally, it associates the initialized structure with the parent
 *   object via ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_event_queue_structure(cls_1055a164 *queue_obj, uint32_t unused_param_2,
                                void *factory_arg_c, void *factory_arg_d)

{
  void *evt_root;
  void *evt_0x01;
  void *evt_0x02;
  void *evt_0x03;
  void *evt_0x04;
  void *evt_0x05;
  void *evt_0x06;
  void *evt_0x07;
  void *evt_0x08;
  void *evt_0x09;
  void *evt_0x0a;
  uint32_t evt_0x0b_ptr;
  void *evt_0x0d;
  void *evt_0x0f_ptr;
  void *evt_0x11_ptr;
  uint32_t evt_0x0c_ptr;
  void *evt_0x0e;
  void *evt_0x10_ptr;
  void *evt_0x12_ptr;
  void *arg_size_0x50;
  void *arg_size_0x150;

  gui_factory_register_info_table((GuiComponentFactory *)queue_obj->field_0x24,
                               (uint *)0x1056088c, factory_arg_c, factory_arg_d);

  evt_root   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150000, (void *)0, (void *)0);
  evt_0x01   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150001, (void *)0x20,  (void *)0x18);
  evt_0x02   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150002, (void *)0,     (void *)0);
  evt_0x03   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150003, (void *)0x1a0, (void *)0x18);
  evt_0x04   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150004, (void *)0x1e8, (void *)0x18);
  evt_0x05   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150005, (void *)0x200, (void *)0x18);
  evt_0x06   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150006, (void *)0x218, (void *)0x48);
  evt_0x07   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150007, (void *)0x20,  (void *)0x198);
  evt_0x08   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150008, (void *)0x68,  (void *)0x198);
  evt_0x09   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150009, (void *)0x1b8, (void *)0x198);
  evt_0x0a   = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000a, (void *)0x200, (void *)0x198);
  evt_0x0b_ptr = (uintptr_t)gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000b, (void *)0x50, (void *)0x120);

  evt_0x0d = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000d, (void *)0, (void *)0);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)evt_0x0b_ptr), (uint16_t)0x1e0, (uint16_t)1);

  evt_0x0f_ptr = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000f, (void *)0x50, (void *)0x120);
  evt_0x11_ptr = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150011, (void *)0x50, (void *)0x120);
  evt_0x0c_ptr = (uintptr_t)gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000c, (void *)0x50, (void *)0x150);

  evt_0x0e = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x315000e, (void *)0, (void *)0);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)evt_0x0c_ptr), (uint16_t)0x1e0, (uint16_t)1);

  evt_0x10_ptr = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150010, (void *)0x50, (void *)0x150);
  evt_0x12_ptr = gui_factory_create_component((GuiComponentFactory *)queue_obj->field_0x24, (void *)0x3150012,
                                            (void *)0x50, (void *)0x150);

  gui_decorator_set_wrapped(evt_0x0d, evt_0x0b_ptr);
  gui_decorator_set_wrapped(evt_0x0e, evt_0x0c_ptr);

  gui_item_add_sub_item((GuiItem *)evt_0x0d, evt_0x0f_ptr);
  gui_item_add_sub_item((GuiItem *)evt_0x0e, evt_0x10_ptr);
  gui_item_add_sub_item((GuiItem *)evt_0x0d, evt_0x12_ptr);
  gui_item_add_sub_item((GuiItem *)evt_0x0e, evt_0x11_ptr);

  arg_size_0x50  = (void *)0x50;
  arg_size_0x150 = (void *)0x150;

  gui_container_add_child(evt_root, evt_0x01, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x02, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x03, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x04, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x05, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x06, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x07, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x08, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x09, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x0a, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x0d, arg_size_0x50, arg_size_0x150);
  gui_container_add_child(evt_root, evt_0x0e, arg_size_0x50, arg_size_0x150);

  graph_link_nextprev((GuiItem *)evt_0x0d, (int)evt_0x0e, 0xf, arg_size_0x150);
  graph_link_nextprev((GuiItem *)evt_0x0e, (int)evt_0x0d, 0x10, arg_size_0x150);

  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)queue_obj, evt_root);
  return;
}
