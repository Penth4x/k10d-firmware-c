/* @k10d allocate_and_register_object_array @ 0x1038bd04
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a series of child objects with specific dimensions and registers them into a
 *   parent container.
 * summary:
 *   The function initializes a base object via gui_factory_register_info_table, then allocates
 *   multiple child objects (IDs 0x3110000-0x311001d) using gui_factory_create_component. It configures
 *   their sizes using call_helper_and_set_flag_104b7726 and
 *   call_helper_and_set_flag_104b7744, and registers all allocated objects into the parent
 *   structure using gui_container_add_child before finalizing with
 *   ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void allocate_and_register_object_array(cls_10559b1c *mgr,uint32_t unused_param_2,void *param_3,void *alloc_height)

{
  short sub_offset;
  void *base_obj;
  void *template_obj;
  int field_a;
  int field_b;
  void *item_02;
  void *item_03;
  void *item_04;
  void *item_05;
  void *item_06;
  void *item_07;
  void *item_08;
  void *item_09;
  void *item_0a;
  void *item_0b;
  void *item_0c;
  void *item_0d;
  void *item_0e;
  void *item_0f;
  void *item_10;
  void *item_11;
  void *item_12;
  void *item_13;
  void *item_14;
  void *item_15;
  void *item_16;
  void *item_17;
  void *pvVar28;
  void *pvVar29;
  void *pvVar30;
  void *pvVar31;
  void *pvVar32;
  void *pvVar33;
  void *reg_height;
  int iVar35;
  void *item_18;
  uint8_t copy_buf [8];
  uint32_t vtbl_out [2];
  uint32_t pair_buf [5];
  
  gui_factory_register_info_table((GuiComponentFactory *)(mgr) ->field_0x24,(uint *)0x10560260/*ROM*/,param_3,alloc_height);
  base_obj = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110000,(void *)(0),(void *)(0));
  template_obj = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110001,(void *)(0),(void *)(0));
  (((vtbl_entry*)(*(int *)((int)template_obj + 0xc)))[5].fn)
            (vtbl_out,(int)((vtbl_entry*)(*(int *)((int)template_obj + 0xc)))[5].adj + (int)template_obj);
  field_a = gui_size_get_width((const GuiSize *)(const void *)vtbl_out);
  field_b = gui_size_get_height((const GuiSize *)(const void *)vtbl_out);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), (0x240U - field_a >> 1) + 0x20, (0x1b0U - field_b >> 1) + 0x18);
  field_b = *(int *)((int)template_obj + 0xc);
  sub_offset = *(short *)(field_b + 0x10);
  field_a = 8;
  do {
    iVar35 = field_a + -4;
    *(uint32_t *)(copy_buf + field_a + -4) = *(uint32_t *)((int)pair_buf + field_a);
    field_a = iVar35;
  } while (iVar35 != 0);
  (((vtbl_entry*)(field_b))[2].fn)((int)sub_offset + (int)template_obj,copy_buf);
  gui_point_delete((GuiPoint *)(void *)copy_buf, 2);
  item_02 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110002,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_02),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_02),0x90,1);
  item_03 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110003,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_03),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_03),0x90,1);
  item_04 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110004,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_04),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_04),0x90,1);
  item_05 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110005,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_05),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_05),0x90,1);
  item_06 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110006,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_06),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_06),0x90,1);
  item_07 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110007,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_07),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_07),0x90,1);
  item_08 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110008,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_08),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_08),0x90,1);
  item_09 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110009,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_09),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_09),0x90,1);
  item_0a = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000a,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0a),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0a),0x90,1);
  item_0b = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000b,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0b),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0b),0x90,1);
  item_0c = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000c,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0c),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0c),0x90,1);
  item_0d = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000d,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0d),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0d),0x90,1);
  item_0e = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000e,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0e),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0e),0x90,1);
  item_0f = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311000f,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_0f),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_0f),0x90,1);
  item_10 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110010,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_10),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_10),0x90,1);
  item_11 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110011,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_11),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_11),0x90,1);
  item_12 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110012,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_12),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_12),0x90,1);
  item_13 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110013,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_13),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(item_13),0x90,1);
  item_14 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110014,(void *)0x20,(void *)0x90);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_14),0x240,1);
  item_15 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110015,(void *)0x20,(void *)0x90);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_15),0x240,1);
  item_16 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110016,(void *)0x20,(void *)0x90);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_16),0x240,1);
  item_17 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110017,(void *)0x20,(void *)0x90);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(item_17),0x240,1);
  item_18 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110018,(void *)(0),(void *)(0));
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x3110019,(void *)0x1b8,(void *)0x198);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311001a,(void *)0x200,(void *)0x198);
  pvVar30 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311001b,(void *)0x20,(void *)0x198);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311001c,(void *)0x80,(void *)0x198);
  pvVar33 = (void *)0x50;
  reg_height = (void *)0xf0;
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(mgr->field_0x24),(void *)0x311001d,(void *)(0x50),(void *)0xf0);
  gui_container_add_child(base_obj,template_obj,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_02,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_03,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_04,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_05,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_06,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_07,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_08,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_09,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0a,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0b,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0c,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0d,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0e,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_0f,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_10,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_11,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_12,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_13,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_14,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_15,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_16,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_17,pvVar33,reg_height);
  gui_container_add_child(base_obj,item_18,pvVar33,reg_height);
  gui_container_add_child(base_obj,pvVar28,pvVar33,reg_height);
  gui_container_add_child(base_obj,pvVar29,pvVar33,reg_height);
  gui_container_add_child(base_obj,pvVar30,pvVar33,reg_height);
  gui_container_add_child(base_obj,pvVar31,pvVar33,reg_height);
  gui_container_add_child(base_obj,pvVar32,pvVar33,reg_height);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)mgr,base_obj);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), 2);
  gui_size_delete((GuiSize *)(void *)vtbl_out, 2);
  return;
}
