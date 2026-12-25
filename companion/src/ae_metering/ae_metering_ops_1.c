/* ae_metering_ops_1.c - Consolidated from 31 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000c0000..0x000c1954. Arithmetic-focused names (soft-float, table math).
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6a. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_shift_parameter @ 0x000c0080
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Calculates a signed offset value from configuration bytes and stores it in a global
 *   variable.
 * summary:
 *   The function reads 16 bytes from 0x3c530 and 0x3c550, performs arithmetic using helper
 *   functions divide_two_integers and unsigned_divide, and branches based on param_1 and
 *   flags in DAT_0003c127. It computes a final value involving differences and sums of
 *   local variables, adjusts it with ae_clamp_index_by_dat_limits and ae_clamp_and_sum_16_values,
 *   and writes the result to DAT_0003c5a0. The specific hardware or subsystem context is
 *   not determinable from the code alone.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_shift_parameter(int param_1)

{
  bool bVar1;
  int iVar2;
  short sVar4;
  uint32_t uVar3;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint32_t frm_b0[16];   /* stock fp-0xb0..-0x71: ONE array (stack0xffffff50) that Ghidra split into the locals below */
  int iStack_70;
  int iStack_6c;
  int iStack_68;
  int iStack_64;
  int iStack_60;
  int iStack_5c;
  int iStack_58;
  int iStack_54;
  int iStack_50;
  int iStack_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  uint uStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  uint32_t uStack_28;
  int iStack_24;
  uint uStack_20;
  short sStack_1c;
  short sStack_1a;
  
  iVar2 = 0x40;
  do {
    iVar8 = iVar2 + -4;
    bVar1 = 3 < iVar2;
    *(uint32_t *)((int)frm_b0 + iVar2 + -4) = *(uint32_t *)(iVar2 + 0xf8ffc);   /* stock: 16 words from 0xf9000 into the frame array (fp-0x98), all overwritten by the loop below; Ghidra wrote it through one scalar local, overrunning the frame */
    iVar2 = iVar8;
  } while (bVar1 && iVar8 != 0);
  DAT_0003c5a2 = DAT_0003c5a2 & 0xfd;
  iVar2 = 0;
  iVar6 = 4;
  iVar8 = 0;
  do {
    *(uint *)((int)((uint8_t *)frm_b0) + iVar8) =
         (uint)*(byte *)(iVar2 + 0x3c550) * 4 + (uint)*(byte *)(iVar2 + 0x3c530);
    *(uint *)((int)(&frm_b0[1]) + iVar8) =
         (uint)*(byte *)(iVar2 + 0x3c551) * 4 + (uint)*(byte *)(iVar2 + 0x3c531);
    *(uint *)((int)(&frm_b0[1]) + iVar8 + 4) =
         (uint)*(byte *)(iVar2 + 0x3c552) * 4 + (uint)*(byte *)(iVar2 + 0x3c532);
    *(uint *)((int)(&frm_b0[1]) + iVar8 + 8) =
         (uint)*(byte *)(iVar2 + 0x3c553) * 4 + (uint)*(byte *)(iVar2 + 0x3c533);
    iVar8 = iVar8 + 0x10;
    iVar2 = iVar2 + 4;
    iVar6 = iVar6 + -1;
  } while (0 < iVar6);
  uVar7 = frm_b0[0];
  if ((&frm_b0[1])[0] < frm_b0[0]) {
    uVar7 = frm_b0[0] + (&frm_b0[1])[0] >> 1;
  }
  iStack_4c = (&frm_b0[1])[1] << 4;
  iStack_50 = (&frm_b0[1])[3] << 4;
  iStack_54 = (&frm_b0[1])[4] << 4;
  iStack_70 = (*(int *)&frm_b0[8]) * 0x10 + (&frm_b0[1])[2] * 0x10;
  iStack_58 = (*(int *)&frm_b0[9]) << 4;
  iStack_5c = (*(int *)&frm_b0[12]) << 4;
  iVar6 = (*(int *)&frm_b0[13]) * 0x10;
  sVar4 = divide_two_integers((&frm_b0[1])[5] + -0x220,4);
  iVar2 = afs_clamp_value_to_range((int)sVar4,0x20,0x40);
  sStack_1c = (short)iVar2;
  iVar2 = iVar2 * (&frm_b0[1])[5];
  sVar4 = divide_two_integers((*(int *)&frm_b0[7]) + -0x220,4);
  iVar8 = afs_clamp_value_to_range((int)sVar4,0x20,0x40);
  sStack_1a = (short)iVar8;
  iStack_6c = iStack_50 + iStack_70 + iVar8 * (*(int *)&frm_b0[7]) + iStack_5c;
  sVar4 = divide_two_integers((*(int *)&frm_b0[10]) + -0x220,4);
  iVar8 = afs_clamp_value_to_range((int)sVar4,0x20,0x40);
  iStack_68 = sStack_1c + iVar8;
  iStack_64 = iStack_6c + iVar8 * (*(int *)&frm_b0[10]) + iVar2 + iStack_4c + iStack_54 + iStack_58;
  sVar4 = divide_two_integers((*(int *)&frm_b0[11]) + -0x220,4);
  iVar2 = afs_clamp_value_to_range((int)sVar4,0x20,0x40);
  iStack_38 = unsigned_divide(iVar2 * (*(int *)&frm_b0[11]) + iStack_64 + iVar6,
                           iStack_68 + sStack_1a + iVar2 + 0x80);
  uStack_3c = frm_b0[14] + frm_b0[15] >> 1;
  iStack_40 = ae_find_min_in_12_uint_array(frm_b0);
  iStack_60 = ae_find_min_per_group_and_sum((int)frm_b0);
  iStack_44 = ae_find_max_in_12_uint_array(frm_b0);
  if (param_1 == 2) {
    _DAT_0003c5a0 = (short)frm_b0[0];
  }
  else if ((((param_1 == 1) || ((DAT_0003c127 & 2) != 0)) || ((DAT_0003c127 & 1) != 0)) ||
          (DAT_0003c440 == '\x11')) {
    iVar2 = unsigned_divide((*(int *)&frm_b0[10]) + (&frm_b0[1])[5] + (&frm_b0[1])[1] + (&frm_b0[1])[2] + (*(int *)&frm_b0[7]) + (*(int *)&frm_b0[11])
                         ,3);
    iVar8 = unsigned_divide((*(int *)&frm_b0[12]) + (*(int *)&frm_b0[8]) + (&frm_b0[1])[3] + (&frm_b0[1])[4] + (*(int *)&frm_b0[9]) + (*(int *)&frm_b0[13]),6
                        );
    uVar3 = unsigned_divide(iVar8 + iVar2,3);
    ae_store_computed_index(uVar7,uVar3,uStack_3c);
    ae_accumulate_threshold_offsets(frm_b0);
  }
  else {
    iStack_30 = ae_compute_offset_difference();
    iStack_34 = 0;
    if ((0x1f < iStack_30) && (iStack_30 < 0x35)) {
      iStack_34 = 1;
    }
    iStack_24 = uVar7 - uStack_3c;
    if ((int)uVar7 < (int)uStack_3c) {
      iStack_24 = -iStack_24;
    }
    uStack_20 = (uint)((int)uVar7 < (int)uStack_3c);
    iVar2 = divide_two_integers(iStack_24,4);
    if (8 < iVar2) {
      iVar2 = 0x10 - iVar2;
    }
    if (iVar2 < 2) {
      iVar2 = 1;
    }
    iVar8 = divide_two_integers(iStack_24,8);
    if (4 < iVar8) {
      iVar8 = 8 - iVar8;
    }
    if (iVar8 < 2) {
      iVar8 = 1;
    }
    ae_set_flag_if_threshold_met(uStack_20,iStack_24);
    iStack_2c = 0;
    if ((int)(uint)DAT_000f9de5 < iStack_24) {
      if (uStack_20 == 1) {
        iVar8 = 1;
        iStack_48 = iVar2;
        if ((DAT_0003c58b & 1) == 0) {
          if ((((DAT_0003c440 == '\0') && (DAT_0003c444 == '\0')) || (DAT_0003c440 != '\0')) &&
             ((iStack_2c = ae_compute_clamped_product(uVar7,iStack_30), 0x40 < (uint)(iStack_44 - iStack_40) &&
              ((0x1ff < frm_b0[14] || (0x1ff < frm_b0[15])))))) {
            if ((0x60 < (int)(frm_b0[14] - frm_b0[15])) || ((int)(frm_b0[14] - frm_b0[15]) < -0x60)) {
              iStack_38 = iStack_60;
            }
            if ((0x60 < (*(int *)&frm_b0[8]) - (*(int *)&frm_b0[9])) || ((*(int *)&frm_b0[8]) - (*(int *)&frm_b0[9]) < -0x60)) {
              iStack_38 = iStack_60;
            }
          }
          if (DAT_0003c57e == '\0') {
            iStack_2c = divide_two_integers(iStack_2c * 3,4);
          }
        }
      }
      else {
        iStack_48 = 1;
        iVar2 = 1;
      }
    }
    else {
      iStack_48 = 2;
      iVar2 = 4;
      iVar8 = 1;
    }
    if ((((DAT_0003c3b1 == '\x01') && ((DAT_0003ce06 & 0x20) != 0)) && (iStack_34 == 1)) &&
       ((DAT_0003c580 & 0x10) == 0)) {
      iVar2 = ae_map_mode_to_group(iVar2);
      iStack_38 = ae_select_field_by_mode(frm_b0,iStack_38);
      if (0x80 < (uint)(iStack_44 - iStack_40)) {
        iVar8 = 0;
      }
    }
    uStack_28 = ae_clamp_index_by_dat_limits(uVar7);
    uVar5 = iVar2 + iStack_48 + iVar8;
    if (uVar5 == 0) {
      _DAT_0003c5a0 = (short)uVar7;
    }
    else {
      sVar4 = divide_two_integers((iStack_38 * iVar2 & 0xffffU) + (uVar7 * iStack_48 & 0xffff) +
                           (uStack_3c * iVar8 & 0xffff),uVar5 & 0xffff);
      _DAT_0003c5a0 = (sVar4 - (short)uStack_28) - (short)iStack_2c;
      if (DAT_0003c57e == '\x01') {
        sVar4 = ae_clamp_and_sum_16_values((int)frm_b0);
        _DAT_0003c5a0 = _DAT_0003c5a0 + sVar4;
      }
    }
    ae_accumulate_threshold_offsets(frm_b0);
  }
  return;
}

/* @k10d find_min_per_group_and_sum @ 0x000c0504
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies 48 bytes from param_1, finds the minimum value in each of 6 groups of 8, and
 *   calls unsigned_divide with their sum.
 * summary:
 *   The function first copies 12 uints (48 bytes) from the buffer pointed to by param_1
 *   into a local array. It then iterates 6 times, each time scanning 8 consecutive uints to
 *   find the minimum value and storing it in a 6-element result array. The minimum-finding
 *   logic sets the corresponding source element to 0xffff after selection. Finally, it sums
 *   the 6 minimum ae_values and passes the sum and the constant 6 to unsigned_divide. The role
 *   of unsigned_divide is unknown.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_find_min_per_group_and_sum(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint local_64 [12];
  uint local_34 [6];
  
  iVar5 = 3;
  iVar4 = 0;
  iVar2 = 8;
  do {
    local_64[iVar4 / 4]     = *(uint *)(param_1 + iVar2);
    local_64[iVar4 / 4 + 1] = *(uint *)(param_1 + iVar2 + 4);
    local_64[iVar4 / 4 + 2] = *(uint *)(param_1 + iVar2 + 8);
    local_64[iVar4 / 4 + 3] = *(uint *)(param_1 + iVar2 + 0xc);
    iVar4 = iVar4 + 0x10;
    iVar2 = iVar2 + 0x10;
    iVar5 = iVar5 + -1;
  } while (0 < iVar5);
  iVar2 = 0;
  do {
    local_34[iVar2] = local_64[0];
    iVar4 = 0;
    iVar5 = 1;
    iVar7 = 0xb;
    iVar6 = 4;
    do {
      if (*(uint *)((int)local_64 + iVar6) < local_34[iVar2]) {
        local_34[iVar2] = *(uint *)((int)local_64 + iVar6);
        iVar4 = iVar5;
      }
      uVar3 = *(uint *)((int)local_64 + iVar6 + 4);
      if (uVar3 < local_34[iVar2]) {
        local_34[iVar2] = uVar3;
        iVar4 = iVar5 + 1;
      }
      uVar3 = *(uint *)((int)local_64 + iVar6 + 8);
      if (uVar3 < local_34[iVar2]) {
        local_34[iVar2] = uVar3;
        iVar4 = iVar5 + 2;
      }
      iVar5 = iVar5 + 3;
      iVar6 = iVar6 + 0xc;
      iVar7 = iVar7 + -3;
    } while (2 < iVar7);
    do {
      if (*(uint *)((int)local_64 + iVar6) < local_34[iVar2]) {
        local_34[iVar2] = *(uint *)((int)local_64 + iVar6);
        iVar4 = iVar5;
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + 4;
      iVar7 = iVar7 + -1;
    } while (0 < iVar7);
    local_64[iVar4] = 0xffff;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 6);
  uVar1 = unsigned_divide(local_34[4] + local_34[2] + local_34[0] + local_34[1] + local_34[3] +
                       local_34[5],6);
  return uVar1;
}

/* @k10d find_min_in_12_uint_array @ 0x000c094e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Scans a 12-element array of uints and returns the smallest value found.
 * summary:
 *   The function takes a pointer to an array of 12 unsigned integers (48 bytes). It
 *   initializes a minimum value from the first element and iterates through the remaining
 *   11 elements in chunks of 5, updating the minimum whenever a smaller value is
 *   encountered. It returns the final minimum value in r4. No callees are invoked, and no
 *   global state is modified.
 * @end */
uint __attribute__((noinline, noipa)) ae_find_min_in_12_uint_array(uint *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_1;
  iVar3 = 3;
  iVar1 = 4;
  do {
    if (*(uint *)(iVar1 + (int)param_1) < uVar2) {
      uVar2 = *(uint *)(iVar1 + (int)param_1);
    }
    if (*(uint *)(iVar1 + 4 + (int)param_1) < uVar2) {
      uVar2 = *(uint *)(iVar1 + 4 + (int)param_1);
    }
    if (*(uint *)(iVar1 + 8 + (int)param_1) < uVar2) {
      uVar2 = *(uint *)(iVar1 + 8 + (int)param_1);
    }
    if (*(uint *)(iVar1 + 0xc + (int)param_1) < uVar2) {
      uVar2 = *(uint *)(iVar1 + 0xc + (int)param_1);
    }
    if (*(uint *)(iVar1 + 0x10 + (int)param_1) < uVar2) {
      uVar2 = *(uint *)(iVar1 + 0x10 + (int)param_1);
    }
    iVar1 = iVar1 + 0x14;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  return uVar2;
}

/* @k10d find_max_in_12_uint_array @ 0x000c09a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the maximum value among 12 consecutive uint elements starting at the given
 *   pointer.
 * summary:
 *   The function iterates over three groups of four uints (12 total) located at param_1,
 *   comparing each against a running maximum initialized to the first element. It has no
 *   callees and no side effects, returning the largest value found in r4.
 * @end */
uint __attribute__((noinline, noipa)) ae_find_max_in_12_uint_array(uint *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_1;
  iVar3 = 3;
  iVar1 = 4;
  do {
    if (uVar2 < *(uint *)(iVar1 + (int)param_1)) {
      uVar2 = *(uint *)(iVar1 + (int)param_1);
    }
    if (uVar2 < *(uint *)(iVar1 + 4 + (int)param_1)) {
      uVar2 = *(uint *)(iVar1 + 4 + (int)param_1);
    }
    if (uVar2 < *(uint *)(iVar1 + 8 + (int)param_1)) {
      uVar2 = *(uint *)(iVar1 + 8 + (int)param_1);
    }
    if (uVar2 < *(uint *)(iVar1 + 0xc + (int)param_1)) {
      uVar2 = *(uint *)(iVar1 + 0xc + (int)param_1);
    }
    if (uVar2 < *(uint *)(iVar1 + 0x10 + (int)param_1)) {
      uVar2 = *(uint *)(iVar1 + 0x10 + (int)param_1);
    }
    iVar1 = iVar1 + 0x14;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  return uVar2;
}

/* @k10d store_computed_index @ 0x000c09fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a linear combination of three parameters and stores the result of a callee
 *   call into a global.
 * summary:
 *   The function calculates an index using the formula param_1 * 2 + param_2 * 4 + param_3.
 *   It passes this index and the constant 7 to unsigned_divide. The return value of
 *   unsigned_divide is stored in the global variable _DAT_0003c5a0. The role of
 *   unsigned_divide and the global variable are not specified in the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_store_computed_index(int param_1,int param_2,int param_3)

{
  IO16(0x3c5a0) = unsigned_divide(param_1 * 2 + param_2 * 4 + param_3,7);
  return;
}

/* @k10d set_flag_if_threshold_met @ 0x000c0a1a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets bit 0 of DAT_0003c5a2 if param_2/4 meets a threshold, then sets bit 1 if bit 0 is
 *   set.
 * summary:
 *   Checks two conditions on DAT_0003c126 and DAT_0003c127 to select a threshold
 *   (DAT_000f9ddb or DAT_000f9ddb+DAT_000f9de3). If param_1 is 1 and param_2 shifted right
 *   by 2 is >= the threshold, sets bit 0 of DAT_0003c5a2. Then, if bit 0 is set, also sets
 *   bit 1 of DAT_0003c5a2. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_if_threshold_met(int param_1,uint param_2)

{
  if ((((BITS8(0x3c127).b3 == 0)) || ((BITS8(0x3c126).b3 != 0))) && ((BITS8(0x3c126).b1 == 0))) {
    if ((param_1 == 1) && ((uint)DAT_000f9ddb + (uint)DAT_000f9de3 <= param_2 >> 2)) {
      BITS8(0x3c5a2).b0 = 1;
    }
  }
  else if ((param_1 == 1) && ((uint)DAT_000f9ddb <= param_2 >> 2)) {
    BITS8(0x3c5a2).b0 = 1;
  }
  if ((BITS8(0x3c5a2).b0 != 0)) {
    BITS8(0x3c5a2).b1 = 1;
  }
  return;
}

/* @k10d map_mode_to_group @ 0x000c0a64
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps a global mode value to a small integer group (1 or 2) based on a switch statement.
 * summary:
 *   Reads the global variable DAT_0003cc6e and returns 1 if its value is in the set
 *   {1,3,7,9,0xb,0xc,0xf,0x10}, returns 2 if in {4,5,6,0x12,0x13,0x14}, otherwise returns
 *   the input parameter unchanged. No side effects or callees.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_map_mode_to_group(uint32_t param_1)

{
  switch(IO8(0x3cc6e)) {
  case 1:
  case 3:
  case 7:
  case 9:
  case 0xb:
  case 0xc:
  case 0xf:
  case 0x10:
    param_1 = 1;
    break;
  case 4:
  case 5:
  case 6:
  case 0x12:
  case 0x13:
  case 0x14:
    param_1 = 2;
  }
  return param_1;
}

/* @k10d select_field_by_mode @ 0x000c0a86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns a specific word from a parameter array based on the value of a global mode
 *   selector.
 * summary:
 *   The function switches on the global variable DAT_0003cc6e to determine which index of
 *   the array pointed to by param_1 to return. It maps several mode ae_values (1, 3, 4, 5, 6,
 *   7, 9 and their high-bit variants) to specific array offsets (0xb, 10, 7, 0, 6, 3, 2
 *   respectively). The selected value is returned in r4, overriding the second argument
 *   param_2.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_select_field_by_mode(uint32_t *param_1,uint32_t param_2)

{
  switch(IO8(0x3cc6e)) {
  case 1:
  case 0xb:
    param_2 = param_1[0xb];
    break;
  case 3:
  case 0xf:
    param_2 = param_1[10];
    break;
  case 4:
  case 0x12:
    param_2 = param_1[7];
    break;
  case 5:
  case 0x13:
    param_2 = *param_1;
    break;
  case 6:
  case 0x14:
    param_2 = param_1[6];
    break;
  case 7:
  case 0xc:
    param_2 = param_1[3];
    break;
  case 9:
  case 0x10:
    param_2 = param_1[2];
  }
  return param_2;
}

/* @k10d compute_clamped_product @ 0x000c0aca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a scaled product of two inputs when several flag and range conditions are met,
 *   else zero.
 * summary:
 *   Checks that param_2 is in [0x20,0x34], bit 4 of DAT_0003c580 is clear, bit 3 of
 *   DAT_0003c127 is set, bit 3 of DAT_0003c126 is clear, and param_1 > 0x23f. If all hold,
 *   computes ((0x40 - param_2) * (param_1 - 0x1a0)) >> 8 and returns it; otherwise returns
 *   0. No callees are invoked and no memory is written.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_clamped_product(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((((0x1f < param_2) && (param_2 < 0x35)) && ((BITS8(0x3c580).b4 == 0))) &&
     ((((BITS8(0x3c127).b3 != 0) && ((BITS8(0x3c126).b3 == 0))) && (0x23f < param_1)))) {
    uVar1 = (0x40 - param_2) * (param_1 - 0x1a0) >> 8;
  }
  return uVar1;
}

/* @k10d clamp_index_by_dat_limits @ 0x000c0b0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps an input value against a base offset and a mode-dependent upper bound.
 * summary:
 *   The function checks if param_1 is less than DAT_000f9de6 * 4, returning 0 if true.
 *   Otherwise, it computes (param_1 - DAT_000f9de6 * 4) / 2 and clamps the result to a
 *   maximum of 0x20 if DAT_0003c57e is 1, or 0x18 otherwise. It returns the clamped value.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_index_by_dat_limits(int param_1)

{
  int iVar1;
  
  if (param_1 < (int)((uint)DAT_000f9de6 * 4)) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)(param_1 + (uint)DAT_000f9de6 * -4) / 2;
    if (IO8(0x3c57e) == '\x01') {
      if (0x20 < iVar1) {
        iVar1 = 0x20;
      }
    }
    else if (0x18 < iVar1) {
      iVar1 = 0x18;
    }
  }
  return iVar1;
}

/* @k10d clamp_and_sum_16_values @ 0x000c0b48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Subtracts a constant from 16 input integers, finds the min and max of the results, and
 *   returns a value derived from their sum if negative.
 * summary:
 *   The function reads 16 32-bit integers from param_1, subtracts the global constant
 *   _DAT_0003c5a0 from each, and stores them in a local array. It then iterates through the
 *   array to find the minimum and maximum ae_values. If the sum of the minimum and maximum is
 *   negative, it calls divide_two_integers with that sum and the constant 4; otherwise, it
 *   returns 0.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_clamp_and_sum_16_values(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_4c [16];
  
  iVar4 = 4;
  iVar3 = 0;
  do {
    local_4c[iVar3 / 4]     = *(int *)(param_1 + iVar3)     - (uint)IO16(0x3c5a0);
    local_4c[iVar3 / 4 + 1] = *(int *)(param_1 + iVar3 + 4) - (uint)IO16(0x3c5a0);
    local_4c[iVar3 / 4 + 2] = *(int *)(param_1 + iVar3 + 8) - (uint)IO16(0x3c5a0);
    local_4c[iVar3 / 4 + 3] = *(int *)(param_1 + iVar3 + 0xc) - (uint)IO16(0x3c5a0);
    iVar3 = iVar3 + 0x10;
    iVar4 = iVar4 + -1;
  } while (0 < iVar4);
  iVar5 = 3;
  iVar4 = 4;
  iVar3 = local_4c[0];
  do {
    if (*(int *)((int)local_4c + iVar4) < iVar3) {
      iVar3 = *(int *)((int)local_4c + iVar4);
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 4);
    if (iVar1 < iVar3) {
      iVar3 = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 8);
    if (iVar1 < iVar3) {
      iVar3 = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 0xc);
    if (iVar1 < iVar3) {
      iVar3 = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 0x10);
    if (iVar1 < iVar3) {
      iVar3 = iVar1;
    }
    iVar4 = iVar4 + 0x14;
    iVar5 = iVar5 + -1;
  } while (0 < iVar5);
  iVar5 = 3;
  iVar4 = 4;
  do {
    if (local_4c[0] < *(int *)((int)local_4c + iVar4)) {
      local_4c[0] = *(int *)((int)local_4c + iVar4);
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 4);
    if (local_4c[0] < iVar1) {
      local_4c[0] = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 8);
    if (local_4c[0] < iVar1) {
      local_4c[0] = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 0xc);
    if (local_4c[0] < iVar1) {
      local_4c[0] = iVar1;
    }
    iVar1 = *(int *)((int)local_4c + iVar4 + 0x10);
    if (local_4c[0] < iVar1) {
      local_4c[0] = iVar1;
    }
    iVar4 = iVar4 + 0x14;
    iVar5 = iVar5 + -1;
  } while (0 < iVar5);
  if (local_4c[0] + iVar3 < 0) {
    uVar2 = divide_two_integers(local_4c[0] + iVar3,4);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d accumulate_threshold_offsets @ 0x000c0dc8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sums a variable number of offsets from param_1 based on comparisons of DAT_0003f503
 *   against a table of thresholds.
 * summary:
 *   The function compares the value at DAT_0003f503 against a series of threshold ae_values
 *   stored in DAT_0003c520 through DAT_0003c52f. Depending on whether the value is less
 *   than or greater than each threshold, it accumulates corresponding offsets from the
 *   array pointed to by param_1 into iVar1 and sets bits in the status words DAT_0003c5a3
 *   and DAT_0003c5a4. If the count of 'greater than' conditions (uVar2) exceeds 1, it calls
 *   unsigned_divide with the accumulated sum and a calculated size (0x10 - uVar2). The
 *   result of unsigned_divide is stored in _DAT_0003c5a0.
 * @end */
void __attribute__((noinline, noipa)) ae_accumulate_threshold_offsets(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  IO8(0x3c5a3) = 0;
  IO8(0x3c5a4) = 0;
  if ((int)(uint)IO16(0x3c5a0) >> 2 <= (int)(IO8(0x3c576) - 0xc)) {
    IO8(0x3c5a3) = IO8(0x3c520) <= IO8(0x3f503);
    iVar1 = *param_1;
    if (IO8(0x3f503) < IO8(0x3c521)) {
      iVar1 = iVar1 + param_1[1];
    }
    IO8(0x3c5a4) = IO8(0x3f503) >= IO8(0x3c521);
    uVar2 = (uint)(IO8(0x3c521) <= IO8(0x3f503));
    if (IO8(0x3c522) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 2;
    }
    iVar1 = iVar1 + param_1[2];
    if (IO8(0x3f503) < IO8(0x3c523)) {
      iVar1 = iVar1 + param_1[3];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 2;
    }
    if (IO8(0x3c524) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 4;
    }
    if (IO8(0x3c525) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 4;
    }
    if (IO8(0x3c526) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 8;
    }
    if (IO8(0x3c527) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 8;
    }
    iVar1 = iVar1 + param_1[4] + param_1[5] + param_1[6] + param_1[7];
    if (IO8(0x3f503) < IO8(0x3c528)) {
      iVar1 = iVar1 + param_1[8];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x10;
    }
    if (IO8(0x3f503) < IO8(0x3c529)) {
      iVar1 = iVar1 + param_1[9];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x10;
    }
    if (IO8(0x3f503) < IO8(0x3c52a)) {
      iVar1 = iVar1 + param_1[10];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x20;
    }
    if (IO8(0x3f503) < IO8(0x3c52b)) {
      iVar1 = iVar1 + param_1[0xb];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x20;
    }
    if (IO8(0x3f503) < IO8(0x3c52c)) {
      iVar1 = iVar1 + param_1[0xc];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x40;
    }
    if (IO8(0x3f503) < IO8(0x3c52d)) {
      iVar1 = iVar1 + param_1[0xd];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x40;
    }
    if (IO8(0x3c52e) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x80;
    }
    if (IO8(0x3c52f) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x80;
    }
    if (1 < uVar2) {
      IO16(0x3c5a0) = unsigned_divide(iVar1 + param_1[0xe] + param_1[0xf],0x10 - uVar2);
    }
  }
  return;
}

/* @k10d quantize_four_sample_deltas @ 0x000c0fae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Converts four 16-bit input samples into 6-bit and 2-bit quantized outputs using a
 *   lookup table and helper functions.
 * summary:
 *   Iterates four times, reading 16-bit ae_values from param_1 and comparing them against
 *   table entries at 0x3f2e0-0x3f313. It calls unsigned_divide and ae_clamp_and_call_helper to
 *   process the differences, then writes the high 6 bits to param_2 and low 2 bits to
 *   param_3. The function performs fixed-point arithmetic with sign correction before the
 *   final quantization step.
 * @end */
void __attribute__((noinline, noipa)) ae_quantize_four_sample_deltas(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  int iStack_28;
  
  iVar4 = 0;
  iStack_28 = 4;
  iVar5 = 0;
  do {
    iVar3 = (uint)*(byte *)(iVar4 + 0x3f2e0) * 4 + (uint)*(byte *)(iVar4 + 0x3f2f0);
    iVar1 = (uint)*(ushort *)(iVar5 + param_1) - iVar3;
    bVar6 = iVar1 < 0;
    if (bVar6) {
      iVar1 = -iVar1;
    }
    uVar2 = unsigned_divide(iVar1 * ((uint)IO8(0x3f320) - (uint)IO8(0x3f321)) * 4,
                         iVar3 - ((uint)*(byte *)(iVar4 + 0x3f300) * 4 +
                                 (uint)*(byte *)(iVar4 + 0x3f310)));
    if (bVar6) {
      uVar2 = (uVar2 ^ 0xffffffff) + 1;
    }
    uVar2 = ae_clamp_and_call_helper(uVar2 + (uint)IO8(0x3f320) * 4);
    *(signed char *)(iVar4 + param_2) = (signed char)(uVar2 >> 2);
    *(byte *)(iVar4 + param_3) = (byte)uVar2 & 3;
    iVar3 = (uint)(byte)((volatile uint8_t *)&DAT_0003f2e1)[iVar4] * 4 + (uint)(byte)((volatile uint8_t *)&DAT_0003f2f1)[iVar4];
    iVar1 = (uint)*(ushort *)(param_1 + iVar5 + 2) - iVar3;
    bVar6 = iVar1 < 0;
    if (bVar6) {
      iVar1 = -iVar1;
    }
    uVar2 = unsigned_divide(iVar1 * ((uint)IO8(0x3f320) - (uint)IO8(0x3f321)) * 4,
                          iVar3 - ((uint)(byte)((volatile uint8_t *)&DAT_0003f301)[iVar4] * 4 +
                                  (uint)(byte)((volatile uint8_t *)&DAT_0003f311)[iVar4]));
    if (bVar6) {
      uVar2 = (uVar2 ^ 0xffffffff) + 1;
    }
    uVar2 = ae_clamp_and_call_helper(uVar2 + (uint)IO8(0x3f320) * 4);
    *(signed char *)(param_2 + iVar4 + 1) = (signed char)(uVar2 >> 2);
    *(byte *)(param_3 + iVar4 + 1) = (byte)uVar2 & 3;
    iVar3 = (uint)*(byte *)(iVar4 + 0x3f2e2) * 4 + (uint)*(byte *)(iVar4 + 0x3f2f2);
    iVar1 = (uint)*(ushort *)(param_1 + iVar5 + 4) - iVar3;
    bVar6 = iVar1 < 0;
    if (bVar6) {
      iVar1 = -iVar1;
    }
    uVar2 = unsigned_divide(iVar1 * ((uint)IO8(0x3f320) - (uint)IO8(0x3f321)) * 4,
                         iVar3 - ((uint)*(byte *)(iVar4 + 0x3f302) * 4 +
                                 (uint)*(byte *)(iVar4 + 0x3f312)));
    if (bVar6) {
      uVar2 = (uVar2 ^ 0xffffffff) + 1;
    }
    uVar2 = ae_clamp_and_call_helper(uVar2 + (uint)IO8(0x3f320) * 4);
    *(signed char *)(param_2 + iVar4 + 2) = (signed char)(uVar2 >> 2);
    *(byte *)(param_3 + iVar4 + 2) = (byte)uVar2 & 3;
    iVar3 = (uint)(byte)((volatile uint8_t *)&DAT_0003f2e3)[iVar4] * 4 + (uint)(byte)((volatile uint8_t *)&DAT_0003f2f3)[iVar4];
    iVar1 = (uint)*(ushort *)(param_1 + iVar5 + 6) - iVar3;
    bVar6 = iVar1 < 0;
    if (bVar6) {
      iVar1 = -iVar1;
    }
    uVar2 = unsigned_divide(iVar1 * ((uint)IO8(0x3f320) - (uint)IO8(0x3f321)) * 4,
                          iVar3 - ((uint)(byte)((volatile uint8_t *)&DAT_0003f303)[iVar4] * 4 +
                                  (uint)(byte)((volatile uint8_t *)&DAT_0003f313)[iVar4]));
    if (bVar6) {
      uVar2 = (uVar2 ^ 0xffffffff) + 1;
    }
    uVar2 = ae_clamp_and_call_helper(uVar2 + (uint)IO8(0x3f320) * 4);
    *(signed char *)(param_2 + iVar4 + 3) = (signed char)(uVar2 >> 2);
    *(byte *)(param_3 + iVar4 + 3) = (byte)uVar2 & 3;
    iVar5 = iVar5 + 8;
    iVar4 = iVar4 + 4;
    iStack_28 = iStack_28 + -1;
  } while (0 < iStack_28);
  return;
}

/* @k10d clamp_and_call_helper @ 0x000c121a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps a 16-bit input to zero if it exceeds 0x7fff, then passes it to
 *   clamp_value_to_range_000d9ac0 with fixed arguments 0x80 and 0x3ff.
 * summary:
 *   The function takes a single parameter, checks if it is greater than 0x7fff, and if so
 *   sets it to 0. It then calls clamp_value_to_range_000d9ac0 with the truncated 16-bit
 *   value, 0x80, and 0x3ff. The role of clamp_value_to_range_000d9ac0 is unknown, so the
 *   specific effect of this call cannot be determined.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_clamp_and_call_helper(uint param_1)

{
  undefined4 uVar1;
  
  if (0x7fff < param_1) {
    param_1 = 0;
  }
  uVar1 = afs_clamp_value_to_range((int)(short)param_1,0x80,0x3ff);
  return uVar1;
}

/* @k10d compute_buffer_size_and_flags @ 0x000c123c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calculates a size by summing conditional fields and sets two status bits based on the
 *   result.
 * summary:
 *   The function sums a series of ae_values from DAT_0003c520 through DAT_0003c52d,
 *   conditionally adding some based on comparisons with DAT_0003f503. It passes the total
 *   and a count to unsigned_divide. If the result times 4 exceeds 0x350, it sets bit 1 of
 *   DAT_0003c581; if it is less than 0x90, it sets bit 0.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_buffer_size_and_flags(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  IO8(0x3c581) = IO8(0x3c581) & 0xfc;
  uVar1 = (uint)IO8(0x3c520);
  if (IO8(0x3f503) < IO8(0x3c521)) {
    uVar1 = uVar1 + IO8(0x3c521);
  }
  uVar3 = (uint)(IO8(0x3c521) <= IO8(0x3f503));
  iVar2 = uVar1 + IO8(0x3c522);
  if (IO8(0x3f503) < IO8(0x3c523)) {
    iVar2 = iVar2 + (uint)IO8(0x3c523);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  iVar2 = iVar2 + (uint)IO8(0x3c524) + (uint)IO8(0x3c525) + (uint)IO8(0x3c526) + (uint)IO8(0x3c527);
  if (IO8(0x3f503) < IO8(0x3c528)) {
    iVar2 = iVar2 + (uint)IO8(0x3c528);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c529)) {
    iVar2 = iVar2 + (uint)IO8(0x3c529);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52a)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52a);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52b)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52b);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52c)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52c);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  if (IO8(0x3f503) < IO8(0x3c52d)) {
    iVar2 = iVar2 + (uint)IO8(0x3c52d);
  }
  else {
    uVar3 = uVar3 + 1;
  }
  iVar2 = unsigned_divide(iVar2,0xe - uVar3);
  if (0x350 < (uint)(iVar2 * 4)) {
    IO8(0x3c581) = IO8(0x3c581) | 2;
  }
  if ((uint)(iVar2 * 4) < 0x90) {
    IO8(0x3c581) = IO8(0x3c581) | 1;
  }
  return;
}

/* @k10d set_flag_if_below_threshold @ 0x000c1336
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 0 of DAT_0003c581 and clamps DAT_0003c5a0 to 0x90 if it is currently below
 *   0x90.
 * summary:
 *   Checks if the signed value in DAT_0003c5a0 is less than 0x90. If true, it sets the
 *   lowest bit of DAT_0003c581 and assigns 0x90 to DAT_0003c5a0. No other side effects or
 *   callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_if_below_threshold(void)

{
  if (IO16(0x3c5a0) < 0x90) {
    BITS8(0x3c581).b0 = 1;
    IO16(0x3c5a0) = 0x90;
  }
  return;
}

/* @k10d transform_four_byte_blocks @ 0x000c134e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes 16 bytes from param_1 into param_2 by applying a per-byte arithmetic
 *   transformation using a lookup table and helper functions.
 * summary:
 *   The function iterates 4 times, processing 4 bytes per iteration (16 bytes total). For
 *   each byte, it reads a corresponding value from a global table at 0x3c540, calls
 *   ae_read_shifted_status_field and ae_compute_buffer_overflow_delta, and passes the result to
 *   clamp_value_to_range_000d9ac0 with a mask of 0xff. The output is written to param_2.
 *   The specific roles of the helper functions and the global table are not determinable
 *   from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_transform_four_byte_blocks(int param_1,int param_2)

{
  byte bVar1;
  signed char cVar2;
  short sVar3;
  short sVar4;
  undefined1 uVar5;
  int iVar6;
  undefined4 uStack_1c;
  
  iVar6 = 0;
  uStack_1c = 4;
  do {
    bVar1 = *(byte *)(iVar6 + param_1);
    cVar2 = *(signed char *)(iVar6 + 0x3c540);
    sVar3 = ae_read_shifted_status_field();
    sVar4 = ae_compute_buffer_overflow_delta();
    uVar5 = afs_clamp_value_to_range((int)(short)(((ushort)bVar1 + (short)cVar2 + sVar3) - sVar4),0,0xff);
    *(undefined1 *)(iVar6 + param_2) = uVar5;
    bVar1 = *(byte *)(param_1 + iVar6 + 1);
    cVar2 = *(signed char *)(iVar6 + 0x3c541);
    sVar3 = ae_read_shifted_status_field();
    sVar4 = ae_compute_buffer_overflow_delta();
    uVar5 = afs_clamp_value_to_range((int)(short)(((ushort)bVar1 + (short)cVar2 + sVar3) - sVar4),0,0xff);
    *(undefined1 *)(param_2 + iVar6 + 1) = uVar5;
    bVar1 = *(byte *)(param_1 + iVar6 + 2);
    cVar2 = *(signed char *)(iVar6 + 0x3c542);
    sVar3 = ae_read_shifted_status_field();
    sVar4 = ae_compute_buffer_overflow_delta();
    uVar5 = afs_clamp_value_to_range((int)(short)(((ushort)bVar1 + (short)cVar2 + sVar3) - sVar4),0,0xff);
    *(undefined1 *)(param_2 + iVar6 + 2) = uVar5;
    bVar1 = *(byte *)(param_1 + iVar6 + 3);
    cVar2 = *(signed char *)(iVar6 + 0x3c543);
    sVar3 = ae_read_shifted_status_field();
    sVar4 = ae_compute_buffer_overflow_delta();
    uVar5 = afs_clamp_value_to_range((int)(short)(((ushort)bVar1 + (short)cVar2 + sVar3) - sVar4),0,0xff);
    *(undefined1 *)(param_2 + iVar6 + 3) = uVar5;
    iVar6 = iVar6 + 4;
    uStack_1c = uStack_1c + -1;
  } while (0 < uStack_1c);
  return;
}

/* @k10d FUN_000c145c @ 0x000c145c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_compute_buffer_status_value(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  
  uVar4 = (uint)IO16(0x3c5a0);
  uVar1 = (ushort)IO8(0x3c568);
  sVar2 = ae_compute_buffer_overflow_delta();
  sVar3 = ae_read_shifted_status_field();
  IO16(0x3c562) = ((short)(uVar4 + 2 >> 2) + uVar1 + sVar2) - sVar3;
  return;
}

/* @k10d compute_buffer_overflow_delta @ 0x000c1486
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns the amount by which a counter exceeds a limit, gated by three flag bits.
 * summary:
 *   Checks three bit flags in DAT_0003c129, DAT_0003c127, and DAT_0003c126. If all
 *   conditions are met, it computes (DAT_0003c560 + 0x4e) - DAT_0003c576, clamping negative
 *   results to zero. Returns 0 if the flag conditions are not met or if the value does not
 *   exceed the limit. No callees are invoked.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_buffer_overflow_delta(void)

{
  int iVar1;
  
  iVar1 = 0;
  if ((((BITS8(0x3c129).b0 != 0)) && ((BITS8(0x3c127).b2 != 0))) && ((BITS8(0x3c126).b1 == 0))) {
    if (IO8(0x3c560) + 0x4e < (int)(uint)IO8(0x3c576)) {
      iVar1 = 0;
    }
    else {
      iVar1 = (IO8(0x3c560) + 0x4e) - (uint)IO8(0x3c576);
    }
  }
  return iVar1;
}

/* @k10d read_shifted_status_field @ 0x000c14c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a 5-bit value extracted from DAT_0003c10c or a full byte from DAT_0003c561
 *   based on flag bits in DAT_0003c126/127.
 * summary:
 *   The function checks bit 3 of DAT_0003c127 and bit 3 of DAT_0003c126; if the former is
 *   set and the latter is clear, it returns bits 2-6 of DAT_0003c10c. If bit 1 of
 *   DAT_0003c126 is set, it overrides the result with the full value of DAT_0003c561.
 *   Otherwise it returns 0. No callees are invoked.
 * @end */
uint __attribute__((noinline, noipa)) ae_read_shifted_status_field(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c126).b3 == 0))) {
    uVar1 = (IO8(0x3c10c) & 0x7c) >> 2;
  }
  if ((BITS8(0x3c126).b1 != 0)) {
    uVar1 = (uint)IO8(0x3c561);
  }
  return uVar1;
}

/* @k10d compute_signed_fixed_point_value @ 0x000c14f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decodes a packed fixed-point value from DAT_0003c108 and optional offset bytes into two
 *   16-bit results.
 * summary:
 *   The function extracts a base value from DAT_0003c108 using a shift-and-multiply pattern
 *   typical of Q-format fixed-point decoding. If bit 4 of DAT_0003c126 is set, it decodes
 *   three additional signed ae_values from DAT_0003c144, DAT_0003c145, and DAT_0003c146 using
 *   similar bit-field extraction and sign-extension logic. It calls divide_two_integers
 *   with a computed index and the third decoded value, then stores the final accumulated
 *   results as 16-bit shorts in DAT_0003c590 and DAT_0003c592, returning the first result.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_signed_fixed_point_value(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = (uint)(IO8(0x3c108) >> 2) * 5 << ((IO8(0x3c108) & 3) << 1);
  iVar5 = iVar4;
  if ((BITS8(0x3c126).b4 != 0)) {
    uVar1 = (IO8(0x3c144) & 0x7e) >> 1;
    if ((BITS8(0x3c144).b0 != 0)) {
      uVar1 = uVar1 << 2;
    }
    if ((BITS8(0x3c144).b7 != 0)) {
      uVar1 = -uVar1;
    }
    iVar5 = iVar4 + uVar1;
    uVar1 = (IO8(0x3c145) & 0x7e) >> 1;
    if ((BITS8(0x3c145).b0 != 0)) {
      uVar1 = uVar1 << 2;
    }
    if ((BITS8(0x3c145).b7 != 0)) {
      uVar1 = -uVar1;
    }
    uVar2 = (IO8(0x3c146) & 0x7e) >> 1;
    if ((BITS8(0x3c146).b0 != 0)) {
      uVar2 = uVar2 << 3;
    }
    if ((BITS8(0x3c146).b7 != 0)) {
      uVar2 = -uVar2;
    }
    iVar3 = divide_two_integers((0x38 - (uint)(byte)((uint8_t *)&DAT_000f90e0)[IO8(0x3c102) & 7]) * uVar2,8);
    iVar4 = iVar4 + uVar1 + iVar3;
  }
  IO16(0x3c592) = (short)iVar4;
  IO16(0x3c590) = (short)iVar5;
  return iVar5;
}

/* @k10d compute_flag_based_value @ 0x000c15b6
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a value from flag bits and a data word, or via callees, and stores it in
 *   DAT_0003c596.
 * summary:
 *   The function checks bits in DAT_0003c126 and DAT_0003c127 to select a calculation path.
 *   If specific flags are set, it computes a value from DAT_0003c108 using bit shifts and
 *   arithmetic; otherwise, it calls ae_compute_signed_fixed_point_value and
 *   ae_compute_bit_index_and_offset to derive the value. The result is stored in DAT_0003c596.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_flag_based_value(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (uint)DAT_000f9deb;
  if ((BITS8(0x3c126).b4 == 0)) {
    if ((BITS8(0x3c127).b3 != 0)) {
      iVar2 = 0;
      for (uVar1 = (uint)(IO8(0x3c108) >> 2) * 5; 0xf < uVar1; uVar1 = uVar1 >> 1) {
        iVar2 = iVar2 + 1;
      }
      uVar1 = (iVar2 << 3 | uVar1 & 7) + (IO8(0x3c108) & 3) * 0x10 + 1;
    }
  }
  else {
    ae_compute_signed_fixed_point_value();
    uVar1 = ae_compute_bit_index_and_offset(__frv_reg_unset(4));
  }
  IO16(0x3c596) = (short)uVar1;
  return uVar1;
}

/* @k10d update_mode_indexed_state @ 0x000c1618
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a control word and a derived value based on a mode index and a status flag.
 * summary:
 *   The function reads a mode index from DAT_0003c102 and a status flag from DAT_0003c127.
 *   If the flag is set, it looks up a value from a table at DAT_000f90e0, adjusts a control
 *   word in DAT_0003c580, and computes a value stored in _DAT_0003c598. The calculation
 *   branches based on whether the upper bits of the mode index are less than 0x21. No MMIO
 *   writes are visible, only internal state updates.
 * @end */
uint __attribute__((noinline, noipa)) ae_update_mode_indexed_state(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = (uint)DAT_000f9dec;
  bVar1 = IO8(0x3c580) | 0x10;
  if ((BITS8(0x3c127).b3 != 0)) {
    uVar2 = (uint)(byte)((uint8_t *)&DAT_000f90e0)[IO8(0x3c102) & 7];
    if (uVar2 != 0x38) {
      bVar1 = IO8(0x3c580) & 0xef;
    }
    IO8(0x3c580) = bVar1;
    uVar3 = (IO8(0x3c102) & 0xf8) >> 1;
    bVar1 = IO8(0x3c580);
    if (uVar3 < 0x21) {
      uVar2 = uVar2 - 8;
    }
    else {
      uVar2 = (uVar2 + uVar3) - 0x28;
    }
  }
  IO8(0x3c580) = bVar1;
  IO16(0x3c598) = (short)uVar2;
  return uVar2;
}

/* @k10d compute_offset_difference @ 0x000c1664
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes the difference between a scaled value from ae_update_mode_indexed_state and a
 *   value from ae_compute_flag_based_value, storing the result in _DAT_0003c59a.
 * summary:
 *   Calls ae_update_mode_indexed_state and ae_compute_flag_based_value to obtain two integer
 *   ae_values. The first value is right-shifted by 1 after adding 0xa0. If the scaled value is
 *   less than the second value, _DAT_0003c59a is set to 0; otherwise, it is set to the
 *   difference between the two ae_values (cast to short).
 * @end */
int __attribute__((noinline, noipa)) ae_compute_offset_difference(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ae_update_mode_indexed_state();
  uVar2 = iVar1 + 0xa0U >> 1;
  iVar1 = ae_compute_flag_based_value();
  if ((int)uVar2 < iVar1) {
    iVar1 = 0;
  }
  else {
    iVar1 = uVar2 - iVar1;
  }
  IO16(0x3c59a) = (short)iVar1;
  return iVar1;
}

/* @k10d compute_and_write_scaled_value @ 0x000c168e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Scales the return value of ae_compute_flag_based_value by 3/4, adds 0x5c, and passes the
 *   result to clamp_value_to_range_000d9ac0 with constants 0x1c and DAT_0003c578.
 * summary:
 *   The function calls ae_compute_flag_based_value to obtain an integer value. It performs a
 *   fixed-point multiplication by 3 (via shift and add) and adds the offset 0x5c. The
 *   resulting short value is passed as the first argument to clamp_value_to_range_000d9ac0,
 *   along with the constant 0x1c and the global DAT_0003c578. The specific roles of the
 *   callees and the global are unknown.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_compute_and_write_scaled_value(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = ae_compute_flag_based_value();
  uVar2 = afs_clamp_value_to_range((int)(short)((short)((uint)(iVar1 * 3) >> 2) + 0x5c),0x1c,IO8(0x3c578));
  return uVar2;
}

/* @k10d compute_flag_adjusted_offsets @ 0x000c16b2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes and stores four derived ae_values into DAT_0003c566 through DAT_0003c56b based on
 *   flag bits and offset constants.
 * summary:
 *   The function reads a base value from DAT_0003c483 and stores it in DAT_0003c566. It
 *   computes a second value in DAT_0003c568 by adding either DAT_0003c48a or 0x40 to the
 *   base, depending on bit 5 of DAT_0003c4de. This value is copied to DAT_0003c56a and
 *   DAT_0003c56b. If bit 6 of DAT_0003c4de is clear, DAT_0003c56a and DAT_0003c56b are
 *   adjusted by subtracting DAT_0003c48d, and DAT_0003c56a may be further incremented by
 *   DAT_0003c567 if bit 0 of DAT_0003c589 is set. No MMIO writes or function calls are
 *   observed.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_flag_adjusted_offsets(void)

{
  IO8(0x3c566) = IO8(0x3c483);
  if ((BITS8(0x3c4de).b5 == 0)) {
    IO8(0x3c568) = IO8(0x3c483) + IO8(0x3c48a);
  }
  else {
    IO8(0x3c568) = IO8(0x3c483) + '@';
  }
  IO8(0x3c56a) = IO8(0x3c568);
  IO8(0x3c56b) = IO8(0x3c568);
  if ((BITS8(0x3c4de).b6 == 0)) {
    IO8(0x3c56a) = IO8(0x3c568) - IO8(0x3c48d);
    IO8(0x3c56b) = IO8(0x3c568) - IO8(0x3c48d);
    if ((BITS8(0x3c589).b0 != 0)) {
      IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
    }
  }
  return;
}

/* @k10d clear_flag_and_conditional_call @ 0x000c1726
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears a global flag and conditionally calls two other functions based on bit 5 of
 *   another global.
 * summary:
 *   The function sets DAT_0003c569 to 0. It then checks if bit 5 (0x20) is set in
 *   DAT_0003c4d0. If the bit is set, it calls ae_lookup_table_entry_by_index and
 *   ae_apply_signed_value_mode. The roles of the global variables and the callees are not
 *   known from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_flag_and_conditional_call(void)

{
  IO8(0x3c569) = 0;
  if ((BITS8(0x3c4d0).b5 != 0)) {
    ae_lookup_table_entry_by_index();
    ae_apply_signed_value_mode(__frv_reg_unset(4));
  }
  return;
}

/* @k10d lookup_table_entry_by_index @ 0x000c1740
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns a byte from one of two lookup tables based on a mode flag and a clamped index.
 * summary:
 *   The function reads a mode flag from DAT_0003c44a and an index from DAT_0003c041. It
 *   clamps the index to a maximum of 4 or 2 depending on the flag, then uses DAT_0003c3c4
 *   as a row offset to index into either the table at 0x000f90f8 (stride 6) or 0x000f90e8
 *   (stride 4). It returns the byte at the calculated offset. No callees are present.
 * @end */
uint8_t __attribute__((noinline, noipa)) ae_lookup_table_entry_by_index(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)IO8(0x3c041);
  if (IO8(0x3c44a) == '\x02') {
    if (4 < uVar2) {
      uVar2 = 4;
    }
    uVar1 = ((uint8_t *)&DAT_000f90f8)[uVar2 + (uint)IO8(0x3c3c4) * 6];
  }
  else {
    if (2 < uVar2) {
      uVar2 = 2;
    }
    uVar1 = ((uint8_t *)&DAT_000f90e8)[uVar2 + (uint)IO8(0x3c3c4) * 4];
  }
  return uVar1;
}

/* @k10d apply_signed_value_mode @ 0x000c177e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Selects a transformation of DAT_0003c452 based on param_1 and passes the result to
 *   ae_adjust_clamped_counters.
 * summary:
 *   The function branches on param_1 (0-4) to compute a value from DAT_0003c452 (double,
 *   identity, zero, negate, or double-negate) and stores it in DAT_0003c569. It then calls
 *   ae_adjust_clamped_counters with a flag (1 or 0) and the computed value. If param_1 is >=5
 *   and bit 1 of DAT_0003c4de is set, it copies DAT_0003c47d to DAT_0003c496. The role of
 *   the DAT globals and ae_adjust_clamped_counters is not determinable from the provided
 *   context.
 * @end */
void __attribute__((noinline, noipa)) ae_apply_signed_value_mode(int param_1)

{
  if (param_1 == 0) {
    IO8(0x3c569) = IO8(0x3c452) << 1;
    ae_adjust_clamped_counters(1,(uint)IO8(0x3c452) << 1);
  }
  else if (param_1 == 1) {
    IO8(0x3c569) = IO8(0x3c452);
    ae_adjust_clamped_counters(1,IO8(0x3c452));
  }
  else if (param_1 == 2) {
    ae_adjust_clamped_counters(1,0);
  }
  else if (param_1 == 3) {
    IO8(0x3c569) = -IO8(0x3c452);
    ae_adjust_clamped_counters(0,IO8(0x3c452));
  }
  else if (param_1 == 4) {
    IO8(0x3c569) = IO8(0x3c452) * -2;
    ae_adjust_clamped_counters(0,(uint)IO8(0x3c452) << 1);
  }
  else if ((BITS8(0x3c4de).b1 != 0)) {
    IO8(0x3c496) = IO8(0x3c47d);
  }
  return;
}

/* @k10d adjust_clamped_counters @ 0x000c180a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates several byte-sized counters by adding or subtracting param_2, applying clamping
 *   via clamp_value_to_range_000d9ac0 based on flag states.
 * summary:
 *   The function branches on bits in DAT_0003c58b and DAT_0003c4de to determine which
 *   globals to modify. It adjusts DAT_0003c568, DAT_0003c56a, DAT_0003c56b, DAT_0003c496,
 *   and DAT_0003c497 by adding or subtracting the low byte of param_2 (sign determined by
 *   param_1). When specific flags are set, it calls clamp_value_to_range_000d9ac0 to clamp
 *   the resulting ae_values against limits stored in other globals (e.g., 0x1c, 0xa4,
 *   DAT_0003c576, DAT_0003c577).
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_counters(int param_1,uint param_2)

{
  signed char cVar1;
  signed char cVar2;
  
  cVar2 = (signed char)param_2;
  if ((BITS8(0x3c58b).b0 == 0)) {
    if ((BITS8(0x3c4de).b1 == 0)) {
      if (param_1 == 0) {
        IO8(0x3c568) = IO8(0x3c568) - cVar2;
      }
      else {
        IO8(0x3c568) = IO8(0x3c568) + cVar2;
      }
    }
    else if (IO8(0x3c440) == '\x11') {
      if (param_1 == 0) {
        cVar2 = -cVar2;
      }
      IO8(0x3c496) = IO8(0x3c47d) + cVar2;
      IO8(0x3c496) = afs_clamp_value_to_range(IO8(0x3c496),0x1c,0xa4);
    }
    else if ((BITS8(0x3c4df).b3 == 0)) {
      if ((param_2 & 1) == 1) {
        cVar2 = (signed char)(param_2 >> 1) + '\x01';
      }
      else {
        cVar2 = (signed char)(param_2 >> 1);
      }
      cVar1 = (signed char)(param_2 >> 1);
      if (param_1 == 0) {
        cVar1 = -cVar1;
        cVar2 = -cVar2;
      }
      IO8(0x3c497) = IO8(0x3c480) + cVar2;
      IO8(0x3c496) = IO8(0x3c47d) + cVar1;
      IO8(0x3c497) = afs_clamp_value_to_range(IO8(0x3c497),IO8(0x3c576),IO8(0x3c577));
      IO8(0x3c496) = afs_clamp_value_to_range(IO8(0x3c496),0x1c,0xa4);
    }
    else {
      if (param_1 == 0) {
        cVar2 = -cVar2;
      }
      IO8(0x3c497) = IO8(0x3c480) + cVar2;
      IO8(0x3c497) = afs_clamp_value_to_range(IO8(0x3c497),IO8(0x3c576),IO8(0x3c577));
    }
  }
  else {
    if ((BITS8(0x3c4de).b1 != 0)) {
      if (IO8(0x3c440) == '\x11') {
        IO8(0x3c496) = IO8(0x3c47d);
      }
      else {
        IO8(0x3c496) = IO8(0x3c47d);
        IO8(0x3c497) = IO8(0x3c480);
      }
    }
    if (param_1 == 0) {
      IO8(0x3c56a) = IO8(0x3c56a) - cVar2;
      IO8(0x3c56b) = IO8(0x3c56b) - cVar2;
    }
    else {
      IO8(0x3c56a) = IO8(0x3c56a) + cVar2;
      IO8(0x3c56b) = IO8(0x3c56b) + cVar2;
    }
  }
  return;
}

/* @k10d FUN_000c1954 @ 0x000c1954
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_conditional_compute_adjusted_offset(void)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  bool bVar4;
  
  BITS8(0x3c580).b0 = 0;
  bVar4 = false;
  if ((((BITS8(0x3c193).b0 != 0)) && ((IO8(0x3c18f) & 0xe0) == DAT_000f9ddc)) &&
     ((IO8(0x3c190) & 0xc0) == 0x40)) {
    bVar1 = IO8(0x3c10c) & 3;
    uVar2 = (IO8(0x3c10a) & 7) >> 1;
    uVar3 = 0;
    if ((BITS8(0x3c127).b3 == 0)) {
      if (((BITS8(0x3c127).b2 == 0)) || ((BITS8(0x3f324).b2 == 0))) {
        bVar4 = true;
      }
      else if ((BITS8(0x3c126).b1 == 0)) {
        bVar1 = 0;
        uVar2 = 0;
      }
    }
    else if ((BITS8(0x3c126).b3 == 0)) {
      uVar3 = 1;
    }
    else {
      bVar4 = (BITS8(0x3f324).b3 == 0);
    }
    if (!bVar4) {
      IO16(0x3c562) =
           ae_compute_adjusted_offset(((IO8(0x3c190) & 0x3f) << 2 | IO8(0x3c18f) & 3) + (uint)IO8(0x3c568) + -8,
                        bVar1,uVar2,uVar3);
    }
  }
  return;
}
