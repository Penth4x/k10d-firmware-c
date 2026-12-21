/* @k10d instantiate_object_array_and_link @ 0x1037c332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates a fixed set of objects via a factory call, links them into a parent structure,
 *   and attaches the result to the input object.
 * summary:
 *   The function calls gui_factory_create_component approximately 55 times with sequential IDs
 *   (0x3060000-0x3060036) and varying size/offset parameters to instantiate objects. It
 *   then calls gui_container_add_child for each created object, passing a common
 *   parent pointer (pvVar1) and fixed size arguments (0x50, 0x150), suggesting registration
 *   or addition to a container. Two specific objects are cross-linked via
 *   graph_link_nextprev, and the final structure is associated with the input object via
 *   ui_screen_set_event_ctx.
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

void instantiate_object_array_and_link(cls_10558c04 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *pvVar24;
  void *pvVar25;
  void *pvVar26;
  void *pvVar27;
  void *pvVar28;
  void *pvVar29;
  void *pvVar30;
  void *pvVar31;
  void *pvVar32;
  void *pvVar33;
  void *pvVar34;
  void *pvVar35;
  void *pvVar36;
  void *pvVar37;
  void *pvVar38;
  void *pvVar39;
  void *pvVar40;
  void *pvVar41;
  void *pvVar42;
  void *pvVar43;
  void *pvVar44;
  void *pvVar45;
  void *pvVar46;
  void *pvVar47;
  uint32_t uVar48;
  void *pvVar49;
  void *iVar50;
  void *iVar51;
  uint32_t uVar52;
  void *pvVar53;
  void *iVar54;
  void *iVar55;
  void *pvVar56;
  void *pvVar57;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055d240/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060001,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060002,(void *)0x20,(void *)0x18);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060003,(void *)0x218,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060004,(void *)0x218,(void *)0x48);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060005,(void *)0x218,(void *)0x78);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060006,(void *)0x218,(void *)0xa8);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060007,(void *)0x218,(void *)0xd8);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060008,(void *)0x218,(void *)0x108);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060009,(void *)0x214,(void *)0x14);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000a,(void *)0x214,(void *)0x44);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000b,(void *)0x214,(void *)0x74);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000c,(void *)0x214,(void *)0xa4);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000d,(void *)0x214,(void *)0xd4);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000e,(void *)0x214,(void *)0x104);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306000f,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar16),0x180,1);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060010,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar17),0x180,1);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060011,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar18),0x180,1);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060012,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar19),0x180,1);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060013,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar20),0x180,1);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060014,(void *)0x80,(void *)0x30);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar21),0x180,1);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060015,(void *)0x170,(void *)0x168);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060016,(void *)0x1cc,(void *)0x170);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060017,(void *)0x1f0,(void *)0x170);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060018,(void *)0x214,(void *)0x170);
  pvVar26 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060019,(void *)0x238,(void *)0x170);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001a,(void *)0x170,(void *)0x168);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001b,(void *)0x170,(void *)0x168);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001c,(void *)0x170,(void *)0x168);
  pvVar30 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001d,(void *)0x170,(void *)0x138);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001e,(void *)(0),(void *)(0));
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306001f,(void *)0x170,(void *)0x168);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060020,(void *)0x170,(void *)0x168);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060021,(void *)0x170,(void *)0x168);
  pvVar35 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060022,(void *)0x170,(void *)0x168);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060023,(void *)0x170,(void *)0x168);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060024,(void *)0x170,(void *)0x168);
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060025,(void *)0x170,(void *)0x168);
  pvVar39 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060026,(void *)(0),(void *)(0));
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060027,(void *)0x170,(void *)0x168);
  pvVar41 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060028,(void *)(0),(void *)(0));
  pvVar42 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060029,(void *)0x20,(void *)0x168);
  pvVar43 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002a,(void *)0x80,(void *)0x198);
  pvVar44 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002b,(void *)0xe0,(void *)0x198);
  pvVar45 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002c,(void *)0x1b8,(void *)0x198);
  pvVar46 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002d,(void *)0x200,(void *)0x198);
  pvVar47 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002e,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar47),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar47),0x90,1);
  uVar48 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x306002f,(void *)0x50,(void *)0x120));
  pvVar49 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060031,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar48)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar50 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060033,(void *)0x50,(void *)0x120);
  iVar51 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060035,(void *)0x50,(void *)0x120);
  uVar52 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060030,(void *)0x50,(void *)0x150));
  pvVar53 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060032,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar52)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar54 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060034,(void *)0x50,(void *)0x150);
  pvVar56 = (void *)0x50;
  pvVar57 = (void *)0x150;
  iVar55 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3060036,(void *)0x50,(void *)0x150);
  gui_decorator_set_wrapped(pvVar49,uVar48);
  gui_decorator_set_wrapped(pvVar53,uVar52);
  gui_item_add_sub_item((GuiItem *)pvVar49, iVar50);
  gui_item_add_sub_item((GuiItem *)pvVar53, iVar54);
  gui_item_add_sub_item((GuiItem *)pvVar49, iVar55);
  gui_item_add_sub_item((GuiItem *)pvVar53, iVar51);
  gui_container_add_child(pvVar1,pvVar2,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar3,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar4,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar5,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar6,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar7,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar8,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar9,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar10,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar11,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar12,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar13,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar14,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar15,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar16,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar17,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar18,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar19,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar20,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar21,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar22,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar23,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar24,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar25,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar26,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar27,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar28,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar29,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar30,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar31,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar32,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar33,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar34,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar35,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar36,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar37,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar38,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar39,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar40,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar41,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar42,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar43,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar44,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar45,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar46,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar47,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar49,pvVar56,pvVar57);
  gui_container_add_child(pvVar1,pvVar53,pvVar56,pvVar57);
  graph_link_nextprev((GuiItem *)pvVar49,(int)pvVar53,0xf,pvVar57);
  graph_link_nextprev((GuiItem *)pvVar53,(int)pvVar49,0x10,pvVar57);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
