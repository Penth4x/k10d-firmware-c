/* @k10d build_object_tree_with_18_nodes @ 0x103b7782
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void build_object_tree_with_18_nodes(cls_1056ac8c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  
  param_1->field_0x4 = 1;
  pvVar1 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table(pvVar1,(uint *)0x1056aed8/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0000,0,0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0001,0,0);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0002,0,0);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0003,(void *)0x20,(void *)0x78);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0004,(void *)0x20,(void *)0x78);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0005,(void *)0x20,(void *)0x78);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0006,(void *)0x20,(void *)0x78);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0007,(void *)0x20,(void *)0x78);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0008,(void *)0x20,(void *)0x78);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0009,(void *)0x20,(void *)0x78);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000a,(void *)0x20,(void *)0x78);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000b,(void *)0x20,(void *)0x78);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000c,(void *)0x20,(void *)0x90);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000e,(void *)0xb0,(void *)0xd8);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0010,(void *)0xb0,(void *)0x108);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000f,(void *)0xb0,(void *)0xd8);
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c000d,(void *)0x20,(void *)0xa8);
  pvVar19 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0011,(void *)0x1b8,(void *)0x198);
  pvVar21 = (void *)0x198;
  pvVar1 = (void *)gui_factory_create_component(pvVar1,(void *)0x20c0012,(void *)0x200,(void *)(0x198));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar9),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar10),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar12),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar13),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar14),0x240,1);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar18),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar9),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar10),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x90,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar12),0x90,1);
  pvVar20 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar13),0x90,0x1);
  gui_container_add_child(pvVar4,pvVar18,pvVar20,pvVar21);
  gui_container_add_child(pvVar4,pvVar19,pvVar20,pvVar21);
  gui_container_add_child(pvVar4,pvVar1,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar5,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar6,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar7,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar8,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar9,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar10,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar11,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar12,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar13,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar14,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar4,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar17,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar15,pvVar20,pvVar21);
  gui_container_add_child(pvVar3,pvVar16,pvVar20,pvVar21);
  gui_container_add_child(pvVar2,pvVar3,pvVar20,pvVar21);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)&param_1->field5_0x8,pvVar2);
  return;
}
