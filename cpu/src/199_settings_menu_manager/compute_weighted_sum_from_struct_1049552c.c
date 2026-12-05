/* @k10d compute_weighted_sum_from_struct_1049552c @ 0x1049552c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int compute_weighted_sum_from_struct_1049552c(int param_1)

{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint32_t *puVar5;
  int iVar6;
  uintptr_t sp;
  
  puVar5 = _frm.auStack_1c + 1;
  alloc_and_zero_two_words_1045c3bc(puVar5);
  iVar1 = *(int *)(*(int *)(param_1 + 0xb0) + 4);
  iVar2 = 8;
  do {
    iVar6 = iVar2 + -4;
    *(uint32_t *)((int)_frm.auStack_1c + iVar2 + 8) = *(uint32_t *)(iVar6 + iVar1 + 0x10);
    iVar2 = iVar6;
  } while (iVar6 != 0);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar2) = *(uint32_t *)((int)_frm.auStack_1c + iVar2 + 8);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)_frm.auStack_1c + iVar2) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_20,2);
  iVar2 = return_first_word_1045c514(puVar5);
  iVar1 = read_struct_field_at_offset_4(puVar5);
  iVar6 = call_single_helper_1045c0f2((uint32_t *)(param_1 + 0x80));
  iVar3 = call_single_helper_with_param_1045c10e(param_1 + 0x80);
  uVar4 = return_first_word_1045c514(puVar5);
  free_heap_if_flagged_1045c402(puVar5,2);
  return ((uint)(iVar2 * iVar1 * 3) >> 1) + iVar6 / 2 + iVar3 * (uVar4 >> 1);
}
