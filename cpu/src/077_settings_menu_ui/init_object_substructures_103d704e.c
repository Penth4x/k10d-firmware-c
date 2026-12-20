/* @k10d init_object_substructures_103d704e @ 0x103d704e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 077_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   Initializes internal sub-objects and links them into a hierarchy using a series of
 *   helper calls.
 * summary:
 *   The function calls gui_factory_register_info_table and then repeatedly invokes
 *   gui_factory_create_component with incrementing IDs (0x1860001-0x1860019) to create or retrieve sub-
 *   objects. It then uses iterate_and_remove_list_entry,
 *   gui_item_add_sub_item, and graph_link_nextprev to establish
 *   relationships between these objects, likely setting up parent-child links or event
 *   handlers. Finally, it calls ui_screen_set_event_ctx to register the constructed
 *   structure with the parent object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "ui_screen_base.h"

void init_object_substructures_103d704e(cls_10596430 *param_1,uint32_t param_2,void *param_3,void *param_4)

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
  void *iVar12;
  void *pvVar13;
  void *pvVar14;
  void *iVar15;
  void *pvVar16;
  void *pvVar17;
  uint8_t *puVar18;
  
  gui_factory_register_info_table((void *)(param_1->field_0x4),(uint *)0x1054cefc/*ROM*/,(void *)(param_3),(void *)(param_4));
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860001,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860002,(void *)(0),(void *)0x44);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860003,(void *)(0),(void *)0x196);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860004,(void *)(0),(void *)0x44);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860005,(void *)(0),(void *)0x2c);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860006,(void *)(0),(void *)0x19c);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860007,(void *)0x20,(void *)0x18);
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860008,(void *)0x20,(void *)0x198);
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860009,(void *)0x80,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x186000c,(void *)0x38,(void *)0x18);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x186000d,(void *)0x20,(void *)0x60);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x186000e,(void *)0x20,(void *)0x60);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar12);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860010,(void *)0x1e8,(void *)0x60);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x186000f,(void *)0x1e8,(void *)0x60);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860011,(void *)0x230,(void *)0x60);
  pvVar16 = (void *)0x1b8;
  puVar18 = (uint8_t *)0x60;
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860012,(void *)0x1b8,(void *)0x60);
  iterate_and_remove_list_entry(pvVar11,pvVar13,pvVar16,puVar18);
  iterate_and_remove_list_entry(pvVar11,pvVar14,pvVar16,puVar18);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar12);
  gui_item_add_sub_item((GuiItem *)pvVar11, iVar15);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0xd,puVar18);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar14,0xe,puVar18);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar13,0xd,puVar18);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar13,0xe,puVar18);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860013,(void *)0x20,(void *)0x90);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860014,(void *)0x20,(void *)0x90);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar12);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860016,(void *)0x1e8,(void *)0x90);
  pvVar16 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860015,(void *)0x1e8,(void *)0x90);
  iVar12 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860017,(void *)0x230,(void *)0x90);
  pvVar17 = (void *)0x1b8;
  puVar18 = (uint8_t *)0x90;
  iVar15 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860018,(void *)0x1b8,(void *)0x90);
  iterate_and_remove_list_entry(pvVar13,pvVar14,pvVar17,puVar18);
  iterate_and_remove_list_entry(pvVar13,pvVar16,pvVar17,puVar18);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar12);
  gui_item_add_sub_item((GuiItem *)pvVar13, iVar15);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar16,0xd,puVar18);
  graph_link_nextprev((GuiItem *)pvVar14,(int)pvVar16,0xe,puVar18);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar14,0xd,puVar18);
  graph_link_nextprev((GuiItem *)pvVar16,(int)pvVar14,0xe,puVar18);
  pvVar16 = (void *)0x0;
  pvVar17 = (void *)0x0;
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x4),(void *)0x1860019,0x0,0x0);
  iterate_and_remove_list_entry(pvVar14,pvVar1,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar2,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar3,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar4,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar5,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar6,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar7,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar8,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar9,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar10,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar11,pvVar16,pvVar17);
  iterate_and_remove_list_entry(pvVar14,pvVar13,pvVar16,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar13,0x10,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar11,(int)pvVar13,0xf,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar11,0x10,pvVar17);
  graph_link_nextprev((GuiItem *)pvVar13,(int)pvVar11,0xf,pvVar17);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(void *)(param_1->field_0x0),(void *)(pvVar14));
  return;
}
