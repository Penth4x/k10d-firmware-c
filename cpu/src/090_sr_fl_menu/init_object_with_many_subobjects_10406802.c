/* @k10d init_object_with_many_subobjects_10406802 @ 0x10406802
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_box.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "gui_glyph_text.h"

void init_object_with_many_subobjects_10406802(cls_105992d4 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  uint32_t *puVar7;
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
  
  param_1->field_0x4 = 1;
  *(uint32_t *)&param_1->field_0x44 = *(uint32_t *)(param_1->field_0x3c + 4);
  *(uint32_t *)&param_1->field_0x48 = *(uint32_t *)(param_1->field_0x3c + 8);
  *(uint32_t *)&param_1->field_0x4c = *(uint32_t *)(param_1->field_0x3c + 0xc);
  param_1->field_0x50 = 0x280;
  param_1->field_0x52 = 0x1e0;
  pvVar1 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table(pvVar1,(uint *)0x10598df8/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070000,0,0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070001,0,0);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070002,0,0);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070003,0,0);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070004,0,0);
  puVar7 = (uint32_t *)gui_factory_create_component(pvVar1,(void *)0x2070005,0,0);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001c,(void *)0x17c,(void *)0x9c);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001d,0,0);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001e,(void *)0x218,(void *)0x60);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070006,(void *)0x200,(void *)0x18);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070007,(void *)0x200,(void *)0x18);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070008,(void *)0x200,(void *)0x18);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070009,(void *)0x200,(void *)0x18);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000a,(void *)0x200,(void *)0x18);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000b,(void *)0x200,(void *)0x18);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000c,(void *)0x200,(void *)0x18);
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000d,(void *)0x200,(void *)0x18);
  pvVar19 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000e,(void *)0x200,(void *)0x18);
  pvVar20 = (void *)gui_factory_create_component(pvVar1,(void *)0x207000f,(void *)0x200,(void *)0x18);
  pvVar21 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070010,(void *)0x200,(void *)0x18);
  pvVar22 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070011,(void *)0x20,(void *)0x18);
  pvVar23 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070012,(void *)0x20,(void *)0x18);
  pvVar24 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070013,(void *)0x20,(void *)0x18);
  pvVar25 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070014,(void *)0x20,(void *)0x18);
  pvVar26 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070015,(void *)0x20,(void *)0x18);
  pvVar27 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070016,(void *)0x20,(void *)0x18);
  pvVar28 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070017,(void *)0x20,(void *)0x18);
  pvVar29 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070018,(void *)0x20,(void *)0x18);
  pvVar30 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070019,(void *)0x20,(void *)0x18);
  pvVar31 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001a,(void *)0x20,(void *)0x18);
  pvVar32 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001b,(void *)0x20,(void *)0x18);
  pvVar33 = (void *)gui_factory_create_component(pvVar1,(void *)0x207001f,(void *)0x20,(void *)0x90);
  pvVar34 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070020,(void *)0xb0,(void *)0x90);
  pvVar35 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002b,(void *)0x20,(void *)0x78);
  pvVar36 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002c,(void *)0x20,(void *)0xa8);
  pvVar37 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002a,(void *)0x80,(void *)0x90);
  pvVar38 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070029,(void *)0x80,(void *)0x90);
  gui_glyph_text_set_mode_and_flag(pvVar38,0x78,2);
  pvVar39 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070021,(void *)0x20,(void *)0x108);
  pvVar40 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070022,(void *)0x20,(void *)0x150);
  pvVar41 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070023,(void *)0x20,(void *)0x120);
  pvVar42 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070024,(void *)0x20,(void *)0x120);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070025,(void *)200,(void *)0x120);
  pvVar44 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070026,(void *)0x80,(void *)0x120);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070027,(void *)0x98,(void *)0x120);
  pvVar46 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070028,(void *)0x98,(void *)0x120);
  pvVar47 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002d,(void *)0x20,(void *)0x198);
  pvVar48 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002e,(void *)0x11c,(void *)0x198);
  pvVar49 = (void *)gui_factory_create_component(pvVar1,(void *)0x207002f,(void *)0x20,(void *)0x198);
  pvVar50 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070030,(void *)0x80,(void *)0x198);
  pvVar51 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070031,(void *)0x158,(void *)0x198);
  pvVar52 = (void *)0x20;
  pvVar53 = (void *)0x198;
  pvVar1 = (void *)gui_factory_create_component(pvVar1,(void *)0x2070032,(void *)0x20,(void *)0x198);
  gui_container_add_child(pvVar3,pvVar11,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar12,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar13,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar14,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar15,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar16,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar17,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar18,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar19,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar20,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar21,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar22,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar23,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar24,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar25,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar26,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar27,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar28,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar29,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar30,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar31,pvVar52,pvVar53);
  gui_container_add_child(pvVar3,pvVar32,pvVar52,pvVar53);
  gui_container_add_child(pvVar5,pvVar39,pvVar52,pvVar53);
  gui_container_add_child(pvVar5,pvVar40,pvVar52,pvVar53);
  gui_container_add_child(pvVar5,pvVar41,pvVar52,pvVar53);
  gui_container_add_child(pvVar5,pvVar42,pvVar52,pvVar53);
  gui_container_add_child(pvVar6,pvVar43,pvVar52,pvVar53);
  gui_container_add_child(pvVar6,pvVar44,pvVar52,pvVar53);
  gui_container_add_child(pvVar6,pvVar45,pvVar52,pvVar53);
  gui_container_add_child(pvVar6,pvVar46,pvVar52,pvVar53);
  gui_container_add_child(pvVar4,pvVar35,pvVar52,pvVar53);
  gui_container_add_child(pvVar4,pvVar36,pvVar52,pvVar53);
  gui_container_add_child(pvVar4,pvVar38,pvVar52,pvVar53);
  gui_container_add_child(pvVar4,pvVar37,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,puVar7,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar3,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar4,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar5,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar6,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar8,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar9,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar10,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar33,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar34,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar47,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar48,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar49,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar50,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar51,pvVar52,pvVar53);
  gui_container_add_child(pvVar2,pvVar1,pvVar52,pvVar53);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)&param_1->field_0x8,pvVar2);
  gui_box_set_fill_color((GuiBox *)(void *)(puVar7),0x44 + (uint32_t)param_1);
  (((vtbl_entry*)(puVar7[3]))[1].fn)((int)puVar7 + (int)*(short *)(puVar7[3] + 8),0);
  return;
}
