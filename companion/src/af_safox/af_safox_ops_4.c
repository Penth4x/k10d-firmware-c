/* af_safox_ops_4.c - Companion SAFOX VIII AF Operations Part 4 (0xd2916..0xd3b68)
 * Consolidated from 29 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d shift_and_accumulate_short_array @ 0x000d2916
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Performs a left-shift and accumulation operation on an array of shorts, counting
 *   elements exceeding a threshold.
 * summary:
 *   The function processes an array of `param_1` shorts pointed to by `param_2`. It
 *   conditionally left-shifts the input data by 1 bit based on the low bit of DAT_0003cd2c,
 *   then accumulates adjacent pairs into the output buffer while counting how many ae_values
 *   exceed the threshold in DAT_0003f252. Finally, it conditionally sets bit 7 of
 *   DAT_0003cb9b if the count meets a condition derived from DAT_0003cd47 and DAT_0003f19c.
 * @end */
void shift_and_accumulate_short_array(int param_1,ushort *param_2)

{
  bool bVar1;
  uint uVar2;
  ushort *puVar3;
  ushort *puVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  ushort *puVar8;
  int iVar9;
  uint16_t uStack_1a[13];   /* stock frame fp-0x1a reaches up to the frame pointer */
  
  iVar7 = 8;
  do {
    iVar9 = iVar7 + -1;
    bVar1 = 0 < iVar7;
    *(uint8_t *)((int)uStack_1a + iVar7 + 1) = ((undefined1 *)0xfb0b3)[iVar7];
    iVar7 = iVar9;
  } while (bVar1 && iVar9 != 0);
  if ((DAT_0003cd2c & 1) == 0) {
    iVar7 = 0;
    do {
      *(short *)(iVar7 + (int)param_2) = *(short *)(iVar7 + (int)(param_2 + -0x6f8)) << 1;
      iVar7 = iVar7 + 2;
      puVar4 = param_2;
      puVar6 = param_2 + -0x6f8;
      puVar8 = param_2 + param_1;
    } while (iVar7 < param_1 * 2);
  }
  else {
    puVar3 = param_2;
    iVar7 = 0;
    do {
      iVar9 = iVar7 + 1;
      puVar4 = puVar3 + 1;
      uStack_1a[iVar7 + 1] = *puVar3;
      puVar3 = puVar4;
      puVar6 = param_2;
      iVar7 = iVar9;
      puVar8 = param_2;
    } while (iVar9 < param_1);
  }
  iVar9 = 0;
  iVar7 = (uint)DAT_0003cd47 + param_1 * -2;
  do {
    if (_DAT_0003f252 <= *puVar6) {
      iVar9 = iVar9 + 1;
    }
    *puVar8 = *puVar6 + puVar6[1];
    puVar6 = puVar6 + 1;
    puVar8 = puVar8 + 1;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  if ((DAT_0003cd2c & 1) == 0) {
    uVar2 = (uint)DAT_0003cd47;
    iVar7 = 0;
    do {
      *(short *)((int)param_2 + iVar7 + (uVar2 - param_1) * 2) =
           *(short *)(iVar7 + (int)puVar6) << 1;
      iVar7 = iVar7 + 2;
    } while (iVar7 < param_1 * 2);
  }
  else {
    iVar7 = (uint)DAT_0003cd47 + param_1 * -2;
    do {
      puVar6 = puVar6 + -1;
      puVar6[param_1] = *puVar6;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    iVar7 = param_1 << 1;
    do {
      puVar4 = puVar4 + -1;
      iVar5 = iVar7 + -2;
      *puVar4 = *(short *)((int)uStack_1a + iVar7) << 1;
      iVar7 = iVar5;
    } while (iVar5 != 0);
  }
  if (((int)((uint)DAT_0003cd47 + param_1 * -2 >> (DAT_0003f19c & 0x1f)) <= iVar9) &&
     ((DAT_0003cd2c & 4) == 0)) {
    DAT_0003cb9b = DAT_0003cb9b | 0x80;
  }
  return;
}

/* @k10d reverse_ushort_array_in_place @ 0x000d2a30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reverses an array of 16-bit elements in memory using a block-copy algorithm.
 * summary:
 *   The function takes a pointer (param_2), a count (param_1), and a stride/offset
 *   (param_3) to reverse the order of param_1 ushort elements. It uses a loop to swap
 *   elements from the start and end of the array, processing 3 elements at a time for
 *   efficiency. The remaining logic involving DAT_0003f19a and bubble_sort_ushort_array
 *   appears to be unrelated or corrupted in the pseudocode, as the primary operation is
 *   clearly an in-place array reversal.
 * @end */
void reverse_ushort_array_in_place(int param_1,int param_2,uint param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ushort *puVar6;
  ushort *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  /* stock frame offsets 0x58..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_58;
    uint8_t pad_0_[4];
    int iStack_50;
    uint8_t pad_1_[4];
    int iStack_48;
    uint8_t pad_2_[4];
    int iStack_40;
    ushort* puStack_3c;
    int iStack_38;
    uint uStack_34;
    int iStack_30;
    int iStack_2c;
    ushort* puStack_28;
    ushort* puStack_24;
  } frame_;
  ushort local_54 [2];
  ushort local_4c;
  ushort local_44;
  puVar7 = (ushort *)(param_2 + param_1 * 2);
  puVar6 = (ushort *)(param_2 + (param_3 & 0xffff) * -2);
  frame_.puStack_24 = puVar6 + 3;
  iVar8 = 0x18;
  do {
    iVar10 = iVar8 + -4;
    bVar2 = 3 < iVar8;
    *(uint32_t *)((int)&frame_.uStack_58 + iVar8) = *(uint32_t *)(iVar8 + 0xfb0b8);
    iVar8 = iVar10;
  } while (bVar2 && iVar10 != 0);
  frame_.puStack_28 = local_54;
  frame_.iStack_30 = 0;
  iVar10 = 0;
  iVar8 = 1;
  frame_.uStack_34 = (uint)DAT_0003f19a;
  if (0 < param_1) {
    iVar4 = 0;
    iVar5 = param_1;
    if (5 < param_1) {
      do {
        iVar9 = param_2 + (param_3 & 0xffff) * -2;
        *(uint16_t *)(iVar4 + param_2) = *(uint16_t *)(iVar4 + iVar9);
        *(uint16_t *)(param_2 + iVar4 + 2) = *(uint16_t *)(iVar9 + iVar4 + 2);
        *(uint16_t *)(param_2 + iVar4 + 4) = *(uint16_t *)(iVar9 + iVar4 + 4);
        iVar4 = iVar4 + 6;
        iVar5 = iVar5 + -3;
      } while (2 < iVar5);
    }
    if (iVar5 != 0) {
      do {
        *(uint16_t *)(iVar4 + param_2) =
             *(uint16_t *)(iVar4 + param_2 + (param_3 & 0xffff) * -2);
        iVar4 = iVar4 + 2;
        iVar5 = iVar5 + -1;
      } while (0 < iVar5);
    }
  }
  local_54[0] = *puVar6;
  local_4c = puVar6[1];
  local_44 = puVar6[2];
  uVar1 = local_54[param_1 * 4];
  iVar5 = (uint)*puVar6 + (uint)puVar6[1] + (uint)puVar6[2] + (uint)uVar1 * -3;
  frame_.puStack_3c = local_54 + param_1 * 4;
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  frame_.iStack_2c = 0;
  if (iVar5 < (int)frame_.uStack_34) {
    bubble_sort_ushort_array((int)local_54,3);
    *puVar7 = *frame_.puStack_3c;
    frame_.iStack_38 = 1;
    if ((DAT_0003f25a & 0x20) != 0) {
      iVar4 = 0;
      iVar5 = 0;
      do {
        if (*(int *)((int)&frame_.iStack_50 + iVar5) == 1) {
          local_54[iVar4 * 4] = *frame_.puStack_3c;
          break;
        }
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 8;
      } while (iVar5 < 0x18);
    }
  }
  else {
    *puVar7 = uVar1;
    frame_.iStack_38 = 0;
  }
  puVar7 = puVar7 + 1;
  iVar5 = 0;
  if (0 < (int)(DAT_0003cd47 - 3)) {
    do {
      iVar8 = iVar8 + 1;
      if (iVar8 == 3) {
        iVar8 = 0;
      }
      if (frame_.iStack_50 == iVar10) {
        frame_.iStack_2c = 0;
      }
      if (frame_.iStack_50 == iVar8) {
        frame_.iStack_30 = 0;
      }
      if (frame_.iStack_48 == iVar10) {
        frame_.iStack_2c = 1;
      }
      if (frame_.iStack_48 == iVar8) {
        frame_.iStack_30 = 1;
      }
      if (frame_.iStack_40 == iVar10) {
        frame_.iStack_2c = 2;
      }
      if (frame_.iStack_40 == iVar8) {
        frame_.iStack_30 = 2;
      }
      local_54[frame_.iStack_2c * 4] = *frame_.puStack_24;
      iVar4 = (uint)local_54[0] + (uint)local_4c + (uint)local_44 +
              (uint)local_54[frame_.iStack_30 * 4] * -3;
      if (iVar4 < 0) {
        iVar4 = -iVar4;
      }
      if (iVar4 < (int)frame_.uStack_34) {
        if (frame_.iStack_38 == 1) {
          recursive_sort_ushort_array((int)frame_.puStack_28,3,frame_.iStack_2c);
        }
        else if (frame_.iStack_38 == 0) {
          bubble_sort_ushort_array((int)frame_.puStack_28,3);
          frame_.iStack_38 = 1;
        }
        *puVar7 = local_54[param_1 * 4];
        if ((DAT_0003f25a & 0x20) != 0) {
          iVar9 = 0;
          iVar4 = 0;
          do {
            if (*(int *)((int)&frame_.iStack_50 + iVar4) == iVar8) {
              local_54[iVar9 * 4] = local_54[param_1 * 4];
              break;
            }
            iVar9 = iVar9 + 1;
            iVar4 = iVar4 + 8;
          } while (iVar4 < 0x18);
        }
      }
      else {
        *puVar7 = local_54[frame_.iStack_30 * 4];
        frame_.iStack_38 = 0;
      }
      puVar7 = puVar7 + 1;
      frame_.puStack_24 = frame_.puStack_24 + 1;
      iVar10 = iVar10 + 1;
      if (iVar10 == 3) {
        iVar10 = 0;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < (int)(DAT_0003cd47 - 3));
  }
  if (0 < param_1) {
    iVar8 = 0;
    if (5 < param_1) {
      do {
        uVar3 = param_3 & 0xffff;
        *(uint16_t *)(iVar8 + (int)puVar7) = *(uint16_t *)((int)puVar7 + iVar8 + uVar3 * -2);
        *(uint16_t *)((int)puVar7 + iVar8 + 2) =
             *(uint16_t *)((int)puVar7 + iVar8 + uVar3 * -2 + 2);
        *(uint16_t *)((int)puVar7 + iVar8 + 4) =
             *(uint16_t *)((int)puVar7 + iVar8 + uVar3 * -2 + 4);
        iVar8 = iVar8 + 6;
        param_1 = param_1 + -3;
      } while (2 < param_1);
    }
    if (param_1 != 0) {
      do {
        *(uint16_t *)(iVar8 + (int)puVar7) =
             *(uint16_t *)((int)puVar7 + iVar8 + (param_3 & 0xffff) * -2);
        iVar8 = iVar8 + 2;
        param_1 = param_1 + -1;
      } while (0 < param_1);
    }
  }
  return;
}

/* @k10d recursive_sort_ushort_array @ 0x000d2d38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Recursively sorts an array of 16-bit integers using a divide-and-conquer comparison
 *   scheme.
 * summary:
 *   The function takes a base pointer (param_1), a count (param_2), and a pivot index
 *   (param_3). It compares 16-bit ae_values at offsets relative to the pivot and recursively
 *   calls bubble_sort_ushort_array on sub-ranges, which is characteristic of a quicksort or
 *   similar sorting algorithm. The specific comparison logic (checking ae_values before and
 *   after the pivot) suggests partitioning steps. No external hardware or specific
 *   subsystem is referenced, only memory operations and recursive calls.
 * @end */
void __attribute__((noipa)) recursive_sort_ushort_array(int param_1,int param_2,int param_3)

{
  ushort uVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  int iVar5;
  
  bVar2 = false;
  bVar3 = false;
  bVar4 = false;
  if ((param_3 == 0) || (param_3 == 2)) {
    if (param_3 == 0) {
      bVar3 = true;
    }
    else if (param_3 == 2) {
      bVar2 = true;
    }
  }
  else {
    iVar5 = param_3 * 8;
    bVar2 = *(ushort *)(iVar5 + param_1) < *(ushort *)(param_1 + iVar5 + -8);
    uVar1 = *(ushort *)(param_1 + iVar5 + 8);
    bVar3 = uVar1 < *(ushort *)(iVar5 + param_1);
    if ((bVar2) && (uVar1 < *(ushort *)(iVar5 + param_1))) {
      bVar4 = true;
    }
  }
  if (!bVar4) {
    if (bVar2) {
      bubble_sort_ushort_array(param_1,param_3 + 1);
    }
    else if (bVar3) {
      bubble_sort_ushort_array(param_1 + param_3 * 8,param_2 - param_3);
    }
  }
  return;
}

/* @k10d bubble_sort_ushort_array @ 0x000d2db6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sorts an array of 16-bit unsigned integers in ascending order using bubble sort.
 * summary:
 *   The function iterates through the array pointed to by param_1, which has param_2
 *   elements. It performs a standard bubble sort, comparing adjacent 16-bit ae_values and
 *   swapping them (as 32-bit words) if they are out of order. The loop structure and
 *   comparison logic (local_14[0] < *(ushort *)...) are characteristic of a bubble sort
 *   implementation.
 * @end */
void __attribute__((noipa)) bubble_sort_ushort_array(int param_1,int param_2)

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

/* @k10d rotate_short_array_in_place @ 0x000d2e3e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Rotates a short array of length DAT_0003cd47 by one position using a circular
 *   difference pass and a reverse copy.
 * summary:
 *   The function takes a pointer to a short array whose length is given by the global
 *   DAT_0003cd47. It first performs a forward pass where each element is replaced by
 *   (element - element[4]) + 0x4000, which is a circular subtraction with wrap-around for a
 *   16-bit value. It then performs a backward pass copying elements to shift the array, and
 *   finally restores the first two original ae_values to complete the rotation. No callees are
 *   invoked.
 * @end */
void rotate_short_array_in_place(short *param_1)

{
  short sVar1;
  short sVar2;
  short *psVar3;
  int iVar4;
  
  sVar1 = *param_1;
  sVar2 = param_1[1];
  iVar4 = IO8(0x3cd47) - 4;
  psVar3 = param_1;
  do {
    *psVar3 = (*psVar3 - psVar3[4]) + 0x4000;
    psVar3 = psVar3 + 1;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  iVar4 = IO8(0x3cd47) - 4;
  do {
    psVar3[1] = psVar3[-1];
    iVar4 = iVar4 + -1;
    psVar3 = psVar3 + -1;
  } while (iVar4 != 0);
  param_1[1] = sVar2;
  *param_1 = sVar1;
  return;
}

/* @k10d copy_two_byte_words_from_offset @ 0x000d2e8e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a variable number of 16-bit words from a source buffer to two destination
 *   buffers.
 * summary:
 *   The function reads a count from the global variable DAT_0003cd47. If the count is non-
 *   zero, it iterates that many times, copying 16-bit ae_values from a source location
 *   (param_1 - 0xdf0) to param_1 and from (param_2 - 0xdf0) to param_2. It effectively
 *   performs a block copy of 2*DAT_0003cd47 bytes from a region offset by -0xdf0 to two
 *   separate destination regions.
 * @end */
void copy_two_byte_words_from_offset(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (IO8(0x3cd47) != 0) {
    iVar1 = 0;
    do {
      *(undefined2 *)(iVar1 + param_1) = *(undefined2 *)(iVar1 + param_1 + -0xdf0);
      *(undefined2 *)(iVar1 + param_2) = *(undefined2 *)(iVar1 + param_2 + -0xdf0);
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar2 < IO8(0x3cd47));
  }
  return;
}

/* @k10d FUN_000d2ecc @ 0x000d2ecc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_write_3cd63(void)

{
  IO8(0x3cd63) = IO8(0x3c108);
  IO8(0x3cd62) = 0x12;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0fe);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == '\b') {
    if (IO8(0x3c109) == '8') {
      IO8(0x3c12b) = '\x03';
    }
    else if (IO8(0x3c109) == '(') {
      IO8(0x3c12b) = '\x04';
    }
  }
  return;
}

/* @k10d update_state_and_call_handler @ 0x000d2f20
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes a small state structure and calls a handler function, then conditionally
 *   increments a status byte.
 * summary:
 *   The function sets DAT_0003cd63 from DAT_0003c136, sets DAT_0003cd62 to 8, and points
 *   _DAT_0003cd68 to DAT_000fb110. It then calls lookup_next_byte_in_table with a pointer
 *   to DAT_0003c12b. If DAT_0003c12b equals 0x0c and _DAT_0003c138 equals 0x69, it sets
 *   DAT_0003c12b to 0x0f. The role of the specific data fields and the handler is not
 *   determinable from the provided context.
 * @end */
void update_state_and_call_handler(void)

{
  IO8(0x3cd63) = (undefined1)IO16(0x3c136);
  IO8(0x3cd62) = 8;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb110);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if ((IO8(0x3c12b) == '\f') && (IO16(0x3c138) == 0x69)) {
    IO8(0x3c12b) = '\x0f';
  }
  return;
}

/* @k10d adjust_char_based_on_state @ 0x000d2f86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Modifies a character variable based on the ae_values of two adjacent state bytes.
 * summary:
 *   The function initializes several global variables, including a pointer to DAT_000fb0d4
 *   and a value of 0x16. It calls lookup_next_byte_in_table to update DAT_0003c12b.
 *   Subsequently, it applies conditional logic to modify DAT_0003c12b if it matches
 *   specific ASCII characters (' ', '&') and DAT_0003c109 matches '8' or 'j'.
 * @end */
void adjust_char_based_on_state(void)

{
  IO8(0x3cd63) = IO8(0x3c108);
  IO8(0x3cd62) = 0x16;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0d4);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == ' ') {
    if (IO8(0x3c109) == '8') {
      IO8(0x3c12b) = '!';
    }
    else if (IO8(0x3c109) == 'j') {
      IO8(0x3c12b) = ')';
    }
  }
  else if ((IO8(0x3c12b) == '&') && (IO8(0x3c109) == 'j')) {
    IO8(0x3c12b) = '*';
  }
  return;
}

/* @k10d remap_key_state_byte @ 0x000d2ff2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Reads a key state byte and rewrites it based on several modifier flag bytes.
 * summary:
 *   The function reads DAT_0003c12b and, depending on its value and the contents of
 *   modifier bytes (DAT_0003c10a-c, DAT_0003c10d-e, DAT_0003c107, DAT_0003c101), overwrites
 *   DAT_0003c12b with a different byte value. It also sets DAT_0003cd62 to 0x14, points
 *   DAT_0003cd68 to DAT_000fb0ea, and calls lookup_next_byte_in_table before the remapping
 *   logic. Finally, it calls set_state_byte_from_flags with a masked value from
 *   DAT_0003c102.
 * @end */
void remap_key_state_byte(void)

{
  IO8(0x3cd63) = IO8(0x3c102) & 0xf8;
  IO8(0x3cd62) = 0x14;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0ea);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == '\x16') {
    if (IO8(0x3c10d) == 'A') {
      IO8(0x3c12b) = '\x13';
    }
    else if (IO8(0x3c10e) == 'c') {
      IO8(0x3c12b) = '\x14';
    }
    else if (IO8(0x3c10c) == '\x02') {
      IO8(0x3c12b) = '2';
    }
  }
  else if (IO8(0x3c12b) == '\x1c') {
    if (IO8(0x3c10c) == '\x03') {
      IO8(0x3c12b) = '/';
    }
    else if (IO8(0x3c101) == 0x94) {
      IO8(0x3c12b) = -1;
    }
  }
  else if (IO8(0x3c12b) == '\x1e') {
    if (IO8(0x3c10c) == '\x01') {
      IO8(0x3c12b) = '\x1f';
    }
    else if ((IO8(0x3c10a) == 'h') || (IO8(0x3c10a) == 'q')) {
      IO8(0x3c12b) = '\x15';
    }
  }
  else if (IO8(0x3c12b) == '\x19') {
    if (IO8(0x3c10a) == 'x') {
      IO8(0x3c12b) = '\x17';
    }
    else if (IO8(0x3c10c) == '\x02') {
      IO8(0x3c12b) = '0';
    }
  }
  else if (IO8(0x3c12b) == '\x18') {
    if (IO8(0x3c10a) == 'x') {
      IO8(0x3c12b) = '-';
    }
    else if (IO8(0x3c10c) == '\x01') {
      IO8(0x3c12b) = -1;
    }
  }
  else if ((IO8(0x3c12b) == '\x1a') && (IO8(0x3c107) == 'A')) {
    IO8(0x3c12b) = '1';
  }
  set_state_byte_from_flags(IO8(0x3cd63));
  return;
}

/* @k10d set_state_byte_from_flags @ 0x000d3116
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a value to DAT_0003c12b based on bits of DAT_0003c107 and param_1.
 * summary:
 *   Checks if bits 4-5 of DAT_0003c107 equal 0x10. If so, it sets DAT_0003c12b to 0x34 if
 *   DAT_0003c101 is -0x28, to 0x35 if param_1 is 0x40, or to 0xff otherwise. No other side
 *   effects are visible.
 * @end */
void set_state_byte_from_flags(int param_1)

{
  if ((IO8(0x3c107) & 0x30) == 0x10) {
    if (IO8(0x3c101) == 0xd8) {
      IO8(0x3c12b) = 0x34;
    }
    else if (param_1 == 0x40) {
      IO8(0x3c12b) = 0x35;
    }
    else {
      IO8(0x3c12b) = 0xff;
    }
  }
  return;
}

/* @k10d dispatch_state_transition_000d314e @ 0x000d314e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Checks a state index and flag bits, then calls one of two handlers based on the current
 *   state value.
 * summary:
 *   Reads a state counter at DAT_0003c12a and validates it is less than 0xc. Copies three
 *   bytes from DAT_0003c104-106 to DAT_0003c115-117 and clears DAT_0003c118. If specific
 *   bits in DAT_0003c107 and DAT_0003f258 are not set, it branches to
 *   update_mode_dependent_globals if the state is 0, otherwise to
 *   branch_on_mode_code_and_value.
 * @end */
void af_safox_write_3c117(void)

{
  if ((IO16(0x3c12a) != 0) && (IO8(0x3c12a) < 0xc)) {
    IO8(0x3c117) = IO8(0x3c106);
    IO8(0x3c116) = IO8(0x3c105);
    IO8(0x3c115) = IO8(0x3c104);
    IO8(0x3c118) = 0;
    if (((IO8(0x3c107) & 0x30) != 0x10) && ((BITS8(0x3f258).b7 == 0))) {
      if (IO8(0x3c12a) == 0) {
        update_mode_dependent_globals();
      }
      else {
        branch_on_mode_code_and_value();
      }
    }
  }
  return;
}

/* @k10d branch_on_mode_code_and_value @ 0x000d31b8
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets global variables based on a mode code and a 16-bit value, calling a helper
 *   function.
 * summary:
 *   The function reads a mode code from DAT_0003c12a and a 16-bit value from
 *   DAT_0003c105/06. It initializes globals DAT_0003cd62, DAT_0003cd63, and _DAT_0003cd68,
 *   then calls lookup_next_byte_in_table. It iterates through a small table to potentially
 *   update these globals, then branches on the mode code to set specific ae_values in
 *   DAT_0003cd62, DAT_0003cd63, _DAT_0003cd68, DAT_0003c117, or DAT_0003c115 based on the
 *   mode code and the 16-bit value.
 * @end */
void branch_on_mode_code_and_value(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = (uint)IO8(0x3c105) * 0x100 + (uint)IO8(0x3c106);
  IO8(0x3cd63) = IO8(0x3c12a);
  IO8(0x3cd62) = 4;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb118);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
  uVar1 = 0;
  do {
    if ((&DAT_000fb27b)[uVar1] == IO8(0x3c12a)) {
      IO8(0x3cd62) = (&DAT_000fb278)[uVar1];
      IO32(0x3cd68) = (uint32_t)((&PTR_DAT_000fb22c)[uVar1]);
      IO8(0x3cd63) = IO8(0x3c106);
      lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
      break;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 3);
  if ((IO8(0x3c12a) == 5) || (IO8(0x3c12a) == 7)) {
    IO8(0x3cd63) = IO8(0x3c106);
    if (IO8(0x3c105) == 5) {
      IO8(0x3cd62) = 0xc;
      IO32(0x3cd68) = (uint32_t)(&DAT_000fb140);
    }
    else {
      IO8(0x3cd62) = 0xe;
      IO32(0x3cd68) = (uint32_t)(&DAT_000fb132);
    }
    lookup_next_byte_in_table((volatile void *)&DAT_0003c116);
  }
  else if (IO8(0x3c12a) == 4) {
    if (iVar2 == 0x4488) {
      IO8(0x3c117) = 0x87;
    }
  }
  else if (IO8(0x3c12a) == 6) {
    if (iVar2 == 0x448a) {
      IO8(0x3c117) = 0x87;
    }
    else if (iVar2 == 0x448c) {
      IO8(0x3c117) = 0x89;
    }
  }
  else if (IO8(0x3c12a) == 9) {
    IO8(0x3c115) = 0x73;
  }
  return;
}

/* @k10d update_mode_dependent_globals @ 0x000d32ca
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a set of global bytes based on a mode code and associated data fields.
 * summary:
 *   The function reads a mode identifier from DAT_0003c12b and uses it to index into lookup
 *   tables to update global variables DAT_0003cd62, DAT_0003cd63, and _DAT_0003cd68. It
 *   then performs a large switch statement on the mode identifier to calculate and write
 *   specific ae_values into a block of global bytes (DAT_0003c115 through DAT_0003c118) using
 *   bitwise operations on other global data fields. It calls lookup_next_byte_in_table with
 *   pointers to these global data structures.
 * @end */
void update_mode_dependent_globals(void)

{
  uint uVar1;
  signed char cVar2;
  
  IO8(0x3cd63) = IO8(0x3c12b);
  IO8(0x3cd62) = 0x16;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb11c);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
  uVar1 = 0;
  do {
    if ((&DAT_000fb28e)[uVar1] == IO8(0x3c12b)) {
      IO8(0x3cd62) = (&DAT_000fb27e)[uVar1];
      IO32(0x3cd68) = (uint32_t)((&PTR_DAT_000fb238)[uVar1]);
      if (IO8(0x3c12b) == 0xf) {
        IO8(0x3cd63) = IO8(0x3c104);
        lookup_next_byte_in_table((volatile void *)&DAT_0003c115);
      }
      else {
        IO8(0x3cd63) = IO8(0x3c106);
        lookup_next_byte_in_table((volatile void *)&DAT_0003c117);
      }
      break;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x10);
  switch(IO8(0x3c12b)) {
  case 0xc:
    if ((IO8(0x3c106) & 0xf) < 3) {
      cVar2 = '\a';
    }
    else if ((IO8(0x3c106) & 0xf) < 8) {
      cVar2 = '\x05';
    }
    else {
      cVar2 = '\x04';
    }
    IO8(0x3c115) = (IO8(0x3c104) & 0xf0) + cVar2;
    break;
  case 0xd:
    if (IO8(0x3c106) == 0x2f) {
      cVar2 = '\x0f';
    }
    else if (IO8(0x3c106) == 0x4f) {
      cVar2 = '\x0e';
    }
    else if (IO8(0x3c106) == 0x6f) {
      cVar2 = '\f';
    }
    else if (IO8(0x3c106) == 0x70) {
      cVar2 = '\v';
    }
    else {
      cVar2 = '\n';
    }
    IO8(0x3c116) = (IO8(0x3c105) & 0xe0) + cVar2;
    break;
  case 0xe:
  case 0x10:
  case 0x12:
  case 0x15:
  case 0x17:
  case 0x1a:
  case 0x1e:
  case 0x20:
  case 0x21:
  case 0x22:
    break;
  case 0xf:
    if ((IO8(0x3c104) == 0x65) && (IO8(0x3c106) == 0xee)) {
      IO8(0x3c115) = 'h';
    }
    break;
  case 0x11:
    IO8(0x3c115) = '`';
    break;
  case 0x13:
  case 0x1b:
    IO8(0x3c115) = (IO8(0x3c104) & 0xf) + 0x60;
    break;
  case 0x14:
    IO8(0x3c115) = 'e';
    break;
  case 0x16:
    IO8(0x3c115) = 's';
    IO8(0x3c117) = (IO8(0x3c106) & 0xe0) + 0x10;
    break;
  case 0x18:
    if (IO8(0x3c105) == 0xb) {
      IO8(0x3c117) = '\x12';
    }
    break;
  case 0x19:
    if (IO8(0x3c103) == 'I') {
      IO8(0x3c117) = '\r';
    }
    if (IO8(0x3c103) == 0x85) {
      IO8(0x3c117) = '\t';
    }
    break;
  case 0x1c:
    IO8(0x3c115) = 'c';
    if (IO8(0x3c10a) == '8') {
      IO8(0x3c117) = -0x6f;
    }
    break;
  case 0x1d:
  case 0x23:
  case 0x24:
    IO8(0x3c115) = 's';
    break;
  case 0x1f:
    IO8(0x3c115) = (IO8(0x3c104) & 0xf) + 0x50;
    break;
  default:
  }
  if (IO8(0x3c12b) == 0x33) {
    IO8(0x3c115) = -0x6e;
    IO8(0x3c116) = '\x03';
    IO8(0x3c118) = 0xc0;
    if (IO8(0x3c104) == 0x82) {
      IO8(0x3c117) = '\x12';
    }
    else {
      IO8(0x3c117) = '\x13';
    }
  }
  return;
}

/* @k10d lookup_next_byte_in_table @ 0x000d34c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Scans a byte table for a specific value and returns the following byte if found.
 * summary:
 *   Iterates through a table defined by DAT_0003cd68 with length DAT_0003cd62 in steps of
 *   2. It compares each byte at the current offset against DAT_0003cd63. If a match is
 *   found, it writes the byte at the next offset (current + 1) to the memory location
 *   pointed to by param_1 and returns. If no match is found, it returns without modifying
 *   param_1.
 * @end */
void __attribute__((noinline)) lookup_next_byte_in_table(volatile uint8_t *param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (IO8(0x3cd62) != 0) {
    do {
      if (*(signed char *)(uVar1 + IO32(0x3cd68)) == IO8(0x3cd63)) {
        *param_1 = *(undefined1 *)(IO32(0x3cd68) + uVar1 + 1);
        return;
      }
      uVar1 = uVar1 + 2 & 0xff;
    } while (uVar1 < IO8(0x3cd62));
  }
  return;
}

/* @k10d dispatch_on_state_flags_000d34fe @ 0x000d34fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects and calls one of four handler functions based on bit flags in two global bytes.
 * summary:
 *   Reads DAT_0003c127 and DAT_0003c128 to determine a state. If bit 5 of DAT_0003c127 is
 *   clear and bit 3 is set, it branches on the value of DAT_0003c100 (0x18 or 0x28) to call
 *   adjust_char_based_on_state or remap_key_state_byte. If bit 5 of DAT_0003c127 is set, it
 *   branches on bit 7 of DAT_0003c128 to call FUN_000d2ecc or
 *   update_state_and_call_handler. No other side effects are visible.
 * @end */
void af_safox_write_3c100(void)

{
  if ((BITS8(0x3c127).b5 == 0)) {
    if ((IO8(0x3c127) & 8) != 0) {
      if (IO8(0x3c100) == '\x18') {
        adjust_char_based_on_state();
      }
      else if (IO8(0x3c100) == '(') {
        remap_key_state_byte();
      }
    }
  }
  else if ((BITS8(0x3c128).b7 == 0)) {
    af_safox_write_3cd63();
  }
  else {
    update_state_and_call_handler();
  }
  return;
}

/* @k10d update_state_flags_and_values @ 0x000d353a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a set of global state variables and flags based on the return value of a helper
 *   function.
 * summary:
 *   The function reads a global value, calls sum_absolute_diffs_of_two_arrays three times
 *   with offsets -1, 0, and +1 to populate adjacent globals. It sets bit 2 of DAT_0003cbd4.
 *   It then calls update_state_flag_and_dispatch_000d38e4 and branches on the result: if 2,
 *   it copies ae_values and calls iterate_and_store_values; if 3, it clears bit 7 of
 *   DAT_0003cb80 and sets bit 0 of DAT_0003cbd4; otherwise, it conditionally sets or clears
 *   bit 7 of DAT_0003cb80 based on bit 5 of DAT_0003cbd4, calling copy_cd30_block_to_ccb0
 *   in one case.
 * @end */
void update_state_flags_and_values(void)

{
  int iVar1;
  
  iVar1 = (int)IO8(0x3cc94);
  IO16(0x3ccb8) = sum_absolute_diffs_of_two_arrays((int)IO8(0x3cc94));
  IO16(0x3ccb6) = sum_absolute_diffs_of_two_arrays(iVar1 + -1);
  IO16(0x3ccba) = sum_absolute_diffs_of_two_arrays(iVar1 + 1);
  IO8(0x3cbd4) = IO8(0x3cbd4) | 4;
  iVar1 = af_safox_write_3cb80_1(iVar1);
  if (iVar1 == 2) {
    IO16(0x3ccb2) = IO16(0x3ccb8);
    IO16(0x3ccb4) = IO16(0x3ccb6);
    iVar1 = iterate_and_store_values((volatile void *)&DAT_0003ccb0);
  }
  if (iVar1 == 3) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0x7f;
    IO8(0x3cbd4) = IO8(0x3cbd4) | 1;
  }
  else if ((IO8(0x3cbd4) & 0x20) == 0) {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x80;
  }
  else {
    copy_cd30_block_to_ccb0();
    IO8(0x3cb80) = IO8(0x3cb80) & 0x7f;
  }
  return;
}

/* @k10d initialize_state_flags_and_buffers @ 0x000d35aa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets specific bits in a status word, initializes adjacent data fields, and calls helper
 *   functions to populate buffer pointers.
 * summary:
 *   The function modifies the global variable DAT_0003cbd4 by setting bits 1 and 2. It
 *   initializes DAT_0003cc94 and DAT_0003cc93, and calls sum_absolute_diffs_of_two_arrays
 *   three times with arguments 0, -1, and 1 to store results in DAT_0003ccb8, DAT_0003ccb6,
 *   and DAT_0003ccba. It then calls af_safox_write_3cb80_1(0) and branches
 *   based on the return value (2 or 3) to further modify DAT_0003cb80 and DAT_0003cbd4,
 *   potentially copying data via iterate_and_store_values.
 * @end */
void initialize_state_flags_and_buffers(void)

{
  int iVar1;
  
  BITS8(0x3cbd4).b1 = 1;
  IO8(0x3cc94) = 0;
  IO8(0x3cc93) = 4;
  IO16(0x3ccb8) = sum_absolute_diffs_of_two_arrays(0);
  IO16(0x3ccb6) = sum_absolute_diffs_of_two_arrays(0xffffffff);
  IO16(0x3ccba) = sum_absolute_diffs_of_two_arrays(1);
  IO8(0x3cbd4) = IO8(0x3cbd4) | 4;
  iVar1 = af_safox_write_3cb80_1(0);
  if (iVar1 == 2) {
    IO16(0x3ccb2) = IO16(0x3ccb8);
    IO16(0x3ccb4) = IO16(0x3ccb6);
    iVar1 = iterate_and_store_values((volatile void *)&DAT_0003ccb0);
  }
  if (iVar1 == 3) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0x7f;
    IO8(0x3cbd4) = IO8(0x3cbd4) | 0x82;
  }
  else {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x80;
    IO8(0x3cbd4) = IO8(0x3cbd4) & 0xfd;
  }
  return;
}

/* @k10d fill_two_entry_blocks @ 0x000d361a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes two 4-word blocks into param_1 using ae_values from
 *   sum_absolute_diffs_of_two_arrays and iterate_and_store_values.
 * summary:
 *   Clears bit 1 of DAT_0003cbd4 and resets DAT_0003cc94. Populates the first block at
 *   param_1 with three calls to sum_absolute_diffs_of_two_arrays (args 0, 1, -1) and one
 *   call to iterate_and_store_values. Sets bit 1 of DAT_0003cbd4, then populates a second
 *   block at an offset determined by DAT_0003cc93 (which is then set to 4) using the same
 *   sequence of calls. Clears bit 1 of DAT_0003cbd4 before returning.
 * @end */
void fill_two_entry_blocks(uint16_t *param_1)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  
  BITS8(0x3cbd4).b1 = 0;
  IO8(0x3cc94) = 0;
  uVar1 = sum_absolute_diffs_of_two_arrays(0);
  *param_1 = uVar1;
  uVar1 = sum_absolute_diffs_of_two_arrays(1);
  param_1[1] = uVar1;
  uVar1 = sum_absolute_diffs_of_two_arrays(0xffffffff);
  param_1[2] = uVar1;
  iterate_and_store_values(param_1 + 3);
  IO8(0x3cbd4) = IO8(0x3cbd4) | 2;
  puVar2 = param_1 + 3 + (IO8(0x3cc93) - 1) * 2;
  IO8(0x3cc93) = 4;
  uVar1 = sum_absolute_diffs_of_two_arrays(0);
  *puVar2 = uVar1;
  uVar1 = sum_absolute_diffs_of_two_arrays(1);
  puVar2[1] = uVar1;
  uVar1 = sum_absolute_diffs_of_two_arrays(0xffffffff);
  puVar2[2] = uVar1;
  iterate_and_store_values(puVar2 + 3);
  BITS8(0x3cbd4).b1 = 0;
  return;
}

/* @k10d iterate_and_store_values @ 0x000d3696
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Iterates through a range of indices, calling helper functions and storing results into
 *   the output buffer.
 * summary:
 *   The function loops from 1 up to the value in DAT_0003cc93. In each iteration, it calls
 *   sum_absolute_diffs_of_two_arrays with an adjusted index. If a specific bit in
 *   DAT_0003cbef is clear, it calls push_value_to_tail_of_list and
 *   update_state_flag_and_dispatch_000d38e4; if update_state_flag_and_dispatch_000d38e4
 *   returns 3, the loop terminates. Otherwise, it stores the result of
 *   sum_absolute_diffs_of_two_arrays into the memory pointed to by param_1 and increments
 *   the pointer. The function returns the last value from
 *   update_state_flag_and_dispatch_000d38e4 or the loop counter.
 * @end */
int __attribute__((noipa)) iterate_and_store_values(volatile uint16_t *param_1)

{
  uint uVar1;
  undefined2 uVar2;
  uint uVar3;
  int iVar4;
  int iStack_20;
  int iStack_1c;
  
  uVar3 = 1;
  iVar4 = 2;
  do {
    iStack_20 = (int)IO8(0x3cc94) + uVar3;
    BITS8(0x3cbd4).b2 = 1;
    uVar1 = uVar3;
    do {
      if ((int)uVar1 < 0) {
        BITS8(0x3cbd4).b2 = 0;
        iStack_1c = iStack_20 + -1;
      }
      else {
        iStack_1c = iStack_20 + 1;
      }
      uVar2 = sum_absolute_diffs_of_two_arrays(iStack_1c);
      if ((BITS8(0x3cbef).b7 == 0)) {
        push_value_to_tail_of_list(param_1, __frv_reg_unset(5));
        iVar4 = af_safox_write_3cb80_1(iStack_20);
        if (iVar4 == 3) {
          uVar3 = (uint)IO8(0x3cc93);
          break;
        }
      }
      else {
        *param_1 = uVar2;
        param_1 = param_1 + 1;
      }
      uVar1 = -uVar3;
      iStack_20 = (int)IO8(0x3cc94) - uVar3;
    } while ((IO8(0x3cbd4) & 4) != 0);
    uVar3 = uVar3 + 1;
    if ((int)(uint)IO8(0x3cc93) <= (int)uVar3) {
      return iVar4;
    }
  } while( true );
}

/* @k10d sum_absolute_diffs_of_two_arrays @ 0x000d3720
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the sum of absolute differences between two 16-bit arrays, clamped to 0xffff.
 * summary:
 *   The function iterates over a range of 16-bit ae_values from two base pointers
 *   (_DAT_0003cc88 and _DAT_0003cc8c), accumulating the absolute difference of each pair.
 *   The iteration count and pointer offsets are determined by param_1 and global state
 *   flags (DAT_0003cbd4, DAT_0003cd47, DAT_0003cc92). The final sum is clamped to a maximum
 *   of 0xffff and returned.
 * @end */
uint __attribute__((noipa)) sum_absolute_diffs_of_two_arrays(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  ushort *puVar5;
  ushort *puVar6;
  
  uVar1 = 0;
  if ((BITS8(0x3cbd4).b1 == 0)) {
    if (param_1 < 0) {
      iVar3 = 0;
      uVar2 = (uint)IO8(0x3cd47) + param_1;
    }
    else {
      uVar2 = (uint)IO8(0x3cd47);
      iVar3 = param_1;
    }
    uVar4 = iVar3 + 4;
    uVar2 = uVar2 - 4;
    puVar5 = (ushort *)(IO32(0x3cc8c) + uVar4 * 2);
    puVar6 = (ushort *)(IO32(0x3cc88) + uVar4 * 2 + param_1 * -2);
  }
  else {
    uVar4 = (uint)IO8(0x3cc92);
    uVar2 = IO8(0x3cc92) + 10;
    puVar6 = (ushort *)(IO32(0x3cc88) + (uint)IO8(0x3cc92) * 2);
    puVar5 = (ushort *)(IO32(0x3cc8c) + (uint)IO8(0x3cc92) * 2 + param_1 * 2);
  }
  do {
    iVar3 = (uint)*puVar6 - (uint)*puVar5;
    if (iVar3 < 0) {
      iVar3 = -iVar3;
    }
    uVar1 = uVar1 + iVar3;
    uVar4 = uVar4 + 1;
    puVar5 = puVar5 + 1;
    puVar6 = puVar6 + 1;
  } while (uVar4 != uVar2);
  if (0xffff < uVar1) {
    uVar1 = 0xffff;
  }
  return uVar1 & 0xffff;
}

/* @k10d push_value_to_tail_of_list @ 0x000d37aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Appends a value to the end of a two-element linked list or queue structure.
 * summary:
 *   The function checks bit 2 of DAT_0003cbd4; if set, it uses DAT_0003ccb6 as the base
 *   pointer, otherwise it uses param_1. It then shifts the first two elements of the
 *   structure down by one position and writes param_2 into the third slot, effectively
 *   appending to a small fixed-size queue or list. No callees are invoked.
 * @end */
void __attribute__((noipa)) push_value_to_tail_of_list(volatile uint16_t *param_1,uint16_t param_2)

{
  if ((BITS8(0x3cbd4).b2 != 0)) {
    param_1 = (volatile undefined2 *)&DAT_0003ccb6;
  }
  *param_1 = param_1[1];
  param_1[1] = param_1[2];
  param_1[2] = param_2;
  return;
}

/* @k10d update_status_word_and_payload @ 0x000d37ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bit 5 of a status byte and copies a 10-byte payload to a destination buffer based
 *   on bit 2 of the original status.
 * summary:
 *   The function reads DAT_0003cbd4, sets bit 5 (0x20), and writes the result back. It
 *   checks bit 2 (0x04) of the original value to select between two 3-byte sources
 *   (DAT_0003ccb0 or DAT_0003ccb6) for the destination at DAT_0003cd34. It also updates
 *   DAT_0003cbd3 (clearing or setting bit 6) and copies several other global variables to
 *   the DAT_0003cd30 block. No callees are invoked.
 * @end */
void update_status_word_and_payload(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3cbd4);
  BITS8(0x3cbd4).b5 = 1;
  if ((bVar1 & 4) == 0) {
    IO16(0x3cd34) = IO16(0x3ccb0);
    IO16(0x3cd36) = IO16(0x3ccb2);
    IO16(0x3cd38) = IO16(0x3ccb4);
    BITS8(0x3cbd3).b6 = 0;
  }
  else {
    IO16(0x3cd34) = IO16(0x3ccb6);
    IO16(0x3cd36) = IO16(0x3ccb8);
    IO16(0x3cd38) = IO16(0x3ccba);
    BITS8(0x3cbd3).b6 = 1;
  }
  IO8(0x3cd30) = IO8(0x3cc95);
  IO8(0x3cd31) = IO8(0x3cb80);
  IO8(0x3cd32) = IO8(0x3cbd4);
  IO16(0x3cd3a) = IO16(0x3ccd0);
  IO16(0x3cd3c) = IO16(0x3ccd2);
  IO16(0x3cd3e) = IO16(0x3ccd4);
  return;
}

/* @k10d copy_cd30_block_to_ccb0 @ 0x000d3858
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a 10-byte block from DAT_0003cd30 to either DAT_0003ccb0 or DAT_0003ccb6 based
 *   on bit 6 of DAT_0003cbd3.
 * summary:
 *   The function reads a 10-byte source block starting at DAT_0003cd30. It checks bit 6
 *   (0x40) of the flag word DAT_0003cbd3 to select one of two destination offsets
 *   (DAT_0003ccb0 or DAT_0003ccb6) for the first three bytes. The remaining seven bytes are
 *   always copied to fixed locations starting at DAT_0003cc95. No external calls are made.
 * @end */
void __attribute__((noipa)) copy_cd30_block_to_ccb0(void)

{
  if ((BITS8(0x3cbd3).b6 == 0)) {
    IO16(0x3ccb0) = IO16(0x3cd34);
    IO16(0x3ccb2) = IO16(0x3cd36);
    IO16(0x3ccb4) = IO16(0x3cd38);
  }
  else {
    IO16(0x3ccb6) = IO16(0x3cd34);
    IO16(0x3ccb8) = IO16(0x3cd36);
    IO16(0x3ccba) = IO16(0x3cd38);
  }
  IO8(0x3cc95) = IO8(0x3cd30);
  IO8(0x3cb80) = IO8(0x3cd31);
  IO8(0x3cbd4) = IO8(0x3cd32);
  IO16(0x3ccd0) = IO16(0x3cd3a);
  IO16(0x3ccd2) = IO16(0x3cd3c);
  IO16(0x3ccd4) = IO16(0x3cd3e);
  return;
}

/* @k10d update_state_flag_and_dispatch_000d38e4 @ 0x000d38e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a status flag based on three 16-bit ae_values and conditionally calls subroutines.
 * summary:
 *   The function reads three unsigned short ae_values from global memory, selecting between
 *   two sets based on bit 2 of DAT_0003cbd4. It sets or clears bit 7 of DAT_0003cb80
 *   depending on whether the first value is strictly less than the other two. If bit 7 is
 *   cleared, it calls accumulate_pairwise_differences and
 *   update_status_flags_from_counters, then conditionally stores param_1 to DAT_0003cc95
 *   and calls update_status_word_and_payload or sets the return value to 3. Returns 2 or 3.
 * @end */
uint32_t __attribute__((noipa)) af_safox_write_3cb80_1(uint32_t param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar4;
  undefined4 uVar5;
  ushort uVar3;
  
  uVar5 = 2;
  bVar1 = IO8(0x3cb80) | 0x80;
  uVar2 = IO16(0x3ccb2);
  uVar4 = IO16(0x3ccb0);
  uVar3 = IO16(0x3ccb4);
  if ((BITS8(0x3cbd4).b2 != 0)) {
    uVar2 = IO16(0x3ccb8);
    uVar4 = IO16(0x3ccba);
    uVar3 = IO16(0x3ccb6);
  }
  if (((uVar2 <= uVar3) && (uVar2 <= uVar4)) && ((uVar2 != uVar3 || (uVar2 != uVar4)))) {
    bVar1 = IO8(0x3cb80) & 0x7f;
  }
  IO8(0x3cb80) = bVar1;
  if ((BITS8(0x3cb80).b7 == 0)) {
    accumulate_pairwise_differences(param_1);
    update_status_flags_from_counters();
    if (((IO8(0x3cb80) & 2) == 0) || ((IO8(0x3cb80) & 0x40) != 0)) {
      if (((IO8(0x3cbd4) & 2) == 0) &&
         (((IO8(0x3cb80) & 0x40) == 0 && ((IO8(0x3cbd4) & 0x20) == 0)))) {
        IO8(0x3cc95) = (signed char)param_1;
        update_status_word_and_payload();
      }
    }
    else {
      uVar5 = 3;
      IO8(0x3cc95) = (signed char)param_1;
    }
  }
  return uVar5;
}

/* @k10d accumulate_pairwise_differences @ 0x000d3964
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the sum of absolute differences between consecutive 16-bit ae_values in two
 *   arrays and stores the clamped results.
 * summary:
 *   The function iterates through two arrays of 16-bit integers, calculating the sum of
 *   absolute differences between adjacent elements for each. It uses a global flag
 *   (DAT_0003cbd4) and several other globals to determine the array bases, lengths, and
 *   offsets. The final sums are clamped to 0xffff and written to DAT_0003ccd0 and
 *   DAT_0003ccd2.
 * @end */
void accumulate_pairwise_differences(int param_1)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  ushort *puVar7;
  ushort *puVar8;
  uint uVar9;
  
  uVar3 = 0;
  uVar2 = 0;
  if ((BITS8(0x3cbd4).b1 == 0)) {
    if (param_1 < 0) {
      iVar6 = 0;
      iVar4 = (IO8(0x3cd47) - 1) + param_1;
    }
    else {
      iVar4 = IO8(0x3cd47) - 1;
      iVar6 = param_1;
    }
    uVar9 = iVar6 + 4;
    uVar5 = iVar4 - 4;
    puVar8 = (ushort *)(IO32(0x3cc88) + uVar9 * 2 + param_1 * -2);
    puVar7 = (ushort *)(IO32(0x3cc8c) + uVar9 * 2);
  }
  else {
    uVar9 = (uint)IO8(0x3cc92);
    uVar5 = IO8(0x3cc92) + 9;
    puVar8 = (ushort *)(IO32(0x3cc88) + (uint)IO8(0x3cc92) * 2);
    puVar7 = (ushort *)(IO32(0x3cc8c) + (uint)IO8(0x3cc92) * 2 + param_1 * 2);
  }
  do {
    uVar1 = *puVar8;
    puVar8 = puVar8 + 1;
    iVar6 = (uint)uVar1 - (uint)*puVar8;
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    uVar3 = uVar3 + iVar6;
    uVar1 = *puVar7;
    puVar7 = puVar7 + 1;
    iVar6 = (uint)uVar1 - (uint)*puVar7;
    if (iVar6 < 0) {
      iVar6 = -iVar6;
    }
    uVar2 = uVar2 + iVar6;
    uVar9 = uVar9 + 1;
  } while (uVar9 != uVar5);
  if (0xffff < uVar3) {
    uVar3 = 0xffff;
  }
  if (0xffff < uVar2) {
    uVar2 = 0xffff;
  }
  IO16(0x3ccd0) = (short)uVar3;
  IO16(0x3ccd2) = (short)uVar2;
  return;
}

/* @k10d update_status_flags_from_counters @ 0x000d3a1c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads counter ae_values and updates a status byte based on threshold comparisons.
 * summary:
 *   The function selects one of two sets of 32-bit ae_values based on bit 2 of DAT_0003cbd4.
 *   It calls compute_clamped_offset_000d3adc with the middle 16 bits of the selected value.
 *   It then compares the result against DAT_0003ccd4 (which is updated in-place) to set or
 *   clear bits 1, 3, and 6 of DAT_0003cb80. Finally, it performs a second comparison
 *   involving the high and low 16 bits of the selected value to potentially set bit 6 of
 *   DAT_0003cb80.
 * @end */
void update_status_flags_from_counters(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  undefined2 uStack_1a;
  
  if ((BITS8(0x3cbd4).b2 == 0)) {
    uStack_1a = IO16(0x3ccb4);
    uVar2 = IO16(0x3ccb2);
    uVar3 = IO16(0x3ccb0);
  }
  else {
    uStack_1a = IO16(0x3ccb6);
    uVar2 = IO16(0x3ccb8);
    uVar3 = IO16(0x3ccba);
  }
  uVar5 = (uint)uVar2;
  IO16(0x3ccd4) = (ushort)((uint)IO16(0x3ccd0) + (uint)IO16(0x3ccd2) >> 1);
  uVar4 = af_safox_write_3cb80_2(uVar5);
  if ((uint)IO16(0x3ccd4) < uVar4 << 1) {
    if (IO16(0x3ccd4) < uVar4) {
      bVar1 = IO8(0x3cb80) & 0xfd | 0x40;
      if (((((BITS8(0x3f259).b2 != 0)) && ((BITS8(0x3cbd4).b1 == 0))) && ((BITS8(0x3ce01).b5 == 0)))
         && (((IO8(0x3cb80) & 8) != 0 && (uVar4 >> 1 <= (uint)IO16(0x3ccd4))))) {
        BITS8(0x3cbd4).b6 = 1;
        bVar1 = IO8(0x3cb80) & 0xbd;
      }
    }
    else {
      bVar1 = IO8(0x3cb80) & 0xbd;
    }
  }
  else {
    bVar1 = IO8(0x3cb80) & 0xbf | 2;
  }
  IO8(0x3cb80) = bVar1;
  if (((IO8(0x3cb80) & 2) != 0) || ((IO8(0x3cb80) & 8) == 0)) {
    if ((uint)uVar3 < (uint)uStack_1a) {
      uVar5 = uStack_1a - uVar5;
    }
    else {
      uVar5 = uVar3 - uVar5;
    }
    if (uVar5 < IO16(0x3ccd4) >> 2) {
      IO8(0x3cb80) = IO8(0x3cb80) | 0x40;
    }
  }
  return;
}

/* @k10d compute_clamped_offset_000d3adc @ 0x000d3adc
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * purpose:
 *   Computes a clamped 16-bit value by adjusting param_1 with several conditional offsets
 *   and clamping the result to [0, 0xffff].
 * summary:
 *   The function reads multiple global state bytes and words (DAT_0003cbb7, DAT_0003cd43,
 *   DAT_0003cb80, DAT_0003ce01, DAT_0003cf0e, DAT_0003cc6f, DAT_0003cbef) to build an
 *   adjustment value. It conditionally halves or clears bit 3 of DAT_0003cd43, toggles bit
 *   3 of DAT_0003cb80, and adds DAT_0003f474 if bit 5 of DAT_0003ce01 is set. It subtracts
 *   this adjustment from param_1, clamps to non-negative, then applies a further +/-
 *   adjustment (DAT_0003f426/DAT_0003f427) gated by DAT_0003cf0e and DAT_0003cbef, finally
 *   clamping to 0xffff. No callees are invoked; all logic is local arithmetic on globals
 *   and the input parameter.
 * @end */
uint af_safox_write_3cb80_2(int param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  
  uVar3 = (uint)IO16(0x3cd4a);
  if ((BITS8(0x3cbb7).b6 != 0)) {
    uVar3 = uVar3 - (IO16(0x3cd4a) >> 2);
  }
  bVar1 = IO8(0x3cd43);
  bVar2 = IO8(0x3cb80) | 8;
  if (IO16(0x3ccd4) < uVar3) {
    bVar1 = IO8(0x3cd43) >> 1;
    bVar2 = IO8(0x3cb80) & 0xf7;
  }
  IO8(0x3cb80) = bVar2;
  uVar3 = (uint)bVar1;
  if ((BITS8(0x3ce01).b5 != 0)) {
    uVar3 = uVar3 + IO8(0x3f474);
  }
  uVar3 = param_1 - uVar3;
  if ((int)uVar3 < 0) {
    uVar3 = 0;
  }
  if (((IO8(0x3cf0e) & 0xf) == 0) && (IO8(0x3cc6f) != '\0')) {
    if ((BITS8(0x3cbef).b6 == 0)) {
      uVar3 = uVar3 - IO8(0x3f426);
      if ((int)uVar3 < 0) {
        uVar3 = 0;
      }
    }
    else {
      uVar3 = uVar3 + IO8(0x3f427);
      if (0xffff < uVar3) {
        uVar3 = 0xffff;
      }
    }
  }
  return uVar3;
}

/* @k10d compute_signed_delta_and_store @ 0x000d3b68
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a signed difference between two 16-bit ae_values, applies a scaling lookup, and
 *   stores the result.
 * summary:
 *   The function reads two 16-bit ae_values from DAT_0003ccb0/4 or DAT_0003ccba/6 based on bit
 *   2 of DAT_0003cbd4. It calculates the difference between these ae_values and a third value
 *   from DAT_0003ccb2/8. If the difference is non-zero, it calls unsigned_divide with the
 *   difference shifted left by 7 bits. The result is added to or subtracted from a base
 *   value (DAT_0003cc95 * 0x100) depending on the sign of the difference, and the final
 *   result is stored in DAT_0003cbf0. Flags in DAT_0003cbd4 and DAT_0003cb80 are updated to
 *   indicate overflow or zero-difference conditions.
 * @end */
void compute_signed_delta_and_store(void)

{
  ushort uVar1;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  ushort uVar2;
  
  uVar3 = IO16(0x3ccb0);
  uVar1 = IO16(0x3ccb4);
  uVar2 = IO16(0x3ccb2);
  if ((BITS8(0x3cbd4).b2 != 0)) {
    uVar3 = IO16(0x3ccba);
    uVar1 = IO16(0x3ccb6);
    uVar2 = IO16(0x3ccb8);
  }
  uVar5 = (uint)uVar1;
  uVar4 = (uint)uVar3;
  IO8(0x3cbd4) = IO8(0x3cbd4) & 0xe7;
  sVar8 = IO8(0x3cc95) * 0x100;
  if (uVar4 == uVar5) {
    BITS8(0x3cbd4).b4 = 1;
    iVar6 = 0;
    iVar7 = 0;
  }
  else if (uVar4 < uVar5) {
    iVar7 = uVar5 - uVar4;
    iVar6 = uVar5 - uVar2;
  }
  else {
    BITS8(0x3cbd4).b3 = 1;
    iVar7 = uVar4 - uVar5;
    iVar6 = uVar4 - uVar2;
  }
  if (iVar7 != 0) {
    if (iVar6 == 0) {
      BITS8(0x3cb80).b6 = 1;
    }
    else {
      uVar4 = unsigned_divide(iVar7 << 7, __frv_reg_unset(5));
      if (uVar4 < 0x100) {
        if ((IO8(0x3cbd4) & 8) == 0) {
          sVar8 = sVar8 + (short)uVar4;
        }
        else {
          sVar8 = sVar8 - (short)uVar4;
        }
      }
      else {
        BITS8(0x3cb80).b6 = 1;
      }
    }
  }
  IO16(0x3cbf0) = sVar8;
  return;
}
