/* @k10d instantiate_and_link_object_array @ 0x1037f13c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates a set of objects via a factory call and links them into a parent structure.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x3070000-0x307001c)
 *   and varying size parameters to instantiate numerous objects. It then uses
 *   gui_container_add_child to add these objects to a parent structure (pvVar1) and
 *   gui_item_add_sub_item/graph_link_nextprev to establish relationships
 *   between specific object groups. Finally, it attaches the constructed structure to the
 *   main object via ui_screen_set_event_ctx.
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

void instantiate_and_link_object_array(cls_10558da4 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar15;
  void *iVar16;
  void *pvVar17;
  uint32_t uVar18;
  void *iVar19;
  void *iVar20;
  void *pvVar21;
  void *iVar22;
  void *iVar23;
  void *pvVar24;
  uint32_t uVar25;
  void *pvVar26;
  void *pvVar27;
  void *iVar28;
  void *iVar29;
  void *pvVar30;
  void *pvVar31;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055d6c8/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070001,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070002,(void *)0x20,(void *)0x18);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070003,(void *)0x1a0,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070004,(void *)0x1e8,(void *)0x18);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070005,(void *)0x200,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070006,(void *)0x218,(void *)0x48);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070007,(void *)0x20,(void *)0x90);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar8),0x60,1);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070017,(void *)0x20,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070018,(void *)0x68,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070019,(void *)0x20,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307001a,(void *)0x80,(void *)0x198);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307001b,(void *)0x1b8,(void *)0x198);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307001c,(void *)0x200,(void *)0x198);
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000b,(void *)0x20,(void *)0x120);
  iVar16 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000a,(void *)0x20,(void *)0x120);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070008,(void *)(0),(void *)(0));
  uVar18 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070009,(void *)0x50,(void *)0x120));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar18)),(uint16_t)(0x120),(uint16_t)(1));
  iVar19 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000c,(void *)0x1a0,(void *)0x120);
  iVar20 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000d,(void *)0x218,(void *)0x120);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000e,(void *)0x1d0,(void *)0x120);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070012,(void *)0x20,(void *)0x150);
  iVar23 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070011,(void *)0x20,(void *)0x150);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x307000f,(void *)(0),(void *)(0));
  uVar25 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070010,(void *)0x50,(void *)0x150));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar25)),(uint16_t)(0x120),(uint16_t)(1));
  pvVar26 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070015,(void *)0x1d0,(void *)0x150);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070016,(void *)0x1d0,(void *)0x150);
  iVar28 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070013,(void *)0x1a0,(void *)0x150);
  pvVar30 = (void *)0x218;
  pvVar31 = (void *)0x150;
  iVar29 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3070014,(void *)0x218,(void *)0x150);
  gui_container_add_child(pvVar1,pvVar2,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar3,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar4,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar5,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar6,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar7,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar8,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar9,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar10,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar11,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar12,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar13,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar14,pvVar30,pvVar31);
  gui_decorator_set_wrapped(pvVar17,uVar18);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar16);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar19);
  gui_item_add_sub_item((GuiItem *)pvVar17, iVar20);
  gui_container_add_child(pvVar1,pvVar21,pvVar30,pvVar31);
  gui_decorator_set_wrapped(pvVar24,uVar25);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar23);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar15);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar28);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar29);
  gui_container_add_child(pvVar1,pvVar26,pvVar30,pvVar31);
  gui_container_add_child(pvVar1,pvVar27,pvVar30,pvVar31);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar24,0xf,pvVar31);
  pvVar2 = (void *)0x10;
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar17,0x10,pvVar31);
  gui_container_add_child(pvVar1,pvVar17,pvVar2,pvVar31);
  gui_container_add_child(pvVar1,pvVar24,pvVar2,pvVar31);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
