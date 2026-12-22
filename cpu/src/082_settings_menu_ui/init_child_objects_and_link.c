/* @k10d init_child_objects_and_link @ 0x103e3f8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 082_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Creates and initializes a series of child objects, links them into a container, and
 *   registers the container.
 * summary:
 *   The function allocates multiple child objects using gui_factory_create_component with specific IDs
 *   and sizes. It initializes these objects via virtual calls and helper functions
 *   (call_helper_and_set_flag_104b7726, call_helper_and_set_flag_104b7744), then links them
 *   into a parent object (pvVar10) using gui_container_add_child. Finally, it
 *   registers the parent object with ui_screen_set_event_ctx. This appears to be an
 *   initialization routine for a composite object structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "event_node_ops_b.h"

void init_child_objects_and_link(cls_10596f7c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x1054d578/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1890001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1890005,(void *)0x20,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar2 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar2 + 0xc) + 8) + (int)pvVar2,0);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1890006,(void *)0x80,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8) + (int)pvVar3,0);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1890008,(void *)0x20,(void *)0x60);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar4),0x90,1);
  (((vtbl_entry*)(*(int *)((int)pvVar4 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar4 + 0xc) + 8) + (int)pvVar4,0);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1890009,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar5),0x90,1);
  (((vtbl_entry*)(*(int *)((int)pvVar5 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar5 + 0xc) + 8) + (int)pvVar5,0);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x189000a,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar6),0x90,1);
  (((vtbl_entry*)(*(int *)((int)pvVar6 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar6 + 0xc) + 8) + (int)pvVar6,0);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x189000b,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar7),0x90,1);
  (((vtbl_entry*)(*(int *)((int)pvVar7 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar7 + 0xc) + 8) + (int)pvVar7,0);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x189000c,(void *)0x20,(void *)0x60);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x90,1);
  (((vtbl_entry*)(*(int *)((int)pvVar8 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar8 + 0xc) + 8) + (int)pvVar8,0);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x189000d,(void *)0x50,(void *)0xf0);
  init_object_with_hash_and_flag(pvVar9,0);
  pvVar11 = (void *)0x0;
  pvVar12 = (void *)0x0;
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x189000e,0x0,0x0);
  gui_container_add_child(pvVar10,pvVar1,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar2,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar3,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar4,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar5,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar6,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar7,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar8,pvVar11,pvVar12);
  gui_container_add_child(pvVar10,pvVar9,pvVar11,pvVar12);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar10));
  return;
}
