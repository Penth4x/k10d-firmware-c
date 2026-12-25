/* @k10d init_grid_of_subobjects @ 0x1038538e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a grid of sub-objects by allocating them with computed offsets and linking
 *   them into a parent structure.
 * summary:
 *   The function writes grid dimensions (width, height, stride, count) into the object at
 *   param_1. It then iterates based on the count (param_1+0x6c) to allocate multiple sub-
 *   objects via gui_factory_create_component, calculating their positions using the grid dimensions. It
 *   links these sub-objects using write_field_at_offset_0x10 and
 *   gui_decorator_set_wrapped, and finally registers them with a parent object (pvVar3)
 *   via gui_container_add_child. The specific offset calculations and grid layout
 *   suggest a structured initialization of a collection of related objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_gui_font_ops.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "imaging_ctx_ops.h"

/* WARNING: Instruction at (ram,0x10385990) overlaps instruction at (ram,0x1038598e)
    */

void init_grid_of_subobjects(cls_105592e8 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  void *pvVar4;
  void *uVar5;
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
  int iVar16;
  uint8_t *puVar17;
  int iVar18;
  int iVar19;
  uint8_t *puVar20;
  int iVar21;
  int iVar22;
  /* stock frame offsets 0x11c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_11c;
    int iStack_118;
    uint8_t* puStack_114;
    uint8_t pad_0_[8];
    uint8_t* puStack_108;
    uint8_t* puStack_104;
    int iStack_100;
    int iStack_fc;
    int iStack_f8;
    uint8_t* puStack_f4;
    int iStack_f0;
    int iStack_ec;
    int iStack_e8;
    uint8_t* puStack_e4;
    uint8_t pad_1_[4];
    uint8_t* puStack_dc;
    int iStack_d8;
    int iStack_d4;
    int iStack_d0;
    uint8_t pad_2_[8];
    int iStack_c4;
    uint8_t pad_3_[40];
    uint32_t auStack_98[4];
    uint32_t auStack_88[4];
    int aiStack_78[4];
    uint32_t auStack_68[4];
    uint32_t auStack_58[8];
    uint32_t auStack_38[4];
    int aiStack_28[4];
    int aiStack_18[4];
  } frame_;
  puVar20 = ((uint8_t *)frame_.aiStack_28 + 0x20);
  param_1->field_0x4c = 0x20;
  param_1->field_0x50 = 0x18;
  param_1->field_0x54 = 0x120;
  *(uint32_t *)&param_1->field_0x58 = 0xc0;
  param_1->field_0x5c = 0x20;
  param_1->field_0x60 = 0;
  param_1->field_0x64 = 2;
  param_1->field_0x68 = 2;
  param_1->field_0x6c = 4;
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055ee60/*ROM*/,param_3,param_4);
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0000,(void *)(0),(void *)(0));
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0001,(void *)(0),(void *)(0));
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_f0 = 0x30b0002;
    puVar17 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_f0), (char *)(param_1->field_0x4c + param_1->field_0x54 * (iVar16 % (int)param_1->field_0x68) & 0xffff), (char *)(param_1->field_0x50 + *(int *)&param_1->field_0x58 * (iVar16 / (int)param_1->field_0x68) & 0xffff));
      *(uint32_t *)(puVar17 + -0x90) = (uintptr_t)uVar5;
      puVar17 = puVar17 + 4;
      frame_.iStack_f0 = frame_.iStack_f0 + 1;
      iVar16 = iVar16 + 1;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    iVar18 = 0x30b0006;
    puVar17 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar18),(void *)(0),(void *)(0));
      *(uint32_t *)(puVar17 + -0x80) = (uintptr_t)uVar5;
      iVar18 = iVar18 + 1;
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar17 + -0x80)), (void *)(uintptr_t)(*(uint32_t *)(puVar17 + -0x90)));
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_ec = 0x30b000a;
    puVar17 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_ec),(void *)(0),(void *)(0));
      *(uint32_t *)(puVar17 + -0x70) = (uintptr_t)uVar5;
      puVar17 = puVar17 + 4;
      frame_.iStack_ec = frame_.iStack_ec + 1;
      iVar16 = iVar16 + 1;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_decorator_set_wrapped(*(void **)(puVar17 + -0x70),*(uint32_t *)(puVar17 + -0x80));
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    iVar18 = 0x30b000e;
    frame_.puStack_108 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar18), (char *)(param_1->field_0x4c + param_1->field_0x54 * (iVar16 % (int)param_1->field_0x68) & 0xffff), (char *)(param_1->field_0x50 + *(int *)&param_1->field_0x58 * (iVar16 / (int)param_1->field_0x68) & 0xffff));
      *(uint32_t *)(frame_.puStack_108 + -0x60) = (uintptr_t)uVar5;
      frame_.puStack_108 = frame_.puStack_108 + 4;
      iVar16 = iVar16 + 1;
      iVar18 = iVar18 + 1;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    iVar18 = 0x30b0012;
    puVar17 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar18),(void *)(0),(void *)(0));
      *(uint32_t *)(puVar17 + -0x50) = (uintptr_t)uVar5;
      iVar18 = iVar18 + 1;
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar17 + -0x50)), (void *)(uintptr_t)(*(uint32_t *)(puVar17 + -0x60)));
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = param_1->field_0x54;
  iVar21 = param_1->field_0x5c;
  iVar18 = param_1->field_0x4c;
  iVar1 = *(int *)&param_1->field_0x58;
  iVar22 = param_1->field_0x60;
  iVar2 = param_1->field_0x50;
  iVar19 = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_d0 = 0x30b0016;
    frame_.puStack_104 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_d0), (char *)(param_1->field_0x54 * (iVar19 % (int)param_1->field_0x68) + iVar18 + (iVar16 - iVar21) / 2 + -0x18 & 0xffff), (char *)(*(int *)&param_1->field_0x58 * (iVar19 / (int)param_1->field_0x68) + iVar2 + (iVar1 - iVar22) / 2 + -0x18 & 0xffff));
      *(uint32_t *)(frame_.puStack_104 + -0x40) = (uintptr_t)uVar5;
      frame_.iStack_d0 = frame_.iStack_d0 + 1;
      iVar19 = iVar19 + 1;
      frame_.puStack_104 = frame_.puStack_104 + 4;
    } while (iVar19 < (int)param_1->field_0x6c);
  }
  frame_.iStack_f8 = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_d8 = 0x30b001a;
    frame_.puStack_114 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_d8),(void *)(0),(void *)(0));
      *(uint32_t *)(frame_.puStack_114 + -0x30) = (uintptr_t)uVar5;
      frame_.iStack_f8 = frame_.iStack_f8 + 1;
      frame_.iStack_d8 = frame_.iStack_d8 + 1;
      frame_.puStack_114 = frame_.puStack_114 + 4;
    } while (frame_.iStack_f8 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  frame_.puStack_e4 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(frame_.puStack_e4 + -0x30)), (void *)(uintptr_t)(*(uint32_t *)(frame_.puStack_e4 + -0x40)));
      iVar16 = iVar16 + 1;
      frame_.puStack_e4 = frame_.puStack_e4 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  frame_.iStack_d4 = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_118 = 0x30b001e;
    frame_.puStack_dc = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_118),(void *)(0),(void *)(0));
      *(uint32_t *)(frame_.puStack_dc + -0x20) = (uintptr_t)uVar5;
      frame_.iStack_d4 = frame_.iStack_d4 + 1;
      frame_.iStack_118 = frame_.iStack_118 + 1;
      frame_.puStack_dc = frame_.puStack_dc + 4;
    } while (frame_.iStack_d4 < (int)param_1->field_0x6c);
  }
  frame_.iStack_c4 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_decorator_set_wrapped(*(void **)(puVar17 + -0x20),*(uint32_t *)(puVar17 + -0x30));
      frame_.iStack_c4 = frame_.iStack_c4 + 1;
      puVar17 = puVar17 + 4;
    } while (frame_.iStack_c4 < (int)param_1->field_0x6c);
  }
  frame_.iStack_11c = 0;
  if (0 < (int)param_1->field_0x6c) {
    frame_.iStack_100 = 0x30b0022;
    frame_.puStack_f4 = puVar20;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_100), (char *)(param_1->field_0x4c + param_1->field_0x54 * (frame_.iStack_11c % (int)param_1->field_0x68) & 0xffff), (char *)(param_1->field_0x50 + *(int *)&param_1->field_0x58 * (frame_.iStack_11c / (int)param_1->field_0x68) & 0xffff));
      *(uint32_t *)(frame_.puStack_f4 + -0x10) = (uintptr_t)uVar5;
      imaging_ctx_call_helper_and_set_flag((int *)(uVar5),(uint16_t)(8));
      frame_.iStack_11c = frame_.iStack_11c + 1;
      frame_.iStack_100 = frame_.iStack_100 + 1;
      frame_.puStack_f4 = frame_.puStack_f4 + 4;
    } while (frame_.iStack_11c < (int)param_1->field_0x6c);
  }
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0026,(void *)0x250,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0027,(void *)(0),(void *)(0));
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0028,(void *)(0),(void *)(0));
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b0029,(void *)(0),(void *)(0));
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b002a,(void *)0x20,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b002b,(void *)0x68,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b002c,(void *)0x1a0,(void *)0x198);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b002d,(void *)0x1e8,(void *)0x198);
  puVar17 = (uint8_t *)0x200;
  pvVar15 = (void *)0x198;
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30b002e,(void *)0x200,(void *)0x198);
  gui_container_add_child(pvVar3,pvVar4,puVar17,pvVar15);
  iVar16 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      iVar18 = *(int *)(puVar17 + -0x10);
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)(puVar17 + -0x70)), (void *)(iVar18));
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)(puVar17 + -0x20)), (void *)(iVar18));
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  frame_.iStack_fc = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      iVar18 = *(int *)(puVar17 + -0x70);
      iVar16 = *(int *)(puVar17 + -0x20);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar18),iVar16,0x10,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar18),iVar16,0xf,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar18),iVar16,0xd,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar18),iVar16,0xe,pvVar15);
      frame_.iStack_fc = frame_.iStack_fc + 1;
      puVar17 = puVar17 + 4;
    } while (frame_.iStack_fc < (int)param_1->field_0x6c);
  }
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[0]),frame_.aiStack_78[2],0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[0]),frame_.aiStack_78[1],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[1]),frame_.aiStack_78[3],0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[1]),frame_.aiStack_78[2],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[1]),frame_.aiStack_78[0],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[2]),frame_.aiStack_78[0],0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[2]),frame_.aiStack_78[3],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[2]),frame_.aiStack_78[1],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[3]),frame_.aiStack_78[1],0x10,pvVar15);
  pvVar4 = (void *)0xe;
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_28[3]),frame_.aiStack_78[2],0xe,pvVar15);
  frame_.iStack_e8 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_container_add_child(pvVar3,*(void **)(puVar17 + -0x70),pvVar4,pvVar15);
      frame_.iStack_e8 = frame_.iStack_e8 + 1;
      puVar17 = puVar17 + 4;
    } while (frame_.iStack_e8 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  puVar17 = puVar20;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_container_add_child(pvVar3,*(void **)(puVar17 + -0x50),pvVar4,pvVar15);
      iVar16 = iVar16 + 1;
      puVar17 = puVar17 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0x6c) {
    do {
      gui_container_add_child(pvVar3,*(void **)(puVar20 + -0x20),pvVar4,pvVar15);
      iVar16 = iVar16 + 1;
      puVar20 = puVar20 + 4;
    } while (iVar16 < (int)param_1->field_0x6c);
  }
  gui_container_add_child(pvVar3,pvVar6,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar7,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar8,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar9,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar10,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar11,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar12,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar13,pvVar4,pvVar15);
  gui_container_add_child(pvVar3,pvVar14,pvVar4,pvVar15);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar3);
  return;
}
