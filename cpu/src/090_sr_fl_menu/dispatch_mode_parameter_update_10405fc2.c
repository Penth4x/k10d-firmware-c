/* @k10d dispatch_mode_parameter_update_10405fc2 @ 0x10405fc2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Selects one of seven parameter-update paths based on param_2 and invokes a virtual
 *   method to apply the change.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and performs a
 *   virtual call to slot 1 with argument 1. It then switches on param_2 (0-6) to select a
 *   specific virtual method offset (ranging from 0xec to 0x7e) and a corresponding data
 *   offset. Each case copies 8 bytes of data, calls a virtual method to process it, and
 *   invokes free_heap_block_if_flagged_1045bc54. The function cleans up local objects
 *   before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_mode_parameter_update_10405fc2(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x58 .. SP-0x44 (0x14 bytes) */
    uint32_t uStack_58;  /* +0x00 */
    uint32_t auStack_54[4];  /* +0x04 */
  } _cfg_58;
  struct {   /* stock frame layout: SP-0x44 .. SP-0x3c (0x8 bytes) */
    uint32_t uStack_44;  /* +0x00 */
    uint8_t local_40[4];  /* +0x04 */
  } _cfg_44;
  struct {   /* stock frame layout: SP-0x3c .. SP-0x34 (0x8 bytes) */
    uint32_t uStack_3c;  /* +0x00 */
    uint8_t local_38[4];  /* +0x04 */
  } _cfg_3c;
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
  
  iVar3 = menu_item_register(param_1,0x316004e);
  iVar4 = menu_item_register(param_1,0x316004f);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3,1);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (&_cfg_58.uStack_58,iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj);
  puVar2 = _cfg_58.auStack_54 + 1;
  alloc_two_word_pair_1045bc2e(puVar2,0,0);
  switch(param_2) {
  case 0:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x36,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_44.uStack_44 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_44.local_40);
    free_heap_block_if_flagged_1045bc54(_cfg_44.local_40,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 1:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x42,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_3c.uStack_3c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_3c.local_38);
    free_heap_block_if_flagged_1045bc54(_cfg_3c.local_38,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 2:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x4e,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_34.uStack_34 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_34.local_30);
    free_heap_block_if_flagged_1045bc54(_cfg_34.local_30,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 3:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,2);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x5a,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_2c.uStack_2c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_2c.local_28);
    free_heap_block_if_flagged_1045bc54(_cfg_2c.local_28,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 4:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x66,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_24.uStack_24 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_24.local_20);
    free_heap_block_if_flagged_1045bc54(_cfg_24.local_20,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 5:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x72,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_1c.uStack_1c + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_1c.local_18);
    free_heap_block_if_flagged_1045bc54(_cfg_1c.local_18,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  case 6:
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].fn)(((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[29].adj + iVar4,6);
    iVar3 = read_first_word_1045bd4c(&_cfg_58.uStack_58);
    iVar5 = get_second_word_of_struct(&_cfg_58.uStack_58);
    store_two_words_to_memory(puVar2,iVar3 + 0x7e,iVar5 + 0x18);
    iVar5 = *(int *)(iVar4 + 0xc);
    sVar1 = *(short *)(iVar5 + 0x10);
    iVar3 = 8;
    do {
      iVar6 = iVar3 + -4;
      *(uint32_t *)((int)&_cfg_14.uStack_14 + iVar3) = *(uint32_t *)((int)_cfg_58.auStack_54 + iVar3);
      iVar3 = iVar6;
    } while (iVar6 != 0);
    (((vtbl_entry*)(iVar5))[2].fn)(sVar1 + iVar4,_cfg_14.local_10);
    free_heap_block_if_flagged_1045bc54(_cfg_14.local_10,2);
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4,1);
    break;
  default:
  }
  free_heap_block_if_flagged_1045bc54(puVar2,2);
  free_heap_block_if_flagged_1045bc54(&_cfg_58.uStack_58,2);
  return;
}
