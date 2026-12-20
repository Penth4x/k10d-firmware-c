/* @k10d instantiate_and_link_object_graph_103be3a4 @ 0x103be3a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 054_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Creates many objects via a factory and wires them into a linked graph, then registers
 *   the root.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1020001-0x1020053)
 *   to instantiate numerous objects. It uses gui_item_add_sub_item and
 *   graph_link_nextprev to establish relationships between these objects and
 *   iterate_and_remove_list_entry to attach them to containers. Finally, it registers the
 *   root container with the parent object via ui_screen_set_event_ctx. The specific
 *   subsystem (e.g., UI, camera state) is not identifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_popup.h"
#include "ui_screen_base.h"

void instantiate_and_link_object_graph_103be3a4(cls_10594f8c *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar18;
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
  void *iVar30;
  void *iVar31;
  void *pvVar32;
  void *pvVar33;
  void *pvVar34;
  void *iVar35;
  void *pvVar36;
  void *iVar37;
  void *pvVar38;
  uint8_t *puVar39;
  void *pvVar40;
  void *pvVar41;
  uint8_t *puVar42;
  void *pvVar43;
  void *pvVar44;
  void *pvVar45;
  uint32_t auStack_10 [2];
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x10547ef8/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020002,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020003,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020004,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020005,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020006,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020007,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020008,(void *)0x1d0,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar7 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar7 + 0xc) + 8) + (int)pvVar7,0);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020009,(void *)0x218,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar8 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar8 + 0xc) + 8) + (int)pvVar8,0);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000b,(void *)0x20,(void *)0x18);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000c,(void *)0x260,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000d,(void *)0x260,(void *)0xf0);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020001,(void *)0x20,(void *)0x198);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000a,(void *)0x80,(void *)0x198);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000e,(void *)0x68,(void *)0x18);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102000f,(void *)0x68,(void *)0x18);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020022,(void *)0x230,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar16 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar16 + 0xc) + 8) + (int)pvVar16,0);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020023,(void *)0x278,(void *)0x198);
  (((vtbl_entry*)(*(int *)((int)pvVar17 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar17 + 0xc) + 8) + (int)pvVar17,0);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020024,(void *)0x80,(void *)0x198);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020049,(void *)0x1b8,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar19 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar19 + 0xc) + 8) + (int)pvVar19,0);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004a,(void *)0x1b8,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar20 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar20 + 0xc) + 8) + (int)pvVar20,0);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004b,(void *)0x1e8,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar21 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar21 + 0xc) + 8) + (int)pvVar21,0);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004c,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar22 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar22 + 0xc) + 8) + (int)pvVar22,0);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004d,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar23 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar23 + 0xc) + 8) + (int)pvVar23,0);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004e,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar24 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar24 + 0xc) + 8) + (int)pvVar24,0);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102004f,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar25 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar25 + 0xc) + 8) + (int)pvVar25,0);
  pvVar26 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020050,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar26 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar26 + 0xc) + 8) + (int)pvVar26,0);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020051,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar27 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar27 + 0xc) + 8) + (int)pvVar27,0);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020052,(void *)0x200,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar28 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar28 + 0xc) + 8) + (int)pvVar28,0);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020011,(void *)0x20,(void *)0x60);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020012,(void *)0x20,(void *)0x60);
  iVar31 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020010,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar30);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020013,(void *)0x1a0,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar30);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020014,(void *)0x1b8,(void *)0x60);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020016,(void *)0x1b8,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar32, iVar30);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020017,(void *)0x1b8,(void *)0x90);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020019,(void *)0x1b8,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar30);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001a,(void *)0x1b8,(void *)0xc0);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001c,(void *)0x1b8,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar30);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001d,(void *)0x19c,(void *)0x60);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020021,(void *)0x1b4,(void *)0x5c);
  puVar42 = (uint8_t *)0x5c;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001e,(void *)0x1b4,(void *)(0x5c));
  puVar39 = (uint8_t *)0x60;
  iVar37 = alloc_two_word_pair_1045bc2e(auStack_10,0x1b8,0x60);
  gui_popup_set_preview_pos(pvVar36, iVar37);
  free_heap_block_if_flagged_1045bc54(auStack_10,2);
  iterate_and_remove_list_entry(pvVar36,pvVar32,puVar39,puVar42);
  iterate_and_remove_list_entry(pvVar36,pvVar33,puVar39,puVar42);
  iterate_and_remove_list_entry(pvVar36,pvVar34,puVar39,puVar42);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar30);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar35);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar18);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar31);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar34,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar33,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar32,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar34,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar33,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar32,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,0xc,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,0x11,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,0xe,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,7,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,0,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,1,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar29,3,puVar42);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020015,(void *)0x1b8,(void *)0x60);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020016,(void *)0x1b8,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar32, iVar35);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020018,(void *)0x1b8,(void *)0x90);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020019,(void *)0x1b8,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar35);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001b,(void *)0x1b8,(void *)0xc0);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001c,(void *)0x1b8,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar35);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020021,(void *)0x1b4,(void *)0x5c);
  puVar42 = (uint8_t *)0x5c;
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102001f,(void *)0x1b4,(void *)(0x5c));
  puVar39 = (uint8_t *)0x60;
  iVar37 = alloc_two_word_pair_1045bc2e(auStack_10,0x1b8,0x60);
  gui_popup_set_preview_pos(pvVar38, iVar37);
  free_heap_block_if_flagged_1045bc54(auStack_10,2);
  iterate_and_remove_list_entry(pvVar38,pvVar32,puVar39,puVar42);
  iterate_and_remove_list_entry(pvVar38,pvVar33,puVar39,puVar42);
  iterate_and_remove_list_entry(pvVar38,pvVar34,puVar39,puVar42);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar30);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar35);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar18);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar31);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar34,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar33,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar32,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar34,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar33,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar32,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,0xc,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,0x11,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,0xe,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,7,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,0,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,1,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar29,3,puVar42);
  pvVar33 = (void *)0x0;
  pvVar34 = (void *)0x0;
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020020,0x0,0x0);
  iterate_and_remove_list_entry(pvVar32,pvVar36,pvVar33,pvVar34);
  iterate_and_remove_list_entry(pvVar32,pvVar38,pvVar33,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar32,0xd,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,0xc,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,0x11,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,0xe,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,7,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,0,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,1,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar29,3,pvVar34);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020025,(void *)0x20,(void *)0x90);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020026,(void *)0x20,(void *)0x90);
  iVar31 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020010,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar30);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020027,(void *)0x1a0,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar30);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020028,(void *)0x1b8,(void *)0x90);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020029,(void *)0x1b8,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar30);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002a,(void *)0x1b8,(void *)0xc0);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002b,(void *)0x1b8,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar30);
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002c,(void *)0x19c,(void *)0x90);
  iVar35 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002e,(void *)0x1b4,(void *)0x8c);
  puVar42 = (uint8_t *)0x8c;
  pvVar38 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002d,(void *)0x1b4,(void *)(0x8c));
  puVar39 = (uint8_t *)0x90;
  iVar37 = alloc_two_word_pair_1045bc2e(auStack_10,0x1b8,0x90);
  gui_popup_set_preview_pos(pvVar38, iVar37);
  free_heap_block_if_flagged_1045bc54(auStack_10,2);
  iterate_and_remove_list_entry(pvVar38,pvVar34,puVar39,puVar42);
  iterate_and_remove_list_entry(pvVar38,pvVar36,puVar39,puVar42);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar30);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar35);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar18);
  gui_item_add_sub_item((GuiItem *)pvVar38, iVar31);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar36,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar36,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar34,0x10,puVar42);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar34,0xf,puVar42);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar38,0xd,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,0xc,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,0x11,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,0xe,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,7,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,0,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,1,puVar42);
  graph_link_nextprev((GuiItem *)pvVar38,(int)pvVar33,3,puVar42);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102002f,(void *)0x20,(void *)0xc0);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020030,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar18);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020031,(void *)0x248,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar34, iVar18);
  pvVar40 = (void *)0x1b8;
  pvVar43 = (void *)0xc0;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020036,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar34,pvVar36,pvVar40,pvVar43);
  pvVar40 = (void *)0x1b8;
  pvVar43 = (void *)0xc0;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020032,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar34,pvVar36,pvVar40,pvVar43);
  pvVar40 = (void *)0x1b8;
  pvVar43 = (void *)0xc0;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020033,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar34,pvVar36,pvVar40,pvVar43);
  pvVar40 = (void *)0x1b8;
  pvVar43 = (void *)0xc0;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020034,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar34,pvVar36,pvVar40,pvVar43);
  pvVar40 = (void *)0x1b8;
  pvVar43 = (void *)0xc0;
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020035,(void *)0x1b8,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar34,pvVar36,pvVar40,pvVar43);
  pvVar36 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020037,(void *)0x20,(void *)0xf0);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020038,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar18);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020039,(void *)0x248,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar36, iVar18);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003a,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003b,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003c,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003d,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003e,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x102003f,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020040,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020041,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar43 = (void *)0x1b8;
  pvVar44 = (void *)0xf0;
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020042,(void *)0x1b8,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar36,pvVar40,pvVar43,pvVar44);
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020043,(void *)0x20,(void *)0x120);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020044,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar40, iVar18);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020045,(void *)0x248,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar40, iVar18);
  pvVar43 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020046,(void *)0x20,(void *)0x150);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020047,(void *)0x20,(void *)0x150);
  gui_item_add_sub_item((GuiItem *)pvVar43, iVar18);
  iVar18 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020048,(void *)0x248,(void *)0x150);
  gui_item_add_sub_item((GuiItem *)pvVar43, iVar18);
  pvVar41 = (void *)0x0;
  pvVar45 = (void *)0x0;
  pvVar44 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1020053,0x0,0x0);
  iterate_and_remove_list_entry(pvVar44,pvVar1,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar2,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar3,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar4,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar5,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar6,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar7,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar8,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar12,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar13,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar16,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar17,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar9,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar10,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar11,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar14,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar19,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar20,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar21,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar22,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar23,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar24,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar25,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar26,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar27,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar28,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar15,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar29,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar32,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar33,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar38,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar34,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar36,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar40,pvVar41,pvVar45);
  iterate_and_remove_list_entry(pvVar44,pvVar43,pvVar41,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar33,0xf,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar29,0x10,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar34,0xf,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar33,0x10,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar34,(int)pvVar36,0xf,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar34,0x10,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar36,(int)pvVar40,0xf,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar40,(int)pvVar36,0x10,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar40,(int)pvVar43,0xf,pvVar45);
  graph_link_nextprev((GuiItem *)pvVar43,(int)pvVar40,0x10,pvVar45);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar44));
  return;
}
