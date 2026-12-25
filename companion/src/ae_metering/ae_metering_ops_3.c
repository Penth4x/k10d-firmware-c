/* ae_metering_ops_3.c - Consolidated from 26 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000c2ca2..0x000c39bf. Arithmetic-focused names (soft-float, table math).
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6a. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_signed_offset_value_000c2ca2 @ 0x000c2ca2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Computes a signed byte value into DAT_0003c560 based on flag bits and arithmetic on
 *   nearby globals.
 * summary:
 *   The function branches on bits of DAT_0003c127 and DAT_0003c126. In one path it extracts
 *   a 3-bit signed value from DAT_000f9dea and subtracts it from a value derived from
 *   DAT_0003f580. In the other path it computes a shifted sum of DAT_0003f584,
 *   DAT_0003f590, and DAT_0003f58c. The result is stored in DAT_0003c560, which is zeroed
 *   if DAT_0003c440 equals 0x11. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_signed_offset_value(void)

{
  signed char cVar1;
  
  if (((BITS8(0x3c127).b3 == 0)) && ((BITS8(0x3c126).b1 == 0))) {
    if ((BITS8(0x3c127).b2 == 0)) {
      IO8(0x3c560) = '\0';
    }
    else {
      cVar1 = (signed char)((DAT_000f9dea & 0x70) >> 4);
      if ((DAT_000f9dea & 0x80) != 0) {
        cVar1 = -cVar1;
      }
      IO8(0x3c560) = ((signed char)IO32(0x3f580) + -8) - cVar1;
      if (IO8(0x3c440) == '\x11') {
        IO8(0x3c560) = '\0';
      }
    }
  }
  else {
    IO8(0x3c560) = (signed char)((uint)((IO32(0x3f584) - IO32(0x3f590)) + IO32(0x3f58c)) >> 1) + -0x10;
    if (IO8(0x3c440) == '\x11') {
      IO8(0x3c560) = '\0';
    }
  }
  return;
}

/* @k10d write_four_bytes_to_0x3c540 @ 0x000c2d26
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes four bytes to memory offset 0x3c540 based on conditional logic and helper
 *   function results.
 * summary:
 *   The function writes four bytes to the memory region starting at 0x3c540. It selects one
 *   of three calculation paths based on flags in DAT_0003c126 and DAT_0003c127. The
 *   calculations involve calling helper functions (ae_compute_shifted_byte_value,
 *   ae_compute_signed_offset_from_tables, ae_scale_table_value_by_mode,
 *   ae_compute_indexed_sized_value, ae_compute_signed_offset_from_table) and using ae_values from
 *   various DAT globals. The specific role of the destination memory and the helper
 *   functions is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_write_four_bytes_to_0x3c540(void)

{
  signed char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  signed char cVar6;
  int iVar7;
  byte bVar8;
  int iStack_2c;
  int iStack_28;
  
  cVar1 = DAT_000f9dd8;
  if (IO8(0x3c440) == '\x11') {
    iVar7 = 0;
    iVar2 = 4;
    do {
      *(signed char *)(iVar7 + 0x3c540) = -cVar1;
      *(signed char *)(iVar7 + 0x3c541) = -cVar1;
      *(signed char *)(iVar7 + 0x3c542) = -cVar1;
      *(signed char *)(iVar7 + 0x3c543) = -cVar1;
      iVar7 = iVar7 + 4;
      iVar2 = iVar2 + -1;
    } while (0 < iVar2);
  }
  else if (((((BITS8(0x3c127).b3 == 0)) && ((BITS8(0x3c127).b0 == 0))) || ((BITS8(0x3c126).b3 != 0)))
          && ((BITS8(0x3c126).b1 == 0))) {
    iVar2 = 0;
    iStack_28 = 4;
    do {
      if ((BITS8(0x3c126).b3 == 0)) {
        if ((BITS8(0x3c127).b2 == 0)) {
          *(signed char *)(iVar2 + 0x3c540) = -cVar1;
        }
        else {
          cVar6 = ae_compute_signed_offset_from_table(iVar2,IO32(0x3f584));
          bVar8 = DAT_000f9dea & 7;
          if ((DAT_000f9dea & 8) != 0) {
            bVar8 = -bVar8;
          }
          *(byte *)(iVar2 + 0x3c540) = (((signed char)IO32(0x3f580) + -8) - bVar8) - cVar6;
        }
      }
      else {
        *(signed char *)(iVar2 + 0x3c540) = IO8(0x3c560) - DAT_000f9dda;
      }
      if ((BITS8(0x3c126).b3 == 0)) {
        if ((BITS8(0x3c127).b2 == 0)) {
          *(signed char *)(iVar2 + 0x3c541) = -cVar1;
        }
        else {
          cVar6 = ae_compute_signed_offset_from_table(iVar2 + 1,IO32(0x3f584));
          bVar8 = DAT_000f9dea & 7;
          if ((DAT_000f9dea & 8) != 0) {
            bVar8 = -bVar8;
          }
          *(byte *)(iVar2 + 0x3c541) = (((signed char)IO32(0x3f580) + -8) - bVar8) - cVar6;
        }
      }
      else {
        *(signed char *)(iVar2 + 0x3c541) = IO8(0x3c560) - DAT_000f9dda;
      }
      if ((BITS8(0x3c126).b3 == 0)) {
        if ((BITS8(0x3c127).b2 == 0)) {
          *(signed char *)(iVar2 + 0x3c542) = -cVar1;
        }
        else {
          cVar6 = ae_compute_signed_offset_from_table(iVar2 + 2,IO32(0x3f584));
          bVar8 = DAT_000f9dea & 7;
          if ((DAT_000f9dea & 8) != 0) {
            bVar8 = -bVar8;
          }
          *(byte *)(iVar2 + 0x3c542) = (((signed char)IO32(0x3f580) + -8) - bVar8) - cVar6;
        }
      }
      else {
        *(signed char *)(iVar2 + 0x3c542) = IO8(0x3c560) - DAT_000f9dda;
      }
      if ((BITS8(0x3c126).b3 == 0)) {
        if ((BITS8(0x3c127).b2 == 0)) {
          *(signed char *)(iVar2 + 0x3c543) = -cVar1;
        }
        else {
          cVar6 = ae_compute_signed_offset_from_table(iVar2 + 3,IO32(0x3f584));
          bVar8 = DAT_000f9dea & 7;
          if ((DAT_000f9dea & 8) != 0) {
            bVar8 = -bVar8;
          }
          *(byte *)(iVar2 + 0x3c543) = (((signed char)IO32(0x3f580) + -8) - bVar8) - cVar6;
        }
      }
      else {
        *(signed char *)(iVar2 + 0x3c543) = IO8(0x3c560) - DAT_000f9dda;
      }
      iVar2 = iVar2 + 4;
      iStack_28 = iStack_28 + -1;
    } while (0 < iStack_28);
  }
  else {
    iVar2 = 0;
    iStack_2c = 4;
    do {
      cVar6 = '\0';
      if (((BITS8(0x3c126).b1 != 0)) && (cVar6 = DAT_000f9dd9, (BITS8(0x3c127).b1 != 0))) {
        cVar6 = cVar1;
      }
      iVar7 = ae_compute_shifted_byte_value(iVar2);
      iVar3 = ae_compute_signed_offset_from_tables(iVar2,IO32(0x3f588));
      iVar4 = ae_scale_table_value_by_mode(iVar2);
      iVar5 = ae_compute_indexed_sized_value(iVar2,IO32(0x3f588));
      *(signed char *)(iVar2 + 0x3c540) =
           (signed char)(((iVar7 + iVar5 + iVar3 + iVar4 + IO32(0x3f584)) - IO32(0x3f590)) + 1U >> 1) -
           cVar6;
      iVar7 = iVar2 + 1;
      cVar6 = '\0';
      if (((BITS8(0x3c126).b1 != 0)) && (cVar6 = DAT_000f9dd9, (BITS8(0x3c127).b1 != 0))) {
        cVar6 = cVar1;
      }
      iVar3 = ae_compute_shifted_byte_value(iVar7);
      iVar4 = ae_compute_signed_offset_from_tables(iVar7,IO32(0x3f588));
      iVar5 = ae_scale_table_value_by_mode(iVar7);
      iVar7 = ae_compute_indexed_sized_value(iVar7,IO32(0x3f588));
      *(signed char *)(iVar2 + 0x3c541) =
           (signed char)(((iVar3 + iVar7 + iVar4 + iVar5 + IO32(0x3f584)) - IO32(0x3f590)) + 1U >> 1) -
           cVar6;
      iVar7 = iVar2 + 2;
      cVar6 = '\0';
      if (((BITS8(0x3c126).b1 != 0)) && (cVar6 = DAT_000f9dd9, (BITS8(0x3c127).b1 != 0))) {
        cVar6 = cVar1;
      }
      iVar3 = ae_compute_shifted_byte_value(iVar7);
      iVar4 = ae_compute_signed_offset_from_tables(iVar7,IO32(0x3f588));
      iVar5 = ae_scale_table_value_by_mode(iVar7);
      iVar7 = ae_compute_indexed_sized_value(iVar7,IO32(0x3f588));
      *(signed char *)(iVar2 + 0x3c542) =
           (signed char)(((iVar3 + iVar7 + iVar4 + iVar5 + IO32(0x3f584)) - IO32(0x3f590)) + 1U >> 1) -
           cVar6;
      iVar7 = iVar2 + 3;
      cVar6 = '\0';
      if (((BITS8(0x3c126).b1 != 0)) && (cVar6 = DAT_000f9dd9, (BITS8(0x3c127).b1 != 0))) {
        cVar6 = cVar1;
      }
      iVar3 = ae_compute_shifted_byte_value(iVar7);
      iVar4 = ae_compute_signed_offset_from_tables(iVar7,IO32(0x3f588));
      iVar5 = ae_scale_table_value_by_mode(iVar7);
      iVar7 = ae_compute_indexed_sized_value(iVar7,IO32(0x3f588));
      *(signed char *)(iVar2 + 0x3c543) =
           (signed char)(((iVar3 + iVar7 + iVar4 + iVar5 + IO32(0x3f584)) - IO32(0x3f590)) + 1U >> 1) -
           cVar6;
      iVar2 = iVar2 + 4;
      iStack_2c = iStack_2c + -1;
    } while (0 < iStack_2c);
  }
  return;
}

/* @k10d compute_shifted_byte_value @ 0x000c3144
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns a value derived from a byte at an offset in a global buffer, shifted and
 *   masked, under a flag and threshold condition.
 * summary:
 *   Checks if bit 1 of DAT_0003c126 is clear and if ae_compute_signed_fixed_point_value()
 *   returns a value less than 0x141. If both conditions are met, it reads a byte from the
 *   global buffer s_0000000000000000_000f9c88 at index param_1 + 0x20, shifts it left by 7
 *   bits, passes the result to unsigned_divide, and returns the result shifted right by 4
 *   bits. Otherwise, it returns 0.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_shifted_byte_value(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (((BITS8(0x3c126).b1 == 0)) && (uVar1 = ae_compute_signed_fixed_point_value(), uVar1 < 0x141)) {
    uVar2 = unsigned_divide((uint)(byte)s_0000000000000000_000f9c88[param_1 + 0x20] << 7, __frv_reg_unset(5));
    uVar2 = uVar2 >> 4;
  }
  return uVar2;
}

/* @k10d compute_signed_offset_from_tables @ 0x000c3182
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects two bytes from one of four lookup tables based on param_1 and param_2, then
 *   returns a signed 16-bit arithmetic result.
 * summary:
 *   The function uses param_1 as an index into four 16-byte tables
 *   (DAT_000f9c28..DAT_000f9c88) to retrieve two unsigned bytes. It treats the first byte
 *   as a signed 7-bit value and the second as a signed 8-bit value, subtracts the second
 *   from param_2 (clamped to zero), and multiplies the result by the first value and a
 *   derived constant from DAT_0003c10b. The final result is right-shifted by 10 and sign-
 *   corrected based on the signs of the input bytes.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_signed_offset_from_tables(int param_1,uint param_2)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  
  if ((byte)s_0000000000000000_000f9c88[param_1] < param_2) {
    if ((byte)s_0000000000000000_000f9c88[param_1 + 0x10] < param_2) {
      uVar4 = (uint)(byte)((uint8_t *)&DAT_000f9c68)[param_1];
      uVar2 = (uint)(byte)((uint8_t *)&DAT_000f9c78)[param_1];
    }
    else {
      uVar4 = (uint)(byte)((uint8_t *)&DAT_000f9c48)[param_1];
      uVar2 = (uint)(byte)((uint8_t *)&DAT_000f9c58)[param_1];
    }
  }
  else {
    uVar4 = (uint)(byte)((uint8_t *)&DAT_000f9c28)[param_1];
    uVar2 = (uint)(byte)((uint8_t *)&DAT_000f9c38)[param_1];
  }
  bVar1 = 0x7f < uVar4;
  if (bVar1) {
    uVar4 = uVar4 & 0x7f;
  }
  iVar5 = ((IO8(0x3c10b) & 0x7c) >> 2) - 0x10;
  bVar6 = iVar5 < 0;
  if (bVar6) {
    iVar5 = -iVar5;
  }
  uVar2 = uVar2 * 2;
  if (0xff < uVar2) {
    uVar2 = -(uVar2 & 0xff);
  }
  if ((int)param_2 < (int)uVar2) {
    iVar3 = 0;
  }
  else {
    iVar3 = param_2 - uVar2;
  }
  uVar2 = iVar5 * uVar4 * iVar3 >> 10;
  if ((signed char)(bVar1 + bVar6) == '\x01') {
    uVar2 = -uVar2;
  }
  return uVar2;
}

/* @k10d scale_table_value_by_mode @ 0x000c322a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Scales a byte from a lookup table by a signed factor derived from a global mode field.
 * summary:
 *   Reads the low 3 bits of DAT_0003c10e to determine a signed multiplier (1, -1, or 2/-2
 *   based on value 0, 1, or >=2). It indexes the table at DAT_000f9cb8 using param_1,
 *   multiplies the resulting byte by this factor, and returns the result shifted right by 4
 *   bits. The function has no callees and only performs arithmetic and memory reads.
 * @end */
uint __attribute__((noinline, noipa)) ae_scale_table_value_by_mode(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = IO8(0x3c10e) & 7;
  iVar3 = uVar1 - 2;
  if (uVar1 < 2) {
    iVar3 = -iVar3;
  }
  uVar2 = (uint)(byte)((uint8_t *)&DAT_000f9cb8)[param_1] * iVar3 >> 4;
  if (uVar1 < 2) {
    uVar2 = -uVar2;
  }
  return uVar2;
}

/* @k10d compute_indexed_sized_value @ 0x000c3264
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Selects four per-index byte ae_values and two sub-function results based on two threshold
 *   comparisons, then combines them into a single integer.
 * summary:
 *   The function indexes into six byte arrays at param_1, choosing which set of ae_values and
 *   which pair of helper functions (ae_compute_weighted_average/aa, ae_compute_divided_difference/f8,
 *   or ae_return_zero_stub/10) to use based on whether two of the bytes are less than
 *   param_2. It applies sign-extension-like corrections to the byte ae_values and helper
 *   results, calls divide_two_integers with a scaled sum and a constant of 0x10 (16), and
 *   returns a composite integer. The specific meaning of the indexed data and the helper
 *   functions is not determinable from the pseudocode alone.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_indexed_sized_value(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uStack_20;
  
  if ((byte)((uint8_t *)&DAT_000f9d58)[param_1] < param_2) {
    if ((byte)((uint8_t *)&DAT_000f9d68)[param_1] < param_2) {
      uStack_20 = (uint)(byte)((uint8_t *)&DAT_000f9ce8)[param_1];
      uVar6 = (uint)(byte)((uint8_t *)&DAT_000f9d18)[param_1];
      uVar2 = ae_return_zero_stub(param_1);
      uVar5 = (uint)(byte)((uint8_t *)&DAT_000f9d48)[param_1];
      uVar3 = ae_compute_byte_difference(param_1);
    }
    else {
      uStack_20 = (uint)(byte)((uint8_t *)&DAT_000f9cd8)[param_1];
      uVar6 = (uint)(byte)((uint8_t *)&DAT_000f9d08)[param_1];
      uVar2 = ae_compute_divided_difference(param_1);
      uVar5 = (uint)(byte)((uint8_t *)&LAB_000f9d38)[param_1];
      uVar3 = ae_negate_double_of_callee(param_1);
    }
  }
  else {
    uStack_20 = (uint)(byte)((uint8_t *)&DAT_000f9cc8)[param_1];
    uVar6 = (uint)(byte)((uint8_t *)&DAT_000f9cf8)[param_1];
    uVar2 = ae_compute_weighted_average(param_1);
    uVar5 = (uint)(byte)((uint8_t *)&DAT_000f9d28)[param_1];
    uVar3 = ae_negate_callee_result(param_1);
  }
  if (0x7f < uStack_20) {
    uStack_20 = -(uStack_20 & 0x7f);
  }
  iVar1 = param_2 * param_2 * uStack_20;
  if (0x7f < uVar6) {
    uVar6 = -(uVar6 & 0x7f);
  }
  if (7 < (int)uVar2) {
    uVar2 = -(uVar2 & 7);
  }
  iVar4 = divide_two_integers((uVar6 + uVar2) * param_2,0x10);
  if (0x7f < uVar5) {
    uVar5 = -(uVar5 & 0x7f);
  }
  if (0xf < (int)uVar3) {
    uVar3 = -(uVar3 & 0xf);
  }
  return iVar4 + ((int)(iVar1 + ((uint)(iVar1 >> 7) >> 0x18)) >> 8) + uVar5 + uVar3;
}

/* @k10d compute_weighted_average_000c3374 @ 0x000c3374
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes the average of two ae_values derived from param_1, one scaled by a lookup table
 *   entry.
 * summary:
 *   Calls ae_compute_divided_difference and ae_negate_double_of_callee with param_1 to obtain two ae_values. The
 *   first value is multiplied by a byte from the table at DAT_000f9d58 indexed by param_1,
 *   then passed to divide_two_integers with a shift amount of 0x10. The final result is the
 *   integer average of the scaled first value and the second value.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_weighted_average(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = ae_compute_divided_difference(param_1);
  iVar1 = divide_two_integers(iVar1 * (uint)(byte)((uint8_t *)&DAT_000f9d58)[param_1],0x10);
  iVar2 = ae_negate_double_of_callee(param_1);
  return (iVar1 + iVar2) / 2;
}

/* @k10d negate_callee_result @ 0x000c33aa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls ae_compute_weighted_average and returns the negation of its result.
 * summary:
 *   The function invokes ae_compute_weighted_average, stores the return value in a
 *   local variable, and returns its arithmetic negation. No other operations, memory
 *   accesses, or side effects are visible in the pseudocode. The caller is
 *   ae_compute_indexed_sized_value.
 * @end */
int __attribute__((noinline, noipa)) ae_negate_callee_result(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = ae_compute_weighted_average(param_x0);
  return -iVar1;
}

/* @k10d FUN_000c33be @ 0x000c33be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline, noipa)) ae_compute_divided_difference(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = (uint)*(byte *)(param_1 + 0x3f330) - (uint)(byte)((uint8_t *)&DAT_000f9d78)[param_1];
  iVar1 = divide_two_integers(iVar2,3);
  return (iVar2 + iVar1 * -3) / 2 + iVar1;
}

/* @k10d negate_double_of_callee @ 0x000c33f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls ae_compute_divided_difference and returns its result multiplied by -2.
 * summary:
 *   The function makes a single call to ae_compute_divided_difference, takes the returned integer value, and
 *   returns its negated double (value * -2). No other operations, memory accesses, or side
 *   effects are visible in the pseudocode. The role of ae_compute_divided_difference is unknown, so the
 *   semantic meaning of the multiplication cannot be determined.
 * @end */
int __attribute__((noinline, noipa)) ae_negate_double_of_callee(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = ae_compute_divided_difference(param_x0);
  return iVar1 * -2;
}

/* @k10d return_zero_stub_000c340c @ 0x000c340c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the constant value 0 with no side effects.
 * summary:
 *   The function body consists solely of a return statement yielding 0. It takes no
 *   arguments and performs no memory accesses or calls. It is invoked by
 *   ae_compute_indexed_sized_value.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_return_zero_stub(uint32_t param_x0)

{
  return 0;
}

/* @k10d compute_byte_difference @ 0x000c3410
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Subtracts a byte at an offset from a byte at a fixed offset within the same object.
 * summary:
 *   The function takes a single pointer argument and returns the difference between two
 *   bytes located within the memory region it points to. It reads the byte at offset
 *   0x3f330 and subtracts the byte at an offset determined by the value of the global
 *   variable DAT_000f9d78. No other operations or side effects are present.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_byte_difference(int param_1)

{
  return (uint)*(byte *)(param_1 + 0x3f330) - (uint)(byte)((uint8_t *)&DAT_000f9d78)[param_1];
}

/* @k10d compute_signed_offset_from_table @ 0x000c3422
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Reads a signed byte from a table indexed by param_1 and returns a scaled/adjusted
 *   offset value.
 * summary:
 *   The function clamps param_2 to a minimum of 0x10 and then branches based on a
 *   comparison with a byte at DAT_000f9d88+param_1. It performs arithmetic on signed bytes
 *   from several adjacent table entries (DAT_000f9d88 through DAT_000f9dc8), calling
 *   divide_two_integers in one path. The result is a signed integer derived from these
 *   table ae_values and the input parameters.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_signed_offset_from_table(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 0x10) {
    param_2 = 0x10;
  }
  if ((byte)((uint8_t *)&DAT_000f9d88)[param_1] < param_2) {
    iVar4 = (uint)(byte)((uint8_t *)&DAT_000f9da8)[param_1] * 2;
    if (0x7f < (byte)((uint8_t *)&DAT_000f9d98)[param_1]) {
      iVar4 = (uint)(byte)((uint8_t *)&DAT_000f9da8)[param_1] * -2;
    }
    uVar2 = (byte)((uint8_t *)&DAT_000f9dc8)[param_1] & 0x7f;
    iVar3 = uVar2 * 2;
    if (0x7f < (byte)((uint8_t *)&DAT_000f9dc8)[param_1]) {
      iVar3 = uVar2 * -2;
    }
    uVar2 = (byte)((uint8_t *)&DAT_000f9db8)[param_1] & 0x7f;
    if (0x7f < (byte)((uint8_t *)&DAT_000f9db8)[param_1]) {
      uVar2 = -uVar2;
    }
    iVar1 = divide_two_integers(uVar2 * (param_2 - (byte)((uint8_t *)&DAT_000f9d88)[param_1]),8);
    iVar1 = iVar1 + iVar4;
    if ((int)uVar2 < 0) {
      if (iVar1 < iVar3) {
        iVar1 = iVar3;
      }
    }
    else if (iVar3 < iVar1) {
      iVar1 = iVar3;
    }
    uVar2 = iVar1 / 2;
  }
  else {
    uVar2 = ((byte)((uint8_t *)&DAT_000f9d98)[param_1] & 0x7f) * (param_2 - 0x10) >> 3;
    if ((uint)(byte)((uint8_t *)&DAT_000f9da8)[param_1] * 2 < uVar2) {
      uVar2 = (uint)(byte)((uint8_t *)&DAT_000f9da8)[param_1] * 2;
    }
    uVar2 = uVar2 / 2;
    if (0x7f < (byte)((uint8_t *)&DAT_000f9d98)[param_1]) {
      uVar2 = -uVar2;
    }
  }
  return uVar2;
}

/* @k10d quantize_value_to_steps @ 0x000c351e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Maps a raw value from ae_compute_signed_fixed_point_value into a discrete step index using
 *   threshold comparisons.
 * summary:
 *   Calls ae_compute_signed_fixed_point_value to get a raw value, then compares it against a
 *   series of hex thresholds (0x69 to 0x141) to assign a negative or zero step value. It
 *   then applies a final arithmetic transformation involving the lower 3 bits of
 *   DAT_0003c10e to produce the return value. The specific meaning of the raw value and the
 *   final step index is not determinable from the code alone.
 * @end */
int __attribute__((noinline, noipa)) ae_quantize_value_to_steps(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)IO8(0x3c10e);
  iVar1 = ae_compute_signed_fixed_point_value();
  if (iVar1 < 0x69) {
    iVar1 = -9;
  }
  else if (iVar1 < 0x71) {
    iVar1 = -8;
  }
  else if (iVar1 < 0x79) {
    iVar1 = -7;
  }
  else if (iVar1 < 0x81) {
    iVar1 = -6;
  }
  else if (iVar1 < 0x91) {
    iVar1 = -5;
  }
  else if (iVar1 < 0xa9) {
    iVar1 = -4;
  }
  else if (iVar1 < 0xc9) {
    iVar1 = -3;
  }
  else if (iVar1 < 0x109) {
    iVar1 = -2;
  }
  else if (iVar1 < 0x141) {
    iVar1 = -1;
  }
  else {
    iVar1 = 0;
  }
  return ((int)(iVar1 - ((uVar2 & 7) - 2)) / 2 + -2) / 2;
}

/* @k10d update_status_flag_bits_000c35c2 @ 0x000c35c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in a status byte based on the state of three other flag bytes.
 * summary:
 *   The function checks bit 0 of DAT_0003c198 and sets bit 6 (0x40) of DAT_0003c58b if set.
 *   It then checks bit 0 of DAT_0003c193; if clear, it sets bit 1 of DAT_0003c58b if bit 1
 *   of DAT_0003c004 is set, otherwise it calls ae_update_status_flag_bits_b. Finally,
 *   if either bit 1 or bit 6 of DAT_0003c58b is set, it sets bit 0 of DAT_0003c58b. The
 *   specific roles of the DAT globals are unknown.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits_a(void)

{
  if ((BITS8(0x3c198).b0 != 0)) {
    BITS8(0x3c58b).b6 = 1;
  }
  if ((BITS8(0x3c193).b0 == 0)) {
    if ((BITS8(0x3c004).b1 != 0)) {
      IO8(0x3c58b) = IO8(0x3c58b) | 2;
    }
  }
  else {
    ae_update_status_flag_bits_b();
  }
  if (((IO8(0x3c58b) & 2) != 0) || ((IO8(0x3c58b) & 0x40) != 0)) {
    IO8(0x3c58b) = IO8(0x3c58b) | 1;
  }
  return;
}

/* @k10d update_status_flag_bits_000c35fa @ 0x000c35fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in DAT_0003c181 and DAT_0003c58b based on conditions in DAT_0003c18e
 *   and other status bytes.
 * summary:
 *   The function checks combinations of bits in DAT_0003c18e, DAT_0003c4df, DAT_0003c589,
 *   and DAT_0003c129. Depending on these conditions, it sets bit 6 (0x40) or bit 7 (0x80)
 *   of DAT_0003c181 and sets bit 1 (value 2) of DAT_0003c58b. No external calls are made;
 *   it only manipulates these global variables.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits_b(void)

{
  if (((BITS8(0x3c18e).b5 != 0)) && ((BITS8(0x3c18e).b3 == 0))) {
    if (((BITS8(0x3c18e).b7 != 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c181).b6 = 1;
    }
    BITS8(0x3c58b).b1 = 1;
  }
  if ((((BITS8(0x3c18e).b4 != 0)) && ((BITS8(0x3c18e).b2 == 0))) && ((BITS8(0x3c181).b6 == 0))) {
    if (((BITS8(0x3c589).b0 == 0)) || ((BITS8(0x3c129).b0 != 0))) {
      if ((BITS8(0x3c58b).b1 != 0)) {
        BITS8(0x3c181).b7 = 1;
      }
    }
    else if (((BITS8(0x3c58b).b1 != 0)) || ((BITS8(0x3c58b).b6 != 0))) {
      BITS8(0x3c181).b7 = 1;
    }
    BITS8(0x3c58b).b1 = 1;
  }
  return;
}

/* @k10d check_and_call_subroutine @ 0x000c3650
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Checks three specific bit flags in two global variables and calls ae_conditional_dispatch_and_adjust(0) if
 *   all conditions are met.
 * summary:
 *   The function tests bit 1 and bit 3 of DAT_0003c58b, and bit 6 of DAT_0003c4d6. If bit 1
 *   is set, bit 3 is clear, and bit 6 is set, it invokes ae_conditional_dispatch_and_adjust with an argument of
 *   0. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_check_and_call_subroutine(void)

{
  if ((((BITS8(0x3c58b).b1 != 0)) && ((BITS8(0x3c58b).b3 == 0))) && ((BITS8(0x3c4d6).b6 != 0))) {
    ae_conditional_dispatch_and_adjust(0);
  }
  return;
}

/* @k10d check_two_flag_conditions_000c366e @ 0x000c366e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests two bit flags in global variables and calls a helper if the first is clear and
 *   the second is set.
 * summary:
 *   The function checks bit 1 of DAT_0003c58b and bit 6 of DAT_0003c4d6. If bit 1 of the
 *   first is 0 and bit 6 of the second is 1, it calls ae_conditional_dispatch_and_adjust with argument 1. No
 *   other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_check_two_flag_conditions(void)

{
  if (((BITS8(0x3c58b).b1 == 0)) && ((BITS8(0x3c4d6).b6 != 0))) {
    ae_conditional_dispatch_and_adjust(1);
  }
  return;
}

/* @k10d FUN_000c3688 @ 0x000c3688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_conditional_dispatch_and_adjust(uint32_t param_1)

{
  if (((IO8(0x3c46d) == '\x01') || (IO8(0x3c46d) == '\x03')) && ((IO8(0x3c1eb) & 2) != 0)) {
    if ((IO8(0x3c1eb) & 8) == 0) {
      ae_set_flag_bits_in_dat(param_1);
    }
  }
  else if ((BITS8(0x3c4de).b2 != 0)) {
    ae_dispatch_state_handler();
    if (IO8(0x3c440) == '\a') {
      ae_adjust_clamped_value_and_notify();
    }
    if (((BITS8(0x3c127).b3 != 0)) && (IO8(0x3c565) <= IO8(0x3c576))) {
      IO16(0x3c57c) = ae_quantize_value_to_steps();
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
      ae_dispatch_state_handler();
      if (IO8(0x3c440) == '\a') {
        ae_adjust_clamped_value_and_notify();
      }
    }
    if ((BITS8(0x3c58c).b1 == 0)) {
      ae_set_flag_bits_in_dat(param_1);
    }
  }
  return;
}

/* @k10d set_flag_bits_in_dat_0003c58b @ 0x000c372e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 7 of DAT_0003c58b and conditionally sets bit 3 when param_1 is zero.
 * summary:
 *   The function modifies the global variable DAT_0003c58b by first ORing bit 3 (value 8)
 *   if param_1 is 0. It then clears all bits except bit 7 and bit 3 (mask 0xbe) and sets
 *   bit 7 (value 0x80). No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_bits_in_dat(int param_1)

{
  if (param_1 == 0) {
    BITS8(0x3c58b).b3 = 1;
  }
  IO8(0x3c58b) = IO8(0x3c58b) & 0xbe | 0x80;
  return;
}

/* @k10d dispatch_on_state_value_000c3740 @ 0x000c3740
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears two status bits in DAT_0003c581, calls ae_compute_and_update_status, then branches to one of ten
 *   handlers based on DAT_0003c440.
 * summary:
 *   The function first zeroes DAT_0003c58c and masks DAT_0003c581 with 0xfc (clearing the
 *   low two bits). It then invokes ae_compute_and_update_status unconditionally. A switch statement on the
 *   value of DAT_0003c440 (ranging from 0 to 0x11) selects one of ten distinct callee
 *   functions to execute. The specific roles of the callees and the meaning of the state
 *   variable are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_on_state_value(void)

{
  IO8(0x3c58c) = 0;
  IO8(0x3c581) = IO8(0x3c581) & 0xfc;
  ae_compute_and_update_status();
  switch(IO8(0x3c440)) {
  case 0:
  case 1:
  case 6:
    ae_compute_and_store_offset_pair();
    break;
  case 2:
    ae_copy_or_compute_state_word();
    break;
  case 3:
    ae_compute_two_derived_values_a();
    break;
  case 4:
    ae_copy_two_globals_conditionally();
    break;
  case 5:
    ae_compute_two_derived_values_b();
    break;
  case 7:
    ae_update_pair_from_flagged_source();
    break;
  case 8:
    ae_branch_on_flag_bit0();
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    ae_update_dat();
    break;
  case 0x11:
    ae_set_flag_from_two_bit_conditions();
  }
  return;
}

/* @k10d branch_on_flag_bit0 @ 0x000c3792
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Checks bit 0 of DAT_0003c4de and either calls ae_update_pair_from_flagged_source_b or writes
 *   two bytes to DAT_0003c564/565.
 * summary:
 *   Reads the low bit of DAT_0003c4de. If clear, invokes ae_update_pair_from_flagged_source_b.
 *   If set, stores 0x74 into DAT_0003c564 and copies DAT_0003c480 into DAT_0003c565. No
 *   other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_branch_on_flag_bit0(void)

{
  if ((BITS8(0x3c4de).b0 == 0)) {
    ae_update_pair_from_flagged_source_b();
  }
  else {
    IO8(0x3c564) = 0x74;
    IO8(0x3c565) = IO8(0x3c480);
  }
  return;
}

/* @k10d set_flag_from_two_bit_conditions @ 0x000c37b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets DAT_0003c564 to 0x80, 0x74, or calls ae_select_and_store_value based on bits
 *   of DAT_0003c4de and DAT_0003c4df.
 * summary:
 *   Checks bit 0 of DAT_0003c4de and bit 3 of DAT_0003c4df. If bit 0 of DAT_0003c4de is
 *   set, writes 0x74 to DAT_0003c564. If bit 0 is clear and bit 3 of DAT_0003c4df is clear,
 *   calls ae_select_and_store_value. If bit 0 is clear and bit 3 of DAT_0003c4df is
 *   set, writes 0x80 to DAT_0003c564. The role of the DAT globals and the callee is not
 *   determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_from_two_bit_conditions(void)

{
  if ((BITS8(0x3c4de).b0 == 0)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      ae_select_and_store_value();
    }
    else {
      IO8(0x3c564) = 0x80;
    }
  }
  else {
    IO8(0x3c564) = 0x74;
  }
  return;
}

/* @k10d FUN_000c37e0 @ 0x000c37e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_update_pair_from_flagged_source(void)

{
  ae_update_pair_from_flagged_source_b();
  return;
}

/* @k10d compute_and_store_offset_pair @ 0x000c37e8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a byte offset and a size/offset value from state flags and stores them into
 *   DAT_0003c565 and DAT_0003c564.
 * summary:
 *   The function branches on DAT_0003c004 and DAT_0003c57a. In the main path, it calls
 *   clamp_value_and_set_flags_000c6682 and clamp_value_and_set_flags_000c66c8 to derive a
 *   base value, then adjusts it using ae_update_mode_indexed_state,
 *   ae_compute_clamped_offset_low, and DAT_000f9de4, clamping the result to non-negative.
 *   It further adjusts the offset via ae_clamp_value_to_range and
 *   clamp_value_and_set_flags_000c6682, applying bounds checks against DAT_0003c562 and
 *   DAT_0003c577. Finally, it writes the computed offset to DAT_0003c565 and a size/offset
 *   value to DAT_0003c564, with special handling for specific states in DAT_0003c440 and
 *   DAT_0003c3be.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_store_offset_pair(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  
  if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
    iVar2 = clamp_value_and_set_flags_000c6682(IO8(0x3c572),IO8(0x3c570),IO8(0x3c571));
    uVar3 = clamp_value_and_set_flags_000c66c8(iVar2,IO8(0x3c572),IO8(0x3c573));
    if (((BITS8(0x3c193).b0 != 0)) && (((BITS8(0x3c58b).b1 != 0) && ((IO8(0x3c127) & 8) != 0)))) {
      if ((BITS8(0x3c101).b5 == 0)) {
        iVar2 = ae_update_mode_indexed_state();
      }
      else {
        iVar2 = -8;
      }
      if ((BITS8(0x3c589).b0 == 0)) {
        iVar4 = ae_compute_clamped_offset_low(uVar3,1);
        iVar2 = ((iVar4 + -0x50) - iVar2) - (uint)DAT_000f9de4;
      }
      else {
        iVar4 = ae_compute_clamped_offset_low(uVar3,1);
        iVar2 = ((iVar4 + -0x60) - iVar2) - (uint)DAT_000f9de4;
      }
      if (iVar2 < 0) {
        iVar2 = 0;
      }
      uVar3 = ae_clamp_value_to_range(uVar3 + iVar2);
      iVar2 = clamp_value_and_set_flags_000c6682(uVar3,IO8(0x3c570),IO8(0x3c571));
      if ((BITS8(0x3c589).b0 == 0)) {
        if (IO8(0x3c56a) < 0x69) {
          iVar4 = uVar3 + iVar2 + -0x10;
          if (iVar4 < (int)(uint)IO16(0x3c562)) {
            iVar4 = 0;
          }
          else {
            iVar4 = iVar4 - (uint)IO16(0x3c562);
          }
          if (8 < iVar4) {
            iVar4 = 8;
          }
          uVar3 = uVar3 + iVar4;
        }
        if ((int)(uint)IO8(0x3c577) < (int)uVar3) {
          uVar3 = (uint)IO8(0x3c577);
        }
      }
    }
    uVar1 = IO16(0x3c562);
    uVar5 = (ushort)iVar2;
    if (((IO8(0x3c127) & 8) == 0) && (((IO8(0x3c127) & 4) == 0 || ((BITS8(0x3c589).b5 == 0))))) {
      uVar5 = (ushort)IO8(0x3c571);
    }
    IO8(0x3c565) = (undefined1)uVar3;
    IO8(0x3c564) = (byte)uVar5;
    IO16(0x3c562) = uVar1;
    if (((IO8(0x3c440) == '\x06') && ((IO8(0x3c3be) == '\x01' || (IO8(0x3c3be) == '\x02')))) ||
       ((IO8(0x3c440) == '\0' && ((IO8(0x3c3bd) == '\x01' || (IO8(0x3c3bd) == '\x02')))))) {
      IO16(0x3c562) = uVar5 + (short)uVar3;
      compute_and_store_two_byte_result();
      IO16(0x3c562) = uVar1;
    }
  }
  else {
    IO8(0x3c565) = ae_compute_and_check_range();
    IO8(0x3c564) = clamp_value_and_set_flags_000c6682(IO8(0x3c565),IO8(0x3c570),IO8(0x3c571));
    if (((IO8(0x3c127) & 8) == 0) && (((IO8(0x3c127) & 4) == 0 || ((BITS8(0x3c589).b5 == 0))))) {
      IO8(0x3c564) = IO8(0x3c571);
    }
  }
  return;
}

/* @k10d clamp_value_to_range_000c39b6 @ 0x000c39b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps an input value to the range defined by two global bounds.
 * summary:
 *   The function takes a single uint parameter and compares it against two global
 *   variables, DAT_0003c576 and DAT_0003c573. It adjusts the parameter to the lower bound
 *   if it is too small, and to the upper bound if it is too large, then returns the clamped
 *   value. No other side effects or callees are present.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_value_to_range(uint param_1)

{
  if ((int)param_1 < (int)(uint)IO8(0x3c576)) {
    param_1 = (uint)IO8(0x3c576);
  }
  if ((int)(uint)IO8(0x3c573) < (int)param_1) {
    param_1 = (uint)IO8(0x3c573);
  }
  return param_1;
}
