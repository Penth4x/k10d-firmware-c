/* @k10d instantiate_and_link_object_graph_103d7d7a @ 0x103d7d7a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 078_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Creates many objects via a factory, links them with two helpers, and registers them
 *   into containers.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1800001-0x180005c)
 *   to create numerous object instances. It then uses
 *   gui_item_add_sub_item and graph_link_nextprev to establish
 *   relationships between these objects, and gui_container_add_child to register them
 *   into container objects. Finally, it calls ui_screen_set_event_ctx to attach the
 *   root of this structure to the parent class instance.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_popup.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void instantiate_and_link_object_graph_103d7d7a(cls_1059656c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar13;
  void *pvVar14;
  void *pvVar15;
  void *pvVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  void *iVar22;
  void *iVar23;
  void *pvVar24;
  void *pvVar25;
  void *iVar26;
  void *pvVar27;
  void *iVar28;
  void *pvVar29;
  void *iVar30;
  void *pvVar31;
  void *iVar32;
  void *iVar33;
  void *pvVar34;
  void *iVar35;
  void *pvVar36;
  void *pvVar37;
  void *pvVar38;
  uint8_t *puVar39;
  void *pvVar40;
  uint8_t *puVar41;
  void *pvVar42;
  uint32_t auStack_10 [2];
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x1054b548/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800002,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800003,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800006,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800008,(void *)0x20,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800009,(void *)0x80,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000d,(void *)0x38,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000b,(void *)0x1a0,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar11 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar11 + 0xc) + 8) + (int)pvVar11,0);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000c,(void *)0x200,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar12 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar12 + 0xc) + 8) + (int)pvVar12,0);
  iVar13 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000a,(void *)0x80,(void *)0x198);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800013,(void *)0x38,(void *)0x60);
  (((vtbl_entry*)(*(int *)((int)pvVar14 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar14 + 0xc) + 8) + (int)pvVar14,0);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800014,(void *)0x38,(void *)0x60);
  (((vtbl_entry*)(*(int *)((int)pvVar15 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar15 + 0xc) + 8) + (int)pvVar15,0);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800015,(void *)0x38,(void *)0x60);
  (((vtbl_entry*)(*(int *)((int)pvVar16 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar16 + 0xc) + 8) + (int)pvVar16,0);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800016,(void *)0x38,(void *)0x60);
  (((vtbl_entry*)(*(int *)((int)pvVar17 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar17 + 0xc) + 8) + (int)pvVar17,0);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800049,(void *)0xec,(void *)0xd8);
  (((vtbl_entry*)(*(int *)((int)pvVar18 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar18 + 0xc) + 8) + (int)pvVar18,0);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004a,(void *)0xf8,(void *)0xf0);
  (((vtbl_entry*)(*(int *)((int)pvVar19 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar19 + 0xc) + 8) + (int)pvVar19,0);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004b,(void *)0xf8,(void *)0xf0);
  (((vtbl_entry*)(*(int *)((int)pvVar20 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar20 + 0xc) + 8) + (int)pvVar20,0);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000e,(void *)0x80,(void *)0x60);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180000f,(void *)0x20,(void *)0x60);
  iVar23 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800010,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar21, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800012,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar21, iVar22);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800017,(void *)0x80,(void *)0x60);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800018,(void *)0x38,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar22);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001a,(void *)0x80,(void *)0x90);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001b,(void *)0x38,(void *)0x90);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800019,(void *)0x38,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar22);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800020,(void *)0x80,(void *)0xc0);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800021,(void *)0x38,(void *)0xc0);
  iVar28 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001f,(void *)0x38,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar22);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001d,(void *)0x80,(void *)0xf0);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001e,(void *)0x38,(void *)0xf0);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180001c,(void *)0x38,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar22);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800023,(void *)0x80,(void *)0x120);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800024,(void *)0x38,(void *)0x120);
  iVar32 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800022,(void *)0x38,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800025,(void *)0x1c,(void *)0x60);
  iVar33 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800026,(void *)0x34,(void *)0x5c);
  puVar41 = (uint8_t *)0x5c;
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800027,(void *)0x34,(void *)(0x5c));
  puVar39 = (uint8_t *)0x60;
  iVar35 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, 0x80, 0x60);
  gui_popup_set_preview_pos(pvVar34, iVar35);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  gui_container_add_child(pvVar34,pvVar24,puVar39,puVar41);
  gui_container_add_child(pvVar34,pvVar25,puVar39,puVar41);
  gui_container_add_child(pvVar34,pvVar29,puVar39,puVar41);
  gui_container_add_child(pvVar34,pvVar27,puVar39,puVar41);
  gui_container_add_child(pvVar34,pvVar31,puVar39,puVar41);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar30);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar28);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar32);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar33);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar13);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar23);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar31,0x10,puVar41);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar25,0xf,puVar41);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar24,0x10,puVar41);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,puVar41);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,puVar41);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar29,0xf,puVar41);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar27,0x10,puVar41);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar31,0xf,puVar41);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar29,0x10,puVar41);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,0xf,puVar41);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar34,0xd,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,0xc,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,0x11,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,0xe,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,7,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,0,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,1,puVar41);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar21,3,puVar41);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800028,(void *)0x20,(void *)0xa8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800029,(void *)0x20,(void *)0xa8);
  iVar23 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800011,(void *)0x20,(void *)0xa8);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002a,(void *)0x1a0,(void *)0xa8);
  gui_item_add_sub_item((GuiItem *)pvVar24, iVar22);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004c,(void *)0x1b8,(void *)0x6e);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004d,(void *)0x1b8,(void *)0x6e);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar22);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004e,(void *)0x1b8,(void *)0x9e);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004f,(void *)0x1b8,(void *)0x9e);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar22);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800050,(void *)0x1b8,(void *)0xce);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800051,(void *)0x1b8,(void *)0xce);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar22);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800052,(void *)0x1b8,(void *)0xfe);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004d,(void *)0x1b8,(void *)0xfe);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar22);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800054,(void *)0x1b8,(void *)0x12e);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180004f,(void *)0x1b8,(void *)0x12e);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar22);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800056,(void *)0x1b8,(void *)0x15e);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800051,(void *)0x1b8,(void *)0x15e);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800058,(void *)0x19c,(void *)0xa8);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800059,(void *)0x1b4,(void *)0x68);
  pvVar42 = (void *)0x68;
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180005a,(void *)0x1b4,(void *)(0x68));
  pvVar40 = (void *)0xa8;
  iVar28 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, 0x1b8, 0xa8);
  gui_popup_set_preview_pos(pvVar38, iVar28);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  gui_container_add_child(pvVar38,pvVar25,pvVar40,pvVar42);
  gui_container_add_child(pvVar38,pvVar27,pvVar40,pvVar42);
  gui_container_add_child(pvVar38,pvVar29,pvVar40,pvVar42);
  gui_container_add_child(pvVar38,pvVar31,pvVar40,pvVar42);
  gui_container_add_child(pvVar38,pvVar36,pvVar40,pvVar42);
  gui_container_add_child(pvVar38,pvVar37,pvVar40,pvVar42);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar13);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar23);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar29,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar27,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar31,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar29,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar36,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar31,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar37,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar36,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,0xc,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,0x11,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,0xe,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,7,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,0,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,1,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar24,3,pvVar42);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002b,(void *)0x1b8,(void *)0xa8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002c,(void *)0x1b8,(void *)0xa8);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar22);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002d,(void *)0x1b8,(void *)0xd8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002e,(void *)0x1b8,(void *)0xd8);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar22);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180002f,(void *)0x1b8,(void *)0x108);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800030,(void *)0x1b8,(void *)0x108);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800032,(void *)0x19c,(void *)0xa8);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800033,(void *)0x1b4,(void *)0xa4);
  pvVar37 = (void *)0xa4;
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800034,(void *)0x1b4,(void *)(0xa4));
  pvVar36 = (void *)0xa8;
  iVar28 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, 0x1b8, 0xa8);
  gui_popup_set_preview_pos(pvVar31, iVar28);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  gui_container_add_child(pvVar31,pvVar25,pvVar36,pvVar37);
  gui_container_add_child(pvVar31,pvVar27,pvVar36,pvVar37);
  gui_container_add_child(pvVar31,pvVar29,pvVar36,pvVar37);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar13);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar23);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar29,0xf,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar27,0x10,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,0xc,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,0x11,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,0xe,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,7,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,0,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,1,pvVar37);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar24,3,pvVar37);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800035,(void *)0x1b8,(void *)0xa8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800036,(void *)0x1b8,(void *)0xa8);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar22);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800037,(void *)0x1b8,(void *)0xd8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800038,(void *)0x1b8,(void *)0xd8);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar22);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800039,(void *)0x1b8,(void *)0x108);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180003a,(void *)0x1b8,(void *)0x108);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180003c,(void *)0x19c,(void *)0xa8);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180003d,(void *)0x1b4,(void *)0xa4);
  pvVar40 = (void *)0xa4;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180003e,(void *)0x1b4,(void *)(0xa4));
  pvVar37 = (void *)0xa8;
  iVar28 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, 0x1b8, 0xa8);
  gui_popup_set_preview_pos(pvVar36, iVar28);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  gui_container_add_child(pvVar36,pvVar25,pvVar37,pvVar40);
  gui_container_add_child(pvVar36,pvVar27,pvVar37,pvVar40);
  gui_container_add_child(pvVar36,pvVar29,pvVar37,pvVar40);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar13);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar23);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar29,0xf,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar27,0x10,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,0xc,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,0x11,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,0xe,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,7,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,0,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,1,pvVar40);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar24,3,pvVar40);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180003f,(void *)0x1b8,(void *)0xa8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800040,(void *)0x1b8,(void *)0xa8);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar22);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800041,(void *)0x1b8,(void *)0xd8);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800042,(void *)0x1b8,(void *)0xd8);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar22);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800043,(void *)0x1b8,(void *)0x108);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800044,(void *)0x1b8,(void *)0x108);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar22);
  iVar22 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800046,(void *)0x19c,(void *)0xa8);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800047,(void *)0x1b4,(void *)0xa4);
  pvVar42 = (void *)0xa4;
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1800048,(void *)0x1b4,(void *)(0xa4));
  pvVar40 = (void *)0xa8;
  iVar28 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, 0x1b8, 0xa8);
  gui_popup_set_preview_pos(pvVar37, iVar28);
  gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
  gui_container_add_child(pvVar37,pvVar25,pvVar40,pvVar42);
  gui_container_add_child(pvVar37,pvVar27,pvVar40,pvVar42);
  gui_container_add_child(pvVar37,pvVar29,pvVar40,pvVar42);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar22);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar13);
  gui_item_add_sub_item((GuiItem *)pvVar37, iVar23);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar29,0xf,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar27,0x10,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,0xc,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,0x11,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,0xe,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,7,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,0,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,1,pvVar42);
  graph_link_nextprev((GuiItem *)pvVar37,(int)pvVar24,3,pvVar42);
  pvVar27 = (void *)0x0;
  pvVar29 = (void *)0x0;
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x180005c,0x0,0x0);
  gui_container_add_child(pvVar25,pvVar1,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar2,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar3,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar4,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar5,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar6,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar7,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar8,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar11,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar12,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar9,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar10,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar14,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar15,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar16,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar17,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar18,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar19,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar20,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar21,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar34,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar24,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar38,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar31,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar36,pvVar27,pvVar29);
  gui_container_add_child(pvVar25,pvVar37,pvVar27,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar24,0x10,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar21,(int)pvVar24,0xf,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar21,0x10,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar21,0xf,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar24,(int)pvVar38,0xd,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar31,0xd,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar36,0xd,pvVar29);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar37,0xd,pvVar29);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar25));
  return;
}
