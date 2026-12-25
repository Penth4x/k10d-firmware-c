/* @k10d build_grid_object_graph_10373d6e @ 0x10373d6e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a grid structure and creates a graph of nodes and edges for a 2D layout.
 * summary:
 *   The function sets up a grid object (param_1) with dimensions and cell sizes. It then
 *   iterates through the grid to create node objects (via gui_factory_create_component) and establishes
 *   connections between them (via graph_link_nextprev and gui_container_add_child).
 *   The code calculates coordinates for each node based on grid indices and connects
 *   adjacent nodes, forming a mesh or graph structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_gui_font_ops.h"
#include "gui_text_label_widget.h"
#include "gui_decorator.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "gui_component.h"
#include "ui_screen_base.h"
#include "gui_container.h"
#include "imaging_ctx_ops.h"

/* WARNING: Instruction at (ram,0x10374548) overlaps instruction at (ram,0x10374546)
    */

void build_grid_object_graph_10373d6e(cls_10558568 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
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
  uint32_t uVar16;
  void *pvVar17;
  void *pvVar18;
  void *pvVar19;
  void *pvVar20;
  void *pvVar21;
  int iVar22;
  uint32_t *puVar23;
  int iVar24;
  int *piVar25;
  uint8_t *puVar26;
  int iVar27;
  uint8_t *puVar28;
  /* stock frame offsets 0x4cc..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_4cc;
    int iStack_4c8;
    uint8_t* puStack_4c4;
    uint32_t* puStack_4c0;
    int iStack_4bc;
    int iStack_4b8;
    uint8_t pad_0_[8];
    int iStack_4ac;
    int iStack_4a8;
    uint8_t pad_1_[4];
    uint32_t* puStack_4a0;
    uint8_t* puStack_49c;
    uint8_t* puStack_498;
    int iStack_494;
    int iStack_490;
    int iStack_48c;
    int iStack_488;
    uint8_t pad_2_[4];
    uint32_t* puStack_480;
    int iStack_47c;
    uint8_t* puStack_478;
    int iStack_474;
    int iStack_470;
    uint32_t* puStack_46c;
    uint8_t* puStack_468;
    int iStack_464;
    int iStack_460;
    uint8_t pad_3_[8];
    uint8_t* puStack_454;
    uint8_t pad_4_[136];
    int aiStack_3c8[16];
    int aiStack_388[16];
    int aiStack_348[4];
    int iStack_338;
    int iStack_334;
    int iStack_330;
    int iStack_32c;
    int iStack_328;
    int iStack_324;
    int iStack_320;
    int iStack_31c;
    int iStack_318;
    int iStack_314;
    int iStack_310;
    int iStack_30c;
    uint32_t auStack_308[16];
    uint32_t auStack_2c8[16];
    uint32_t auStack_288[16];
    uint32_t auStack_248[16];
    int aiStack_208[4];
    int iStack_1f8;
    int iStack_1f4;
    int iStack_1f0;
    int iStack_1ec;
    int iStack_1e8;
    int iStack_1e4;
    int iStack_1e0;
    int iStack_1dc;
    int iStack_1d8;
    int iStack_1d4;
    int iStack_1d0;
    int iStack_1cc;
    int aiStack_1c8[16];
    uint32_t auStack_188[16];
    uint32_t auStack_148[16];
    uint32_t auStack_108[16];
    uint32_t auStack_c8[16];
    uint32_t auStack_88[16];
    uint32_t auStack_48[16];
  } frame_;
  puVar26 = ((uint8_t *)frame_.auStack_48 + 0x40);
  param_1->field_0x48 = 0x20;
  param_1->field_0x4c = 0x18;
  param_1->field_0x50 = 0x80;
  param_1->field_0x54 = 0x60;
  param_1->field_0x58 = 0;
  param_1->field_0x5c = 0;
  param_1->field_0x60 = 4;
  param_1->field_0x64 = 4;
  param_1->field_0x68 = 0x10;
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055a504/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020001,(void *)(0),(void *)(0));
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar24 = 0x3020002;
    piVar25 = frame_.aiStack_1c8;
    do {
      iVar3 = (int)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar24), (char *)(param_1->field_0x48 + param_1->field_0x50 * (iVar22 % (int)param_1->field_0x64) & 0xffff), (char *)(param_1->field_0x4c + param_1->field_0x54 * (iVar22 / (int)param_1->field_0x64) & 0xffff)));
      piVar25[-0x80] = iVar3;
      iVar24 = iVar24 + 1;
      iVar22 = iVar22 + 1;
      piVar25 = piVar25 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  frame_.iStack_48c = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar22 = 0x3020012;
    puVar23 = frame_.auStack_188;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar22),(void *)(0),(void *)(0)));
      puVar23[-0x80] = uVar4;
      iVar22 = iVar22 + 1;
      frame_.iStack_48c = frame_.iStack_48c + 1;
      puVar23 = puVar23 + 1;
    } while (frame_.iStack_48c < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    piVar25 = frame_.aiStack_1c8;
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(piVar25[-0x70]), (void *)(uintptr_t)(piVar25[-0x80]));
      iVar22 = iVar22 + 1;
      piVar25 = piVar25 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar24 = 0x3020022;
    puVar23 = frame_.auStack_148;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar24),(void *)(0),(void *)(0)));
      puVar23[-0x80] = uVar4;
      iVar24 = iVar24 + 1;
      iVar22 = iVar22 + 1;
      puVar23 = puVar23 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    puVar23 = frame_.auStack_188;
    do {
      gui_decorator_set_wrapped((GuiDecoratorItem *)(void *)((char *)puVar23[-0x70]),puVar23[-0x80]);
      iVar22 = iVar22 + 1;
      puVar23 = puVar23 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_4cc = 0x3020032;
    puVar23 = frame_.auStack_108;
    do {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_4cc), (char *)(param_1->field_0x48 + param_1->field_0x50 * (iVar22 % (int)param_1->field_0x64) & 0xffff), (char *)(param_1->field_0x4c + param_1->field_0x54 * (iVar22 / (int)param_1->field_0x64) & 0xffff)));
      puVar23[-0x80] = uVar4;
      puVar23 = puVar23 + 1;
      frame_.iStack_4cc = frame_.iStack_4cc + 1;
      iVar22 = iVar22 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_4ac = 0x3020042;
    puVar23 = frame_.auStack_c8;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_4ac),(void *)(0),(void *)(0)));
      puVar23[-0x80] = uVar4;
      puVar23 = puVar23 + 1;
      frame_.iStack_4ac = frame_.iStack_4ac + 1;
      iVar22 = iVar22 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    puVar23 = frame_.auStack_108;
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(puVar23[-0x70]), (void *)(uintptr_t)(puVar23[-0x80]));
      iVar22 = iVar22 + 1;
      puVar23 = puVar23 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = param_1->field_0x54;
  iVar3 = param_1->field_0x5c;
  iVar24 = param_1->field_0x4c;
  frame_.iStack_488 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar27 = 0x3020052;
    frame_.puStack_4a0 = frame_.auStack_88;
    do {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar27), (char *)(param_1->field_0x48 + param_1->field_0x50 * (frame_.iStack_488 % (int)param_1->field_0x64) + 0x50U & 0xffff),(char *)(param_1->field_0x54 * (frame_.iStack_488 / (int)param_1->field_0x64) + iVar24 + (iVar22 - iVar3) / 2 + -0x18 & 0xffff)));
      frame_.puStack_4a0[-0x80] = uVar4;
      iVar27 = iVar27 + 1;
      frame_.iStack_488 = frame_.iStack_488 + 1;
      frame_.puStack_4a0 = frame_.puStack_4a0 + 1;
    } while (frame_.iStack_488 < (int)param_1->field_0x68);
  }
  frame_.iStack_460 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_464 = 0x3020062;
    puVar23 = frame_.auStack_48;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_464),(void *)(0),(void *)(0)));
      puVar23[-0x80] = uVar4;
      puVar23 = puVar23 + 1;
      frame_.iStack_460 = frame_.iStack_460 + 1;
      frame_.iStack_464 = frame_.iStack_464 + 1;
    } while (frame_.iStack_460 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    puVar23 = frame_.auStack_88;
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(puVar23[-0x70]), (void *)(uintptr_t)(puVar23[-0x80]));
      puVar23 = puVar23 + 1;
      iVar22 = iVar22 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  frame_.iStack_4a8 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_474 = 0x3020072;
    frame_.puStack_454 = puVar26;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_474),(void *)(0),(void *)(0)));
      *(uint32_t *)(frame_.puStack_454 + -0x200) = uVar4;
      frame_.iStack_4a8 = frame_.iStack_4a8 + 1;
      frame_.iStack_474 = frame_.iStack_474 + 1;
      frame_.puStack_454 = frame_.puStack_454 + 4;
    } while (frame_.iStack_4a8 < (int)param_1->field_0x68);
  }
  frame_.iStack_490 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.puStack_46c = frame_.auStack_48;
    puVar28 = puVar26;
    do {
      gui_decorator_set_wrapped((GuiDecoratorItem *)(void *)(*(void **)(puVar28 + -0x200)),frame_.puStack_46c[-0x80]);
      puVar28 = puVar28 + 4;
      frame_.iStack_490 = frame_.iStack_490 + 1;
      frame_.puStack_46c = frame_.puStack_46c + 1;
    } while (frame_.iStack_490 < (int)param_1->field_0x68);
  }
  frame_.iStack_4b8 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_47c = 0x3020082;
    frame_.puStack_478 = puVar26;
    do {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_47c), (char *)(param_1->field_0x48 + param_1->field_0x50 * (frame_.iStack_4b8 % (int)param_1->field_0x64) & 0xffff), (char *)(param_1->field_0x4c + param_1->field_0x54 * (frame_.iStack_4b8 / (int)param_1->field_0x64) & 0xffff)));
      *(uint32_t *)(frame_.puStack_478 + -0x1c0) = uVar4;
      imaging_ctx_call_helper_and_set_flag((int *)(uVar4),(uint16_t)(8));
      frame_.iStack_4b8 = frame_.iStack_4b8 + 1;
      frame_.iStack_47c = frame_.iStack_47c + 1;
      frame_.puStack_478 = frame_.puStack_478 + 4;
    } while (frame_.iStack_4b8 < (int)param_1->field_0x68);
  }
  iVar24 = param_1->field_0x48 + 8;
  iVar22 = param_1->field_0x4c + 8;
  frame_.iStack_4c8 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.iStack_470 = 0x3020092;
    frame_.puStack_49c = puVar26;
    do {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_470), (char *)(param_1->field_0x50 * (frame_.iStack_4c8 % (int)param_1->field_0x64) + iVar24 & 0xffff),(char *)(param_1->field_0x54 * (frame_.iStack_4c8 / (int)param_1->field_0x64) + iVar22 & 0xffff)));
      *(uint32_t *)(frame_.puStack_49c + -0x180) = uVar4;
      frame_.iStack_4c8 = frame_.iStack_4c8 + 1;
      frame_.iStack_470 = frame_.iStack_470 + 1;
      frame_.puStack_49c = frame_.puStack_49c + 4;
    } while (frame_.iStack_4c8 < (int)param_1->field_0x68);
  }
  iVar3 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar27 = 0x30200a2;
    frame_.puStack_4c4 = puVar26;
    while( true ) {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar27), (char *)(param_1->field_0x50 * (iVar3 % (int)param_1->field_0x64) + iVar24 & 0xffff),(char *)(param_1->field_0x54 * (iVar3 / (int)param_1->field_0x64) + iVar22 & 0xffff)));
      *(uint32_t *)(frame_.puStack_4c4 + -0x140) = uVar4;
      frame_.puStack_4c4 = frame_.puStack_4c4 + 4;
      iVar3 = iVar3 + 1;
      if ((int)param_1->field_0x68 <= iVar3) break;
      iVar27 = iVar27 + 1;
    }
  }
  iVar3 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar27 = 0x30200b2;
    puVar28 = puVar26;
    do {
      uVar4 = (uint32_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar27), (char *)(param_1->field_0x50 * (iVar3 % (int)param_1->field_0x64) + iVar24 & 0xffff),(char *)(param_1->field_0x54 * (iVar3 / (int)param_1->field_0x64) + iVar22 & 0xffff)));
      *(uint32_t *)(puVar28 + -0x100) = uVar4;
      iVar27 = iVar27 + 1;
      iVar3 = iVar3 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar3 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar24 = 0x30200c2;
    puVar28 = puVar26;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar24),(void *)(0),(void *)(0)));
      *(uint32_t *)(puVar28 + -0xc0) = uVar4;
      iVar24 = iVar24 + 1;
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar28 + -0xc0)), (void *)(uintptr_t)(*(uint32_t *)(puVar28 + -0x180)));
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar24 = 0x30200d2;
    frame_.puStack_498 = puVar26;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar24),(void *)(0),(void *)(0)));
      *(uint32_t *)(frame_.puStack_498 + -0x80) = uVar4;
      frame_.puStack_498 = frame_.puStack_498 + 4;
      iVar22 = iVar22 + 1;
      iVar24 = iVar24 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar28 + -0x80)), (void *)(uintptr_t)(*(uint32_t *)(puVar28 + -0x140)));
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  frame_.iStack_4bc = 0;
  if (0 < (int)param_1->field_0x68) {
    iVar22 = 0x30200e2;
    puVar28 = puVar26;
    do {
      uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar22),(void *)(0),(void *)(0)));
      *(uint32_t *)(puVar28 + -0x40) = uVar4;
      iVar22 = iVar22 + 1;
      frame_.iStack_4bc = frame_.iStack_4bc + 1;
      puVar28 = puVar28 + 4;
    } while (frame_.iStack_4bc < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)(puVar28 + -0x40)), (void *)(uintptr_t)(*(uint32_t *)(puVar28 + -0x100)));
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f2,(void *)0x250,(void *)0x18);
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f3,(void *)(0),(void *)(0));
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f4,(void *)(0),(void *)(0));
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f5,(void *)(0),(void *)(0));
  pvVar9 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f6,(void *)0x20,(void *)0x198);
  pvVar10 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f7,(void *)0x80,(void *)0x198);
  pvVar11 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f8,(void *)200,(void *)0x198);
  pvVar12 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200f9,(void *)0x110,(void *)0x198);
  pvVar13 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200fa,(void *)0x1e8,(void *)0x198);
  pvVar14 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200fb,(void *)0x230,(void *)0x198);
  uVar4 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200fe,(void *)0x80,(void *)0xa8));
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020100,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar4)),(uint16_t)(0x180),(uint16_t)(1));
  iVar22 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020102,(void *)0x80,(void *)0xa8));
  iVar24 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020104,(void *)0x80,(void *)0xa8));
  uVar16 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200ff,(void *)0x80,(void *)0xd8));
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020101,(void *)(0),(void *)(0));
  gui_text_label_widget_set_h_layout((GuiTextLabelWidget *)(uintptr_t)((uint32_t *)(uVar16)),(uint16_t)(0x180),(uint16_t)(1));
  iVar3 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020103,(void *)0x80,(void *)0xd8));
  iVar27 = (uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020105,(void *)0x80,(void *)0xd8));
  gui_decorator_set_wrapped((GuiDecoratorItem *)(void *)(pvVar15),uVar4);
  gui_decorator_set_wrapped((GuiDecoratorItem *)(void *)(pvVar17),uVar16);
  gui_item_add_sub_item((GuiItem *)pvVar15, (void *)(iVar22));
  gui_item_add_sub_item((GuiItem *)pvVar15, (void *)(iVar27));
  gui_item_add_sub_item((GuiItem *)pvVar17, (void *)(iVar3));
  gui_item_add_sub_item((GuiItem *)pvVar17, (void *)(iVar24));
  pvVar18 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200fc,(void *)0x78,(void *)0xa0);
  puVar28 = (uint8_t *)0x78;
  pvVar20 = (void *)0xa0;
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x30200fd,(void *)0x78,(void *)0xa0);
  imaging_ctx_call_helper_and_set_flag(pvVar19,8);
  gui_container_add_child(pvVar18,pvVar19,puVar28,pvVar20);
  gui_container_add_child(pvVar18,pvVar15,puVar28,pvVar20);
  gui_container_add_child(pvVar18,pvVar17,puVar28,pvVar20);
  graph_link_nextprev((GuiItem *)pvVar15,(int)pvVar17,0xf,pvVar20);
  graph_link_nextprev((GuiItem *)pvVar17,(int)pvVar15,0x10,pvVar20);
  pvVar15 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020106,(void *)0x20,(void *)0x198);
  pvVar17 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020107,(void *)0x80,(void *)0x198);
  pvVar19 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020108,(void *)0x1b8,(void *)0x198);
  puVar28 = (uint8_t *)0x200;
  pvVar21 = (void *)0x198;
  pvVar20 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3020109,(void *)0x200,(void *)0x198);
  gui_container_add_child(pvVar1,pvVar2,puVar28,pvVar21);
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.puStack_480 = frame_.auStack_148;
    puVar28 = puVar26;
    do {
      iVar24 = *(int *)(puVar28 + -0x1c0);
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(frame_.puStack_480[-0x80]), (void *)(iVar24));
      gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)(puVar28 + -0x200)), (void *)(iVar24));
      puVar28 = puVar28 + 4;
      frame_.puStack_480 = frame_.puStack_480 + 1;
      iVar22 = iVar22 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  frame_.iStack_494 = 0;
  if (0 < (int)param_1->field_0x68) {
    frame_.puStack_4c0 = frame_.auStack_148;
    frame_.puStack_468 = puVar26;
    do {
      iVar24 = frame_.puStack_4c0[-0x80];
      iVar22 = *(int *)(frame_.puStack_468 + -0x200);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar24),iVar22,0x10,pvVar21);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar24),iVar22,0xf,pvVar21);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar24),iVar22,0xd,pvVar21);
      graph_link_nextprev((GuiItem *)(uintptr_t)(iVar24),iVar22,0xe,pvVar21);
      frame_.iStack_494 = frame_.iStack_494 + 1;
      frame_.puStack_468 = frame_.puStack_468 + 4;
      frame_.puStack_4c0 = frame_.puStack_4c0 + 1;
    } while (frame_.iStack_494 < (int)param_1->field_0x68);
  }
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[0]),frame_.iStack_338,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[0]),frame_.aiStack_348[1],0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[1]),frame_.iStack_334,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[1]),frame_.aiStack_348[2],0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[1]),frame_.aiStack_348[0],0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[2]),frame_.iStack_330,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[2]),frame_.aiStack_348[3],0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[2]),frame_.aiStack_348[1],0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[3]),frame_.iStack_32c,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[3]),frame_.iStack_338,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_208[3]),frame_.aiStack_348[2],0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f8),frame_.aiStack_348[0],0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f8),frame_.iStack_328,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f8),frame_.iStack_334,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f8),frame_.aiStack_348[3],0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f4),frame_.aiStack_348[1],0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f4),frame_.iStack_324,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f4),frame_.iStack_330,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f4),frame_.iStack_338,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f0),frame_.aiStack_348[2],0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f0),frame_.iStack_320,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f0),frame_.iStack_32c,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1f0),frame_.iStack_334,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1ec),frame_.aiStack_348[3],0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1ec),frame_.iStack_31c,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1ec),frame_.iStack_328,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1ec),frame_.iStack_330,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e8),frame_.iStack_338,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e8),frame_.iStack_318,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e8),frame_.iStack_324,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e8),frame_.iStack_32c,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e4),frame_.iStack_334,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e4),frame_.iStack_314,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e4),frame_.iStack_320,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e4),frame_.iStack_328,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e0),frame_.iStack_330,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e0),frame_.iStack_310,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e0),frame_.iStack_31c,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1e0),frame_.iStack_324,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1dc),frame_.iStack_32c,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1dc),frame_.iStack_30c,0xf,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1dc),frame_.iStack_318,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1dc),frame_.iStack_320,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d8),frame_.iStack_328,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d8),frame_.iStack_314,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d8),frame_.iStack_31c,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d4),frame_.iStack_324,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d4),frame_.iStack_310,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d4),frame_.iStack_318,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d0),frame_.iStack_320,0x10,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d0),frame_.iStack_30c,0xd,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1d0),frame_.iStack_314,0xe,pvVar21);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1cc),frame_.iStack_31c,0x10,pvVar21);
  pvVar2 = (void *)0xe;
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.iStack_1cc),frame_.iStack_310,0xe,pvVar21);
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    puVar23 = frame_.auStack_148;
    do {
      gui_container_add_child(pvVar1,(char *)puVar23[-0x80],pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar23 = puVar23 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    puVar23 = frame_.auStack_c8;
    do {
      gui_container_add_child(pvVar1,(char *)puVar23[-0x80],pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar23 = puVar23 + 1;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_container_add_child(pvVar1,*(void **)(puVar28 + -0x200),pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_container_add_child(pvVar1,*(void **)(puVar28 + -0xc0),pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  puVar28 = puVar26;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_container_add_child(pvVar1,*(void **)(puVar28 + -0x80),pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar28 = puVar28 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  iVar22 = 0;
  if (0 < (int)param_1->field_0x68) {
    do {
      gui_container_add_child(pvVar1,*(void **)(puVar26 + -0x40),pvVar2,pvVar21);
      iVar22 = iVar22 + 1;
      puVar26 = puVar26 + 4;
    } while (iVar22 < (int)param_1->field_0x68);
  }
  gui_container_add_child(pvVar1,pvVar5,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar6,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar7,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar8,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar9,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar10,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar11,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar12,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar13,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar14,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar18,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar15,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar17,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar19,pvVar2,pvVar21);
  gui_container_add_child(pvVar1,pvVar20,pvVar2,pvVar21);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}
