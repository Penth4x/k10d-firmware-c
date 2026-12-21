/* @k10d init_event_queue_chain @ 0x1038e852
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates and links a chain of event queue objects with specific sizes and flags.
 * summary:
 *   The function allocates a parent object and multiple child objects using gui_factory_create_component
 *   with IDs in the 0x3140000 range. It configures specific child objects with
 *   call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744, then links
 *   them into a chain using gui_decorator_set_wrapped and
 *   gui_item_add_sub_item. Finally, it registers the chain with the
 *   parent object via gui_container_add_child and ui_screen_set_event_ctx.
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

void init_event_queue_chain(cls_1055a090 *queue_ctx, uint32_t unused_param, void *match_key, void *match_val)

{
  void *parent_node;
  void *child_0x3140001;
  void *child_0x3140002;
  void *child_0x3140003;
  void *child_0x3140004;
  void *child_0x3140005;
  void *child_0x3140006;
  uint32_t child_0x3140007;
  void *child_0x3140009;
  void *child_0x314000b;
  uint32_t child_0x3140008;
  void *child_0x314000a;
  void *child_0x314000c;
  void *link_size_lo;
  void *link_size_hi;

  gui_factory_register_info_table((GuiComponentFactory *)queue_ctx->field_0x24, (uint *)0x10560774, match_key, match_val);

  parent_node = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140000, (void *)0, (void *)0);
  child_0x3140001 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140001, (void *)0x20, (void *)0x18);
  child_0x3140002 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140002, (void *)0x20, (void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)child_0x3140002), 0x240, 1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)child_0x3140002), 0x90, 1);

  child_0x3140003 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140003, (void *)0x20, (void *)0x198);
  child_0x3140004 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140004, (void *)0x80, (void *)0x198);
  child_0x3140005 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140005, (void *)0x1b8, (void *)0x198);
  child_0x3140006 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140006, (void *)0x200, (void *)0x198);
  child_0x3140007 = (uint32_t)gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140007, (void *)0x50, (void *)0x120);
  child_0x3140009 = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140009, (void *)0, (void *)0);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)child_0x3140007), 0x1e0, 1);

  child_0x314000b = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x314000b, (void *)0x50, (void *)0x120);
  child_0x3140008 = (uint32_t)gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x3140008, (void *)0x50, (void *)0x150);
  child_0x314000a = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x314000a, (void *)0, (void *)0);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)child_0x3140008), 0x1e0, 1);

  link_size_hi = (void *)0x150;
  link_size_lo = (void *)0x50;
  child_0x314000c = gui_factory_create_component((GuiComponentFactory *)queue_ctx->field_0x24, (void *)0x314000c, (void *)0x50, (void *)0x150);

  gui_decorator_set_wrapped(child_0x3140009, child_0x3140007);
  gui_decorator_set_wrapped(child_0x314000a, child_0x3140008);
  gui_item_add_sub_item((GuiItem *)child_0x3140009, child_0x314000b);
  gui_item_add_sub_item((GuiItem *)child_0x314000a, child_0x314000c);

  gui_container_add_child(parent_node, child_0x3140001, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140002, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140003, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140004, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140005, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140006, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x3140009, link_size_lo, link_size_hi);
  gui_container_add_child(parent_node, child_0x314000a, link_size_lo, link_size_hi);

  graph_link_nextprev((GuiItem *)child_0x3140009, (int)child_0x314000a, 0xf, link_size_hi);
  graph_link_nextprev((GuiItem *)child_0x314000a, (int)child_0x3140009, 0x10, link_size_hi);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)queue_ctx, parent_node);
}
