/* @k10d init_twenty_one_subobjects @ 0x1038f3f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates and registers 21 sub-objects with a parent container using sequential IDs.
 * summary:
 *   The function initializes a parent object at param_1+0x24, then calls gui_factory_create_component 21
 *   times with incrementing IDs (0x3170000-0x3170015) to create sub-objects. It configures
 *   specific sub-objects (indices 1 and 20) via call_helper_and_set_flag_104b7726 and
 *   call_helper_and_set_flag_104b7744, then registers all 21 sub-objects with the parent
 *   using gui_container_add_child. Finally, it links the first sub-object to the
 *   parent via ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_text_label_widget.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_twenty_one_subobjects(cls_1055a234 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *pvVar22;
  void *pvVar23;
  uint8_t *puVar24;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x10560a1c/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170001,(void *)0x20,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar2),0x240,1);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170002,(void *)0x20,(void *)0x18);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170003,(void *)0xe0,(void *)0x90);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170004,(void *)0xe0,(void *)0xd8);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170005,(void *)0x170,(void *)0xd8);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170006,(void *)0x128,(void *)0x120);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170007,(void *)0x98,(void *)0xd8);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170008,(void *)0x1a0,(void *)0xd8);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170009,(void *)0x128,(void *)0x150);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000a,(void *)0x1a0,(void *)0x78);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000b,(void *)0x1d0,(void *)0x78);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000c,(void *)(0),(void *)(0));
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000d,(void *)0x20,(void *)0x18);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000e,(void *)0x20,(void *)0x18);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x317000f,(void *)0x20,(void *)0x18);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170010,(void *)0x200,(void *)0x168);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170011,(void *)0x200,(void *)0x168);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170012,(void *)0x200,(void *)0x168);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170013,(void *)0x200,(void *)0x168);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170014,(void *)0x200,(void *)0x168);
  puVar24 = (uint8_t *)0x78;
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3170015,(void *)0x20,(void *)(0x78));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar22),0x240,1);
  pvVar23 = (void *)0x1;
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar22),0x90,0x1);
  gui_container_add_child(pvVar1,pvVar2,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar3,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar4,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar5,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar6,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar7,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar8,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar9,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar10,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar11,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar12,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar13,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar14,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar15,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar16,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar17,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar18,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar19,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar20,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar21,pvVar23,puVar24);
  gui_container_add_child(pvVar1,pvVar22,pvVar23,puVar24);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
