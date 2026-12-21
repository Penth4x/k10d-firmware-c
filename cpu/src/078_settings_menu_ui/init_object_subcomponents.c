/* @k10d init_object_subcomponents @ 0x103d9dea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 078_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Initializes and links multiple sub-objects within the class instance using a factory
 *   helper.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1880001-0x1880014)
 *   to create or retrieve sub-objects. It then configures some of these objects via
 *   call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744, links pairs of
 *   them using gui_decorator_set_wrapped and gui_item_add_sub_item, and
 *   registers all created objects into a container (pvVar16) via
 *   gui_container_add_child. Finally, it establishes bidirectional links between two
 *   specific sub-objects and calls ui_screen_set_event_ctx to finalize the setup.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_object_subcomponents(cls_105965fc *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  uint32_t uVar12;
  void *pvVar13;
  void *iVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_1054d3d4/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880002,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880003,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880006,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000a,(void *)0x1a0,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar8 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar8 + 0xc) + 8) + (int)pvVar8,0);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000b,(void *)0x1e8,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar9 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar9 + 0xc) + 8) + (int)pvVar9,0);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000c,(void *)0x38,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000d,(void *)0x20,(void *)0x60);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar11),0x90,1);
  uVar12 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000f,(void *)0x38,(void *)0x120));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar12)),(uint16_t)(0x210),(uint16_t)(1));
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x188000e,(void *)(0),(void *)(0));
  gui_decorator_set_wrapped(pvVar13,uVar12);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880010,(void *)0x38,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar14);
  uVar12 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880012,(void *)0x38,(void *)0x150));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar12)),(uint16_t)(0x210),(uint16_t)(1));
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880011,(void *)(0),(void *)(0));
  gui_decorator_set_wrapped(pvVar15,uVar12);
  iVar14 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880013,(void *)0x38,(void *)0x150);
  gui_item_add_sub_item((GuiItem *)pvVar15, iVar14);
  pvVar17 = (void *)0x0;
  pvVar18 = (void *)0x0;
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1880014,0x0,0x0);
  gui_container_add_child(pvVar16,pvVar1,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar2,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar3,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar4,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar5,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar6,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar7,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar8,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar9,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar10,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar11,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar13,pvVar17,pvVar18);
  gui_container_add_child(pvVar16,pvVar15,pvVar17,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar15,0xf,pvVar18);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar13,0x10,pvVar18);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar16));
  return;
}
