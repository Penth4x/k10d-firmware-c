/* @k10d init_nested_object_tree @ 0x1040c8c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Constructs a hierarchical object tree by allocating and linking numerous sub-objects
 *   via helper functions.
 * summary:
 *   The function sets a flag at param_1+4, allocates a root object via
 *   gui_factory_get_instance, and then repeatedly calls gui_factory_create_component to create
 *   child objects with specific sizes and offsets. It links these children to parent nodes
 *   using gui_container_add_child in a structured, multi-level hierarchy. Finally, it
 *   calls a virtual method on the root and passes the constructed tree to
 *   ui_screen_set_event_ctx.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_factory.h"
#include "ui_screen_base.h"
#include "gui_container.h"

void init_nested_object_tree(int param_1,uint32_t param_2,void *param_3,void *param_4)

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
  
  *(uint8_t *)(param_1 + 4) = 1;
  pvVar1 = (void *)gui_factory_get_instance();
  gui_factory_register_info_table(pvVar1,(uint *)0x1059a8a4/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0000,0,0);
  pvVar43 = (void *)0x18;
  pvVar45 = (void *)0x20;
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0001,(void *)0x18,(void *)0x20);
  gui_container_add_child(pvVar2,pvVar3,pvVar43,pvVar45);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0002,0,0);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0003,0,0);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0004,(void *)0x20,0);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0005,(void *)0x20,(void *)0x30);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0006,(void *)0x20,(void *)0x60);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0007,(void *)0x20,(void *)0x90);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0008,(void *)0x20,(void *)0xc0);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0009,(void *)0x20,(void *)0xf0);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000a,(void *)0x20,(void *)0x120);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000b,(void *)0x20,(void *)0x150);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000c,(void *)0x20,(void *)0x180);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000d,(void *)0x20,(void *)0x1b0);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000e,(void *)0x140,0);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d000f,(void *)0x140,(void *)0x30);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0010,(void *)0x140,(void *)0x60);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0011,(void *)0x140,(void *)0x90);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0012,(void *)0x140,(void *)0xc0);
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0013,(void *)0x140,(void *)0xf0);
  pvVar19 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0014,(void *)0x140,(void *)0x120);
  pvVar20 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0015,(void *)0x140,(void *)0x150);
  pvVar21 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0016,(void *)0x140,(void *)0x180);
  pvVar22 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0017,(void *)0x140,(void *)0x1b0);
  pvVar23 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0018,(void *)0x20,0);
  pvVar24 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0019,(void *)0x20,(void *)0x30);
  pvVar25 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001a,(void *)0x20,(void *)0x60);
  pvVar26 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001b,(void *)0x20,(void *)0x90);
  pvVar27 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001c,(void *)0x20,(void *)0xc0);
  pvVar28 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001d,(void *)0x20,(void *)0xf0);
  pvVar29 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001e,(void *)0x20,(void *)0x120);
  pvVar30 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d001f,(void *)0x20,(void *)0x150);
  pvVar31 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0020,(void *)0x20,(void *)0x180);
  pvVar32 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0021,(void *)0x20,(void *)0x1b0);
  pvVar33 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0022,(void *)0x140,0);
  pvVar34 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0023,(void *)0x140,(void *)0x30);
  pvVar35 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0024,(void *)0x140,(void *)0x60);
  pvVar36 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0025,(void *)0x140,(void *)0x90);
  pvVar37 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0026,(void *)0x140,(void *)0xc0);
  pvVar38 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0027,(void *)0x140,(void *)0xf0);
  pvVar39 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0028,(void *)0x140,(void *)0x120);
  pvVar40 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0029,(void *)0x140,(void *)0x150);
  pvVar41 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002a,(void *)0x140,(void *)0x180);
  pvVar44 = (void *)0x140;
  pvVar46 = (void *)0x1b0;
  pvVar42 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002b,(void *)0x140,(void *)0x1b0);
  gui_container_add_child(pvVar3,pvVar45,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar4,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar5,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar6,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar7,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar8,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar9,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar10,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar11,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar12,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar13,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar14,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar15,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar16,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar17,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar18,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar19,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar20,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar21,pvVar44,pvVar46);
  gui_container_add_child(pvVar3,pvVar22,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar23,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar24,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar25,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar26,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar27,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar28,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar29,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar30,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar31,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar32,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar33,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar34,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar35,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar36,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar37,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar38,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar39,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar40,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar41,pvVar44,pvVar46);
  gui_container_add_child(pvVar43,pvVar42,pvVar44,pvVar46);
  gui_container_add_child(pvVar2,pvVar3,pvVar44,pvVar46);
  gui_container_add_child(pvVar2,pvVar43,pvVar44,pvVar46);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  (((vtbl_entry*)(*(int *)((int)pvVar43 + 0xc)))[1].fn)
            ((int)pvVar43 + (int)*(short *)(*(int *)((int)pvVar43 + 0xc) + 8),0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002c,0,0);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002d,(void *)0x128,(void *)0x18);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002e,(void *)0x20,(void *)0x48);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d002f,(void *)0x20,(void *)0x78);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0030,(void *)0x20,(void *)0xa8);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0031,(void *)0x20,(void *)0xd8);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0032,(void *)0x20,(void *)0x108);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0033,(void *)0x20,(void *)0x138);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0034,(void *)0x20,(void *)0x168);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0035,(void *)0x20,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0036,(void *)0x1e8,(void *)0x48);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0037,(void *)0x1e8,(void *)0x78);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0038,(void *)0x1e8,(void *)0xa8);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0039,(void *)0x1e8,(void *)0xd8);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003a,(void *)0x1e8,(void *)0x108);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003b,(void *)0x1e8,(void *)0x138);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003c,(void *)0x1e8,(void *)0x168);
  pvVar19 = (void *)0x1e8;
  pvVar20 = (void *)0x198;
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003d,(void *)0x1e8,(void *)0x198);
  gui_container_add_child(pvVar3,pvVar43,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar45,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar4,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar5,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar6,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar7,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar8,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar9,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar10,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar11,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar12,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar13,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar14,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar15,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar16,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar17,pvVar19,pvVar20);
  gui_container_add_child(pvVar3,pvVar18,pvVar19,pvVar20);
  gui_container_add_child(pvVar2,pvVar3,pvVar19,pvVar20);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003e,0,0);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d003f,(void *)0x110,(void *)0x60);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0040,(void *)0x20,(void *)0x108);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0041,(void *)0x20,(void *)0x138);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0042,(void *)0x20,(void *)0x168);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0043,(void *)0x20,(void *)0x198);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0044,(void *)0x80,(void *)0x108);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0045,(void *)0xf8,(void *)0x108);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0046,(void *)0x170,(void *)0x108);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0047,(void *)0x1e8,(void *)0x108);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0048,(void *)0x80,(void *)0x138);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0049,(void *)0xf8,(void *)0x138);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004a,(void *)0x170,(void *)0x138);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004b,(void *)0x1e8,(void *)0x138);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004c,(void *)0x80,(void *)0x168);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004d,(void *)0xf8,(void *)0x168);
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004e,(void *)0x170,(void *)0x168);
  pvVar18 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d004f,(void *)0x1e8,(void *)0x168);
  pvVar19 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0050,(void *)0x80,(void *)0x198);
  pvVar20 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0051,(void *)0xf8,(void *)0x198);
  pvVar21 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0052,(void *)0x170,(void *)0x198);
  pvVar23 = (void *)0x1e8;
  pvVar24 = (void *)0x198;
  pvVar22 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0053,(void *)0x1e8,(void *)0x198);
  gui_container_add_child(pvVar3,pvVar43,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar45,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar4,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar5,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar6,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar7,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar8,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar9,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar10,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar11,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar12,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar13,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar14,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar15,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar16,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar17,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar18,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar19,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar20,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar21,pvVar23,pvVar24);
  gui_container_add_child(pvVar3,pvVar22,pvVar23,pvVar24);
  gui_container_add_child(pvVar2,pvVar3,pvVar23,pvVar24);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0054,0,0);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0055,(void *)0x20,(void *)0x30);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0056,(void *)0x98,(void *)0x90);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0057,(void *)0x98,(void *)0xd8);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0058,(void *)0x98,(void *)0x120);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0059,(void *)0x98,(void *)0x168);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d005a,(void *)0x170,(void *)0x90);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d005b,(void *)0x170,(void *)0xd8);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d005c,(void *)0x170,(void *)0x120);
  pvVar11 = (void *)0x170;
  pvVar12 = (void *)0x168;
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d005d,(void *)0x170,(void *)0x168);
  gui_container_add_child(pvVar3,pvVar43,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar45,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar4,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar5,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar6,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar7,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar8,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar9,pvVar11,pvVar12);
  gui_container_add_child(pvVar3,pvVar10,pvVar11,pvVar12);
  gui_container_add_child(pvVar2,pvVar3,pvVar11,pvVar12);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d005e,0,0);
  gui_factory_create_component(pvVar1,(void *)0x20d005f,(void *)0x80,(void *)0x18);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0060,(void *)0x20,(void *)0x18);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0061,(void *)0x20,(void *)0x48);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0062,(void *)0x50,(void *)0x78);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0063,(void *)0x38,(void *)0xa8);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0064,(void *)0x20,(void *)0xd8);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0065,(void *)0x50,(void *)0x108);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0066,(void *)0x20,(void *)0x138);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0067,(void *)0x158,(void *)0x138);
  pvVar10 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0068,(void *)0x20,(void *)0x168);
  pvVar11 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0069,(void *)0x68,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006a,(void *)0x20,(void *)0x18);
  pvVar13 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006b,(void *)0x20,(void *)0x48);
  pvVar14 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006c,(void *)0x20,(void *)0xd8);
  pvVar15 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006d,(void *)0x20,(void *)0x138);
  pvVar16 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006e,(void *)0x158,(void *)0x138);
  pvVar19 = (void *)0x168;
  pvVar18 = (void *)0x20;
  pvVar17 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d006f,(void *)0x20,(void *)0x168);
  gui_container_add_child(pvVar3,pvVar43,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar45,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar4,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar5,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar6,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar7,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar8,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar9,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar10,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar11,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar12,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar13,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar14,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar15,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar16,pvVar18,pvVar19);
  gui_container_add_child(pvVar3,pvVar17,pvVar18,pvVar19);
  gui_container_add_child(pvVar2,pvVar3,pvVar18,pvVar19);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8) + (int)pvVar3,0);
  pvVar3 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0070,0,0);
  pvVar43 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0071,(void *)200,(void *)0x18);
  pvVar45 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0072,(void *)0x50,(void *)0x48);
  pvVar4 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0073,(void *)0x50,(void *)0x78);
  pvVar5 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0074,(void *)0x50,(void *)0xa8);
  pvVar6 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0075,(void *)0x50,(void *)0xf0);
  pvVar7 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0076,(void *)0x110,(void *)0xf0);
  pvVar8 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0077,(void *)0x50,(void *)0x138);
  pvVar9 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0078,(void *)0x50,(void *)0x168);
  pvVar11 = (void *)0x198;
  pvVar10 = (void *)0x50;
  pvVar1 = (void *)gui_factory_create_component(pvVar1,(void *)0x20d0079,(void *)0x50,(void *)0x198);
  gui_container_add_child(pvVar3,pvVar43,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar45,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar4,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar5,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar6,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar7,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar8,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar9,pvVar10,pvVar11);
  gui_container_add_child(pvVar3,pvVar1,pvVar10,pvVar11);
  gui_container_add_child(pvVar2,pvVar3,pvVar10,pvVar11);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),0);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)(char *)(param_1 + 8),pvVar2);
  return;
}
