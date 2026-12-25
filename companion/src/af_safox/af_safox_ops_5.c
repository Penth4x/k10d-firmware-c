/* af_safox_ops_5.c - Companion SAFOX VIII AF Operations Part 5 (0xd3bfa..0xd4ece)
 * Consolidated from 29 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d adjust_byte_counter_by_mode @ 0x000d3bfa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Adjusts a signed byte counter based on the low nibble of a mode byte and a signed half-
 *   value.
 * summary:
 *   Reads the low nibble of DAT_0003cb9b; if it is 9 or 6, subtracts 5 from DAT_0003cc93
 *   and sets DAT_0003cc94 to 5 or 0xfb respectively. If bit 2 of DAT_0003ce06 is set and
 *   bit 6 of DAT_0003cbef is clear, it halves the signed value in DAT_0003cc95 (rounding
 *   toward zero) and subtracts the absolute result from the original DAT_0003cc93. No
 *   callees are invoked.
 * @end */
void adjust_byte_counter_by_mode(void)

{
  signed char cVar1;
  int iVar2;
  
  cVar1 = IO8(0x3cc93);
  if ((IO8(0x3cb9b) & 0xf) == 9) {
    IO8(0x3cc94) = 5;
    IO8(0x3cc93) = IO8(0x3cc93) + -5;
  }
  else {
    IO8(0x3cc94) = 0;
  }
  if ((IO8(0x3cb9b) & 0xf) == 6) {
    IO8(0x3cc94) = 0xfb;
    IO8(0x3cc93) = IO8(0x3cc93) + -5;
  }
  if (((BITS8(0x3ce06).b2 != 0)) && ((BITS8(0x3cbef).b6 == 0))) {
    iVar2 = (int)IO8(0x3cc95);
    if (IO8(0x3cc95) < '\0') {
      iVar2 = iVar2 + -1;
    }
    iVar2 = iVar2 >> 1;
    IO8(0x3cc94) = (undefined1)iVar2;
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    IO8(0x3cc93) = cVar1 - (signed char)iVar2;
  }
  return;
}

/* @k10d accumulate_signed_delta @ 0x000d3c6c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a signed offset from two DAT ae_values and adds it to a running accumulator.
 * summary:
 *   The function calculates the difference between _DAT_0003f24e and _DAT_0003cd78,
 *   adjusting the sign based on the state of DAT_0003f1b2. It applies scaling factors
 *   (DAT_0003cd48/49) and clamps the result using thresholds in DAT_0003f1b3-f1b5 before
 *   calling unsigned_divide. The final result is stored in _DAT_0003cc28 and added to the
 *   accumulator at _DAT_0003cbf0.
 * @end */
void accumulate_signed_delta(void)

{
  short sVar2;
  int iVar1;
  uint uVar3;
  ushort uVar4;
  short sVar5;
  
  uVar4 = 0;
  if (IO8(0x3f1b2) == 0) {
    sVar2 = IO16(0x3f24e) - IO16(0x3cd78);
    uVar3 = 0x2a;
  }
  else {
    uVar3 = 1;
    sVar2 = IO16(0x3cd78) - IO16(0x3f24e);
  }
  iVar1 = (int)sVar2;
  if (iVar1 < 0) {
    iVar1 = (int)-sVar2;
    if (IO8(0x3f1b2) != 0) {
      uVar3 = (uint)IO8(0x3f1b3);
      sVar5 = (short)(uVar3 * 3 >> 1);
      if (sVar5 < iVar1) {
        iVar1 = (int)(short)(-sVar2 - sVar5);
        uVar3 = (uint)IO8(0x3f1b2);
        uVar4 = (ushort)((uint)IO8(0x3cd49) * 3 >> 2);
      }
      else {
        uVar4 = 0;
      }
    }
    IO16(0x3cc28) = unsigned_divide(iVar1 * (uint)IO8(0x3cd49) >> 1,uVar3);
    IO16(0x3cc28) = uVar4 + IO16(0x3cc28);
  }
  else {
    if (IO8(0x3f1b2) != 0) {
      uVar3 = (uint)IO8(0x3f1b4);
      if (iVar1 < (short)(ushort)IO8(0x3f1b4)) {
        uVar4 = 0;
      }
      else {
        iVar1 = (int)(short)(sVar2 - (ushort)IO8(0x3f1b4));
        uVar3 = (uint)IO8(0x3f1b5);
        uVar4 = (ushort)(IO8(0x3cd48) >> 1);
      }
    }
    sVar2 = unsigned_divide(iVar1 * (uint)IO8(0x3cd48) >> 1,uVar3);
    IO16(0x3cc28) = -(uVar4 + sVar2);
  }
  IO16(0x3cbf0) = IO16(0x3cbf0) + IO16(0x3cc28);
  return;
}

/* @k10d compute_two_derived_values_000d3d56 @ 0x000d3d56
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes two 16-bit ae_values from global state and passes them to a helper function.
 * summary:
 *   The function reads flags and data from the 0x0003c1xx region. It performs arithmetic
 *   operations involving multiplication, shifting, and addition to derive two 16-bit ae_values
 *   stored at 0x0003cc70 and 0x0003cc72. It also stores offsets at 0x0003cc78 and
 *   0x0003cc7a. Finally, it calls apply_signed_offset_pair twice with pointers to the
 *   computed ae_values.
 * @end */
void af_safox_write_3cc70(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((BITS8(0x3ce00).b0 != 0)) {
    if ((IO8(0x3c101) & 4) == 0) {
      uVar2 = 1;
    }
    else if ((IO8(0x3c101) & 0x20) == 0) {
      uVar2 = IO8(0x3c102) & 7;
    }
    else {
      uVar2 = 7;
    }
    bVar1 = ((uint8_t *)&DAT_000fb304)[uVar2];
    uVar2 = (uint)bVar1;
    uVar4 = IO8(0x3c104) & 0xf;
    uVar3 = 3 - ((IO8(0x3c106) & 0x60) >> 5);
    if ((BITS8(0x3c581).b5 == 0)) {
      IO16(0x3cc70) =
           ((short)(uVar2 * 3 >> (uVar3 & 0x1f)) + 0x40) -
           ((short)(uVar2 * uVar4 >> (uVar3 & 0x1f)) + (short)((IO8(0x3c104) & 0xf0) >> 1));
    }
    else {
      IO16(0x3cc70) =
           ((ushort)bVar1 * 3 + 0x40) - ((IO8(0x3c106) & 0x1f) * 4 + (ushort)bVar1 * (short)uVar4);
    }
    IO16(0x3cc78) = (IO8(0x3c105) & 0x1f) << 3;
    uVar4 = IO8(0x3c115) & 0xf;
    uVar3 = 3 - ((IO8(0x3c117) & 0x60) >> 5);
    if ((BITS8(0x3c581).b5 == 0)) {
      IO16(0x3cc72) =
           ((short)(uVar2 * 3 >> (uVar3 & 0x1f)) + 0x40) -
           ((short)(uVar2 * uVar4 >> (uVar3 & 0x1f)) + (short)((IO8(0x3c115) & 0xf0) >> 1));
    }
    else {
      IO16(0x3cc72) =
           ((ushort)bVar1 * 3 + 0x40) - ((IO8(0x3c117) & 0x1f) * 4 + (ushort)bVar1 * (short)uVar4);
    }
    IO16(0x3cc72) =
          IO16(0x3cc72) + (short)*(const uint *)(0xfb30c + (uint)(IO8(0x3c118) >> 6) * 4);
    IO16(0x3cc7a) = (IO8(0x3c116) & 0x1f) << 3;
    apply_signed_offset_pair((volatile void *)&DAT_0003cc70);
    apply_signed_offset_pair((volatile void *)&DAT_0003cc78);
  }
  return;
}

/* @k10d apply_signed_offset_pair @ 0x000d3ea4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Adds two signed 16-bit offsets, derived from a global config word, to the first two
 *   shorts of a 4-short structure.
 * summary:
 *   Reads the first two shorts of param_1, computes their signed difference, and scales it
 *   by the low and high nibbles of DAT_0003f476 to produce two offset ae_values. These offsets
 *   are added back to the original ae_values and stored in param_1[2] and param_1[3]. The
 *   function has no callees and only modifies the input structure.
 * @end */
void apply_signed_offset_pair(volatile short *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  
  iVar3 = (int)*param_1;
  iVar2 = (int)param_1[1];
  iVar1 = iVar2 - iVar3;
  if (iVar2 < iVar3) {
    iVar1 = -iVar1;
  }
  sVar4 = (short)(iVar1 * (IO8(0x3f476) & 0xf) >> 4);
  sVar5 = (short)(iVar1 * (IO8(0x3f476) & 0xf0) >> 8);
  if (iVar2 < iVar3) {
    sVar4 = -sVar4;
    sVar5 = -sVar5;
  }
  param_1[2] = *param_1 + sVar5;
  param_1[3] = param_1[1] + sVar4;
  return;
}

/* @k10d accumulate_dat_0003cbf0 @ 0x000d3efc
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Adds DAT_0003cc2a to DAT_0003cbf0 after updating DAT_0003cc2a via clamp_signed_value.
 * summary:
 *   The function calls clamp_signed_value with the sum of DAT_0003cc2a and DAT_0003cd7a,
 *   stores the result back into DAT_0003cc2a, then adds that value to DAT_0003cbf0. No
 *   MMIO, no branches, no other side effects are visible. The roles of the three DAT
 *   globals and the callee are unknown, so the behavior is described mechanically only.
 * @end */
void af_safox_write_3cc2a(void)

{
  IO16(0x3cc2a) = clamp_signed_value((int)IO16(0x3cc2a) + (int)IO16(0x3cd7a));
  IO16(0x3cbf0) = IO16(0x3cbf0) + IO16(0x3cc2a);
  return;
}

/* @k10d accumulate_signed_offset_adjustments @ 0x000d3f30
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a signed offset adjustment from table lookups and arithmetic, then adds it to
 *   a running accumulator.
 * summary:
 *   The function initializes a local accumulator (_DAT_0003cc2c) from _DAT_0003cd40. It
 *   performs two conditional adjustments: first, a table-driven lookup based on flags in
 *   DAT_0003cbef and ae_values in a 0x10-byte table at 0x3f1a0, calling clamp_signed_value;
 *   second, a calculation involving DAT_0003cd47 and DAT_0003ccd6, calling
 *   divide_two_integers if a specific condition is met. The final accumulated value is
 *   added to _DAT_0003cbf0. The specific hardware or subsystem context is not determinable
 *   from the pseudocode alone.
 * @end */
void accumulate_signed_offset_adjustments(void)

{
  signed char *pcVar1;
  short sVar3;
  uint uVar2;
  int iVar4;
  uint uVar5;
  signed char cVar6;
  int iVar7;
  int iVar8;
  
  IO16(0x3cc2c) = IO16(0x3cd40) + -0x100;
  if ((BITS8(0x3cbef).b5 == 0)) {
    iVar7 = (int)IO16(0x3f24c) + (int)IO16(0x3f1be) >> 2;
    iVar8 = 0;
    iVar4 = 0;
    do {
      pcVar1 = (signed char *)(iVar4 + 0x3f1a0);
      cVar6 = IO8(0x3c12b);
      if (((*pcVar1 != '\x01') && (cVar6 = IO8(0x3c12a), *pcVar1 != '\x02')) &&
         (cVar6 = IO8(0x3c113), *pcVar1 != '\x04')) break;
      if ((*(signed char *)(iVar4 + 0x3f1a1) != '\0') && (*(signed char *)(iVar4 + 0x3f1a1) == cVar6)) {
        iVar7 = iVar7 + ((int)*(short *)(iVar8 * 4 + 0x3f1a2) >> 2);
        break;
      }
      iVar8 = iVar8 + 1;
      iVar4 = iVar4 + 4;
    } while (iVar4 < 0x10);
    if (((BITS8(0x3f3e1).b7 == 0)) && (IO16(0x3cef0) < 9)) {
      iVar7 = iVar7 - (uint)IO8(0x3f1bc);
    }
    sVar3 = clamp_signed_value(iVar7);
    IO16(0x3cc2c) = IO16(0x3cc2c) + sVar3;
  }
  if (((BITS8(0x3f25a).b0 != 0)) && ((BITS8(0x3cbef).b5 == 0))) {
    uVar5 = (uint)(IO8(0x3cd47) >> 1);
    uVar2 = IO8(0x3ccd6) + 2;
    if ((uVar2 < uVar5) && (((IO8(0x3cb9b) & 0x1f) == 0x15 || ((BITS8(0x3cbd4).b1 != 0))))) {
      uVar2 = uVar5 - uVar2;
      iVar4 = (int)IO8(0x3cd2a);
    }
    else if ((uVar2 < uVar5) || (((IO8(0x3cb9b) & 0x1f) != 0x1a && ((BITS8(0x3cbd4).b1 == 0))))) {
      iVar4 = 0;
    }
    else {
      uVar2 = uVar2 - uVar5;
      iVar4 = (int)IO8(0x3cd2b);
    }
    if (iVar4 < 0) {
      sVar3 = divide_two_integers(uVar2 * iVar4 * 4,IO8(0x3cd47));
      IO16(0x3cc2c) = IO16(0x3cc2c) + sVar3;
    }
  }
  IO16(0x3cbf0) = IO16(0x3cbf0) + IO16(0x3cc2c);
  return;
}

/* @k10d accumulate_signed_offset @ 0x000d4098
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Adds a signed offset derived from DAT_0003cd42 and clamp_signed_value to the
 *   accumulator DAT_0003cbf0.
 * summary:
 *   Reads a 16-bit value from DAT_0003cd42, calls clamp_signed_value on DAT_0003cc2e, then
 *   computes (uVar1*2 - 0x100) - result and stores it back to DAT_0003cc2e. The computed
 *   value is added to the accumulator DAT_0003cbf0. The role of the DAT globals and
 *   clamp_signed_value is not determinable from the given information.
 * @end */
void accumulate_signed_offset(void)

{
  ushort uVar1;
  
  uVar1 = (ushort)IO8(0x3cd42);
  IO16(0x3cc2e) = clamp_signed_value((int)IO16(0x3cc2e));
  IO16(0x3cc2e) = (uVar1 * 2 + -0x100) - IO16(0x3cc2e);
  IO16(0x3cbf0) = IO16(0x3cbf0) + IO16(0x3cc2e);
  return;
}

/* @k10d accumulate_shifted_samples @ 0x000d40d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Accumulates a variable number of 16-bit samples from a rotating buffer and right-shifts
 *   the sum.
 * summary:
 *   The function checks several flag bits in DAT_0003cbef and DAT_0003c021. If a specific
 *   condition is met, it calls clear_six_word_globals_000d41b0. It then extracts a shift
 *   amount from DAT_0003f258, rotates a 4-slot buffer of 16-bit ae_values (DAT_0003cc80-0x86),
 *   and sums a number of slots determined by the shift amount. The sum is right-shifted by
 *   the shift amount and stored in DAT_0003cbf0. This pattern is characteristic of a moving
 *   average or low-pass filter implementation.
 * @end */
void __attribute__((noinline)) accumulate_shifted_samples(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if ((((BITS8(0x3cbef).b6 != 0)) || ((BITS8(0x3c021).b0 != 0))) && (IO8(0x3cc90) != 0)) {
    af_safox_write_3cc80();
  }
  if ((((BITS8(0x3c021).b0 == 0)) &&
      (bVar1 = (byte)(((uint)IO8(0x3f258) << 0x1a) >> 0x1e), IO8(0x3cc91) = bVar1, bVar1 != 0)) &&
     (bVar1 != 3)) {
    IO8(0x3cc91) = bVar1 << 1;
    if (IO8(0x3cc90) == 0) {
      IO16(0x3cc80) = IO16(0x3cbf0);
      IO16(0x3cc82) = IO16(0x3cbf0);
      IO16(0x3cc84) = IO16(0x3cbf0);
    }
    IO16(0x3cc86) = IO16(0x3cc84);
    IO16(0x3cc84) = IO16(0x3cc82);
    IO16(0x3cc82) = IO16(0x3cc80);
    IO16(0x3cc80) = IO16(0x3cbf0);
    if (IO8(0x3cc90) < 4) {
      IO8(0x3cc90) = IO8(0x3cc90) + 1;
    }
    if (bVar1 != 0) {
      iVar2 = 0;
      do {
        iVar3 = iVar3 + (short)IO16(0x3cc80 + iVar2);
        iVar2 = iVar2 + 2;
      } while (iVar2 < (int)((uint)IO8(0x3cc91) * 2));
    }
    IO16(0x3cbf0) = (undefined2)(iVar3 >> bVar1);
  }
  return;
}

/* @k10d clear_six_word_globals_000d41b0 @ 0x000d41b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeroes six consecutive 16-bit/32-bit global variables at 0x3cc80-0x3cc91.
 * summary:
 *   The function writes zero to _DAT_0003cc80, _DAT_0003cc82, _DAT_0003cc84, _DAT_0003cc86,
 *   DAT_0003cc90, and DAT_0003cc91. It has no arguments, no return value, and no callees.
 *   The role of these specific globals is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noipa)) af_safox_write_3cc80(void)

{
  IO16(0x3cc80) = 0;
  IO16(0x3cc82) = 0;
  IO16(0x3cc84) = 0;
  IO16(0x3cc86) = 0;
  IO8(0x3cc90) = 0;
  IO8(0x3cc91) = 0;
  return;
}

/* @k10d rotate_and_average_four_values @ 0x000d41dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Rotates a 4-element 16-bit ring buffer and stores the average of the four ae_values.
 * summary:
 *   Selects a source value from DAT_0003c056 or DAT_0003c07a based on the flag at
 *   DAT_0003f1b2. If the buffer at DAT_0003cd70 is zero, it initializes all four slots with
 *   the source value. It then shifts the buffer contents (cd74->cd76, cd72->cd74,
 *   cd70->cd72) and inserts the new source value at cd70. Finally, it calculates the
 *   arithmetic mean of the four ae_values and stores it at DAT_0003cd78. No MMIO or external
 *   calls are made.
 * @end */
void rotate_and_average_four_values(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = IO16(0x3c056);
  if (IO8(0x3f1b2) != '\0') {
    uVar4 = IO16(0x3c07a);
  }
  if (IO16(0x3cd70) == 0) {
    IO16(0x3cd70) = uVar4;
    IO16(0x3cd72) = uVar4;
    IO16(0x3cd74) = uVar4;
  }
  uVar3 = IO16(0x3cd74);
  uVar2 = IO16(0x3cd72);
  uVar1 = IO16(0x3cd70);
  IO16(0x3cd76) = IO16(0x3cd74);
  IO16(0x3cd74) = IO16(0x3cd72);
  IO16(0x3cd72) = IO16(0x3cd70);
  IO16(0x3cd70) = uVar4;
  IO16(0x3cd78) = (short)((uint)uVar4 + (uint)uVar1 + (uint)uVar2 + (uint)uVar3 >> 2);
  return;
}

/* @k10d clear_four_word_block @ 0x000d4242
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes zero to four consecutive 16-bit words in a data segment.
 * summary:
 *   The function sets four adjacent 16-bit globals (_DAT_0003cd70 through _DAT_0003cd76) to
 *   zero. It has no arguments, no return value, and no callees. The role of the data block
 *   is not determinable from the pseudocode alone.
 * @end */
void clear_four_word_block(void)

{
  IO16(0x3cd70) = 0;
  IO16(0x3cd72) = 0;
  IO16(0x3cd74) = 0;
  IO16(0x3cd76) = 0;
  return;
}

/* @k10d rotate_and_average_three_values @ 0x000d425e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Rotates three 16-bit ae_values stored in consecutive globals and stores their average in a
 *   fourth global.
 * summary:
 *   If the first of three globals (_DAT_0003cee8) is zero, all three are initialized from
 *   _DAT_0003c07c. The function then shifts the three ae_values down by one position
 *   (cee8<-c07c, ceea<-cee8, ceec<-ceea, ceee<-old ceec) and computes the arithmetic mean
 *   of the three original ae_values, storing the result in _DAT_0003cef0. No callees are
 *   invoked; the operation is purely on these adjacent 16-bit data words.
 * @end */
void rotate_and_average_three_values(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (IO16(0x3cee8) == 0) {
    IO16(0x3cee8) = IO16(0x3c07c);
    IO16(0x3ceea) = IO16(0x3c07c);
    IO16(0x3ceec) = IO16(0x3c07c);
  }
  uVar3 = IO16(0x3ceec);
  uVar2 = IO16(0x3ceea);
  uVar1 = IO16(0x3cee8);
  IO16(0x3ceee) = IO16(0x3ceec);
  IO16(0x3ceec) = IO16(0x3ceea);
  IO16(0x3ceea) = IO16(0x3cee8);
  IO16(0x3cee8) = IO16(0x3c07c);
  IO16(0x3cef0) = (short)((uint)IO16(0x3c07c) + (uint)uVar1 + (uint)uVar2 + (uint)uVar3 >> 2);
  return;
}

/* @k10d clear_four_word_globals @ 0x000d42ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets four consecutive 16-bit global variables to zero.
 * summary:
 *   The function writes zero to four adjacent 16-bit data locations (_DAT_0003cee8 through
 *   _DAT_0003ceee). It has no parameters, no return value, and no callees. The specific
 *   role of these globals is not determinable from the provided pseudocode.
 * @end */
void clear_four_word_globals(void)

{
  IO16(0x3cee8) = 0;
  IO16(0x3ceea) = 0;
  IO16(0x3ceec) = 0;
  IO16(0x3ceee) = 0;
  return;
}

/* @k10d FUN_000d42d6 @ 0x000d42d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline)) af_safox_write_3c565(int param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if (param_1 != 0) {
    bVar1 = IO8(0x3c565);
    if (IO8(0x3c565) == 0) {
      bVar1 = IO8(0x3c576);
    }
    uVar3 = bVar1 - 0x4c;
    if (((int)uVar3 < 0) || ((IO8(0x3f4ba) != 0 && (uVar3 < IO8(0x3f4ba))))) {
      uVar3 = 0;
    }
    else if (IO8(0x3f4bb) < uVar3) {
      uVar3 = (uint)IO16(0x3f4b8);
    }
    else {
      uVar3 = (param_1 * uVar3 >> 3) - (uint)IO8(0x3f4bc) >> 2;
    }
    iVar2 = -uVar3;
  }
  return iVar2;
}

/* @k10d reset_state_and_dispatch @ 0x000d433a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears several state flags and calls one of two handlers based on a 4-bit field.
 * summary:
 *   The function checks bit 7 of DAT_0003f282 to decide whether to copy DAT_0003cc6e or
 *   zero it into DAT_0003cc6f. It then clears DAT_0003cc6e, masks DAT_0003cbef to 0xf0, and
 *   zeros _DAT_0003ce82. Finally, it branches on the lower 4 bits of DAT_0003cf0e to call
 *   either poll_status_and_dispatch_event or compare_two_16bit_values.
 * @end */
void reset_state_and_dispatch(void)

{
  if ((BITS8(0x3f282).b7 == 0)) {
    IO8(0x3cc6f) = IO8(0x3cc6e);
  }
  else {
    IO8(0x3cc6f) = 0;
  }
  IO8(0x3cc6e) = 0;
  IO8(0x3cbef) = IO8(0x3cbef) & 0xf0;
  IO16(0x3ce82) = 0;
  if ((IO8(0x3cf0e) & 0xf) == 0) {
    poll_status_and_dispatch_event();
  }
  else {
    compare_two_16bit_values(__frv_reg_unset(4));
  }
  return;
}

/* @k10d compare_two_16bit_values @ 0x000d4380
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads two 16-bit ae_values from a table, compares them, and calls a handler if they differ
 *   by more than 0x18.
 * summary:
 *   The function loads two indices from DAT_0003cf0c and DAT_0003cf0d, uses
 *   update_status_flags_and_write_state to resolve them, and reads 16-bit ae_values from a
 *   table at 0x3cc32. It applies conditional overrides based on flags in DAT_0003cb80,
 *   DAT_0003cbb7, and DAT_0003cb9b. If both ae_values are negative, it calls
 *   clear_six_word_globals_000d41b0; otherwise, it calculates the absolute difference and
 *   calls update_short_at_offset_0x3cbf2, load_two_byte_pair_from_table,
 *   update_state_flags_and_copy_params, and compute_signed_product_with_offset if the
 *   difference is significant or the ae_values are ordered in a specific way.
 * @end */
void compare_two_16bit_values(int param_1)

{
  bool bVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    ushort uStack_20;
    uint16_t uStack_1e;
    ushort uStack_1c;
    ushort uStack_1a;
  } frame_;
  int iVar6;
  
  uVar4 = (uint)DAT_0003cf0c;
  uVar3 = (uint)DAT_0003cf0d;
  iVar6 = 4;
  do {
    iVar5 = iVar6 + -1;
    bVar1 = 0 < iVar6;
    *(uint8_t *)((int)&frame_.uStack_1e + iVar6 + 1) = *(uint8_t *)(iVar6 + 0xfb367);
    iVar6 = iVar5;
  } while (bVar1 && iVar5 != 0);
  frame_.uStack_20 = 0xffff;
  frame_.uStack_1e = 0xffff;
  frame_.uStack_1c = 0;
  frame_.uStack_1a = 0;
  if (((param_1 != 4) && (param_1 != 8)) && (update_status_flags_and_write_state(uVar4), (DAT_0003cb80 & 1) != 0)) {
    frame_.uStack_20 = *(ushort *)(uVar4 * 2 + 0x3cc32);
    frame_.uStack_1c = _DAT_0003ccd4;
    if ((DAT_0003cb80 == 0x1f) && ((DAT_0003cbb7 & 0x10) == 0)) {
      if ((DAT_0003cb9b & 0x1f) != 0x1f) {
        frame_.uStack_20 = 0x7fe6;
      }
    }
    else {
      frame_.uStack_20 = 0x7fff;
    }
  }
  update_status_flags_and_write_state(uVar3);
  if ((DAT_0003cb80 & 1) != 0) {
    frame_.uStack_1e = *(ushort *)(uVar3 * 2 + 0x3cc32);
    frame_.uStack_1a = _DAT_0003ccd4;
    if ((DAT_0003cb80 == 0x1f) && ((DAT_0003cbb7 & 0x10) == 0)) {
      if ((DAT_0003cb9b & 0x1f) != 0x1f) {
        frame_.uStack_1e = 0x7fe6;
      }
    }
    else {
      frame_.uStack_1e = 0x7fff;
    }
  }
  iterate_and_call_subroutine();
  if (((short)frame_.uStack_20 < 0) && ((short)frame_.uStack_1e < 0)) {
    af_safox_write_3cc80();
  }
  else {
    if (frame_.uStack_1e < frame_.uStack_20) {
      uVar2 = frame_.uStack_20 - frame_.uStack_1e;
    }
    else {
      uVar2 = frame_.uStack_1e - frame_.uStack_20;
    }
    if (uVar2 < 0x19) {
      if (frame_.uStack_1a < frame_.uStack_1c) {
        uVar3 = uVar4;
      }
    }
    else if (frame_.uStack_20 < frame_.uStack_1e) {
      uVar3 = uVar4;
    }
    update_short_at_offset_0x3cbf2(uVar3);
    load_two_byte_pair_from_table(uVar3);
    update_state_flags_and_copy_params(uVar3);
    compute_signed_product_with_offset();
  }
  return;
}

/* @k10d iterate_and_call_subroutine @ 0x000d44bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls update_status_flags_and_write_state for a sequence of 20 ae_values (0-19) if
 *   specific flag conditions are met.
 * summary:
 *   The function checks three global flags (DAT_0003c3b1, DAT_0003f286, DAT_0003cbef). If
 *   the condition is true, it loops 4 times, calling update_status_flags_and_write_state
 *   with arguments 0 through 19 (skipping ae_values stored in DAT_0003cf0c and DAT_0003cf0d
 *   under certain conditions). It finally clears DAT_0003cb80. The specific role of
 *   update_status_flags_and_write_state is unknown.
 * @end */
void __attribute__((noipa)) iterate_and_call_subroutine(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (((IO8(0x3c3b1) == '\x01') && ((BITS8(0x3f286).b4 != 0))) || ((BITS8(0x3cbef).b5 != 0))) {
    uVar1 = 0;
    iVar3 = 4;
    do {
      if (((uVar1 != IO8(0x3cf0c)) && (uVar1 != IO8(0x3cf0d))) &&
         ((IO8(0x3cf0d) < 0x11 || (((int)uVar1 < 10 || (0xf < (int)uVar1)))))) {
        update_status_flags_and_write_state(uVar1);
      }
      uVar2 = uVar1 + 1;
      if (((uVar2 != IO8(0x3cf0c)) && (uVar2 != IO8(0x3cf0d))) &&
         ((IO8(0x3cf0d) < 0x11 || (((int)uVar2 < 10 || (0xf < (int)uVar2)))))) {
        update_status_flags_and_write_state(uVar2);
      }
      uVar2 = uVar1 + 2;
      if (((uVar2 != IO8(0x3cf0c)) && (uVar2 != IO8(0x3cf0d))) &&
         ((IO8(0x3cf0d) < 0x11 || (((int)uVar2 < 10 || (0xf < (int)uVar2)))))) {
        update_status_flags_and_write_state(uVar2);
      }
      uVar2 = uVar1 + 3;
      if (((uVar2 != IO8(0x3cf0c)) && (uVar2 != IO8(0x3cf0d))) &&
         ((IO8(0x3cf0d) < 0x11 || (((int)uVar2 < 10 || (0xf < (int)uVar2)))))) {
        update_status_flags_and_write_state(uVar2);
      }
      uVar2 = uVar1 + 4;
      if (((uVar2 != IO8(0x3cf0c)) && (uVar2 != IO8(0x3cf0d))) &&
         ((IO8(0x3cf0d) < 0x11 || (((int)uVar2 < 10 || (0xf < (int)uVar2)))))) {
        update_status_flags_and_write_state(uVar2);
      }
      uVar1 = uVar1 + 5;
      iVar3 = iVar3 + -1;
    } while (0 < iVar3);
    IO8(0x3cb80) = 0;
  }
  return;
}

/* @k10d update_short_at_offset_0x3cbf2 @ 0x000d45a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally reads and updates a 16-bit value at offset 0x3cbf2 of the object pointed
 *   to by param_1.
 * summary:
 *   The function checks several global flag bytes (DAT_0003cc90, DAT_0003cb80,
 *   DAT_0003ce07, DAT_0003ce08, DAT_0003f259) to determine if an update should occur. If
 *   conditions are met, it reads a short from param_1 + 0x3cbf2 into _DAT_0003cc82 and
 *   either copies it to _DAT_0003cc80 or computes an average with _DAT_0003cc80. Under
 *   specific sign-mismatch conditions, it writes the computed average back to param_1 +
 *   0x3cbf2. No callees are invoked.
 * @end */
void __attribute__((noipa)) update_short_at_offset_0x3cbf2(int param_1)

{
  if ((IO8(0x3cc90) == '\0') && (((BITS8(0x3cb80).b3 == 0) || ((BITS8(0x3ce07).b3 != 0))))) {
    param_1 = param_1 * 2;
    IO16(0x3cc82) = *(ushort *)(param_1 + 0x3cbf2);
    if (((BITS8(0x3ce07).b3 == 0)) || ((BITS8(0x3ce08).b6 != 0))) {
      IO16(0x3cc80) = *(ushort *)(param_1 + 0x3cbf2);
    }
    else {
      IO16(0x3cc84) = (short)((int)(short)IO16(0x3cc80) + (int)(short)IO16(0x3cc82) >> 1);
      if ((((BITS8(0x3f259).b3 != 0)) && (IO16(0x3cc84) < 1)) &&
         ((short)(IO16(0x3cc80) ^ IO16(0x3cc82)) < 0)) {
        *(short *)(param_1 + 0x3cbf2) = IO16(0x3cc84);
      }
    }
  }
  return;
}

/* @k10d poll_status_and_dispatch_event @ 0x000d4622
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Clears status bits, polls a 16-entry event queue with a timeout, and dispatches the
 *   first valid event to a handler chain.
 * summary:
 *   The function first calls update_status_flags_and_write_state 16 times to clear or
 *   initialize a series of state variables. It then clears specific bits in DAT_0003cb80
 *   and DAT_0003cbef. A loop polls DAT_0003cb80 and related bytes up to 16 times, waiting
 *   for a condition where bit 0 or bit 3 is set and bit 4 is clear. If the timeout is
 *   reached or a valid event is found, it calls check_keypad_state to retrieve an event ID.
 *   If the ID is valid and not 4, it calls select_min_value_from_table, then passes the
 *   result to update_short_at_offset_0x3cbf2, load_two_byte_pair_from_table, and
 *   update_state_flags_and_copy_params, finishing with compute_signed_product_with_offset.
 *   If bit 0 is not set, it calls clear_six_word_globals_000d41b0 instead.
 * @end */
void poll_status_and_dispatch_event(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0x11;
  do {
    update_status_flags_and_write_state(iVar2);
    update_status_flags_and_write_state(iVar2 + 1);
    update_status_flags_and_write_state(iVar2 + 2);
    iVar2 = iVar2 + 3;
    iVar3 = iVar3 + -3;
  } while (2 < iVar3);
  do {
    update_status_flags_and_write_state(iVar2);
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  IO8(0x3cb80) = IO8(0x3cb80) & 0xf6;
  IO8(0x3cbef) = IO8(0x3cbef) & 0xef;
  iVar2 = 0;
  while ((((bVar1 = IO8(0x3cb80), (*(byte *)(iVar2 + 0x3cb81) & 1) == 0 ||
           (bVar1 = IO8(0x3cb80) | 1, (*(byte *)(iVar2 + 0x3cb81) & 8) == 0)) ||
          ((*(byte *)(iVar2 + 0x3cbb8) & 0x10) != 0)) ||
         (((IO8(0x3cb80) = IO8(0x3cb80) | 9, bVar1 = IO8(0x3cb80), iVar2 == 0x10 || (iVar2 == 9)) ||
          ((BITS8(0x3f25a).b1 != 0)))))) {
    IO8(0x3cb80) = bVar1;
    iVar2 = iVar2 + 1;
    if (0x10 < iVar2) {
LAB_000d4698:
      if ((IO8(0x3cb80) & 1) == 0) {
        af_safox_write_3cc80();
      }
      else {
        iVar2 = check_keypad_state();
        if (-1 < iVar2) {
          if (iVar2 != 4) {
            iVar2 = select_min_value_from_table();
          }
          update_short_at_offset_0x3cbf2(iVar2);
          load_two_byte_pair_from_table(iVar2);
          update_state_flags_and_copy_params(iVar2);
          compute_signed_product_with_offset();
        }
      }
      return;
    }
  }
  IO8(0x3cbef) = IO8(0x3cbef) | 0x10;
  goto LAB_000d4698;
}

/* @k10d select_min_value_from_table @ 0x000d46cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Iterates through a table of 17 entries to find the index of the minimum value based on
 *   a comparison with a threshold.
 * summary:
 *   The function loops through 17 items, reading ae_values from a table at DAT_0003cc30 and
 *   applying conditional logic based on flags in DAT_0003cb80. It stores intermediate
 *   results in a local array. In a second phase, it compares these stored ae_values against a
 *   threshold (DAT_0003f471) to determine a final index, which is then passed to
 *   select_entry_by_threshold_000d4884. The logic appears to be a selection or minimization
 *   algorithm over a fixed-size dataset.
 * @end */
uint32_t __attribute__((noipa)) select_min_value_from_table(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  /* stock frame offsets 0x90..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint auStack_90[17];
    uint auStack_4c[11];
    uint auStack_20[3];
  } frame_;
  int iVar5;
  
  uVar9 = 0x12;
  iVar5 = 0x11;
  iVar4 = 0x22;
  iVar3 = 0x44;
  do {
    iVar2 = iVar5 + -1;
    uVar9 = uVar9 - 1;
    uVar7 = (uint)IO16(0x3cc30 + iVar4);
    if ((short)IO16(0x3cbf0 + iVar4) < 0) {
      uVar7 = -uVar7;
    }
    if (((IO8(0x3cb80 + iVar5) & 1) == 0) ||
       (((DAT_0003cb80 & 8) != 0 &&
        ((IO8(0x3cb80 + iVar5) & 8) == 0 || ((IO8(0x3cbb7 + iVar5) & 0x10) != 0))))) {
LAB_000d473a:
      uVar7 = 0xffff0001;
    }
    else {
      bVar1 = false;
      if ((iVar2 != 0x10) && (iVar2 != 9)) {
        bVar1 = true;
      }
      if ((!bVar1) && ((DAT_0003cbef & 0x10) != 0)) goto LAB_000d473a;
    }
    if (DAT_0003cc6f == uVar9) {
      uVar7 = uVar7 + (uint)DAT_0003f424 + (uint)DAT_0003cc6c;
    }
    *(uint *)((int)frame_.auStack_90 + iVar3) = uVar7;
    iVar5 = iVar2;
    iVar4 = iVar4 + -2;
    iVar3 = iVar3 + -4;
    if (iVar2 == 0) {
      uVar9 = (uint)DAT_0003f471;
      iVar3 = 0xc;
      frame_.auStack_20[2] = 4;
      iVar5 = 0x30;
      iVar4 = 0x18;
      do {
        iVar3 = iVar3 + -1;
        iVar2 = iVar5 + -4;
        uVar7 = (uint)*(byte *)(iVar4 + 0xfb31a);
        if ((int)frame_.auStack_90[*(byte *)(iVar4 + 0xfb31a) + 1] <
            (int)(frame_.auStack_90[*(byte *)(iVar4 + 0xfb31b) + 1] + uVar9)) {
          uVar7 = (uint)*(byte *)(iVar4 + 0xfb31b);
        }
        *(uint *)((int)frame_.auStack_4c + iVar5) = uVar7;
        iVar5 = iVar2;
        iVar4 = iVar4 + -2;
      } while (iVar2 != 0);
      iVar5 = iVar3 * 4;
      do {
        iVar4 = iVar5 + 4;
        if (iVar4 == 0x30) {
          uVar9 = (uint)DAT_0003f425;
        }
        uVar8 = *(uint *)((int)frame_.auStack_4c + iVar5 + 8);
        if ((int)frame_.auStack_90[uVar7 + 1] < (int)(frame_.auStack_90[uVar8 + 1] + uVar9)) {
          uVar7 = uVar8;
        }
        iVar5 = iVar4;
      } while (iVar4 < 0x30);
      uVar6 = af_safox_write_3cc6c(uVar7);
      return uVar6;
    }
  } while( true );
}

/* @k10d check_keypad_state @ 0x000d480c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a series of status flags and updates a bitmask based on a loop over 17 bytes.
 * summary:
 *   The function checks multiple bits in DAT_0003f259 and DAT_0003cb80. If specific
 *   conditions are met, it iterates through 17 bytes starting at DAT_0003cbb7, clearing or
 *   setting bit 0 of DAT_0003cb80 based on bit 4 of each byte. It calls
 *   clear_six_word_globals_000d41b0 if the final state of bit 0 is clear or if a specific
 *   flag (0x40) is set. Returns 0, 4, or -1.
 * @end */
uint32_t __attribute__((noipa)) check_keypad_state(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if (((BITS8(0x3f259).b4 != 0)) && ((BITS8(0x3cb80).b3 == 0))) {
    if (((BITS8(0x3f259).b5 == 0)) || ((IO8(0x3cb85) & 1) == 0)) {
      if ((BITS8(0x3f259).b6 == 0)) {
        if (((BITS8(0x3f25a).b2 != 0)) && ((IO8(0x3cf10) & 0xf) == 0)) {
          IO8(0x3cb80) = IO8(0x3cb80) & 0xfe;
          iVar3 = 0x11;
          do {
            iVar2 = iVar3 + -1;
            if ((IO8(0x3cbb7 + iVar3) & 0x10) == 0) {
              IO8(0x3cb80) = IO8(0x3cb80) | 1;
            }
            else {
              IO8(0x3cb80 + iVar3) = IO8(0x3cb80 + iVar3) & 0xfe;
            }
            iVar3 = iVar2;
          } while (iVar2 != 0);
          uVar1 = 0;
          if ((IO8(0x3cb80) & 1) == 0) {
            af_safox_write_3cc80();
            uVar1 = 0xffffffff;
          }
        }
      }
      else {
        af_safox_write_3cc80();
        uVar1 = 0xffffffff;
      }
    }
    else {
      uVar1 = 4;
    }
  }
  return uVar1;
}

/* @k10d select_entry_by_threshold_000d4884 @ 0x000d4884
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Scans a table of 17 entries to find the best match based on a threshold comparison.
 * summary:
 *   The function iterates through 17 items (indices 0x11 down to 0) in a table starting at
 *   0x3cb80. It checks specific bit flags (bit 0 and bit 3) in each entry's descriptor. For
 *   valid entries, it compares a value from a parallel table at 0x3cc30 against a threshold
 *   derived from param_1. It returns the index of the entry that best satisfies the
 *   condition, or the original param_1 if no better match is found. It also updates a
 *   global variable DAT_0003cc6c based on flags in DAT_0003ce05/06.
 * @end */
int af_safox_write_3cc6c(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar5;
  int iVar4;
  
  IO8(0x3cc6c) = 0;
  iVar2 = param_1;
  if (((BITS8(0x3ce06).b5 != 0)) || ((BITS8(0x3ce05).b0 != 0))) {
    if ((ushort)((ushort)IO8(0x3ce12) + (ushort)IO8(0x3ce13)) < *(ushort *)(param_1 * 2 + 0x3cc32))
    {
      iVar1 = IO8(0x3cc6f) - 1;
      iVar4 = 0x11;
      iVar5 = 0x22;
      do {
        iVar3 = iVar4 + -1;
        if (((IO8(0x3cb80 + iVar4) & 1) != 0) && ((IO8(0x3cb80 + iVar4) & 8) != 0)) {
          if ((iVar3 == iVar1) &&
             (iVar2 = iVar1,
             *(ushort *)(iVar1 * 2 + 0x3cc32) <=
             (ushort)((ushort)IO8(0x3ce12) + (ushort)IO8(0x3ce13)))) break;
          if (IO16(0x3cc30 + iVar5) < *(ushort *)(param_1 * 2 + 0x3cc32)) {
            param_1 = iVar3;
          }
        }
        iVar2 = param_1;
        iVar4 = iVar3;
        iVar5 = iVar5 + -2;
      } while (iVar3 != 0);
    }
    IO8(0x3cc6c) = IO8(0x3f470);
  }
  return iVar2;
}

/* @k10d update_state_flags_and_copy_params @ 0x000d4910
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a status byte based on a counter match and copies several parameter ae_values from
 *   indexed tables into global state variables.
 * summary:
 *   The function checks if DAT_0003cc6f equals param_1 + 1; if true, it clears bit 6 of
 *   DAT_0003cbef, otherwise it sets bit 6. It then updates the lower nibble of DAT_0003cbef
 *   using a lookup table at 0x000fb334. It stores param_1 + 1 into DAT_0003cc6e and copies
 *   multiple 1-byte and 2-byte ae_values from arrays indexed by param_1 into various global
 *   variables (DAT_0003cbf0, DAT_0003cc30, DAT_0003cb80, DAT_0003cbd4, DAT_0003cb9b).
 *   Finally, it calls accumulate_shifted_samples.
 * @end */
void __attribute__((noipa)) update_state_flags_and_copy_params(int param_1)

{
  if ((uint)IO8(0x3cc6f) == param_1 + 1U) {
    BITS8(0x3cbef).b6 = 0;
  }
  else {
    BITS8(0x3cbef).b6 = 1;
  }
  IO8(0x3cbef) = IO8(0x3cbef) & 0xf0 | ((uint8_t *)&DAT_000fb334)[param_1] & 0xf;
  IO8(0x3cc6e) = (undefined1)(param_1 + 1U);
  IO16(0x3cbf0) = *(undefined2 *)(param_1 * 2 + 0x3cbf2);
  IO16(0x3cc30) = *(undefined2 *)(param_1 * 2 + 0x3cc32);
  IO8(0x3cb80) = *(undefined1 *)(param_1 + 0x3cb81);
  IO8(0x3cbd4) = *(undefined1 *)(param_1 + 0x3cbd5);
  IO8(0x3cb9b) = *(undefined1 *)(param_1 + 0x3cb9c);
  accumulate_shifted_samples();
  return;
}

/* @k10d load_two_byte_pair_from_table @ 0x000d49a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a 16-bit value and a byte from a lookup table indexed by param_1 into two global
 *   variables.
 * summary:
 *   The function uses param_1 as an index into the table at 0x000fb348. It reads a 16-bit
 *   value from an offset derived from the table entry (entry*2 + 0x3f440) and stores it in
 *   _DAT_0003cd44. It also reads a byte from (entry + 0x3f458) and stores it in
 *   DAT_0003cd46. No other side effects or callees are present.
 * @end */
uint __attribute__((noipa)) load_two_byte_pair_from_table(int param_1)

{
  uint uVar1;
  
  uVar1 = (uint)(byte)((uint8_t *)&DAT_000fb348)[param_1];
  IO16(0x3cd44) = *(undefined2 *)(uVar1 * 2 + 0x3f440);
  IO8(0x3cd46) = *(undefined1 *)(uVar1 + 0x3f458);
  return uVar1;
}

/* @k10d populate_global_state_from_index @ 0x000d49c6
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Copies a 160-byte block to the stack and populates a series of global variables with
 *   derived ae_values based on param_1.
 * summary:
 *   The function initializes a local 160-byte array by copying data from 0xfb368. It calls
 *   load_two_byte_pair_from_table with param_1 to obtain a base pointer, then uses this
 *   pointer to read various bytes and words into global variables (DAT_0003ccxx,
 *   DAT_0003cdxx). It calculates an offset (iVar5) based on specific ranges of param_1
 *   (0,3,6; 0xb,0xd,0xf; 0x11-0x13) and adds it to ae_values from the local array to update
 *   globals. It also calls FUN_000d42d6 with a value derived from the base pointer.
 * @end */
void populate_global_state_from_index(int param_1)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  signed char cVar4;
  int iVar5;
  int aiStack_bc [41];
  
  iVar3 = 0xa0;
  do {
    iVar5 = iVar3 + -4;
    bVar1 = 3 < iVar3;
    *(undefined4 *)((int)aiStack_bc + iVar3) = *(undefined4 *)(iVar3 + 0xfb368);
    iVar3 = iVar5;
  } while (bVar1 && iVar5 != 0);
  IO16(0x3ce82) = IO16(0x3ce82) | (&DAT_000fb008)[(byte)((volatile uint8_t *)&DAT_000fb334)[param_1]];
  iVar3 = load_two_byte_pair_from_table(param_1);
  IO8(0x3cc93) = *(undefined1 *)(iVar3 + 0x3f464);
  IO8(0x3cd47) = (&DAT_0003f274)[iVar3];
  if (((param_1 == 0) || (param_1 == 3)) || (param_1 == 6)) {
    iVar5 = 0x26 - (uint)IO8(0x3cd47);
  }
  else if (((param_1 == 0xb) || (param_1 == 0xd)) || (param_1 == 0xf)) {
    iVar5 = 0x2c - (uint)IO8(0x3cd47);
  }
  else if (((param_1 == 0x11) || (param_1 == 0x12)) || (param_1 == 0x13)) {
    iVar5 = 0x2c - (uint)(IO8(0x3cd47) >> 1);
  }
  else {
    iVar5 = 0;
  }
  IO32(0x3cc88) = aiStack_bc[param_1 * 2 + 1] + iVar5 * 2;
  IO32(0x3cc8c) = aiStack_bc[param_1 * 2 + 2] + iVar5 * 2;
  param_1 = param_1 * 2;
  IO16(0x3cd40) = *(undefined2 *)(param_1 + 0x3f1c0);
  IO8(0x3cd2a) = *(undefined1 *)(param_1 + 0x3f1e8);
  IO8(0x3cd2b) = *(undefined1 *)(param_1 + 0x3f1e9);
  if (((BITS8(0x3cbef).b5 != 0)) || (cVar4 = IO8(0x3f1bd), (BITS8(0x3c4dd).b2 != 0))) {
    cVar4 = '\0';
  }
  IO8(0x3cd48) = *(signed char *)(iVar3 + 0x3f268) + cVar4;
  IO8(0x3cd49) = *(signed char *)(iVar3 + 0x3f25c) + cVar4;
  IO8(0x3cd4c) = *(undefined1 *)(iVar3 + 0x3f408);
  IO16(0x3cd4a) = (ushort)*(byte *)(iVar3 + 0x3f414) << 2;
  IO8(0x3cd43) = *(undefined1 *)(iVar3 + 0x3f434);
  IO8(0x3cd42) = *(undefined1 *)(iVar3 + 0x3f428);
  iVar5 = (uint)(byte)((uint8_t *)&DAT_000fb35c)[iVar3] * 2;
  IO16(0x3cc2a) = IO16(0x3cc70 + iVar5);
  IO16(0x3cc2e) = IO16(0x3cc78 + iVar5);
  IO16(0x3cd7a) = af_safox_write_3c565(*(undefined1 *)((byte)((uint8_t *)&DAT_000fb35c)[iVar3] + 0x3f1b6));
  bVar2 = IO8(0x3cd47) >> 1;
  IO8(0x3cd4d) = bVar2 - 2;
  IO8(0x3cd4e) = bVar2 - 7;
  IO8(0x3cd4f) = bVar2 - 6;
  return;
}

/* @k10d update_status_flags_and_write_state @ 0x000d4b7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes and updates a set of global status flags based on input parameters, then
 *   writes the resulting state to memory.
 * summary:
 *   The function initializes a global flag (DAT_0003cb80) and conditionally updates several
 *   other global bytes (DAT_0003cbd4, DAT_0003cbb7, DAT_0003cbd2, DAT_0003cbd3) based on
 *   the value of param_1 and calls to helper functions. It then writes these computed
 *   ae_values back to memory locations relative to param_1 (e.g., param_1 + 0x3cb9c). The
 *   logic involves bit manipulation and conditional branching based on the return ae_values of
 *   FUN_000d51a2, FUN_000d5236, and dispatch_state_machine_000d52dc.
 * @end */
void __attribute__((noipa)) update_status_flags_and_write_state(int param_1)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  
  IO8(0x3cb80) = 0;
  if ((((&DAT_0003cf10)[param_1] & 0x80) == 0) || (iVar3 = cc_select_priority_level(param_1), iVar3 != 3))
  goto LAB_000d4d3e;
  populate_global_state_from_index(param_1);
  IO8(0x3cc95) = *(undefined1 *)(param_1 + 0x3cc96);
  IO8(0x3cbd4) = *(byte *)(param_1 + 0x3cbd5) & 0x82;
  IO8(0x3cbb7) = *(byte *)(param_1 + 0x3cbb8) & 0x60;
  bVar2 = (&DAT_0003cf10)[param_1] & 0xf;
  if ((uint)IO8(0x3cc6f) == param_1 + 1U) {
    BITS8(0x3cbef).b6 = 0;
  }
  else {
    BITS8(0x3cbef).b6 = 1;
  }
  if ((param_1 == 0x10) || (param_1 == 9)) {
    IO8(0x3cbd2) = IO8(0x3cbd2) | 2;
  }
  else {
    IO8(0x3cbd2) = IO8(0x3cbd2) | 1;
  }
  if ((IO8(0x3cbd2) & 0xf & IO8(0x3cbd2) >> 4) == 0) {
    IO8(0x3cbd3) = bVar2 | IO8(0x3cbd3) & 0xe0;
  }
  else {
    IO8(0x3cbd3) = bVar2 | IO8(0x3cbd3) & 0xf0 | 0x10;
  }
  cc_update_state_flags_and_call_helpers();
  iVar3 = cc_accumulate_offset_and_write_status();
  if ((iVar3 == 0) && (iVar3 = cc_compute_derived_values_and_rotate(), iVar3 == 0)) {
    iVar3 = cc_dispatch_state_machine();
  }
  if (iVar3 == 1) {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x20;
    IO8(0x3cbb7) = IO8(0x3cbb7) | 0x20;
LAB_000d4c8e:
    IO8(0x3cb80) = IO8(0x3cb80) & 0xfe;
    IO8(0x3cbd4) = IO8(0x3cbd4) & 0x7d;
  }
  else if (iVar3 == 2) goto LAB_000d4c8e;
  if ((BITS8(0x3cb9b).b4 == 0)) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0xef;
  }
  else {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x10;
  }
  if ((BITS8(0x3cb9b).b5 == 0)) {
    IO8(0x3cb80) = IO8(0x3cb80) & 0xdf;
  }
  else {
    IO8(0x3cb80) = IO8(0x3cb80) | 0x20;
  }
  IO8(0x3cbd2) = IO8(0x3cbd2) & 0xf0;
  bVar1 = false;
  if (((IO8(0x3cb80) & 8) != 0) && ((BITS8(0x3ce07).b3 == 0))) {
    bVar1 = true;
  }
  if (bVar1) {
    IO8(0x3cbb7) = IO8(0x3cbb7) | 0x40;
  }
  else {
    IO8(0x3cbb7) = IO8(0x3cbb7) & 0xbf;
  }
  *(byte *)(param_1 + 0x3cb9c) = IO8(0x3cb9b);
  *(byte *)(param_1 + 0x3cbd5) = IO8(0x3cbd4);
  *(byte *)(param_1 + 0x3cbb8) = IO8(0x3cbb7);
  *(undefined1 *)(param_1 + 0x3cc96) = IO8(0x3cc95);
  iVar3 = param_1 * 2;
  *(undefined2 *)(iVar3 + 0x3cbf2) = IO16(0x3cbf0);
  *(undefined2 *)(iVar3 + 0x3cc32) = IO16(0x3cc30);
  *(undefined1 *)(param_1 + 0x3ccdc) = IO8(0x3ccd6);
  *(undefined2 *)(iVar3 + 0x3ccf6) = IO16(0x3ccd8);
  update_two_signed_offsets(param_1);
LAB_000d4d3e:
  *(byte *)(param_1 + 0x3cb81) = IO8(0x3cb80);
  return;
}

/* @k10d clear_byte_array_fields @ 0x000d4d4e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Masks specific bits in a 20-byte region and zeroes three adjacent globals.
 * summary:
 *   The function first calls zero_memory_bytes with arguments 0x55 and a pointer to
 *   DAT_0003cb80. It then iterates four times, masking bytes at offsets 0x3cbd5 through
 *   0x3cbd9 with 0xf2 and then 0xf, effectively zeroing all but the lowest nibble of each
 *   byte. Finally, it sets DAT_0003cbef, DAT_0003cc6c, and DAT_0003cc6f to 0 and calls
 *   clear_six_word_globals_000d41b0.
 * @end */
void clear_byte_array_fields(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  
  sm_zero_memory_bytes(0x55,(volatile void *)&DAT_0003cb80);
  iVar2 = 0;
  iVar3 = 4;
  do {
    pbVar1 = (byte *)(iVar2 + 0x3cbd5);
    *pbVar1 = *pbVar1 & 0xf2;
    *pbVar1 = *pbVar1 & 0xf;
    pbVar1 = (byte *)(iVar2 + 0x3cbd6);
    *pbVar1 = *pbVar1 & 0xf2;
    *pbVar1 = *pbVar1 & 0xf;
    pbVar1 = (byte *)(iVar2 + 0x3cbd7);
    *pbVar1 = *pbVar1 & 0xf2;
    *pbVar1 = *pbVar1 & 0xf;
    pbVar1 = (byte *)(iVar2 + 0x3cbd8);
    *pbVar1 = *pbVar1 & 0xf2;
    *pbVar1 = *pbVar1 & 0xf;
    pbVar1 = (byte *)(iVar2 + 0x3cbd9);
    *pbVar1 = *pbVar1 & 0xf2;
    *pbVar1 = *pbVar1 & 0xf;
    iVar2 = iVar2 + 5;
    iVar3 = iVar3 + -1;
  } while (0 < iVar3);
  IO8(0x3cbef) = 0;
  IO8(0x3cc6c) = 0;
  IO8(0x3cc6f) = 0;
  af_safox_write_3cc80();
  return;
}

/* @k10d process_flagged_buffer_groups @ 0x000d4dc2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Iterates over 20 flag bytes and conditionally processes 5-byte groups based on bit 4.
 * summary:
 *   Sets bit 7 of DAT_0003cbef. Loops 4 times, checking 5 consecutive bytes starting at
 *   0x3cb81 for bit 4 (0x10). For each set flag, it calls populate_global_state_from_index
 *   with an index, copies a byte from 0x3ccdc to DAT_0003ccd6, calls
 *   af_safox_write_3cc92, and calls fill_two_entry_blocks with an offset
 *   incrementing by 0x280. The specific roles of the callees and data structures are
 *   unknown.
 * @end */
void process_flagged_buffer_groups(void)

{
  int iVar1;
  int iVar2;
  int iStack_1c;
  
  BITS8(0x3cbef).b7 = 1;
  iVar1 = 0;
  iStack_1c = 4;
  iVar2 = 0;
  do {
    if ((*(byte *)(iVar1 + 0x3cb81) & 0x10) != 0) {
      populate_global_state_from_index(iVar1);
      IO8(0x3ccd6) = *(undefined1 *)(iVar1 + 0x3ccdc);
      af_safox_write_3cc92();
      fill_two_entry_blocks((uint16_t *)(iVar2 + 0x3d000));
    }
    if ((*(byte *)(iVar1 + 0x3cb82) & 0x10) != 0) {
      populate_global_state_from_index(iVar1 + 1);
      IO8(0x3ccd6) = *(undefined1 *)(iVar1 + 0x3ccdd);
      af_safox_write_3cc92();
      fill_two_entry_blocks((uint16_t *)(iVar2 + 0x3d080));
    }
    if ((*(byte *)(iVar1 + 0x3cb83) & 0x10) != 0) {
      populate_global_state_from_index(iVar1 + 2);
      IO8(0x3ccd6) = *(undefined1 *)(iVar1 + 0x3ccde);
      af_safox_write_3cc92();
      fill_two_entry_blocks((uint16_t *)(iVar2 + 0x3d100));
    }
    if ((*(byte *)(iVar1 + 0x3cb84) & 0x10) != 0) {
      populate_global_state_from_index(iVar1 + 3);
      IO8(0x3ccd6) = *(undefined1 *)(iVar1 + 0x3ccdf);
      af_safox_write_3cc92();
      fill_two_entry_blocks((uint16_t *)(iVar2 + 0x3d180));
    }
    if (((&DAT_0003cb85)[iVar1] & 0x10) != 0) {
      populate_global_state_from_index(iVar1 + 4);
      IO8(0x3ccd6) = *(undefined1 *)(iVar1 + 0x3cce0);
      af_safox_write_3cc92();
      fill_two_entry_blocks((uint16_t *)(iVar2 + 0x3d200));
    }
    iVar1 = iVar1 + 5;
    iVar2 = iVar2 + 0x280;
    iStack_1c = iStack_1c + -1;
  } while (0 < iStack_1c);
  return;
}

/* @k10d update_two_signed_offsets @ 0x000d4ece
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally computes and stores two clamped signed 8-bit offset ae_values into a per-
 *   instance structure.
 * summary:
 *   Gated by bit 5 of DAT_0003cbef, the function calls populate_global_state_from_index
 *   twice and shifts DAT_0003cd47 right by 1 each time. It computes a difference between
 *   _DAT_0003cbf0 and a short value at offset 0x3cbf2 in the param_1-scaled structure,
 *   clamps it to [-0x80, 0x7e], and writes the result to offsets 0x3cec0 and 0x3cec1. The
 *   computation is only performed if specific bits in DAT_0003cb9b are set and
 *   dispatch_state_machine_000d52dc returns 3.
 * @end */
void update_two_signed_offsets(int param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  uVar3 = IO8(0x3cbd4);
  bVar2 = IO8(0x3cb9b);
  uVar1 = IO8(0x3cb80);
  if ((BITS8(0x3cbef).b5 != 0)) {
    IO8(0x3cb80) = 0;
    IO8(0x3cbd4) = 0;
    populate_global_state_from_index(param_1);
    IO8(0x3cd47) = IO8(0x3cd47) >> 1;
    IO8(0x3cc93) = 4;
    iVar6 = 0x7f;
    if (((bVar2 & 5) == 5) && (iVar4 = cc_dispatch_state_machine(), iVar4 == 3)) {
      iVar6 = (int)IO16(0x3cbf0) - (int)*(short *)(param_1 * 2 + 0x3cbf2);
      if (iVar6 < 0x7f) {
        if (iVar6 < -0x80) {
          iVar6 = 0x80;
        }
      }
      else {
        iVar6 = 0x7e;
      }
    }
    iVar4 = param_1 * 2;
    *(signed char *)(iVar4 + 0x3cec0) = (signed char)iVar6;
    IO8(0x3cb80) = 0;
    IO8(0x3cbd4) = 0;
    populate_global_state_from_index(param_1);
    IO8(0x3cd47) = IO8(0x3cd47) >> 1;
    IO8(0x3cc93) = 4;
    IO32(0x3cc88) = (uint)IO8(0x3cd47) * 2 + IO32(0x3cc88);
    IO32(0x3cc8c) = (uint)IO8(0x3cd47) * 2 + IO32(0x3cc8c);
    iVar6 = 0x7f;
    if (((bVar2 >> 1 & 5) == 5) && (iVar5 = cc_dispatch_state_machine(), iVar5 == 3)) {
      iVar6 = (int)IO16(0x3cbf0) - (int)*(short *)(iVar4 + 0x3cbf2);
      if (iVar6 < 0x7f) {
        if (iVar6 < -0x80) {
          iVar6 = 0x80;
        }
      }
      else {
        iVar6 = 0x7e;
      }
    }
    *(signed char *)(iVar4 + 0x3cec1) = (signed char)iVar6;
  }
  IO8(0x3cb80) = uVar1;
  IO8(0x3cbd4) = uVar3;
  return;
}
