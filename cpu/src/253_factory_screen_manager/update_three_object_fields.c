/* @k10d update_three_object_fields @ 0x104e7688
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Updates three sub-object fields within a container by calling virtual slot 2 on each
 *   with prepared data.
 * summary:
 *   The function iterates over three pointers stored at offsets 0x1c, 0x3c, and 0x2c of the
 *   input object. For each, it prepares a local buffer (using alloc_two_word_pair_1045bc2e
 *   and a function at 0x1045bce8), invokes virtual slot 2 of the sub-object with a computed
 *   address and the buffer, and then calls free_heap_block_if_flagged_1045bc54 on the local
 *   buffers. It finally sets a flag at offset 9 of the input object to 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"

void update_three_object_fields(cls_105c136c *param_1,int param_2)

{
  short sVar1;
  int *piVar2;
  void *uVar3;
  uint32_t *puVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int aiStack_2c[3];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
  } frame_;
  piVar2 = (int *)(param_1->field_0x1c);
  sVar1 = *(short *)(piVar2 + 4);
  puVar4 = frame_.auStack_1c + 1;
  uVar3 = (void *)gui_point_new((GuiPoint *)(void *)puVar4, 8, 8);
  gui_point_sub((GuiPoint *)(void *)frame_.auStack_20, (const GuiPoint *)(const void *)param_2, (const GuiPoint *)(const void *)uVar3);
  iVar8 = 8;
  do {
    iVar6 = iVar8 + -4;
    *(uint32_t *)((int)frame_.aiStack_2c + iVar8) = *(uint32_t *)((int)frame_.aiStack_2c + iVar8 + 8);
    iVar8 = iVar6;
  } while (iVar6 != 0);
  piVar5 = frame_.aiStack_2c + 1;
  (*(code *)piVar2[5])((int)&param_1->field_0x10 + (int)sVar1,piVar5);
  gui_point_delete((GuiPoint *)(void *)piVar5, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  iVar6 = param_1->field_0x3c;
  frame_.aiStack_2c[0] = (int)&param_1->field_0x30 + (int)*(short *)(iVar6 + 0x10);
  uVar3 = (void *)gui_point_new((GuiPoint *)(void *)piVar5, 4, 4);
  gui_point_sub((GuiPoint *)(void *)frame_.auStack_20, (const GuiPoint *)(const void *)param_2, (const GuiPoint *)(const void *)uVar3);
  iVar8 = 8;
  do {
    iVar7 = iVar8 + -4;
    *(uint32_t *)((int)frame_.auStack_1c + iVar8) = *(uint32_t *)((int)frame_.aiStack_2c + iVar8 + 8);
    iVar8 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(frame_.aiStack_2c[0],puVar4);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_point_delete((GuiPoint *)(void *)piVar5, 2);
  iVar6 = param_1->field_0x2c;
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar8 = 8;
  do {
    iVar7 = iVar8 + -4;
    *(uint32_t *)((int)frame_.auStack_1c + iVar8) = *(uint32_t *)(iVar7 + param_2);
    iVar8 = iVar7;
  } while (iVar7 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)((uint8_t *)&param_1->field_0x20 + sVar1,puVar4);
  gui_point_delete((GuiPoint *)(void *)puVar4, 2);
  param_1->field_0x9 = 1;
  return;
}
