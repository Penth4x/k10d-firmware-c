/* @k10d copy_two_word_blocks_via_helper @ 0x10408a00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 091_settings_menu_ui (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_two_word_blocks_via_helper(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,int param_5)

{
  struct {   /* the stock frame: SP-0x1c .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[8];
    uint32_t auStack_14[3];
    uint8_t _pad_14[8];
  } _frm;
  int iVar1;
  int iVar2;
  uintptr_t sp;
  
  alloc_two_word_pair_1045c3dc(_frm.auStack_14 + 1,0x100,0xc0);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar2) = *(uint32_t *)((int)_frm.auStack_14 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_14 + 1,2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_5) = *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
