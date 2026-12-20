/* @k10d instantiate_and_link_object_graph_103c0fcc @ 0x103c0fcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 055_settings_ui_manager (unit names are model-proposed)
 * purpose:
 *   Creates many objects via a factory and links them into a parent-child graph using
 *   container helpers.
 * summary:
 *   The function calls gui_factory_create_component repeatedly with sequential IDs (0x1070001-0x107003f)
 *   to instantiate numerous objects. It then uses gui_item_add_sub_item
 *   and iterate_and_remove_list_entry to establish relationships between these objects,
 *   forming a hierarchical structure. Finally, it registers the root object via
 *   ui_screen_set_event_ctx. The specific subsystem (UI, data model, etc.) is not
 *   determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void instantiate_and_link_object_graph_103c0fcc(cls_105950ac *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar26;
  void *pvVar27;
  void *pvVar28;
  void *pvVar29;
  void *iVar30;
  void *pvVar31;
  void *pvVar32;
  void *pvVar33;
  void *pvVar34;
  void *pvVar35;
  uint8_t *puVar36;
  void *pvVar37;
  void *pvVar38;
  uint8_t *puVar39;
  void *pvVar40;
  void *pvVar41;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)&DAT_105498ac/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070001,(void *)0x20,(void *)0x198);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070002,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070003,(void *)(0),(void *)0x44);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070004,(void *)(0),(void *)0x196);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070005,(void *)(0),(void *)0x44);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070006,(void *)(0),(void *)0x2c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070007,(void *)(0),(void *)0x19c);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070008,(void *)0x20,(void *)0x8c);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070009,(void *)0x1d0,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000a,(void *)0x218,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000d,(void *)0x80,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000b,(void *)0x20,(void *)0x18);
  (((vtbl_entry*)(*(int *)((int)pvVar12 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar12 + 0xc) + 8) + (int)pvVar12,0);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070010,(void *)0x260,(void *)0x60);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070011,(void *)0x260,(void *)0x90);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070012,(void *)0x260,(void *)0xc0);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070013,(void *)0x260,(void *)0xf0);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070014,(void *)0x260,(void *)0x120);
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070015,(void *)0x260,(void *)0x150);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000c,(void *)0x20,(void *)0x90);
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000c,(void *)0x20,(void *)0xc0);
  pvVar21 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000c,(void *)0x20,(void *)0xf0);
  pvVar22 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000c,(void *)0x20,(void *)0x120);
  pvVar23 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000c,(void *)0x20,(void *)0x150);
  pvVar24 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000f,(void *)200,(void *)0x18);
  pvVar25 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107000e,(void *)0x20,(void *)0x18);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070016,(void *)0xf8,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar26);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070017,(void *)0xb0,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar26);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070018,(void *)0x128,(void *)0x48);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar26);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070019,(void *)0xb0,(void *)0x18);
  gui_item_add_sub_item((GuiItem *)pvVar25, iVar26);
  pvVar27 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001a,(void *)0x20,(void *)0x60);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001b,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar26);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001c,(void *)0x218,(void *)0x60);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001d,(void *)0x218,(void *)0x60);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001e,(void *)0x248,(void *)0x60);
  puVar36 = (uint8_t *)0x200;
  puVar39 = (uint8_t *)0x60;
  iVar30 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107001f,(void *)0x200,(void *)0x60);
  iterate_and_remove_list_entry(pvVar27,pvVar29,puVar36,puVar39);
  iterate_and_remove_list_entry(pvVar27,pvVar28,puVar36,puVar39);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar26);
  gui_item_add_sub_item((GuiItem *)pvVar27, iVar30);
  pvVar28 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070020,(void *)0x38,(void *)0x90);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070021,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar26);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070022,(void *)0x218,(void *)0x90);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070023,(void *)0x218,(void *)0x90);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070024,(void *)0x218,(void *)0x90);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070025,(void *)0x218,(void *)0x90);
  pvVar37 = (void *)0x248;
  puVar36 = (uint8_t *)0x90;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070026,(void *)0x248,(void *)0x90);
  iterate_and_remove_list_entry(pvVar28,pvVar29,pvVar37,puVar36);
  iterate_and_remove_list_entry(pvVar28,pvVar31,pvVar37,puVar36);
  iterate_and_remove_list_entry(pvVar28,pvVar32,pvVar37,puVar36);
  iterate_and_remove_list_entry(pvVar28,pvVar33,pvVar37,puVar36);
  gui_item_add_sub_item((GuiItem *)pvVar28, iVar26);
  pvVar29 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070027,(void *)0x38,(void *)0xc0);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070028,(void *)0x20,(void *)0xc0);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar26);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070029,(void *)0x218,(void *)0xc0);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002a,(void *)0x218,(void *)0xc0);
  pvVar33 = (void *)0x248;
  pvVar37 = (void *)0xc0;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002b,(void *)0x248,(void *)0xc0);
  iterate_and_remove_list_entry(pvVar29,pvVar31,pvVar33,pvVar37);
  iterate_and_remove_list_entry(pvVar29,pvVar32,pvVar33,pvVar37);
  gui_item_add_sub_item((GuiItem *)pvVar29, iVar26);
  pvVar31 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002c,(void *)0x38,(void *)0xf0);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002d,(void *)0x20,(void *)0xf0);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar26);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002e,(void *)0x218,(void *)0xf0);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107002f,(void *)0x218,(void *)0xf0);
  pvVar37 = (void *)0x248;
  pvVar40 = (void *)0xf0;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070030,(void *)0x248,(void *)0xf0);
  iterate_and_remove_list_entry(pvVar31,pvVar32,pvVar37,pvVar40);
  iterate_and_remove_list_entry(pvVar31,pvVar33,pvVar37,pvVar40);
  gui_item_add_sub_item((GuiItem *)pvVar31, iVar26);
  pvVar32 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070031,(void *)0x38,(void *)0x120);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070032,(void *)0x20,(void *)0x120);
  gui_item_add_sub_item((GuiItem *)pvVar32, iVar26);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070033,(void *)0x218,(void *)0x120);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070034,(void *)0x218,(void *)0x120);
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070035,(void *)0x218,(void *)0x120);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070036,(void *)0x218,(void *)0x120);
  pvVar35 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070037,(void *)0x218,(void *)0x120);
  pvVar38 = (void *)0x248;
  pvVar41 = (void *)0x120;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070038,(void *)0x248,(void *)0x120);
  iterate_and_remove_list_entry(pvVar32,pvVar33,pvVar38,pvVar41);
  iterate_and_remove_list_entry(pvVar32,pvVar37,pvVar38,pvVar41);
  iterate_and_remove_list_entry(pvVar32,pvVar40,pvVar38,pvVar41);
  iterate_and_remove_list_entry(pvVar32,pvVar34,pvVar38,pvVar41);
  iterate_and_remove_list_entry(pvVar32,pvVar35,pvVar38,pvVar41);
  gui_item_add_sub_item((GuiItem *)pvVar32, iVar26);
  pvVar33 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1070039,(void *)0x38,(void *)0x150);
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003a,(void *)0x20,(void *)0x150);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar26);
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003b,(void *)0x218,(void *)0x150);
  pvVar40 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003c,(void *)0x218,(void *)0x150);
  pvVar34 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003d,(void *)0x218,(void *)0x150);
  pvVar35 = (void *)0x248;
  pvVar38 = (void *)0x150;
  iVar26 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003e,(void *)0x248,(void *)0x150);
  iterate_and_remove_list_entry(pvVar33,pvVar37,pvVar35,pvVar38);
  iterate_and_remove_list_entry(pvVar33,pvVar40,pvVar35,pvVar38);
  iterate_and_remove_list_entry(pvVar33,pvVar34,pvVar35,pvVar38);
  gui_item_add_sub_item((GuiItem *)pvVar33, iVar26);
  pvVar40 = (void *)0x0;
  pvVar34 = (void *)0x0;
  pvVar37 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x107003f,0x0,0x0);
  iterate_and_remove_list_entry(pvVar37,pvVar1,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar2,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar3,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar4,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar5,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar6,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar7,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar25,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar9,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar10,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar11,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar12,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar13,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar14,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar15,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar16,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar17,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar18,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar24,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar19,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar20,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar21,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar22,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar23,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar27,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar28,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar29,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar31,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar32,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar33,pvVar40,pvVar34);
  iterate_and_remove_list_entry(pvVar37,pvVar8,pvVar40,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar25,(int)pvVar27,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar25,0x10,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar27,(int)pvVar28,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar27,0x10,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar28,(int)pvVar29,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar28,0x10,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar29,(int)pvVar31,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar29,0x10,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar31,(int)pvVar32,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar31,0x10,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar32,(int)pvVar33,0xf,pvVar34);
  graph_link_nextprev((GuiItem *)pvVar33,(int)pvVar32,0x10,pvVar34);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar37));
  return;
}
