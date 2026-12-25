/* @k10d create_grid_of_child_objects @ 0x1038371e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Creates a 4x4 grid of child objects at calculated coordinates and links them into a
 *   parent container.
 * summary:
 *   The function initializes a struct with grid dimensions (4x4) and offsets, then iterates
 *   to create 16 child objects using gui_factory_create_component at computed X/Y positions. It links
 *   these objects using gui_decorator_set_wrapped and write_field_at_offset_0x10, and
 *   attaches them to a parent object via gui_container_add_child. The code also
 *   creates additional objects with specific sizes and links them, suggesting a structured
 *   layout of UI elements or display components.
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

void create_grid_of_child_objects(cls_105590b8 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  int iVar1;
  void *pvVar2;
  void *pvVar3;
  int iVar4;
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
  int *piVar17;
  uint8_t *puVar18;
  uint8_t *puVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  /* stock frame offsets 0x2f4..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_2f4;
    int iStack_2f0;
    uint8_t pad_0_[8];
    uint8_t* puStack_2e4;
    uint8_t* puStack_2e0;
    uint8_t* puStack_2dc;
    int iStack_2d8;
    int iStack_2d4;
    uint8_t* puStack_2d0;
    uint8_t* puStack_2cc;
    int iStack_2c8;
    int iStack_2c4;
    int iStack_2c0;
    int iStack_2bc;
    int iStack_2b8;
    uint8_t pad_1_[4];
    uint8_t* puStack_2b0;
    int iStack_2ac;
    uint8_t* puStack_2a8;
    uint8_t pad_2_[8];
    int iStack_29c;
    uint8_t pad_3_[80];
    int aiStack_248[16];
    uint32_t auStack_208[16];
    int aiStack_1c8[4];
    int iStack_1b8;
    int iStack_1b4;
    int iStack_1b0;
    int iStack_1ac;
    int iStack_1a8;
    int iStack_1a4;
    int iStack_1a0;
    int iStack_19c;
    int iStack_198;
    int iStack_194;
    int iStack_190;
    int iStack_18c;
    uint32_t auStack_188[16];
    uint32_t auStack_148[16];
    uint32_t auStack_108[16];
    uint32_t auStack_c8[16];
    int aiStack_88[4];
    int iStack_78;
    int iStack_74;
    int iStack_70;
    int iStack_6c;
    int iStack_68;
    int iStack_64;
    int iStack_60;
    int iStack_5c;
    int iStack_58;
    int iStack_54;
    int iStack_50;
    int iStack_4c;
    int aiStack_48[16];
  } frame_;
  puVar18 = ((uint8_t *)frame_.aiStack_88 + 0x80);
  param_1->field_0x88 = 0x20;
  param_1->field_0x8c = 0x18;
  param_1->field_0x90 = 0x80;
  param_1->field_0x94 = 0x60;
  param_1->field_0x98 = 0;
  param_1->field_0x9c = 0;
  param_1->field_0xa0 = 4;
  param_1->field_0xa4 = 4;
  param_1->field_0xa8 = 0x10;
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055e1b8/*ROM*/,param_3,param_4);
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0000,(void *)(0),(void *)(0));
  pvVar3 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0001,(void *)(0),(void *)(0));
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    iVar20 = 0x30d0002;
    piVar17 = frame_.aiStack_48;
    do {
      iVar4 = (int)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar20), (char *)(param_1->field_0x88 + param_1->field_0x90 * (iVar16 % (int)param_1->field_0xa4) & 0xffff), (char *)(param_1->field_0x8c + param_1->field_0x94 * (iVar16 / (int)param_1->field_0xa4) & 0xffff)));
      piVar17[-0x80] = iVar4;
      iVar20 = iVar20 + 1;
      iVar16 = iVar16 + 1;
      piVar17 = piVar17 + 1;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    iVar20 = 0x30d0012;
    frame_.puStack_2e4 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar20),(void *)(0),(void *)(0));
      *(uint32_t *)(frame_.puStack_2e4 + -0x200) = (uintptr_t)uVar5;
      frame_.puStack_2e4 = frame_.puStack_2e4 + 4;
      iVar16 = iVar16 + 1;
      iVar20 = iVar20 + 1;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  frame_.iStack_2bc = 0;
  if (0 < (int)param_1->field_0xa8) {
    piVar17 = frame_.aiStack_48;
    frame_.puStack_2d0 = puVar18;
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(frame_.puStack_2d0 + -0x200)), (void *)(uintptr_t)(piVar17[-0x80]));
      piVar17 = piVar17 + 1;
      frame_.iStack_2bc = frame_.iStack_2bc + 1;
      frame_.puStack_2d0 = frame_.puStack_2d0 + 4;
    } while (frame_.iStack_2bc < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    iVar20 = 0x30d0022;
    frame_.puStack_2a8 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar20),(void *)(0),(void *)(0));
      *(uint32_t *)(frame_.puStack_2a8 + -0x1c0) = (uintptr_t)uVar5;
      frame_.puStack_2a8 = frame_.puStack_2a8 + 4;
      iVar16 = iVar16 + 1;
      iVar20 = iVar20 + 1;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_decorator_set_wrapped(*(void **)(puVar19 + -0x1c0),*(uint32_t *)(puVar19 + -0x200));
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    iVar20 = 0x30d0032;
    frame_.puStack_2b0 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar20), (char *)(param_1->field_0x88 + param_1->field_0x90 * (iVar16 % (int)param_1->field_0xa4) & 0xffff), (char *)(param_1->field_0x8c + param_1->field_0x94 * (iVar16 / (int)param_1->field_0xa4) & 0xffff));
      *(uint32_t *)(frame_.puStack_2b0 + -0x180) = (uintptr_t)uVar5;
      frame_.puStack_2b0 = frame_.puStack_2b0 + 4;
      iVar16 = iVar16 + 1;
      iVar20 = iVar20 + 1;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    iVar20 = 0x30d0042;
    puVar19 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar20),(void *)(0),(void *)(0));
      *(uint32_t *)(puVar19 + -0x140) = (uintptr_t)uVar5;
      iVar20 = iVar20 + 1;
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar19 + -0x140)), (void *)(uintptr_t)(*(uint32_t *)(puVar19 + -0x180)));
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = param_1->field_0x90;
  iVar21 = param_1->field_0x98;
  iVar20 = param_1->field_0x88;
  iVar4 = param_1->field_0x94;
  iVar22 = param_1->field_0x9c;
  iVar1 = param_1->field_0x8c;
  frame_.iStack_2b8 = 0;
  if (0 < (int)param_1->field_0xa8) {
    frame_.iStack_2c8 = 0x30d0052;
    frame_.puStack_2e0 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_2c8), (char *)(param_1->field_0x90 * (frame_.iStack_2b8 % (int)param_1->field_0xa4) + iVar20 + (iVar16 - iVar21) / 2 + -0x18 & 0xffff), (char *)(param_1->field_0x94 * (frame_.iStack_2b8 / (int)param_1->field_0xa4) + iVar1 + (iVar4 - iVar22) / 2 + -0x18 & 0xffff));
      *(uint32_t *)(frame_.puStack_2e0 + -0x100) = (uintptr_t)uVar5;
      frame_.iStack_2b8 = frame_.iStack_2b8 + 1;
      frame_.iStack_2c8 = frame_.iStack_2c8 + 1;
      frame_.puStack_2e0 = frame_.puStack_2e0 + 4;
    } while (frame_.iStack_2b8 < (int)param_1->field_0xa8);
  }
  frame_.iStack_2c0 = 0;
  if (0 < (int)param_1->field_0xa8) {
    frame_.iStack_2d8 = 0x30d0062;
    puVar19 = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_2d8),(void *)(0),(void *)(0));
      *(uint32_t *)(puVar19 + -0xc0) = (uintptr_t)uVar5;
      puVar19 = puVar19 + 4;
      frame_.iStack_2c0 = frame_.iStack_2c0 + 1;
      frame_.iStack_2d8 = frame_.iStack_2d8 + 1;
    } while (frame_.iStack_2c0 < (int)param_1->field_0xa8);
  }
  frame_.iStack_2f0 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar19 + -0xc0)), (void *)(uintptr_t)(*(uint32_t *)(puVar19 + -0x100)));
      frame_.iStack_2f0 = frame_.iStack_2f0 + 1;
      puVar19 = puVar19 + 4;
    } while (frame_.iStack_2f0 < (int)param_1->field_0xa8);
  }
  frame_.iStack_29c = 0;
  if (0 < (int)param_1->field_0xa8) {
    frame_.iStack_2c4 = 0x30d0072;
    frame_.puStack_2dc = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_2c4),(void *)(0),(void *)(0));
      *(uint32_t *)(frame_.puStack_2dc + -0x80) = (uintptr_t)uVar5;
      frame_.iStack_29c = frame_.iStack_29c + 1;
      frame_.iStack_2c4 = frame_.iStack_2c4 + 1;
      frame_.puStack_2dc = frame_.puStack_2dc + 4;
    } while (frame_.iStack_29c < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_decorator_set_wrapped(*(void **)(puVar19 + -0x80),*(uint32_t *)(puVar19 + -0xc0));
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  frame_.iStack_2f4 = 0;
  if (0 < (int)param_1->field_0xa8) {
    frame_.iStack_2d4 = 0x30d0082;
    frame_.puStack_2cc = puVar18;
    do {
      uVar5 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_2d4), (char *)(param_1->field_0x88 + param_1->field_0x90 * (frame_.iStack_2f4 % (int)param_1->field_0xa4) & 0xffff), (char *)(param_1->field_0x8c + param_1->field_0x94 * (frame_.iStack_2f4 / (int)param_1->field_0xa4) & 0xffff));
      *(uint32_t *)(frame_.puStack_2cc + -0x40) = (uintptr_t)uVar5;
      imaging_ctx_call_helper_and_set_flag((int *)(uVar5),(uint16_t)(8));
      frame_.iStack_2f4 = frame_.iStack_2f4 + 1;
      frame_.iStack_2d4 = frame_.iStack_2d4 + 1;
      frame_.puStack_2cc = frame_.puStack_2cc + 4;
    } while (frame_.iStack_2f4 < (int)param_1->field_0xa8);
  }
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0092,(void *)0x250,(void *)0x18);
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0093,(void *)(0),(void *)(0));
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0094,(void *)(0),(void *)(0));
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0095,(void *)(0),(void *)(0));
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0096,(void *)0x20,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0097,(void *)0x68,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0098,(void *)0x1a0,(void *)0x198);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d0099,(void *)0x1e8,(void *)0x198);
  puVar19 = (uint8_t *)0x200;
  pvVar15 = (void *)0x198;
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30d009a,(void *)0x200,(void *)0x198);
  gui_container_add_child(pvVar2,pvVar3,puVar19,pvVar15);
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      iVar20 = *(int *)(puVar19 + -0x40);
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)(puVar19 + -0x1c0)), (void *)(iVar20));
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)(puVar19 + -0x80)), (void *)(iVar20));
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  frame_.iStack_2ac = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      iVar20 = *(int *)(puVar19 + -0x1c0);
      iVar16 = *(int *)(puVar19 + -0x80);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar20),iVar16,0x10,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar20),iVar16,0xf,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar20),iVar16,0xd,pvVar15);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar20),iVar16,0xe,pvVar15);
      frame_.iStack_2ac = frame_.iStack_2ac + 1;
      puVar19 = puVar19 + 4;
    } while (frame_.iStack_2ac < (int)param_1->field_0xa8);
  }
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[0]),frame_.iStack_1b8,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[0]),frame_.aiStack_1c8[1],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[1]),frame_.iStack_1b4,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[1]),frame_.aiStack_1c8[2],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[1]),frame_.aiStack_1c8[0],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[2]),frame_.iStack_1b0,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[2]),frame_.aiStack_1c8[3],0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[2]),frame_.aiStack_1c8[1],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[3]),frame_.iStack_1ac,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[3]),frame_.iStack_1b8,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_88[3]),frame_.aiStack_1c8[2],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_78),frame_.aiStack_1c8[0],0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_78),frame_.iStack_1a8,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_78),frame_.iStack_1b4,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_78),frame_.aiStack_1c8[3],0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_74),frame_.aiStack_1c8[1],0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_74),frame_.iStack_1a4,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_74),frame_.iStack_1b0,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_74),frame_.iStack_1b8,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_70),frame_.aiStack_1c8[2],0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_70),frame_.iStack_1a0,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_70),frame_.iStack_1ac,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_70),frame_.iStack_1b4,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_6c),frame_.aiStack_1c8[3],0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_6c),frame_.iStack_19c,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_6c),frame_.iStack_1a8,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_6c),frame_.iStack_1b0,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_68),frame_.iStack_1b8,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_68),frame_.iStack_198,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_68),frame_.iStack_1a4,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_68),frame_.iStack_1ac,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_64),frame_.iStack_1b4,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_64),frame_.iStack_194,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_64),frame_.iStack_1a0,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_64),frame_.iStack_1a8,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_60),frame_.iStack_1b0,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_60),frame_.iStack_190,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_60),frame_.iStack_19c,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_60),frame_.iStack_1a4,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_5c),frame_.iStack_1ac,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_5c),frame_.iStack_18c,0xf,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_5c),frame_.iStack_198,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_5c),frame_.iStack_1a0,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_58),frame_.iStack_1a8,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_58),frame_.iStack_194,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_58),frame_.iStack_19c,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_54),frame_.iStack_1a4,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_54),frame_.iStack_190,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_54),frame_.iStack_198,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_50),frame_.iStack_1a0,0x10,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_50),frame_.iStack_18c,0xd,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_50),frame_.iStack_194,0xe,pvVar15);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_4c),frame_.iStack_19c,0x10,pvVar15);
  pvVar3 = (void *)0xe;
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_4c),frame_.iStack_190,0xe,pvVar15);
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_container_add_child(pvVar2,*(void **)(puVar19 + -0x1c0),pvVar3,pvVar15);
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  puVar19 = puVar18;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_container_add_child(pvVar2,*(void **)(puVar19 + -0x140),pvVar3,pvVar15);
      iVar16 = iVar16 + 1;
      puVar19 = puVar19 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  iVar16 = 0;
  if (0 < (int)param_1->field_0xa8) {
    do {
      gui_container_add_child(pvVar2,*(void **)(puVar18 + -0x80),pvVar3,pvVar15);
      iVar16 = iVar16 + 1;
      puVar18 = puVar18 + 4;
    } while (iVar16 < (int)param_1->field_0xa8);
  }
  gui_container_add_child(pvVar2,pvVar6,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar7,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar8,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar9,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar10,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar11,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar12,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar13,pvVar3,pvVar15);
  gui_container_add_child(pvVar2,pvVar14,pvVar3,pvVar15);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar2);
  return;
}
