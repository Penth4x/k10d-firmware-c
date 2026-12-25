/* @k10d build_viewfinder_overlay_grid @ 0x1037fcb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 3x3 grid of UI overlay objects with calculated positions and links them
 *   into a display hierarchy.
 * summary:
 *   The function writes grid dimensions (0x40, 0xc0, etc.) to a struct at param_1. It then
 *   calls gui_factory_create_component repeatedly to create object handles for a 3x3 grid, calculating
 *   X/Y coordinates based on the stored dimensions and offsets. These handles are grouped
 *   into rows and columns, linked via write_field_at_offset_0x10 and
 *   gui_decorator_set_wrapped, and finally registered with a parent container (pvVar1)
 *   using gui_container_add_child. The specific coordinate math (dividing by 3, using
 *   modulo) strongly suggests a grid layout for a viewfinder overlay (e.g., focus points or
 *   exposure zones).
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

/* WARNING: Instruction at (ram,0x1037ff6a) overlaps instruction at (ram,0x1037ff68)
    */

void build_viewfinder_overlay_grid(cls_10558e74 *param_1,uint32_t param_2,void *param_3,void *param_4)

{
  void *pvVar1;
  void *pvVar2;
  void *uVar3;
  void *pvVar4;
  void *pvVar5;
  void *pvVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  void *pvVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  /* stock frame offsets 0x29c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_29c;
    int iStack_298;
    uint8_t pad_0_[4];
    int iStack_290;
    int iStack_28c;
    int iStack_288;
    int iStack_284;
    int iStack_280;
    uint8_t pad_1_[8];
    int iStack_274;
    int iStack_270;
    uint8_t pad_2_[108];
    int iStack_200;
    int iStack_1fc;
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
    uint8_t pad_3_[36];
    int iStack_1a4;
    uint8_t pad_4_[20];
    int iStack_18c;
    int iStack_188;
    int iStack_184;
    int iStack_180;
    int iStack_17c;
    uint8_t pad_5_[56];
    uint32_t auStack_140[6];
    uint32_t auStack_128[6];
    uint32_t auStack_110[6];
    uint32_t auStack_f8[6];
    int aiStack_e0[6];
    uint32_t auStack_c8[6];
    uint32_t auStack_b0[6];
    uint32_t auStack_98[6];
    uint32_t auStack_80[6];
    int aiStack_68[6];
    uint32_t auStack_50[6];
    uint32_t auStack_38[6];
    int aiStack_20[6];
  } frame_;
  param_1->field_0x30 = 0x40;
  *(uint32_t *)&param_1->field_0x34 = 0x40;
  *(uint32_t *)&param_1->field_0x38 = 0xc0;
  *(uint32_t *)&param_1->field_0x3c = 0xc0;
  param_1->field_0x48 = 0x80;
  param_1->field_0x4c = 0x60;
  gui_factory_register_info_table((GuiComponentFactory *)(param_1) ->field_0x24,(uint *)0x1055d920/*ROM*/,param_3,param_4);
  pvVar1 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080000,(void *)(0),(void *)(0));
  pvVar2 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080001,(void *)(0),(void *)(0));
  iVar11 = 0;
  frame_.iStack_180 = 1;
  iVar14 = 0x3080002;
  frame_.iStack_288 = 0;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar14), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * (iVar11 % 3)) - 8U & 0xffff),(char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * (iVar11 / 3)) - 0x20U & 0xffff));
    *(uint32_t *)((int)frame_.auStack_140 + frame_.iStack_288) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 1), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 1) % 3)) - 8U & 0xffff), (char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 1) / 3)) - 0x20U & 0xffff));
    *(uint32_t *)((int)frame_.auStack_140 + frame_.iStack_288 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 2), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 2) % 3)) - 8U & 0xffff), (char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 2) / 3)) - 0x20U & 0xffff));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.auStack_140 + frame_.iStack_288 + 8) = (uintptr_t)uVar3;
    iVar14 = iVar14 + 3;
    frame_.iStack_288 = frame_.iStack_288 + 0xc;
    frame_.iStack_180 = frame_.iStack_180 + -1;
  } while (-1 < frame_.iStack_180);
  frame_.iStack_18c = 1;
  iVar14 = 0;
  iVar11 = 0x3080008;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar11),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_128 + iVar14) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 1),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_128 + iVar14 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 2),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_128 + iVar14 + 8) = (uintptr_t)uVar3;
    iVar11 = iVar11 + 3;
    iVar14 = iVar14 + 0xc;
    frame_.iStack_18c = frame_.iStack_18c + -1;
  } while (-1 < frame_.iStack_18c);
  iVar11 = 0;
  iVar14 = 1;
  do {
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_128 + iVar11)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_140 + iVar11)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_128 + iVar11 + 4)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_140 + iVar11 + 4)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_128 + iVar11 + 8)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_140 + iVar11 + 8)));
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  iVar11 = 0;
  frame_.iStack_188 = 1;
  frame_.iStack_29c = 0;
  iVar14 = 0x308000e;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar14), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * (iVar11 % 3) & 0xffff), (char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * (iVar11 / 3) & 0xffff));
    *(uint32_t *)((int)frame_.auStack_110 + frame_.iStack_29c) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 1), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 1) % 3) & 0xffff),(char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 1) / 3) & 0xffff));
    *(uint32_t *)((int)frame_.auStack_110 + frame_.iStack_29c + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 2), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 2) % 3) & 0xffff),(char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 2) / 3) & 0xffff));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.auStack_110 + frame_.iStack_29c + 8) = (uintptr_t)uVar3;
    iVar14 = iVar14 + 3;
    frame_.iStack_29c = frame_.iStack_29c + 0xc;
    frame_.iStack_188 = frame_.iStack_188 + -1;
  } while (-1 < frame_.iStack_188);
  frame_.iStack_1a4 = 1;
  iVar14 = 0;
  iVar11 = 0x3080014;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar11),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_f8 + iVar14) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 1),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_f8 + iVar14 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 2),(void *)(0),(void *)(0));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.auStack_f8 + iVar14 + 8) = (uintptr_t)uVar3;
    iVar14 = iVar14 + 0xc;
    frame_.iStack_1a4 = frame_.iStack_1a4 + -1;
  } while (-1 < frame_.iStack_1a4);
  frame_.iStack_184 = 1;
  iVar11 = 0;
  do {
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_f8 + iVar11)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_110 + iVar11)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_f8 + iVar11 + 4)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_110 + iVar11 + 4)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_f8 + iVar11 + 8)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_110 + iVar11 + 8)));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_184 = frame_.iStack_184 + -1;
  } while (-1 < frame_.iStack_184);
  frame_.iStack_28c = 0x308001a;
  for (iVar14 = 0; iVar14 < 6; iVar14 += 3) {
    frame_.aiStack_e0[iVar14]     = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_28c),(void *)(0),(void *)(0)));
    frame_.aiStack_e0[iVar14 + 1] = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_28c + 1),(void *)(0),(void *)(0)));
    frame_.aiStack_e0[iVar14 + 2] = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_28c + 2),(void *)(0),(void *)(0)));
    frame_.iStack_28c = frame_.iStack_28c + 3;
  }
  frame_.iStack_1f4 = 1;
  iVar11 = 0;
  do {
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_e0 + iVar11),*(uint32_t *)((int)frame_.auStack_f8 + iVar11));
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_e0 + iVar11 + 4), *(uint32_t *)((int)frame_.auStack_f8 + iVar11 + 4));
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_e0 + iVar11 + 8), *(uint32_t *)((int)frame_.auStack_f8 + iVar11 + 8));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_1f4 = frame_.iStack_1f4 + -1;
  } while (-1 < frame_.iStack_1f4);
  frame_.iStack_290 = 0;
  frame_.iStack_1f0 = 1;
  frame_.iStack_274 = 0;
  frame_.iStack_270 = 0x3080020;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_270), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * (frame_.iStack_290 % 3) & 0xffff),(char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * (frame_.iStack_290 / 3) & 0xffff));
    *(uint32_t *)((int)frame_.auStack_c8 + frame_.iStack_274) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_270 + 1), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((frame_.iStack_290 + 1) % 3) & 0xffff),(char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((frame_.iStack_290 + 1) / 3) & 0xffff));
    *(uint32_t *)((int)frame_.auStack_c8 + frame_.iStack_274 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_270 + 2), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((frame_.iStack_290 + 2) % 3) & 0xffff),(char *)(*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((frame_.iStack_290 + 2) / 3) & 0xffff));
    *(uint32_t *)((int)frame_.auStack_c8 + frame_.iStack_274 + 8) = (uintptr_t)uVar3;
    frame_.iStack_290 = frame_.iStack_290 + 3;
    frame_.iStack_270 = frame_.iStack_270 + 3;
    frame_.iStack_274 = frame_.iStack_274 + 0xc;
    frame_.iStack_1f0 = frame_.iStack_1f0 + -1;
  } while (-1 < frame_.iStack_1f0);
  frame_.iStack_1ec = 1;
  frame_.iStack_298 = 0;
  iVar11 = 0x3080026;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar11),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_b0 + frame_.iStack_298) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 1),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_b0 + frame_.iStack_298 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 2),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_b0 + frame_.iStack_298 + 8) = (uintptr_t)uVar3;
    iVar11 = iVar11 + 3;
    frame_.iStack_298 = frame_.iStack_298 + 0xc;
    frame_.iStack_1ec = frame_.iStack_1ec + -1;
  } while (-1 < frame_.iStack_1ec);
  iVar14 = 1;
  iVar11 = 0;
  do {
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_b0 + iVar11)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_c8 + iVar11)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_b0 + iVar11 + 4)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_c8 + iVar11 + 4)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_b0 + iVar11 + 8)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_c8 + iVar11 + 8)));
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  iVar11 = param_1->field_0x30 + (int)param_1->field_0x48 / 2 + -0x18;
  iVar14 = *(int *)&param_1->field_0x34 + (int)param_1->field_0x4c / 2 + -0x18;
  iVar12 = 0;
  frame_.iStack_1e8 = 1;
  iVar13 = 0;
  frame_.iStack_280 = 0x308002c;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(frame_.iStack_280), (char *)(*(int *)&param_1->field_0x38 * (iVar12 % 3) + iVar11 & 0xffff), (char *)(*(int *)&param_1->field_0x3c * (iVar12 / 3) + iVar14 & 0xffff));
    *(uint32_t *)((int)frame_.auStack_98 + iVar13) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_280 + 1), (char *)(*(int *)&param_1->field_0x38 * ((iVar12 + 1) % 3) + iVar11 & 0xffff), (char *)(*(int *)&param_1->field_0x3c * ((iVar12 + 1) / 3) + iVar14 & 0xffff));
    *(uint32_t *)((int)frame_.auStack_98 + iVar13 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(frame_.iStack_280 + 2), (char *)(*(int *)&param_1->field_0x38 * ((iVar12 + 2) % 3) + iVar11 & 0xffff), (char *)(*(int *)&param_1->field_0x3c * ((iVar12 + 2) / 3) + iVar14 & 0xffff));
    *(uint32_t *)((int)frame_.auStack_98 + iVar13 + 8) = (uintptr_t)uVar3;
    iVar12 = iVar12 + 3;
    frame_.iStack_280 = frame_.iStack_280 + 3;
    iVar13 = iVar13 + 0xc;
    frame_.iStack_1e8 = frame_.iStack_1e8 + -1;
  } while (-1 < frame_.iStack_1e8);
  frame_.iStack_1e4 = 1;
  iVar14 = 0;
  iVar11 = 0x3080032;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar11),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_80 + iVar14) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 1),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_80 + iVar14 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 2),(void *)(0),(void *)(0));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.auStack_80 + iVar14 + 8) = (uintptr_t)uVar3;
    iVar14 = iVar14 + 0xc;
    frame_.iStack_1e4 = frame_.iStack_1e4 + -1;
  } while (-1 < frame_.iStack_1e4);
  frame_.iStack_1e0 = 1;
  iVar11 = 0;
  do {
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_80 + iVar11)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_98 + iVar11)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_80 + iVar11 + 4)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_98 + iVar11 + 4)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_80 + iVar11 + 8)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_98 + iVar11 + 8)));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_1e0 = frame_.iStack_1e0 + -1;
  } while (-1 < frame_.iStack_1e0);
  iVar11 = 0x3080038;
  for (iVar14 = 0; iVar14 < 6; iVar14 += 3) {
    frame_.aiStack_68[iVar14]     = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar11),(void *)(0),(void *)(0)));
    frame_.aiStack_68[iVar14 + 1] = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 1),(void *)(0),(void *)(0)));
    frame_.aiStack_68[iVar14 + 2] = (int)(uintptr_t)(gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar11 + 2),(void *)(0),(void *)(0)));
    iVar11 = iVar11 + 3;
  }
  frame_.iStack_1d8 = 1;
  iVar11 = 0;
  do {
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_68 + iVar11),*(uint32_t *)((int)frame_.auStack_80 + iVar11));
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_68 + iVar11 + 4), *(uint32_t *)((int)frame_.auStack_80 + iVar11 + 4));
    gui_decorator_set_wrapped(*(void **)((int)frame_.aiStack_68 + iVar11 + 8), *(uint32_t *)((int)frame_.auStack_80 + iVar11 + 8));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_1d8 = frame_.iStack_1d8 + -1;
  } while (-1 < frame_.iStack_1d8);
  iVar11 = 0;
  frame_.iStack_1d4 = 1;
  iVar12 = 0;
  iVar14 = 0x308003e;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar14), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * (iVar11 % 3) & 0xffff), (char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * (iVar11 / 3) ) - 0x18U & 0xffff));
    *(uint32_t *)((int)frame_.auStack_50 + iVar12) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 1), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 1) % 3) & 0xffff),(char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 1) / 3)) - 0x18U & 0xffff));
    *(uint32_t *)((int)frame_.auStack_50 + iVar12 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 2), (char *)(param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 2) % 3) & 0xffff),(char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 2) / 3)) - 0x18U & 0xffff));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.auStack_50 + iVar12 + 8) = (uintptr_t)uVar3;
    iVar14 = iVar14 + 3;
    iVar12 = iVar12 + 0xc;
    frame_.iStack_1d4 = frame_.iStack_1d4 + -1;
  } while (-1 < frame_.iStack_1d4);
  iVar12 = 1;
  iVar11 = 0;
  iVar14 = 0x3080044;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar14),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_38 + iVar11) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 1),(void *)(0),(void *)(0));
    *(uint32_t *)((int)frame_.auStack_38 + iVar11 + 4) = (uintptr_t)uVar3;
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar14 + 2),(void *)(0),(void *)(0));
    iVar14 = iVar14 + 3;
    *(uint32_t *)((int)frame_.auStack_38 + iVar11 + 8) = (uintptr_t)uVar3;
    iVar12 = iVar12 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar12);
  frame_.iStack_200 = 1;
  iVar11 = 0;
  do {
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_38 + iVar11)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_50 + iVar11)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_38 + iVar11 + 4)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_50 + iVar11 + 4)));
    gui_spacer_proxy_set_child((GuiSpacerProxy *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_38 + iVar11 + 8)), (void *)(uintptr_t)(*(uint32_t *)((int)frame_.auStack_50 + iVar11 + 8)));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_200 = frame_.iStack_200 + -1;
  } while (-1 < frame_.iStack_200);
  iVar11 = 0;
  frame_.iStack_1d0 = 1;
  iVar14 = 0;
  iVar12 = 0x308004a;
  do {
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)(iVar12), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * (iVar11 % 3)) - 0x10U & 0xffff),(char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * (iVar11 / 3)) - 0x28U & 0xffff));
    *(uint32_t *)((int)frame_.aiStack_20 + iVar14) = (uintptr_t)uVar3;
    imaging_ctx_call_helper_and_set_flag((int *)(uVar3),(uint16_t)(8));
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar12 + 1), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 1) % 3)) - 0x10U & 0xffff), (char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 1) / 3)) - 0x28U & 0xffff));
    *(uint32_t *)((int)frame_.aiStack_20 + iVar14 + 4) = (uintptr_t)uVar3;
    imaging_ctx_call_helper_and_set_flag((int *)(uVar3),(uint16_t)(8));
    uVar3 = gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(char *)(iVar12 + 2), (char *)((param_1->field_0x30 + *(int *)&param_1->field_0x38 * ((iVar11 + 2) % 3)) - 0x10U & 0xffff), (char *)((*(int *)&param_1->field_0x34 + *(int *)&param_1->field_0x3c * ((iVar11 + 2) / 3)) - 0x28U & 0xffff));
    iVar11 = iVar11 + 3;
    *(uint32_t *)((int)frame_.aiStack_20 + iVar14 + 8) = (uintptr_t)uVar3;
    imaging_ctx_call_helper_and_set_flag((int *)(uVar3),(uint16_t)(8));
    iVar12 = iVar12 + 3;
    iVar14 = iVar14 + 0xc;
    frame_.iStack_1d0 = frame_.iStack_1d0 + -1;
  } while (-1 < frame_.iStack_1d0);
  pvVar4 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080050,(void *)0x260,(void *)0x18);
  pvVar5 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080051,(void *)(0),(void *)(0));
  pvVar6 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080052,(void *)(0),(void *)(0));
  pvVar7 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080053,(void *)(0),(void *)(0));
  pvVar9 = (void *)0x1a0;
  pvVar10 = (void *)0x198;
  pvVar8 = (void *)gui_factory_create_component((GuiComponentFactory *)(param_1->field_0x24),(void *)0x3080056,(void *)0x1a0,(void *)0x198);
  gui_container_add_child(pvVar1,pvVar2,pvVar9,pvVar10);
  frame_.iStack_1cc = 1;
  iVar11 = 0;
  do {
    iVar14 = *(int *)((int)frame_.aiStack_20 + iVar11);
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_e0 + iVar11)), (void *)(iVar14));
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_68 + iVar11)), (void *)(iVar14));
    iVar14 = *(int *)((int)frame_.aiStack_20 + iVar11 + 4);
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_e0 + iVar11 + 4)), (void *)(iVar14));
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_68 + iVar11 + 4)), (void *)(iVar14));
    iVar14 = *(int *)((int)frame_.aiStack_20 + iVar11 + 8);
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_e0 + iVar11 + 8)), (void *)(iVar14));
    gui_item_add_sub_item((GuiItem *)(uintptr_t)(*(int *)((int)frame_.aiStack_68 + iVar11 + 8)), (void *)(iVar14));
    iVar11 = iVar11 + 0xc;
    frame_.iStack_1cc = frame_.iStack_1cc + -1;
  } while (-1 < frame_.iStack_1cc);
  frame_.iStack_1fc = 1;
  iVar11 = 0;
  do {
    iVar12 = *(int *)((int)frame_.aiStack_e0 + iVar11);
    iVar14 = *(int *)((int)frame_.aiStack_68 + iVar11);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0x10,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xf,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xd,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xe,pvVar10);
    iVar12 = *(int *)((int)frame_.aiStack_e0 + iVar11 + 4);
    iVar14 = *(int *)((int)frame_.aiStack_68 + iVar11 + 4);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0x10,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xf,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xd,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xe,pvVar10);
    iVar12 = *(int *)((int)frame_.aiStack_e0 + iVar11 + 8);
    iVar14 = *(int *)((int)frame_.aiStack_68 + iVar11 + 8);
    iVar11 = iVar11 + 0xc;
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0x10,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xf,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xd,pvVar10);
    graph_link_nextprev((GuiItem *)(uintptr_t)(iVar12),iVar14,0xe,pvVar10);
    frame_.iStack_1fc = frame_.iStack_1fc + -1;
  } while (-1 < frame_.iStack_1fc);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[0]),frame_.aiStack_e0[3],0xf,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[0]),frame_.aiStack_e0[1],0xd,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[1]),frame_.aiStack_e0[4],0xf,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[1]),frame_.aiStack_e0[2],0xd,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[1]),frame_.aiStack_e0[0],0xe,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[2]),frame_.aiStack_e0[5],0xf,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[2]),frame_.aiStack_e0[3],0xd,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[2]),frame_.aiStack_e0[1],0xe,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[3]),frame_.aiStack_e0[0],0x10,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[3]),frame_.aiStack_e0[4],0xd,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[3]),frame_.aiStack_e0[2],0xe,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[4]),frame_.aiStack_e0[1],0x10,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[4]),frame_.aiStack_e0[5],0xd,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[4]),frame_.aiStack_e0[3],0xe,pvVar10);
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[5]),frame_.aiStack_e0[2],0x10,pvVar10);
  pvVar2 = (void *)0xe;
  graph_link_nextprev((GuiItem *)(uintptr_t)(frame_.aiStack_68[5]),frame_.aiStack_e0[4],0xe,pvVar10);
  iVar14 = 1;
  iVar11 = 0;
  do {
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_128 + iVar11),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_128 + iVar11 + 4),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_128 + iVar11 + 8),pvVar2,pvVar10);
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  iVar14 = 1;
  iVar11 = 0;
  do {
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_e0 + iVar11),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_e0 + iVar11 + 4),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_e0 + iVar11 + 8),pvVar2,pvVar10);
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  frame_.iStack_1f8 = 1;
  iVar11 = 0;
  do {
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_b0 + iVar11),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_b0 + iVar11 + 4),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_b0 + iVar11 + 8),pvVar2,pvVar10);
    iVar11 = iVar11 + 0xc;
    frame_.iStack_1f8 = frame_.iStack_1f8 + -1;
  } while (-1 < frame_.iStack_1f8);
  iVar14 = 1;
  iVar11 = 0;
  do {
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_68 + iVar11),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_68 + iVar11 + 4),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.aiStack_68 + iVar11 + 8),pvVar2,pvVar10);
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  iVar14 = 1;
  iVar11 = 0;
  do {
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_38 + iVar11),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_38 + iVar11 + 4),pvVar2,pvVar10);
    gui_container_add_child(pvVar1,*(void **)((int)frame_.auStack_38 + iVar11 + 8),pvVar2,pvVar10);
    iVar14 = iVar14 + -1;
    iVar11 = iVar11 + 0xc;
  } while (-1 < iVar14);
  gui_container_add_child(pvVar1,pvVar4,pvVar2,pvVar10);
  gui_container_add_child(pvVar1,pvVar5,pvVar2,pvVar10);
  gui_container_add_child(pvVar1,pvVar6,pvVar2,pvVar10);
  gui_container_add_child(pvVar1,pvVar7,pvVar2,pvVar10);
  gui_container_add_child(pvVar1,pvVar8,pvVar2,pvVar10);
  ui_screen_set_event_ctx((UiScreenBase *)(uintptr_t)param_1,pvVar1);
  return;
}