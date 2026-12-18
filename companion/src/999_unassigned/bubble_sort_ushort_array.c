/* @k10d bubble_sort_ushort_array @ 0x000d2db6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sorts an array of 16-bit unsigned integers in ascending order using bubble sort.
 * summary:
 *   The function iterates through the array pointed to by param_1, which has param_2
 *   elements. It performs a standard bubble sort, comparing adjacent 16-bit values and
 *   swapping them (as 32-bit words) if they are out of order. The loop structure and
 *   comparison logic (local_14[0] < *(ushort *)...) are characteristic of a bubble sort
 *   implementation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void bubble_sort_ushort_array(int param_1,int param_2)

{
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar8;
  uint32_t key_rec[2];   /* 8-byte record: key = high 16 bits of word 0 (big-endian FR30) */
  
  if (1 < param_2) {
    iVar5 = 8;
    iVar2 = 0;
    do {
      key_rec[0] = *(uint32_t *)(param_1 + iVar5);
      key_rec[1] = *(uint32_t *)(param_1 + iVar5 + 4);
      iVar3 = iVar2;
      if ((-1 < iVar2) && (iVar6 = iVar2 * 8, (ushort)(key_rec[0] >> 16) < *(ushort *)(iVar6 + param_1))) {
        iVar4 = (iVar2 + 1) * 8;
        iVar8 = iVar2;
        do {
          *(uint32_t *)(param_1 + iVar4) = *(uint32_t *)(param_1 + iVar6);
          *(uint32_t *)(param_1 + iVar4 + 4) = *(uint32_t *)(param_1 + iVar6 + 4);
          iVar3 = iVar8 + -1;
          iVar6 = iVar6 + -8;
          iVar4 = iVar4 + -8;
        } while ((0 < iVar8) && (iVar8 = iVar3, (ushort)(key_rec[0] >> 16) < *(ushort *)(iVar6 + param_1)));
      }
      *(uint32_t *)(param_1 + (iVar3 + 1) * 8) = key_rec[0];
      *(uint32_t *)(param_1 + (iVar3 + 1) * 8 + 4) = key_rec[1];
      iVar2 = iVar2 + 1;
      iVar5 = iVar5 + 8;
    } while (iVar2 < param_2 + -1);
  }
  return;
}
