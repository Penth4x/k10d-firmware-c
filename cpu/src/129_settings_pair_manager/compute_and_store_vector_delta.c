/* @k10d compute_and_store_vector_delta @ 0x1045bce8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 129_settings_pair_manager (address-natural: after add_two_point_structs 0x1045bc92)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Type propagation algorithm not settling */

void compute_and_store_vector_delta(int param_1,int *param_2,int *param_3)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  int iVar2;
  uintptr_t sp;
  int aiStack_18 [3];
  
  alloc_and_zero_two_words_1045bc0e(aiStack_18 + 1);
  aiStack_18[1] = *param_2 - *param_3;
  aiStack_18[2] = param_2[1] - param_3[1];
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2) = *(uint32_t *)((int)aiStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  free_heap_block_if_flagged_1045bc54(aiStack_18 + 1,2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
