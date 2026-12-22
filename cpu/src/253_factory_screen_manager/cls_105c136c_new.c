/* @k10d cls_105c136c_new @ 0x104e7812
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105c136c; returns param_1)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105c136c (vtable 0x105c136c, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105c136c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_init_241.h"
#include "gui_size.h"
#include "gui_filled_rect.h"
#include "gui_rect_frame.h"
#include "gui_rect.h"
#include "gui_leaf.h"

/* WARNING: Type propagation algorithm not settling */

cls_105b49ec * cls_105c136c_new(cls_105c136c *param_1)

{
  short sVar1;
  cls_105b4bbc **ppcVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  uint32_t *puVar5;
  uint32_t *puVar6;
  cls_105b3cfc *pcVar7;
  cls_105b3d9c *pcVar8;
  int *piVar9;
  uint32_t uVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  /* stock frame offsets 0x34..0x8: contiguous 44-byte region (uVar3 = apcStack_34+7 writes 8B across auStack_18+uStack_14) */
  struct {
    cls_105b4bbc* apcStack_34[5];  /* -0x34 .. -0x20 */
    uint8_t pad_0_[8];             /* -0x20 .. -0x18 */
    uint8_t auStack_18[4];         /* -0x18 .. -0x14 */
    uint32_t uStack_14;            /* -0x14 .. -0x10 */
    uint8_t local_10[8];           /* -0x10 .. -0x08 */
  } frame_;
  
  if ((param_1 != (cls_105c136c *)0x0) || (param_1 = (cls_105c136c *)heap_alloc((void *)0x48), (cls_105b49ec *)param_1 != (cls_105b49ec *)0x0)) {
    gui_leaf_new((GuiLeaf *)(void *)(param_1));
    ((cls_105b49ec *)param_1)->field_0xc = (uintptr_t)(&DAT_105c136c/*ROM*/);
    piVar9 = &((cls_105b49ec *)param_1)->field_0x10;
    cls_105b989c_new((cls_105b989c *)piVar9);
    puVar4 = (uint8_t *)&((cls_105b49ec *)param_1)->field_0x20;
    gui_rect_new((GuiRect *)(void *)(puVar4));
    puVar5 = &((cls_105b49ec *)param_1)->field_0x30;
    gui_rect_new((GuiRect *)(void *)(puVar5));
    puVar6 = &((cls_105b49ec *)param_1)->field_0x40;
    gui_size_new((GuiSize *)(void *)puVar6, 0x1e0, 0x30);
    piVar11 = (int *)((uintptr_t)(((cls_105b49ec *)param_1)->field_0x1c));
    sVar1 = *(short *)(piVar11 + 0x20);
    pcVar7 = (cls_105b3cfc *)heap_alloc((void *)0x30);
    if (pcVar7 == (cls_105b3cfc *)0x0) {
      pcVar7 = (cls_105b3cfc *)0x0;
    }
    else {
      gui_rect_frame_new((GuiRectFrame *)(uintptr_t)(pcVar7));
    }
    (*(code *)piVar11[0x21])((int)piVar9 + (int)sVar1,pcVar7,0);
    iVar12 = *(int *)&((cls_105b49ec *)param_1)->field_0x2c;
    sVar1 = *(short *)(iVar12 + 0x80);
    pcVar8 = (cls_105b3d9c *)heap_alloc((void *)0x2c);
    if (pcVar8 == (cls_105b3d9c *)0x0) {
      pcVar8 = (cls_105b3d9c *)0x0;
    }
    else {
      gui_filled_rect_new((GuiFilledRect *)(uintptr_t)(pcVar8));
    }
    (((vtbl_entry*)(iVar12))[16].fn)(puVar4 + sVar1,pcVar8,0);
    iVar12 = ((cls_105b49ec *)param_1)->field_0x3c;
    sVar1 = *(short *)(iVar12 + 0x80);
    pcVar8 = (cls_105b3d9c *)heap_alloc((void *)0x2c);
    if (pcVar8 == (cls_105b3d9c *)0x0) {
      pcVar8 = (cls_105b3d9c *)0x0;
    }
    else {
      gui_filled_rect_new((GuiFilledRect *)(uintptr_t)(pcVar8));
    }
    (((vtbl_entry*)(iVar12))[16].fn)((int)puVar5 + (int)sVar1,pcVar8,0);
    uVar10 = (uintptr_t)(frame_.apcStack_34 + 5);
    piVar11 = (int *)gui_size_new((GuiSize *)(void *)uVar10, 0x10, 0x10);
    gui_size_add((GuiSize *)(void *)frame_.local_10, (const GuiSize *)(const void *)puVar6, (const GuiSize *)(const void *)piVar11);
    iVar12 = 8;
    do {
      iVar13 = iVar12 + -4;
      *(uint32_t *)(iVar13 + (int)(frame_.apcStack_34 + 3)) = *(uint32_t *)((int)&frame_.uStack_14 + iVar12);
      iVar12 = iVar13;
    } while (iVar13 != 0);
    ppcVar2 = frame_.apcStack_34 + 1;
    frame_.apcStack_34[1] = frame_.apcStack_34[3];
    frame_.apcStack_34[2] = frame_.apcStack_34[4];
    gui_rect_set_size((GuiRect *)(void *)(piVar9), (uint32_t *)ppcVar2);
    gui_size_delete((GuiSize *)(void *)ppcVar2, 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.apcStack_34 + 3), 2);
    gui_size_delete((GuiSize *)(void *)uVar10, 2);
    uVar3 = (uintptr_t)(frame_.apcStack_34 + 7);
    frame_.apcStack_34[0] = (cls_105b4bbc *)puVar5;
    piVar9 = (int *)gui_size_new((GuiSize *)(void *)uVar3, 8, 8);
    gui_size_add((GuiSize *)(void *)(uintptr_t)(frame_.apcStack_34 + 1), (const GuiSize *)(const void *)puVar6, (const GuiSize *)(const void *)piVar9);
    iVar12 = 8;
    do {
      iVar13 = iVar12 + -4;
      *(uint32_t *)((int)frame_.apcStack_34 + iVar12 + 0x10U) =
           *(uint32_t *)((int)frame_.apcStack_34 + iVar12);
      iVar12 = iVar13;
    } while (iVar13 != 0);
    gui_rect_set_size((GuiRect *)(void *)((frame_.apcStack_34[0])),(uint32_t *)(uVar10));
    gui_size_delete((GuiSize *)(void *)uVar10, 2);
    gui_size_delete((GuiSize *)(void *)ppcVar2, 2);
    gui_size_delete((GuiSize *)(void *)uVar3, 2);
    uVar10 = (uintptr_t)((void *)gui_size_new((GuiSize *)(void *)uVar3, 0, 0));
    gui_rect_set_size((GuiRect *)(void *)((puVar4)),(uint32_t *)(uVar10));
    gui_size_delete((GuiSize *)(void *)uVar3, 2);
  }
  return (cls_105b49ec *)param_1;
}
