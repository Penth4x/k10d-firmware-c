/* @k10d create_and_register_object_set @ 0x1040256e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Creates a large set of objects with sequential IDs and registers each with a parent
 *   manager.
 * summary:
 *   The function calls gui_factory_create_component approximately 85 times with sequential IDs
 *   (0x3160000-0x316005a) to create objects, passing varying size and type parameters. It
 *   then registers each created object with a parent object (derived from param_1+0x24) via
 *   gui_container_add_child. Several objects are further configured using
 *   call_helper_and_set_flag_104b7726 and call_helper_and_set_flag_104b7744, and linked
 *   together using gui_decorator_set_wrapped and gui_item_add_sub_item.
 *   The final call ui_screen_set_event_ctx likely activates or finalizes the setup.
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

void create_and_register_object_set(cls_10598538 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *pvVar48;
  void *pvVar49;
  void *pvVar50;
  void *pvVar51;
  void *pvVar52;
  void *pvVar53;
  void *pvVar54;
  void *pvVar55;
  void *pvVar56;
  void *pvVar57;
  void *pvVar58;
  void *pvVar59;
  void *pvVar60;
  void *pvVar61;
  void *pvVar62;
  void *pvVar63;
  void *pvVar64;
  void *pvVar65;
  void *pvVar66;
  void *pvVar67;
  void *pvVar68;
  void *pvVar69;
  void *pvVar70;
  void *pvVar71;
  void *pvVar72;
  void *pvVar73;
  void *pvVar74;
  void *pvVar75;
  void *pvVar76;
  void *pvVar77;
  void *pvVar78;
  void *pvVar79;
  void *pvVar80;
  void *pvVar81;
  void *pvVar82;
  void *pvVar83;
  uint32_t uVar84;
  void *pvVar85;
  void *iVar86;
  void *iVar87;
  uint32_t uVar88;
  void *pvVar89;
  void *iVar90;
  void *iVar91;
  void *pvVar92;
  void *pvVar93;
  
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x105986c4/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160001,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160002,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar3),0x60,1);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160003,(void *)0x20,(void *)0xd8);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160004,(void *)0x230,(void *)0xd8);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160005,(void *)0x20,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160006,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160007,(void *)0x20,(void *)0x18);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160008,(void *)0x20,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160009,(void *)0x80,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000a,(void *)0xb0,(void *)0x18);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000b,(void *)0x1a0,(void *)0x18);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000c,(void *)0x1e8,(void *)0x18);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000d,(void *)0x200,(void *)0x18);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000e,(void *)0x20,(void *)0x198);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316000f,(void *)0x80,(void *)0x198);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160010,(void *)0x1b8,(void *)0x198);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160011,(void *)0x200,(void *)0x198);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160012,(void *)0x20,(void *)0x18);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160013,(void *)0x20,(void *)0x18);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160014,(void *)0x1a0,(void *)0x18);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160015,(void *)0x248,(void *)0x18);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160016,(void *)0x1d0,(void *)0x18);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160017,(void *)0x1d0,(void *)0x18);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160018,(void *)0x1d0,(void *)0x18);
  pvVar26 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160019,(void *)0x20,(void *)0x48);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001a,(void *)0x20,(void *)0x48);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001b,(void *)0x1a0,(void *)0x48);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001c,(void *)0x248,(void *)0x48);
  pvVar30 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001d,(void *)0x1d0,(void *)0x48);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001e,(void *)0x1d0,(void *)0x48);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316001f,(void *)0x1d0,(void *)0x48);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160020,(void *)0x20,(void *)0x78);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160021,(void *)0x20,(void *)0x78);
  pvVar35 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160022,(void *)0x1a0,(void *)0x78);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160023,(void *)0x248,(void *)0x78);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160024,(void *)0x1d0,(void *)0x78);
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160025,(void *)0x1d0,(void *)0x78);
  pvVar39 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160026,(void *)0x1d0,(void *)0x78);
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160027,(void *)0x1d0,(void *)0x78);
  pvVar41 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160028,(void *)0x1d0,(void *)0x78);
  pvVar42 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160029,(void *)0x1d0,(void *)0x78);
  pvVar43 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002a,(void *)0x1d0,(void *)0x78);
  pvVar44 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002b,(void *)0x1d0,(void *)0x78);
  pvVar45 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002c,(void *)0x1d0,(void *)0x78);
  pvVar46 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002d,(void *)0x1d0,(void *)0x78);
  pvVar47 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002e,(void *)0x1b8,(void *)0x78);
  pvVar48 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316002f,(void *)0x1b8,(void *)0x78);
  pvVar49 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160030,(void *)0x1b8,(void *)0x78);
  pvVar50 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160031,(void *)0x1b8,(void *)0x78);
  pvVar51 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160032,(void *)0x20,(void *)0xa8);
  pvVar52 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160033,(void *)0x20,(void *)0xa8);
  pvVar53 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160034,(void *)0x1a0,(void *)0xa8);
  pvVar54 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160035,(void *)0x248,(void *)0xa8);
  pvVar55 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160036,(void *)0x1b8,(void *)0xa8);
  pvVar56 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160037,(void *)(0),(void *)(0));
  pvVar57 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160038,(void *)0x20,(void *)0xd8);
  pvVar58 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160039,(void *)0x20,(void *)0xd8);
  pvVar59 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003a,(void *)0x1a0,(void *)0xd8);
  pvVar60 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003b,(void *)0x248,(void *)0xd8);
  pvVar61 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003c,(void *)0x1d0,(void *)0xd8);
  pvVar62 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003d,(void *)0x1d0,(void *)0xd8);
  pvVar63 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003e,(void *)0x20,(void *)0x108);
  pvVar64 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316003f,(void *)0x20,(void *)0x108);
  pvVar65 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160040,(void *)0x1a0,(void *)0x108);
  pvVar66 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160041,(void *)0x248,(void *)0x108);
  pvVar67 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160042,(void *)0x1b8,(void *)0x108);
  pvVar68 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160043,(void *)(0),(void *)(0));
  pvVar69 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160044,(void *)0x20,(void *)0x138);
  pvVar70 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160045,(void *)0x20,(void *)0x138);
  pvVar71 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160046,(void *)0x1a0,(void *)0x138);
  pvVar72 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160047,(void *)0x248,(void *)0x138);
  pvVar73 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160048,(void *)0x1b8,(void *)0x138);
  pvVar74 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160049,(void *)(0),(void *)(0));
  pvVar75 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004a,(void *)0x20,(void *)0x168);
  pvVar76 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004b,(void *)0x20,(void *)0x168);
  pvVar77 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004d,(void *)0x1a0,(void *)0x168);
  pvVar78 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004c,(void *)0x248,(void *)0x168);
  pvVar79 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004e,(void *)0x1b8,(void *)0x168);
  pvVar80 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316004f,(void *)(0),(void *)(0));
  pvVar81 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160050,(void *)0x20,(void *)0x168);
  pvVar82 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160051,(void *)0x68,(void *)0x168);
  pvVar83 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160052,(void *)0x20,(void *)0x78);
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar83),0x240,1);
  gui_text_label_widget_set_v_layout((GuiTextLabelWidget *)(uintptr_t)(pvVar83),0x90,1);
  uVar84 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160053,(void *)0x50,(void *)0x120));
  pvVar85 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160055,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar84)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar86 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160057,(void *)0x50,(void *)0x120);
  iVar87 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160059,(void *)0x50,(void *)0x120);
  uVar88 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160054,(void *)0x50,(void *)0x150));
  pvVar89 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160056,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar88)),(uint16_t)(0x1e0),(uint16_t)(1));
  iVar90 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3160058,(void *)0x50,(void *)0x150);
  pvVar92 = (void *)0x50;
  pvVar93 = (void *)0x150;
  iVar91 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x316005a,(void *)0x50,(void *)0x150);
  gui_decorator_set_wrapped(pvVar85,uVar84);
  gui_decorator_set_wrapped(pvVar89,uVar88);
  gui_item_add_sub_item((GuiItem *)pvVar85, iVar86);
  gui_item_add_sub_item((GuiItem *)pvVar89, iVar90);
  gui_item_add_sub_item((GuiItem *)pvVar85, iVar91);
  gui_item_add_sub_item((GuiItem *)pvVar89, iVar87);
  gui_container_add_child(pvVar1,pvVar2,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar3,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar4,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar5,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar6,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar7,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar8,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar9,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar10,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar11,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar12,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar13,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar14,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar15,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar16,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar17,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar18,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar19,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar20,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar21,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar22,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar23,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar24,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar25,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar26,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar27,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar28,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar29,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar30,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar31,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar32,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar33,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar34,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar35,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar36,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar37,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar38,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar39,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar40,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar41,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar42,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar43,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar44,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar45,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar46,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar47,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar48,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar49,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar50,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar51,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar52,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar53,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar54,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar55,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar56,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar57,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar58,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar59,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar60,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar61,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar62,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar63,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar64,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar65,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar66,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar67,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar68,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar69,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar70,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar71,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar72,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar73,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar74,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar75,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar76,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar77,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar78,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar79,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar80,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar81,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar82,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar83,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar85,pvVar92,pvVar93);
  gui_container_add_child(pvVar1,pvVar89,pvVar92,pvVar93);
  graph_link_nextprev((GuiItem *)pvVar85,(int)pvVar89,0xf,pvVar93);
  graph_link_nextprev((GuiItem *)pvVar89,(int)pvVar85,0x10,pvVar93);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
