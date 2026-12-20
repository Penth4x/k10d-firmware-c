/* @k10d update_pair_object_state @ 0x103a5376
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 045_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Retrieves two objects, invokes virtual methods to update their state, and writes
 *   calculated values back to them.
 * summary:
 *   The function calls menu_item_register twice to obtain two object pointers. It invokes
 *   virtual methods (slot 5) on both objects to update internal state, then uses
 *   return_first_word_1045c514 and alloc_two_word_pair_1045bc2e to compute values which are
 *   written back to the objects via virtual methods (slot 2). Finally, it cleans up
 *   temporary stack structures using free_heap_block_if_flagged_1045bc54 and
 *   free_heap_if_flagged_1045c402. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void update_pair_object_state(void *param_1)

{
  struct {   /* the stock frame: SP-0x5c .. SP+0x0, every local at its stock offset */
    int iStack_5c;
    uint8_t auStack_58[4];
    uint32_t auStack_54[9];
    uint8_t auStack_30[8];
    uint8_t auStack_28[8];
    uint32_t auStack_20[2];
    uint32_t auStack_18[2];
    uint8_t auStack_10[8];
    uint8_t _pad_54[8];
  } _frm;
  short sVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint32_t *puVar7;
  int iVar8;
  int iVar9;
  
  iVar3 = (int)param_1 + 8;
  iVar4 = menu_item_register(iVar3,0x2080016);
  iVar5 = menu_item_register(iVar3,0x2080017);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (_frm.auStack_10,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)((int)_frm.auStack_54 + iVar6) = *(uint32_t *)((int)&_frm.auStack_18[1] + iVar6);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (_frm.auStack_10,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)((int)_frm.auStack_54 + iVar6 + 8) = *(uint32_t *)((int)&_frm.auStack_18[1] + iVar6);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  puVar2 = _frm.auStack_54 + 3;
  iVar6 = return_first_word_1045c514(puVar2);
  puVar7 = _frm.auStack_54 + 1;
  iVar8 = return_first_word_1045c514(puVar7);
  alloc_two_word_pair_1045bc2e(_frm.auStack_54 + 5,(0x260 - iVar6) - iVar8,0x198);
  iVar6 = return_first_word_1045c514(puVar2);
  alloc_two_word_pair_1045bc2e(_frm.auStack_54 + 7,0x260 - iVar6,0x198);
  iVar8 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar8 + 0x10);
  iVar6 = 8;
  do {
    iVar9 = iVar6 + -4;
    *(uint32_t *)(_frm.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_frm.auStack_54 + iVar6 + 0x10);
    iVar6 = iVar9;
  } while (iVar9 != 0);
  (((vtbl_entry*)(iVar8))[2].fn)(sVar1 + iVar4,_frm.auStack_58);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_58,2);
  iVar4 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar4 + 0x10);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)(_frm.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_frm.auStack_54 + iVar6 + 0x18);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar5,_frm.auStack_58);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_58,2);
  iVar4 = menu_item_register(iVar3,0x2080019);
  iVar5 = menu_item_register(iVar3,0x208001a);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (_frm.auStack_30,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  _frm.iStack_5c = -0x20;
  (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].fn)
            (_frm.auStack_28,((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[5].adj + iVar5);
  iVar6 = return_first_word_1045c514(puVar2);
  iVar3 = return_first_word_1045c514(puVar7);
  alloc_two_word_pair_1045bc2e(_frm.auStack_20,(0x260 - iVar6) - iVar3,0x198);
  iVar6 = return_first_word_1045c514(puVar2);
  alloc_two_word_pair_1045bc2e(&_frm.auStack_18[0],0x260 - iVar6,0x198);
  iVar3 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar8 = iVar6 + -4;
    *(uint32_t *)(_frm.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_frm.auStack_54 + iVar6 + 0x10);
    iVar6 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(iVar4 + sVar1,_frm.auStack_58);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_58,2);
  iVar3 = *(int *)(iVar5 + 0xc);
  sVar1 = *(short *)(iVar3 + 0x10);
  iVar6 = 8;
  do {
    iVar4 = iVar6 + -4;
    *(uint32_t *)(_frm.auStack_58 + iVar6 + -4) = *(uint32_t *)((int)_frm.auStack_54 + iVar6 + 0x18);
    iVar6 = iVar4;
  } while (iVar4 != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(sVar1 + iVar5,_frm.auStack_58);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_58,2);
  free_heap_block_if_flagged_1045bc54(&_frm.auStack_18[0],2);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_20,2);
  free_heap_if_flagged_1045c402(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x54)) + 0x0) + _frm.iStack_5c,2);
  free_heap_if_flagged_1045c402(_frm.auStack_30,2);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_54 + 7,2);
  free_heap_block_if_flagged_1045bc54(_frm.auStack_54 + 5,2);
  free_heap_if_flagged_1045c402(puVar2,2);
  free_heap_if_flagged_1045c402(puVar7,2);
  return;
}
