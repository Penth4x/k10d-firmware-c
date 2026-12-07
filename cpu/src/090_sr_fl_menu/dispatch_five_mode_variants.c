/* @k10d dispatch_five_mode_variants @ 0x1040512a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Selects one of five code paths based on param_2, each performing a similar sequence of
 *   virtual calls and data copies.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and initializes local
 *   structures. It then branches on param_2 (0-4), where each branch calls a virtual method
 *   with a specific argument (6 or 2), copies 8 bytes of data, and invokes another virtual
 *   method. Finally, it calls cleanup functions on the local structures. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_five_mode_variants(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint32_t *puVar4;
  int iVar5;
  int iVar6;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x48 .. SP-0x34 (0x14 bytes) */
    uint32_t uStack_48;  /* +0x00 */
    uint32_t auStack_44[4];  /* +0x04 */
  } _cfg_48;
  struct {   /* stock frame layout: SP-0x34 .. SP-0x2c (0x8 bytes) */
    uint32_t uStack_34;  /* +0x00 */
    uint8_t local_30[4];  /* +0x04 */
  } _cfg_34;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x24 (0x8 bytes) */
    uint32_t uStack_2c;  /* +0x00 */
    uint8_t local_28[4];  /* +0x04 */
  } _cfg_2c;
  struct {   /* stock frame layout: SP-0x24 .. SP-0x1c (0x8 bytes) */
    uint32_t uStack_24;  /* +0x00 */
    uint8_t local_20[4];  /* +0x04 */
  } _cfg_24;
  struct {   /* stock frame layout: SP-0x1c .. SP-0x14 (0x8 bytes) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t local_18[4];  /* +0x04 */
  } _cfg_1c;
  struct {   /* stock frame layout: SP-0x14 .. SP-0x8 (0xc bytes) */
    uint32_t uStack_14;  /* +0x00 */
    uint8_t local_10[8];  /* +0x04 */
  } _cfg_14;
  
  iVar2 = menu_item_register(param_1,0x3160036);
  iVar3 = menu_item_register(param_1,0x3160037);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar2 + 0xc) + 8) + iVar2,1);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[3].fn)
            (&_cfg_48.uStack_48,iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[3].adj);
  puVar4 = _cfg_48.auStack_44 + 1;
  alloc_two_word_pair_1045bc2e(puVar4,0,0);
  if (param_2 == 0) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,6);
    iVar2 = read_first_word_1045bd4c(&_cfg_48.uStack_48);
    iVar5 = get_second_word_of_struct(&_cfg_48.uStack_48);
    store_two_words_to_memory(puVar4,iVar2 + 0x36,iVar5 + 0x18);
    iVar5 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -4;
      *(uint32_t *)((int)&_cfg_34.uStack_34 + iVar2) = *(uint32_t *)((int)_cfg_48.auStack_44 + iVar2);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,_cfg_34.local_30);
    free_heap_block_if_flagged_1045bc54(_cfg_34.local_30,2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  }
  else if (param_2 == 1) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,6);
    iVar2 = read_first_word_1045bd4c(&_cfg_48.uStack_48);
    iVar5 = get_second_word_of_struct(&_cfg_48.uStack_48);
    store_two_words_to_memory(puVar4,iVar2 + 0x48,iVar5 + 0x18);
    iVar5 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -4;
      *(uint32_t *)((int)&_cfg_2c.uStack_2c + iVar2) = *(uint32_t *)((int)_cfg_48.auStack_44 + iVar2);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,_cfg_2c.local_28);
    free_heap_block_if_flagged_1045bc54(_cfg_2c.local_28,2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  }
  else if (param_2 == 2) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,2);
    iVar2 = read_first_word_1045bd4c(&_cfg_48.uStack_48);
    iVar5 = get_second_word_of_struct(&_cfg_48.uStack_48);
    store_two_words_to_memory(puVar4,iVar2 + 0x5a,iVar5 + 0x18);
    iVar5 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -4;
      *(uint32_t *)((int)&_cfg_24.uStack_24 + iVar2) = *(uint32_t *)((int)_cfg_48.auStack_44 + iVar2);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,_cfg_24.local_20);
    free_heap_block_if_flagged_1045bc54(_cfg_24.local_20,2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  }
  else if (param_2 == 3) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,6);
    iVar2 = read_first_word_1045bd4c(&_cfg_48.uStack_48);
    iVar5 = get_second_word_of_struct(&_cfg_48.uStack_48);
    store_two_words_to_memory(puVar4,iVar2 + 0x6c,iVar5 + 0x18);
    iVar5 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -4;
      *(uint32_t *)((int)&_cfg_1c.uStack_1c + iVar2) = *(uint32_t *)((int)_cfg_48.auStack_44 + iVar2);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,_cfg_1c.local_18);
    free_heap_block_if_flagged_1045bc54(_cfg_1c.local_18,2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  }
  else if (param_2 == 4) {
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[29].adj + iVar3,6);
    iVar2 = read_first_word_1045bd4c(&_cfg_48.uStack_48);
    iVar5 = get_second_word_of_struct(&_cfg_48.uStack_48);
    store_two_words_to_memory(puVar4,iVar2 + 0x7e,iVar5 + 0x18);
    iVar5 = *(int *)(iVar3 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar2 = 8;
    do {
      iVar6 = iVar2 + -4;
      *(uint32_t *)((int)&_cfg_14.uStack_14 + iVar2) = *(uint32_t *)((int)_cfg_48.auStack_44 + iVar2);
      iVar2 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar3,_cfg_14.local_10);
    free_heap_block_if_flagged_1045bc54(_cfg_14.local_10,2);
    (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  }
  free_heap_block_if_flagged_1045bc54(puVar4,2);
  free_heap_block_if_flagged_1045bc54(&_cfg_48.uStack_48,2);
  return;
}
