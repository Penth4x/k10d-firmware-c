/* settings_ops_4.c - Companion Settings Part 4 (0xf5090..0xf667c)
 * Consolidated from 31 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_clamped_value_from_ram @ 0x000f5090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) compute_clamped_value_from_ram(void)

{
  short sVar2;
  undefined4 uVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    sVar2 = (short)(IO8(0x3c48a) + 2 >> 2) + -9;
  }
  else {
    sVar2 = (ushort)(IO8(0x3c48a) >> 3) * 3 + (ushort)(byte)((uint8_t *)&DAT_000fc8f0)[IO8(0x3c48a) & 7] +
            -0x11;
  }
  uVar1 = clamp_value_to_range_000d9ac0((int)sVar2,0,0xe);
  return uVar1;
}

/* @k10d compute_and_dispatch_value @ 0x000f50d6
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a short value from DAT_0003c48d and a branch on DAT_0003c3ac, then passes it
 *   to clamp_value_to_range_000d9ac0.
 * summary:
 *   Reads DAT_0003c48d and branches on DAT_0003c3ac. In one path it calls
 *   divide_two_integers with (0x42 - DAT_0003c48d, 4) and subtracts 9; in the other it
 *   calls divide_two_integers with (0x40 - DAT_0003c48d, 8), multiplies by 3, adds a byte
 *   from a table at DAT_000fc8f0 indexed by (DAT_0003c48d + 0x40) & 7, and subtracts 0x11.
 *   The resulting short is passed as the first argument to clamp_value_to_range_000d9ac0
 *   with second and third arguments 0 and 0xe. The roles of the DAT globals and the two
 *   callees are not established.
 * @end */
uint32_t __attribute__((noinline, noipa)) compute_and_dispatch_value(void)

{
  short sVar2;
  undefined4 uVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    sVar2 = divide_two_integers(0x42 - IO8(0x3c48d),4);
    sVar2 = sVar2 + -9;
  }
  else {
    sVar2 = divide_two_integers(0x40 - IO8(0x3c48d),8);
    sVar2 = sVar2 * 3 + (ushort)(byte)((uint8_t *)&DAT_000fc8f0)[(int)IO8(0x3c48d) + 0x40U & 7] + -0x11;
  }
  uVar1 = clamp_value_to_range_000d9ac0((int)sVar2,0,0xe);
  return uVar1;
}

/* @k10d decode_two_nibble_indices @ 0x000f513c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Splits a byte from a lookup table into two 4-bit indices and passes each to a helper.
 * summary:
 *   Selects one of two lookup tables based on DAT_0003c3ac, reads a byte at param_1, and
 *   extracts low/high nibbles. Calls or_bytes_into_four_globals_1 twice with four
 *   byte pointers derived from each nibble. Sets bits in DAT_0003c4b0 and DAT_0003c4b4
 *   based on whether param_1 is less than or greater than 7.
 * @end */
void __attribute__((noinline, noipa)) decode_two_nibble_indices(int param_1)

{
  bool bVar1;
  bool bVar2;
  byte bVar3;
  uint uVar4;
  uint uVar5;
  
  bVar1 = false;
  bVar2 = false;
  IO8(0x3c4b0) = 0;
  IO8(0x3c4b4) = 0;
  IO8(0x3c4b8) = 0;
  IO8(0x3c4bc) = 0;
  if (IO8(0x3c3ac) == '\0') {
    uVar4 = (byte)((uint8_t *)&DAT_000fa83b)[param_1] & 0xf;
    uVar5 = (uint)((byte)((uint8_t *)&DAT_000fa83b)[param_1] >> 4);
    if (param_1 < 7) {
      bVar2 = true;
    }
    else if (7 < param_1) {
      bVar1 = true;
    }
  }
  else {
    uVar4 = (byte)((uint8_t *)&DAT_000fa84b)[param_1] & 0xf;
    uVar5 = (uint)((byte)((uint8_t *)&DAT_000fa84b)[param_1] >> 4);
    if (param_1 < 7) {
      bVar2 = true;
    }
    else if (7 < param_1) {
      bVar1 = true;
    }
  }
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faabe)[uVar4],((uint8_t *)&DAT_000faacd)[uVar4],((uint8_t *)&DAT_000faadc)[uVar4],
               ((uint8_t *)&DAT_000faaeb)[uVar4]);
  or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faafa)[uVar5],((uint8_t *)&DAT_000fab09)[uVar5],((uint8_t *)&DAT_000fab18)[uVar5],
               ((uint8_t *)&DAT_000fab27)[uVar5]);
  bVar3 = IO8(0x3c4b4) | 8;
  if (bVar1) {
    IO8(0x3c4b0) = IO8(0x3c4b0) | 1;
  }
  else if (bVar2) {
    IO8(0x3c4b0) = IO8(0x3c4b0) | 1;
    BITS8(0x3c4bc).b0 = 1;
    BITS8(0x3c4b1).b7 = 1;
    bVar3 = IO8(0x3c4b4) | 9;
  }
  IO8(0x3c4b4) = bVar3;
  return;
}

/* @k10d set_flags_and_call_handler @ 0x000f5218
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in four global flag variables and calls a handler with parameters
 *   from one of two lookup tables.
 * summary:
 *   The function unconditionally sets bit 7 of DAT_0003c4b9 and bit 3 of DAT_0003c4b7 and
 *   DAT_0003c4bb. It then branches on DAT_0003c3ac to select one of two sets of four byte
 *   values from lookup tables at 0x000fab72 or 0x000fabb2, sets additional bits in
 *   DAT_0003c4b1, DAT_0003c4b5, and DAT_0003c4bd, and finally calls update_four_byte_flags
 *   with the selected values.
 * @end */
void __attribute__((noinline, noipa)) set_flags_and_call_handler(int param_1, uint32_t param_x1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  BITS8(0x3c4b9).b7 = 1;
  BITS8(0x3c4b7).b3 = 1;
  BITS8(0x3c4bb).b3 = 1;
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = ((uint8_t *)&DAT_000fab72)[param_1];
    uVar2 = ((uint8_t *)&DAT_000fab82)[param_1];
    uVar3 = ((uint8_t *)&DAT_000fab92)[param_1];
    uVar4 = ((uint8_t *)&DAT_000faba2)[param_1];
    IO8(0x3c4b1) = IO8(0x3c4b1) | 7;
    IO8(0x3c4b5) = IO8(0x3c4b5) | 0x85;
    BITS8(0x3c4bd).b0 = 1;
  }
  else {
    IO8(0x3c4b5) = IO8(0x3c4b5) | 0x87;
    IO8(0x3c4bd) = IO8(0x3c4bd) | 7;
    uVar1 = ((uint8_t *)&DAT_000fabb2)[param_1];
    uVar2 = ((uint8_t *)&DAT_000fabc2)[param_1];
    uVar3 = ((uint8_t *)&DAT_000fabd2)[param_1];
    uVar4 = ((uint8_t *)&DAT_000fabe2)[param_1];
    BITS8(0x3c4b1).b0 = 1;
  }
  update_four_byte_flags(uVar1,uVar2,uVar3,uVar4);
  return;
}

/* @k10d update_mode_flags_and_params @ 0x000f529c
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets bit flags in DAT_0003c4b2-b7 and calls parameter update routines based on
 *   DAT_0003c44a.
 * summary:
 *   The function ORs specific bits into several DAT_0003c4xx globals. It selects parameters
 *   from tables at 0xfa96a, 0xfa9a6, and 0xfa9e2 based on the value of DAT_0003c44a (0, 1,
 *   2, or other) and passes them to or_bytes_into_four_globals and
 *   set_four_flag_bytes. If DAT_0003c44a is non-zero, it further adjusts flags and calls
 *   compute_and_emit_indexed_values or compute_indexed_lookup_or with a calculated index.
 * @end */
void __attribute__((noinline, noipa)) update_mode_flags_and_params(void)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  BITS8(0x3c4b5).b6 = 1;
  BITS8(0x3c4b7).b6 = 1;
  BITS8(0x3c4b3).b5 = 1;
  if (IO8(0x3c44a) == '\0') {
    iVar4 = 0xe;
    iVar5 = 0xe;
    iVar6 = 0;
  }
  else if (IO8(0x3c44a) == '\x01') {
    iVar4 = 3;
    iVar5 = 10;
    iVar6 = 10;
  }
  else if (IO8(0x3c44a) == '\x02') {
    iVar4 = 5;
    iVar5 = 10;
    iVar6 = 10;
  }
  else {
    iVar4 = 10;
    iVar5 = 10;
    iVar6 = 10;
  }
  or_bytes_into_four_globals(*(undefined1 *)(iVar4 + 0xfa96a),*(undefined1 *)(iVar4 + 0xfa979),
               *(undefined1 *)(iVar4 + 0xfa988),*(undefined1 *)(iVar4 + 0xfa997));
  or_bytes_into_four_globals(*(undefined1 *)(iVar5 + 0xfa9a6),*(undefined1 *)(iVar5 + 0xfa9b5),
               *(undefined1 *)(iVar5 + 0xfa9c4),*(undefined1 *)(iVar5 + 0xfa9d3));
  set_four_flag_bytes((&DAT_000fa9e2)[iVar6],(&DAT_000fa9f0)[iVar6],(&DAT_000fa9fe)[iVar6],
               (&DAT_000faa0c)[iVar6]);
  if (IO8(0x3c44a) == '\0') {
    BITS8(0x3c4b2).b7 = 1;
    BITS8(0x3c4be).b5 = 1;
  }
  else {
    BITS8(0x3c4ba).b6 = 1;
    BITS8(0x3c4b6).b4 = 0;
    if (IO8(0x3c3ac) == '\0') {
      bVar1 = ((uint8_t *)&DAT_000fc8f8)[(uint)IO8(0x3c44e) * 2];
      bVar2 = ((uint8_t *)&DAT_000fc8f9)[(uint)IO8(0x3c44e) * 2];
    }
    else {
      bVar1 = ((uint8_t *)&DAT_000fc902)[(uint)IO8(0x3c44e) * 2];
      bVar2 = ((uint8_t *)&DAT_000fc903)[(uint)IO8(0x3c44e) * 2];
    }
    or_bytes_into_four_globals(((uint8_t *)&DAT_000faa1a)[bVar2],((uint8_t *)&DAT_000faa27)[bVar2],((uint8_t *)&DAT_000faa34)[bVar2],
                 ((uint8_t *)&DAT_000faa41)[bVar2]);
    or_bytes_into_four_globals(((uint8_t *)&DAT_000faa4e)[bVar1],((uint8_t *)&DAT_000faa5b)[bVar1],((uint8_t *)&DAT_000faa68)[bVar1],
                 ((uint8_t *)&DAT_000faa75)[bVar1]);
    if (IO8(0x3c3ac) == '\0') {
      uVar3 = IO8(0x3c48a) + 2 >> 2;
      if (uVar3 < 10) {
        iVar4 = 0;
      }
      else {
        iVar4 = uVar3 - 9;
      }
      if (0xd < iVar4) {
        iVar4 = 0xf;
      }
    }
    else {
      iVar4 = (uint)(IO8(0x3c48a) >> 3) * 3 + (uint)(byte)((uint8_t *)&DAT_000fc8f0)[IO8(0x3c48a) & 7] + -0x11;
      if (iVar4 < 1) {
        iVar4 = 0;
      }
      if (0xd < iVar4) {
        iVar4 = 0xf;
      }
    }
    if (IO8(0x3c44a) == '\x01') {
      compute_and_emit_indexed_values(__frv_reg_unset(4));
    }
    else if (IO8(0x3c44a) == '\x02') {
      compute_indexed_lookup_or(iVar4);
    }
  }
  return;
}

/* @k10d compute_and_emit_indexed_values @ 0x000f543c
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * purpose:
 *   Computes three clamped indices from state flags and calls a function with OR-combined
 *   table lookups.
 * summary:
 *   The function reads and modifies several byte-sized state variables (DAT_0003c4b1,
 *   DAT_0003c4b5, etc.) based on the values of DAT_0003c3ac and DAT_0003c44e. It calculates
 *   three indices (param_1, iVar9, iVar7) which are clamped to the range 0-15 and adjusted
 *   based on combinations of DAT_0003c3c4 and DAT_0003c041. Finally, it calls
 *   update_four_byte_flags with four arguments derived from OR-ing bytes at these indices
 *   from four different tables (DAT_000fab72, DAT_000fab82, DAT_000fab92, DAT_000faba2).
 * @end */
void __attribute__((noinline, noipa)) compute_and_emit_indexed_values(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  bVar1 = IO8(0x3c4b1) | 1;
  bVar2 = IO8(0x3c4bd) | 1;
  bVar6 = IO8(0x3c4b9) | 0x80;
  bVar3 = IO8(0x3c4b5) | 0x85;
  bVar4 = IO8(0x3c4b7) | 8;
  bVar5 = IO8(0x3c4bb) | 8;
  iVar8 = param_1;
  iVar9 = param_1;
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c4b1) = IO8(0x3c4b1) | 7;
    IO8(0x3c4b5) = bVar3;
    IO8(0x3c4bd) = bVar2;
    if (IO8(0x3c44e) == '\0') {
      iVar8 = param_1 + 1;
      iVar9 = param_1 + -1;
    }
    else if (IO8(0x3c44e) == '\x01') {
      iVar8 = param_1 + 2;
      iVar9 = param_1 + -2;
    }
    else if (IO8(0x3c44e) == '\x02') {
      iVar8 = param_1 + 3;
      iVar9 = param_1 + -3;
    }
    else if (IO8(0x3c44e) == '\x03') {
      iVar8 = param_1 + 4;
      iVar9 = param_1 + -4;
    }
    else if (IO8(0x3c44e) == '\x04') {
      iVar8 = param_1 + 5;
      iVar9 = param_1 + -5;
    }
    else if (IO8(0x3c44e) == '\x05') {
      iVar8 = param_1 + 6;
      iVar9 = param_1 + -6;
    }
  }
  else {
    IO8(0x3c4b5) = IO8(0x3c4b5) | 0x87;
    IO8(0x3c4bd) = IO8(0x3c4bd) | 7;
    IO8(0x3c4b1) = bVar1;
    if (IO8(0x3c44e) == '\0') {
      iVar8 = param_1 + 1;
      iVar9 = param_1 + -1;
    }
    else if (IO8(0x3c44e) == '\x01') {
      iVar8 = param_1 + 2;
      iVar9 = param_1 + -2;
    }
    else if (IO8(0x3c44e) == '\x02') {
      iVar8 = param_1 + 3;
      iVar9 = param_1 + -3;
    }
    else if (IO8(0x3c44e) == '\x03') {
      iVar8 = param_1 + 4;
      iVar9 = param_1 + -4;
    }
    else if (IO8(0x3c44e) == '\x04') {
      iVar8 = param_1 + 5;
      iVar9 = param_1 + -5;
    }
    else if (IO8(0x3c44e) == '\x05') {
      iVar8 = param_1 + 6;
      iVar9 = param_1 + -6;
    }
  }
  if (((iVar9 < 1) && (iVar9 = 0xf, (BITS8(0x3c028).b1 == 0))) && ((BITS8(0x3c022).b0 != 0))) {
    BITS8(0x3c4b5).b7 = 0;
    bVar4 = IO8(0x3c4b7) & 0xf7;
  }
  IO8(0x3c4b7) = bVar4;
  if (((0xd < iVar8) && (iVar8 = 0xf, (BITS8(0x3c028).b1 == 0))) && ((BITS8(0x3c022).b0 != 0))) {
    bVar6 = IO8(0x3c4b9) & 0x7f;
    bVar5 = IO8(0x3c4bb) & 0xf7;
  }
  IO8(0x3c4bb) = bVar5;
  IO8(0x3c4b9) = bVar6;
  iVar7 = iVar8;
  iVar10 = iVar9;
  if (((BITS8(0x3c022).b0 != 0)) && ((BITS8(0x3c028).b1 == 0))) {
    if (((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x01')) ||
         ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\0')))) ||
        ((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x02')))) ||
       ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x02')))) {
      iVar7 = 0xf;
    }
    else if ((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x02')) ||
             ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x02')))) ||
            (((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\0')) ||
             ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x01')))))) {
      iVar7 = 0xf;
      iVar10 = iVar8;
    }
    else if (((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\0')) ||
              ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x01')))) ||
             ((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x01')))) ||
            ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\0')))) {
      iVar7 = 0xf;
      iVar10 = iVar8;
      param_1 = iVar9;
    }
  }
  update_four_byte_flags((&DAT_000fab72)[param_1] | (&DAT_000fab72)[iVar10] | (&DAT_000fab72)[iVar7],
               (&DAT_000fab82)[param_1] | (&DAT_000fab82)[iVar10] | (&DAT_000fab82)[iVar7],
               ((uint8_t *)&DAT_000fab92)[param_1] | ((uint8_t *)&DAT_000fab92)[iVar10] | ((uint8_t *)&DAT_000fab92)[iVar7],
               ((uint8_t *)&DAT_000faba2)[param_1] | ((uint8_t *)&DAT_000faba2)[iVar10] | ((uint8_t *)&DAT_000faba2)[iVar7]);
  return;
}

/* @k10d compute_indexed_lookup_or @ 0x000f56ac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes four clamped indices from a base and state flags, then ORs bytes from four
 *   parallel lookup tables and passes the results to a helper.
 * summary:
 *   The function reads byte-sized state variables (DAT_0003c4b1, etc.) and a mode selector
 *   (DAT_0003c44e) to determine offsets for four indices. It clamps these indices to a
 *   maximum of 15 and applies additional logic based on flags in DAT_0003c022 and
 *   DAT_0003c028. Finally, it ORs together bytes from four parallel lookup tables
 *   (DAT_000fab72, etc.) using the computed indices and passes the results to
 *   update_four_byte_flags.
 * @end */
void __attribute__((noinline, noipa)) compute_indexed_lookup_or(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  
  bVar1 = IO8(0x3c4b1) | 1;
  bVar2 = IO8(0x3c4bd) | 1;
  bVar6 = IO8(0x3c4b9) | 0x80;
  bVar3 = IO8(0x3c4b5) | 0x85;
  bVar4 = IO8(0x3c4b7) | 8;
  bVar5 = IO8(0x3c4bb) | 8;
  iVar9 = param_1;
  iVar10 = param_1;
  iVar12 = param_1;
  iVar13 = param_1;
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c4b1) = IO8(0x3c4b1) | 7;
    IO8(0x3c4b5) = bVar3;
    IO8(0x3c4bd) = bVar2;
    if (IO8(0x3c44e) == '\0') {
      iVar9 = param_1 + 2;
      iVar10 = param_1 + -2;
      iVar12 = param_1 + 1;
      iVar13 = param_1 + -1;
    }
    else if (IO8(0x3c44e) == '\x01') {
      iVar9 = param_1 + 4;
      iVar10 = param_1 + -4;
      iVar12 = param_1 + 2;
      iVar13 = param_1 + -2;
    }
    else if (IO8(0x3c44e) == '\x02') {
      iVar9 = param_1 + 6;
      iVar10 = param_1 + -6;
      iVar12 = param_1 + 3;
      iVar13 = param_1 + -3;
    }
    else if (IO8(0x3c44e) == '\x03') {
      iVar9 = param_1 + 8;
      iVar10 = param_1 + -8;
      iVar12 = param_1 + 4;
      iVar13 = param_1 + -4;
    }
  }
  else {
    IO8(0x3c4b5) = IO8(0x3c4b5) | 0x87;
    IO8(0x3c4bd) = IO8(0x3c4bd) | 7;
    IO8(0x3c4b1) = bVar1;
    if (IO8(0x3c44e) == '\0') {
      iVar9 = param_1 + 2;
      iVar10 = param_1 + -2;
      iVar12 = param_1 + 1;
      iVar13 = param_1 + -1;
    }
    else if (IO8(0x3c44e) == '\x01') {
      iVar9 = param_1 + 4;
      iVar10 = param_1 + -4;
      iVar12 = param_1 + 2;
      iVar13 = param_1 + -2;
    }
    else if (IO8(0x3c44e) == '\x02') {
      iVar9 = param_1 + 6;
      iVar10 = param_1 + -6;
      iVar12 = param_1 + 3;
      iVar13 = param_1 + -3;
    }
    else if (IO8(0x3c44e) == '\x03') {
      iVar9 = param_1 + 8;
      iVar10 = param_1 + -8;
      iVar12 = param_1 + 4;
      iVar13 = param_1 + -4;
    }
    else if (IO8(0x3c44e) == '\x04') {
      iVar9 = param_1 + 10;
      iVar10 = param_1 + -10;
      iVar12 = param_1 + 5;
      iVar13 = param_1 + -5;
    }
    else if (IO8(0x3c44e) == '\x05') {
      iVar9 = param_1 + 0xc;
      iVar10 = param_1 + -0xc;
      iVar12 = param_1 + 6;
      iVar13 = param_1 + -6;
    }
  }
  if (iVar13 < 1) {
    iVar13 = 0xf;
  }
  if (0xd < iVar12) {
    iVar12 = 0xf;
  }
  if (((iVar10 < 1) && (iVar10 = 0xf, (BITS8(0x3c028).b1 == 0))) && ((BITS8(0x3c022).b0 != 0))) {
    BITS8(0x3c4b5).b7 = 0;
    bVar4 = IO8(0x3c4b7) & 0xf7;
  }
  IO8(0x3c4b7) = bVar4;
  if (((0xd < iVar9) && (iVar9 = 0xf, (BITS8(0x3c028).b1 == 0))) && ((BITS8(0x3c022).b0 != 0))) {
    bVar6 = IO8(0x3c4b9) & 0x7f;
    bVar5 = IO8(0x3c4bb) & 0xf7;
  }
  IO8(0x3c4bb) = bVar5;
  IO8(0x3c4b9) = bVar6;
  iVar7 = iVar9;
  iVar8 = iVar12;
  iVar11 = iVar10;
  iVar14 = iVar13;
  if (((BITS8(0x3c022).b0 != 0)) && ((BITS8(0x3c028).b1 == 0))) {
    iVar8 = iVar9;
    if ((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x01')) ||
        ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x01')))) ||
       (((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x03')) ||
        ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x02')))))) {
      iVar7 = 0xf;
    }
    else if ((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x02')) ||
             ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x03')))) ||
            (((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x01')) ||
             ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x01')))))) {
      iVar7 = 0xf;
      iVar11 = iVar12;
      iVar14 = iVar10;
    }
    else if (((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x03')) ||
              ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\0')))) ||
             ((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x04')))) ||
            ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x04')))) {
      iVar7 = 0xf;
      iVar8 = iVar12;
    }
    else if ((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\x04')) ||
             ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x04')))) ||
            (((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\0')) ||
             ((IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\x03')))))) {
      iVar7 = 0xf;
      iVar11 = iVar12;
    }
    else if ((((IO8(0x3c3c4) == '\0') && (IO8(0x3c041) == '\0')) ||
             ((IO8(0x3c3c4) == '\x01' && (IO8(0x3c041) == '\x02')))) ||
            (((IO8(0x3c3c4) == '\x02' && (IO8(0x3c041) == '\x02')) ||
             ((iVar8 = iVar12, IO8(0x3c3c4) == '\x03' && (IO8(0x3c041) == '\0')))))) {
      iVar7 = 0xf;
      iVar8 = iVar9;
      iVar11 = iVar12;
      iVar14 = iVar10;
      param_1 = iVar13;
    }
  }
  update_four_byte_flags((&DAT_000fab72)[param_1] | (&DAT_000fab72)[iVar14] | (&DAT_000fab72)[iVar11] |
               (&DAT_000fab72)[iVar8] | (&DAT_000fab72)[iVar7],
               ((uint8_t *)&DAT_000fab82)[param_1] | ((uint8_t *)&DAT_000fab82)[iVar14] | ((uint8_t *)&DAT_000fab82)[iVar11] |
               ((uint8_t *)&DAT_000fab82)[iVar8] | ((uint8_t *)&DAT_000fab82)[iVar7],
               ((uint8_t *)&DAT_000fab92)[param_1] | ((uint8_t *)&DAT_000fab92)[iVar14] | ((uint8_t *)&DAT_000fab92)[iVar11] |
               ((uint8_t *)&DAT_000fab92)[iVar8] | ((uint8_t *)&DAT_000fab92)[iVar7],
               ((uint8_t *)&DAT_000faba2)[param_1] | ((uint8_t *)&DAT_000faba2)[iVar14] | ((uint8_t *)&DAT_000faba2)[iVar11] |
               ((uint8_t *)&DAT_000faba2)[iVar8] | ((uint8_t *)&DAT_000faba2)[iVar7]);
  return;
}

/* @k10d compute_clamped_index_and_dispatch @ 0x000f5a1e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a clamped index from DAT_0003c574 and calls select_and_apply_byte_pair with it
 *   and a secondary flag.
 * summary:
 *   Reads DAT_0003c574 and applies different arithmetic based on DAT_0003c3ac, clamping the
 *   result to the range [0, 0xe]. If DAT_0003c022 bit 0 is clear, it overrides the index to
 *   0xf and the flag to 0. Finally, it calls select_and_apply_byte_pair with the computed
 *   index and flag. The specific meaning of the index and flag is not determinable from the
 *   provided context.
 * @end */
void __attribute__((noinline, noipa)) compute_clamped_index_and_dispatch(void)

{
  int iVar1;
  undefined1 uVar2;
  
  if (IO8(0x3c3ac) == '\0') {
    iVar1 = (IO8(0x3c574) + 2 >> 2) - 9;
  }
  else {
    iVar1 = (uint)(IO8(0x3c574) >> 3) * 3 + (uint)(byte)((uint8_t *)&DAT_000fc8f0)[IO8(0x3c574) & 7] + -0x11;
  }
  uVar2 = iVar1 < 0;
  if ((bool)uVar2) {
    iVar1 = 0;
  }
  if (0xd < iVar1) {
    iVar1 = 0xe;
    uVar2 = 2;
  }
  if ((BITS8(0x3c022).b0 == 0)) {
    iVar1 = 0xf;
    uVar2 = 0;
  }
  select_and_apply_byte_pair(iVar1,uVar2);
  return;
}

/* @k10d select_and_apply_byte_pair @ 0x000f5a7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects one of two byte pairs from indexed tables based on a flag, then calls a helper
 *   with the selected values.
 * summary:
 *   The function checks the flag at DAT_0003c3ac to choose between two sets of four byte
 *   tables (DAT_000fabf2..DAT_000fac62). It indexes these tables with param_1 to retrieve
 *   four bytes, updates several bit flags in the DAT_0003c4b1..DAT_0003c4bd range, and
 *   passes the four retrieved bytes to update_four_byte_flags. It then performs additional
 *   bit manipulations on DAT_0003c4b5, DAT_0003c4b7, DAT_0003c4b9, and DAT_0003c4bb,
 *   conditionally clearing specific bits if param_2 is 1 or 2 and DAT_0003c028 bit 1 is
 *   clear.
 * @end */
void __attribute__((noinline, noipa)) select_and_apply_byte_pair(int param_1,int param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = ((uint8_t *)&DAT_000fabf2)[param_1];
    uVar2 = ((uint8_t *)&DAT_000fac02)[param_1];
    uVar3 = ((uint8_t *)&DAT_000fac12)[param_1];
    uVar4 = ((uint8_t *)&DAT_000fac22)[param_1];
    IO8(0x3c4b1) = IO8(0x3c4b1) | 7;
    IO8(0x3c4b5) = IO8(0x3c4b5) | 5;
    BITS8(0x3c4bd).b0 = 1;
  }
  else {
    IO8(0x3c4b5) = IO8(0x3c4b5) | 7;
    IO8(0x3c4bd) = IO8(0x3c4bd) | 7;
    uVar1 = ((uint8_t *)&DAT_000fac32)[param_1];
    uVar2 = ((uint8_t *)&DAT_000fac42)[param_1];
    uVar3 = ((uint8_t *)&DAT_000fac52)[param_1];
    uVar4 = ((uint8_t *)&DAT_000fac62)[param_1];
    BITS8(0x3c4b1).b0 = 1;
  }
  update_four_byte_flags(uVar1,uVar2,uVar3,uVar4);
  bVar5 = IO8(0x3c4b5) | 0x80;
  bVar6 = IO8(0x3c4b7) | 8;
  if ((param_2 == 1) && ((BITS8(0x3c028).b1 == 0))) {
    bVar5 = IO8(0x3c4b5) & 0x7f;
    bVar6 = IO8(0x3c4b7) & 0xf7;
  }
  IO8(0x3c4b7) = bVar6;
  IO8(0x3c4b5) = bVar5;
  bVar5 = IO8(0x3c4b9) | 0x80;
  bVar6 = IO8(0x3c4bb) | 8;
  if ((param_2 == 2) && ((BITS8(0x3c028).b1 == 0))) {
    bVar5 = IO8(0x3c4b9) & 0x7f;
    bVar6 = IO8(0x3c4bb) & 0xf7;
  }
  IO8(0x3c4bb) = bVar6;
  IO8(0x3c4b9) = bVar5;
  return;
}

/* @k10d select_and_apply_nibble_params @ 0x000f5b28
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Selects a 16-bit index from lookup tables based on state flags and applies four
 *   associated 4-byte parameter sets via or_bytes_into_four_globals_1.
 * summary:
 *   The function reads state flags (DAT_0003f324, DAT_0003f327, DAT_0003c022, DAT_0003c440)
 *   to determine a base offset and a 16-bit index from lookup tables at 0x000fa916,
 *   0x000fa926, or 0x000fa942. It extracts four 4-bit nibbles from this index and uses them
 *   to index into four separate arrays of 4-byte structures. Each of these four 4-byte
 *   values is passed to or_bytes_into_four_globals_1. The function also sets bits in
 *   DAT_0003c4bb or DAT_0003c4b8 depending on DAT_0003f327.
 * @end */
void __attribute__((noinline, noipa)) select_and_apply_nibble_params(void)

{
  ushort uVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar4 = 0x40;
  }
  else {
    uVar4 = 0x48;
  }
  if ((BITS8(0x3f327).b0 == 0)) {
    BITS8(0x3c4bb).b0 = 1;
  }
  else {
    BITS8(0x3c4b8).b1 = 1;
  }
  if (((BITS8(0x3c022).b0 != 0)) ||
     ((IO8(0x3c440) != '\a' && (((BITS8(0x3c4db).b5 == 0) || ((BITS8(0x3c410).b6 == 0))))))) {
    uVar2 = IO8(0x3c566);
    if ((BITS8(0x3c022).b0 == 0)) {
      uVar2 = IO8(0x3c483);
    }
    uVar3 = clamp_value_to_range_000d9ac0(uVar2,0x20,uVar4);
    if (((IO8(0x3c440) == '\x06') || (IO8(0x3c440) == '\a')) || (IO8(0x3c3c8) != '\0')) {
      if (IO8(0x3c3ac) == '\0') {
        uVar1 = *(const ushort *)(0xfa926 + ((uVar3 + 2 >> 2) - 6) * 2);
        uVar3 = uVar1 & 0xf;
        uVar7 = uVar1 >> 4 & 0xf;
        uVar6 = uVar1 >> 8 & 0xf;
        uVar5 = (uint)(uVar1 >> 0xc);
      }
      else {
        uVar1 = *(const ushort *)
                (0xfa942 +
                ((uVar3 >> 3) * 3 + (uint)(byte)((volatile uint8_t *)&DAT_000fc8f0)[uVar3 & 7] + -9) * 2);
        uVar3 = uVar1 & 0xf;
        uVar7 = uVar1 >> 4 & 0xf;
        uVar6 = uVar1 >> 8 & 0xf;
        uVar5 = (uint)(uVar1 >> 0xc);
      }
    }
    else {
      uVar1 = *(const ushort *)(0xfa916 + ((uVar3 + 3 >> 3) - 3) * 2);
      uVar3 = uVar1 & 0xf;
      uVar7 = uVar1 >> 4 & 0xf;
      uVar6 = uVar1 >> 8 & 0xf;
      uVar5 = (uint)(uVar1 >> 0xc);
    }
    if (IO8(0x3c440) == '\x06') {
      if (((((BITS8(0x3c580).b3 != 0)) || ((BITS8(0x3c58b).b5 != 0))) ||
          (((BITS8(0x3c580).b2 != 0) || (((BITS8(0x3c581).b1 != 0) || ((BITS8(0x3c581).b0 != 0)))))))
         && ((BITS8(0x3c028).b1 == 0))) {
        uVar3 = DAT_000fa940 & 0xf;
        uVar7 = DAT_000fa940 >> 4 & 0xf;
        uVar6 = DAT_000fa940 >> 8 & 0xf;
        uVar5 = (uint)(DAT_000fa940 >> 0xc);
      }
    }
    else if ((BITS8(0x3c4db).b1 != 0)) {
      if (IO8(0x3c4a6) < 9) {
        uVar3 = 0xd;
        uVar7 = 0xd;
        uVar6 = 0xd;
        uVar5 = 0xd;
      }
      else {
        BITS8(0x3c4db).b1 = 0;
        IO8(0x3c4a6) = 0;
      }
    }
    or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faa82)[uVar3],((uint8_t *)&DAT_000faa91)[uVar3],((uint8_t *)&DAT_000faaa0)[uVar3],
                 ((uint8_t *)&DAT_000faaaf)[uVar3]);
    or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faabe)[uVar7],((uint8_t *)&DAT_000faacd)[uVar7],((uint8_t *)&DAT_000faadc)[uVar7],
                 ((uint8_t *)&DAT_000faaeb)[uVar7]);
    or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faafa)[uVar6],((uint8_t *)&DAT_000fab09)[uVar6],((uint8_t *)&DAT_000fab18)[uVar6],
                 ((uint8_t *)&DAT_000fab27)[uVar6]);
    or_bytes_into_four_globals_1(((uint8_t *)&DAT_000fab36)[uVar5],((uint8_t *)&DAT_000fab45)[uVar5],((uint8_t *)&DAT_000fab54)[uVar5],
                 ((uint8_t *)&DAT_000fab63)[uVar5]);
  }
  return;
}

/* @k10d clear_state_flags_and_set_bit @ 0x000f5d3e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Zeroes a 16-byte state block, preserves bit 3 of a flag byte, and sets bit 7 of another
 *   flag byte.
 * summary:
 *   The function writes zero to DAT_0003c4b0 through DAT_0003c4be, clearing a 16-byte
 *   region. It then masks DAT_0003c4bf to keep only bit 3 (value 8) and sets bit 7 (0x80)
 *   in DAT_0003c4da. No callees are invoked, and the specific meaning of these globals is
 *   not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) clear_state_flags_and_set_bit(void)

{
  IO8(0x3c4b0) = 0;
  IO8(0x3c4b1) = 0;
  IO8(0x3c4b2) = 0;
  IO8(0x3c4b3) = 0;
  IO8(0x3c4b4) = 0;
  IO8(0x3c4b5) = 0;
  IO8(0x3c4b6) = 0;
  IO8(0x3c4b7) = 0;
  IO8(0x3c4b8) = 0;
  IO8(0x3c4b9) = 0;
  IO8(0x3c4ba) = 0;
  IO8(0x3c4bb) = 0;
  IO8(0x3c4bc) = 0;
  IO8(0x3c4bd) = 0;
  IO8(0x3c4be) = 0;
  IO8(0x3c4bf) = IO8(0x3c4bf) & 8;
  BITS8(0x3c4da).b7 = 1;
  return;
}

/* @k10d update_mode_dependent_flags @ 0x000f5dca
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally sets or clears bits in two byte variables based on a mode selector, then
 *   calls a series of update routines.
 * summary:
 *   The function reads a mode value from DAT_0003c440 and conditionally modifies bits 5 and
 *   6 of DAT_0003c4b3 and DAT_0003c4b7 based on various other state flags. It writes these
 *   modified values back to the globals and then calls ten subsequent functions
 *   (set_status_flags_by_mode through update_flag_byte_from_state). The specific meaning of
 *   the mode values and flags is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) update_mode_dependent_flags(void)

{
  byte bVar1;
  byte bVar2;
  
  if (((IO8(0x3c440) == 8) && ((BITS8(0x3c4de).b0 == 0))) ||
      (((IO8(0x3c440) == 0x11) &&
       ((((BITS8(0x3c4d4).b6 == 0) && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))))
       ) && (((BITS8(0x3c1eb).b5 != 0) && ((BITS8(0x3c038).b1 == 0)))))) {
    compute_clamped_index_and_dispatch();
  }
  bVar1 = IO8(0x3c4b3);
  bVar2 = IO8(0x3c4b7);
  if ((IO8(0x3c440) != 0) && (IO8(0x3c440) != 1)) {
    if (IO8(0x3c440) == 4) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      if (((IO8(0x3c3c1) == '\0') && (((BITS8(0x3c58a).b6 != 0) || ((BITS8(0x3c58a).b7 != 0)))))
         && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))) {
        bVar1 = IO8(0x3c4b3) & 0xdf;
      }
    }
    else if (IO8(0x3c440) == 5) {
      bVar2 = IO8(0x3c4b7) | 0x40;
      if (((IO8(0x3c3c1) == '\0') &&
          ((((BITS8(0x3c58a).b2 != 0) || ((BITS8(0x3c58a).b3 != 0))) && ((BITS8(0x3c022).b0 != 0)))))
         && ((IO8(0x3c028) & 2) == 0)) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 2) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      if (((IO8(0x3c3c1) == '\x01') && ((BITS8(0x3c580).b7 != 0))) &&
         (((BITS8(0x3c580).b3 != 0) && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))))) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 3) {
      bVar2 = IO8(0x3c4b7) | 0x40;
      if ((((IO8(0x3c3c1) == '\x01') && ((BITS8(0x3c580).b6 != 0))) && ((BITS8(0x3c580).b2 != 0)))
         && (((BITS8(0x3c022).b0 != 0) && ((IO8(0x3c028) & 2) == 0)))) {
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
    else if (IO8(0x3c440) == 8) {
      if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
        bVar1 = IO8(0x3c4b3) | 0x20;
        bVar2 = IO8(0x3c4b7) | 0x40;
      }
      else {
        bVar1 = IO8(0x3c4b3) | 0x20;
      }
    }
    else if (IO8(0x3c440) == 0x11) {
      if ((((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) && ((BITS8(0x3c4d4).b6 == 0)))
      {
        bVar2 = IO8(0x3c4b7) | 0x40;
      }
    }
    else if (((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) && (IO8(0x3c440) == 7)) {
      bVar1 = IO8(0x3c4b3) | 0x20;
      bVar2 = IO8(0x3c4b7) | 0x40;
      if ((((BITS8(0x3c581).b2 != 0)) || ((BITS8(0x3c581).b3 != 0))) && ((IO8(0x3c028) & 2) == 0)) {
        bVar1 = IO8(0x3c4b3) & 0xdf;
        bVar2 = IO8(0x3c4b7) & 0xbf;
      }
    }
  }
  IO8(0x3c4b7) = bVar2;
  IO8(0x3c4b3) = bVar1;
  set_status_flags_by_mode();
  set_flag_by_mode_index();
  update_flag_bit_6();
  adjust_flag_bit_6();
  update_status_byte_flags();
  update_status_flag_bits_1();
  update_status_flag_bit3();
  set_flag_if_bit1_set();
  update_flag_byte_from_state();
  return;
}

/* @k10d set_status_flags_by_mode @ 0x000f5fb8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in three global flag variables based on the value of a mode
 *   selector.
 * summary:
 *   The function reads a global variable DAT_0003c46d and uses a switch statement to OR
 *   specific bit patterns into three adjacent global variables (DAT_0003c4b7, DAT_0003c4bb,
 *   DAT_0003c4bf). The bit patterns set (0x20, 2, 0x22) vary depending on the case value
 *   (1-10). No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) set_status_flags_by_mode(void)

{
  switch(IO8(0x3c46d)) {
  case 1:
    IO8(0x3c4bb) = IO8(0x3c4bb) | 0x20;
    break;
  case 2:
    IO8(0x3c4bf) = IO8(0x3c4bf) | 0x20;
    break;
  case 3:
    IO8(0x3c4bb) = IO8(0x3c4bb) | 0x20;
    IO8(0x3c4bf) = IO8(0x3c4bf) | 0x20;
    break;
  case 5:
  case 6:
  case 7:
    IO8(0x3c4b7) = IO8(0x3c4b7) | 2;
    break;
  case 8:
  case 10:
    IO8(0x3c4b7) = IO8(0x3c4b7) | 0x22;
    break;
  case 9:
    IO8(0x3c4bb) = IO8(0x3c4bb) | 0x20;
    IO8(0x3c4b7) = IO8(0x3c4b7) | 0x22;
  }
  return;
}

/* @k10d set_flag_by_mode_index @ 0x000f5ffc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in three flag words based on the value of a mode index.
 * summary:
 *   Reads the 8-bit value at DAT_0003c447 and uses it as a switch index. Depending on the
 *   case, it ORs the value 2 or 0x10 into one of three adjacent byte variables
 *   (DAT_0003c4bb, DAT_0003c4bf, DAT_0003c4b7). The function has no callees and only
 *   modifies these local/global state variables.
 * @end */
void __attribute__((noinline, noipa)) set_flag_by_mode_index(void)

{
  switch(IO8(0x3c447)) {
  case 0:
    IO8(0x3c4bb) = IO8(0x3c4bb) | 2;
    break;
  case 1:
    IO8(0x3c4bf) = IO8(0x3c4bf) | 2;
    IO8(0x3c4bb) = IO8(0x3c4bb) | 2;
    break;
  case 2:
  case 3:
    IO8(0x3c4bf) = IO8(0x3c4bf) | 0x10;
    break;
  case 4:
  case 5:
    BITS8(0x3c4b7).b4 = 1;
  }
  return;
}

/* @k10d update_flag_bit_6 @ 0x000f6030
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets or clears bit 6 of the byte at DAT_0003c4b5 based on bits in
 *   DAT_0003c4d0 and DAT_0003c4d3.
 * summary:
 *   The function reads DAT_0003c4b5 and conditionally modifies bit 6 (0x40) based on the
 *   state of bit 5 (0x20) in DAT_0003c4d0 and bit 4 (0x10) in DAT_0003c4d3. If specific
 *   conditions are met, it sets bit 6; otherwise, it clears it. The result is written back
 *   to DAT_0003c4b5. No other side effects or callees are involved.
 * @end */
void __attribute__((noinline, noipa)) update_flag_bit_6(void)

{
  byte bVar1;
  
  if (((((BITS8(0x3c4d0).b5 != 0)) || (bVar1 = IO8(0x3c4b5), (BITS8(0x3c4d3).b4 != 0))) &&
      (bVar1 = IO8(0x3c4b5) | 0x40, (BITS8(0x3c4d0).b5 != 0))) &&
     (((BITS8(0x3c4d3).b4 != 0) && ((BITS8(0x3c028).b2 == 0))))) {
    bVar1 = IO8(0x3c4b5) & 0xbf;
  }
  IO8(0x3c4b5) = bVar1;
  return;
}

/* @k10d adjust_flag_bit_6 @ 0x000f605a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets or clears bit 6 of the byte at DAT_0003c4b9 based on three other
 *   flag bytes.
 * summary:
 *   Reads DAT_0003c4b9 and conditionally modifies bit 6 (0x40). If DAT_0003c4d3 has bit 3
 *   set, DAT_0003c393 has bit 2 set, and DAT_0003c028 has bit 1 clear, bit 6 is set;
 *   otherwise, if the first two conditions hold, bit 6 is cleared. The result is written
 *   back to DAT_0003c4b9. No MMIO or known subsystem registers are touched.
 * @end */
void __attribute__((noinline, noipa)) adjust_flag_bit_6(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3c4b9);
  if ((((BITS8(0x3c4d3).b3 != 0)) && (bVar1 = IO8(0x3c4b9) | 0x40, (BITS8(0x3c393).b2 != 0))) &&
     ((BITS8(0x3c028).b1 == 0))) {
    bVar1 = IO8(0x3c4b9) & 0xbf;
  }
  IO8(0x3c4b9) = bVar1;
  return;
}

/* @k10d clear_flag_bits_and_call_two_routines @ 0x000f607c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally clears specific bits in three global byte variables, then calls two other
 *   functions.
 * summary:
 *   The function checks bit 0 of DAT_0003c022 and, if clear, masks off bit 0 of
 *   DAT_0003c58c, bit 2 of DAT_0003c58b, and bit 0 of DAT_0003c18e. It then checks bit 0 of
 *   DAT_0003c036 and, if clear, masks off bit 0 of DAT_0003c58c again. Finally, it calls
 *   set_bit1_of_dat_0003c4b3 and set_bit2_of_dat_0003c4bf. The roles of the DAT globals and
 *   the two callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_bits_and_call_two_routines(void)

{
  if ((BITS8(0x3c022).b0 == 0)) {
    BITS8(0x3c58c).b0 = 0;
    IO8(0x3c58b) = IO8(0x3c58b) & 0xe9;
    BITS8(0x3c18e).b0 = 0;
  }
  if ((BITS8(0x3c036).b0 == 0)) {
    BITS8(0x3c58c).b0 = 0;
  }
  set_bit1_of_dat_0003c4b3();
  set_bit2_of_dat_0003c4bf();
  return;
}

/* @k10d set_bit1_of_dat_0003c4b3 @ 0x000f60ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets bit 1 of the global DAT_0003c4b3 based on several other global flag
 *   bits.
 * summary:
 *   The function reads multiple 1-bit and multi-bit flags from globals in the
 *   0x0003c000-0x0003c500 range. Depending on the combination of these flags, it ORs the
 *   value 2 into DAT_0003c4b3. It has no callees and performs no memory writes other than
 *   to DAT_0003c4b3. The specific meaning of the flags and the target global is not
 *   determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) set_bit1_of_dat_0003c4b3(void)

{
  if (((BITS8(0x3c58b).b4 == 0)) || ((BITS8(0x3c198).b0 == 0))) {
    if ((BITS8(0x3c198).b0 == 0)) {
      if ((((BITS8(0x3c58c).b0 != 0)) && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c028).b2 != 0))) {
        BITS8(0x3c4b3).b1 = 1;
      }
    }
    else {
      BITS8(0x3c4b3).b1 = 1;
    }
  }
  else if ((BITS8(0x3c028).b0 != 0)) {
    BITS8(0x3c4b3).b1 = 1;
  }
  return;
}

/* @k10d set_bit2_of_dat_0003c4bf @ 0x000f60ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets bit 2 (value 4) of the global flag word at DAT_0003c4bf based on
 *   several other flag bits.
 * summary:
 *   The function evaluates a nested decision tree over multiple single-byte global flags
 *   (DAT_0003c022, DAT_0003c193, DAT_0003c18e, DAT_0003c58b, DAT_0003c198, DAT_0003c58c,
 *   DAT_0003c4de, DAT_0003c028). Depending on the combination of set/clear bits, it may OR
 *   the value 4 into DAT_0003c4bf. No other side effects or memory writes occur. The role
 *   of the individual flag bytes is not determinable from this code alone.
 * @end */
void __attribute__((noinline, noipa)) set_bit2_of_dat_0003c4bf(void)

{
  if ((((BITS8(0x3c022).b5 == 0)) || ((BITS8(0x3c193).b0 == 0))) ||
     (((BITS8(0x3c18e).b5 == 0) && ((BITS8(0x3c18e).b4 == 0))))) {
    if ((((BITS8(0x3c58b).b4 == 0)) || ((BITS8(0x3c198).b0 == 0))) &&
       (((BITS8(0x3c58b).b2 == 0) || ((BITS8(0x3c58b).b1 == 0))))) {
      if (((BITS8(0x3c198).b0 == 0)) && ((BITS8(0x3c58b).b1 == 0))) {
        if ((((BITS8(0x3c58c).b0 != 0)) && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c028).b2 != 0))) {
          BITS8(0x3c4bf).b2 = 1;
        }
      }
      else {
        BITS8(0x3c4bf).b2 = 1;
      }
    }
    else if ((BITS8(0x3c028).b0 != 0)) {
      BITS8(0x3c4bf).b2 = 1;
    }
  }
  else if ((BITS8(0x3c18e).b0 == 0)) {
    if (((BITS8(0x3c198).b0 != 0)) || ((BITS8(0x3c58b).b1 != 0))) {
      BITS8(0x3c4bf).b2 = 1;
    }
  }
  else if ((BITS8(0x3c028).b0 != 0)) {
    BITS8(0x3c4bf).b2 = 1;
  }
  return;
}

/* @k10d set_bit_7_of_0x3c4bd @ 0x000f616e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 7 of the global variable at 0x3c4bd, conditionally based on bits in 0x3c4d0
 *   and 0x3c4d1.
 * summary:
 *   The function checks bit 3 of DAT_0003c4d1. If clear, it checks bit 6 of DAT_0003c4d0;
 *   if that is set, it sets bit 7 of DAT_0003c4bd. If bit 3 of DAT_0003c4d1 is set, it
 *   unconditionally sets bit 7 of DAT_0003c4bd. No other side effects or callees are
 *   present.
 * @end */
void __attribute__((noinline, noipa)) set_bit_7_of_0x3c4bd(void)

{
  if ((BITS8(0x3c4d1).b3 == 0)) {
    if ((BITS8(0x3c4d0).b6 != 0)) {
      BITS8(0x3c4bd).b7 = 1;
    }
  }
  else {
    BITS8(0x3c4bd).b7 = 1;
  }
  return;
}

/* @k10d update_status_flag_bits @ 0x000f618a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 3 of a status word and conditionally sets or clears bits in two related flag
 *   registers based on state variables.
 * summary:
 *   The function first clears bit 3 (0x08) of DAT_0003c4db. It then evaluates a complex set
 *   of conditions involving DAT_0003f326, DAT_0003c410, and several other state variables
 *   (DAT_0003c483, DAT_0003c566, DAT_0003c3b0). Depending on these conditions, it sets bit
 *   3 of DAT_0003c4db and either sets bit 0 of DAT_0003c4bb or bit 1 of DAT_0003c4b8, based
 *   on bit 0 of DAT_0003f327. In one branch, it also calls clear_flag_bit_based_on_state
 *   and may clear the previously set bit in DAT_0003c4bb or DAT_0003c4b8 if additional
 *   conditions are met.
 * @end */
void __attribute__((noinline, noipa)) update_status_flag_bits_1(void)

{
  BITS8(0x3c4db).b3 = 0;
  if ((BITS8(0x3f326).b2 == 0)) {
    if ((BITS8(0x3c410).b6 == 0)) {
      if ((IO8(0x3c483) < 0x30) || (IO8(0x3c3b0) != '\x01')) {
        if ((IO8(0x3c483) < 0x38) || (IO8(0x3c3b0) != '\x02')) {
          if ((IO8(0x3c483) < 0x40) || (IO8(0x3c3b0) != '\x03')) {
            if ((0x47 < IO8(0x3c483)) && (IO8(0x3c3b0) == '\x04')) {
              IO8(0x3c4db) = IO8(0x3c4db) | 8;
              if ((BITS8(0x3f327).b0 == 0)) {
                BITS8(0x3c4bb).b0 = 1;
              }
              else {
                BITS8(0x3c4b8).b1 = 1;
              }
            }
          }
          else {
            IO8(0x3c4db) = IO8(0x3c4db) | 8;
            if ((BITS8(0x3f327).b0 == 0)) {
              BITS8(0x3c4bb).b0 = 1;
            }
            else {
              BITS8(0x3c4b8).b1 = 1;
            }
          }
        }
        else {
          IO8(0x3c4db) = IO8(0x3c4db) | 8;
          if ((BITS8(0x3f327).b0 == 0)) {
            BITS8(0x3c4bb).b0 = 1;
          }
          else {
            BITS8(0x3c4b8).b1 = 1;
          }
        }
      }
      else {
        IO8(0x3c4db) = IO8(0x3c4db) | 8;
        if ((BITS8(0x3f327).b0 == 0)) {
          BITS8(0x3c4bb).b0 = 1;
        }
        else {
          BITS8(0x3c4b8).b1 = 1;
        }
      }
    }
  }
  else {
    if ((IO8(0x3c566) < 0x30) || (IO8(0x3c3b0) != '\x01')) {
      if ((IO8(0x3c566) < 0x38) || (IO8(0x3c3b0) != '\x02')) {
        if ((IO8(0x3c566) < 0x40) || (IO8(0x3c3b0) != '\x03')) {
          if ((0x47 < IO8(0x3c566)) && (IO8(0x3c3b0) == '\x04')) {
            if ((BITS8(0x3f327).b0 == 0)) {
              BITS8(0x3c4bb).b0 = 1;
            }
            else {
              BITS8(0x3c4b8).b1 = 1;
            }
            clear_flag_bit_based_on_state();
          }
        }
        else {
          if ((BITS8(0x3f327).b0 == 0)) {
            BITS8(0x3c4bb).b0 = 1;
          }
          else {
            BITS8(0x3c4b8).b1 = 1;
          }
          clear_flag_bit_based_on_state();
        }
      }
      else {
        if ((BITS8(0x3f327).b0 == 0)) {
          BITS8(0x3c4bb).b0 = 1;
        }
        else {
          BITS8(0x3c4b8).b1 = 1;
        }
        clear_flag_bit_based_on_state();
      }
    }
    else {
      if ((BITS8(0x3f327).b0 == 0)) {
        BITS8(0x3c4bb).b0 = 1;
      }
      else {
        BITS8(0x3c4b8).b1 = 1;
      }
      clear_flag_bit_based_on_state();
    }
    if (((((BITS8(0x3c410).b6 != 0)) && (IO8(0x3c440) != '\x06')) && (IO8(0x3c440) != '\a')) &&
       ((BITS8(0x3c028).b1 == 0))) {
      if ((BITS8(0x3f327).b0 == 0)) {
        IO8(0x3c4bb) = IO8(0x3c4bb) & 0xfe;
      }
      else {
        IO8(0x3c4b8) = IO8(0x3c4b8) & 0xfd;
      }
    }
  }
  return;
}

/* @k10d clear_flag_bit_based_on_state @ 0x000f62cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears bit 0 of DAT_0003c4bb or bit 1 of DAT_0003c4b8 depending on bit 0 of
 *   DAT_0003f327, gated by DAT_0003c440==6 and bit 1 of DAT_0003c028 being clear.
 * summary:
 *   Checks three global conditions: DAT_0003c440 equals 6, bit 1 of DAT_0003c028 is 0, and
 *   then branches on bit 0 of DAT_0003f327. If that bit is 0, it clears bit 0 of
 *   DAT_0003c4bb; otherwise it clears bit 1 of DAT_0003c4b8. No callees are invoked and no
 *   other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_bit_based_on_state(void)

{
  if ((IO8(0x3c440) == '\x06') && ((BITS8(0x3c028).b1 == 0))) {
    if ((BITS8(0x3f327).b0 == 0)) {
      BITS8(0x3c4bb).b0 = 0;
    }
    else {
      BITS8(0x3c4b8).b1 = 0;
    }
  }
  return;
}

/* @k10d update_status_flag_bit3 @ 0x000f62f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets or clears bit 3 of DAT_0003c4b3 based on a complex combination of other status
 *   flags.
 * summary:
 *   The function evaluates a large boolean expression involving multiple DAT_0003cxxx
 *   globals. If the condition is true, it sets bit 3 (0x8) of DAT_0003c4b3. Otherwise, it
 *   may clear bit 3 under a secondary set of conditions. The result is written back to
 *   DAT_0003c4b3. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) update_status_flag_bit3(void)

{
  byte bVar1;
  
  if (((((IO8(0x3c037) & 0x3f) >> 4 == 1) || ((BITS8(0x3c127).b3 == 0))) ||
      (((BITS8(0x3c127).b5 != 0) && ((BITS8(0x3c12c).b6 == 0))))) ||
     ((((((BITS8(0x3c126).b5 != 0) && ((BITS8(0x3c143).b6 != 0))) &&
        ((BITS8(0x3c143).b5 != 0))) && ((BITS8(0x3c12d).b0 == 0))) ||
      (((((BITS8(0x3c127).b3 != 0) && ((BITS8(0x3c143).b5 == 0))) && ((BITS8(0x3c101).b7 == 0)))
       || ((((BITS8(0x3c127).b3 != 0) && ((BITS8(0x3c030).b3 == 0))) && (IO8(0x3c3b3) == '\x01')))))))
     ) {
    bVar1 = IO8(0x3c4b3) | 8;
  }
  else {
    bVar1 = IO8(0x3c4b3);
    if (((((BITS8(0x3f326).b7 != 0)) && ((BITS8(0x3c127).b3 != 0))) && (IO8(0x3c3c2) == '\x01')) &&
       ((IO8(0x3c3b3) == '\x01' && (bVar1 = IO8(0x3c4b3) | 8, (BITS8(0x3c028).b1 == 0))))) {
      bVar1 = IO8(0x3c4b3) & 0xf7;
    }
  }
  IO8(0x3c4b3) = bVar1;
  return;
}

/* @k10d set_flag_if_bit1_set @ 0x000f638c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 2 of DAT_0003c4bb if bit 1 of DAT_0003c07e is set.
 * summary:
 *   Checks bit 1 of the global DAT_0003c07e. If that bit is set, it ORs the value 4 (bit 2)
 *   into the global DAT_0003c4bb. No other operations or side effects are present.
 * @end */
void __attribute__((noinline, noipa)) set_flag_if_bit1_set(void)

{
  if ((BITS8(0x3c07e).b1 != 0)) {
    BITS8(0x3c4bb).b2 = 1;
  }
  return;
}

/* @k10d update_status_byte_flags @ 0x000f639c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates a status byte by setting specific bits based on the state of three global flag
 *   variables.
 * summary:
 *   The function reads DAT_0003c46b, DAT_0003c4d3, and DAT_0003f327 to determine which bits
 *   to set in DAT_0003c4bb. It conditionally sets bit 1 (value 0x02) in DAT_0003c4b8 and
 *   sets bit 4 (0x10) or bit 5 (0x11) in the target byte. The final value is written back
 *   to DAT_0003c4bb. No external calls are made.
 * @end */
void __attribute__((noinline, noipa)) update_status_byte_flags(void)

{
  byte bVar1;
  
  if (IO8(0x3c46b) == '\0') {
    bVar1 = IO8(0x3c4bb);
    if ((BITS8(0x3c4d3).b7 != 0)) {
      if ((BITS8(0x3f327).b0 == 0)) {
        BITS8(0x3c4b8).b1 = 1;
        bVar1 = IO8(0x3c4bb) | 0x10;
      }
      else {
        bVar1 = IO8(0x3c4bb) | 0x11;
      }
    }
  }
  else {
    bVar1 = IO8(0x3c4bb) | 0x10;
    if ((BITS8(0x3c4d3).b7 != 0)) {
      if ((BITS8(0x3f327).b0 == 0)) {
        BITS8(0x3c4b8).b1 = 1;
      }
      else {
        bVar1 = IO8(0x3c4bb) | 0x11;
      }
    }
  }
  IO8(0x3c4bb) = bVar1;
  return;
}

/* @k10d set_bit4_in_dat_0003c4bb @ 0x000f63da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 4 (0x10) of the global variable DAT_0003c4bb.
 * summary:
 *   The function performs a single read-modify-write operation on the global variable
 *   DAT_0003c4bb, ORing it with the constant 0x10 to set bit 4. No other registers, memory
 *   locations, or functions are touched. The role of DAT_0003c4bb is not determinable from
 *   the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) set_bit4_in_dat_0003c4bb(void)

{
  BITS8(0x3c4bb).b4 = 1;
  return;
}

/* @k10d clear_bit_and_branch_on_flags @ 0x000f63e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 3 of DAT_0003c4bf and branches to one of two callees based on bit 0 of
 *   DAT_0003c491.
 * summary:
 *   The function first calls clear_state_flags_and_set_bit, then clears bit 3 of the global
 *   DAT_0003c4bf. It checks bit 0 of DAT_0003c491; if clear, it conditionally sets bit 1 of
 *   DAT_0003c028 or DAT_0003c4d0 based on other flag bits and calls split_and_or_bytes_to_globals. If bit 0
 *   is set, it calls dispatch_nibble_table_entries instead. The specific roles of these
 *   globals and callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) clear_bit_and_branch_on_flags(void)

{
  clear_state_flags_and_set_bit();
  BITS8(0x3c4bf).b3 = 0;
  if ((BITS8(0x3c491).b0 == 0)) {
    if ((BITS8(0x3c030).b2 != 0)) {
      BITS8(0x3c028).b1 = 1;
    }
    if ((BITS8(0x3c393).b3 != 0)) {
      BITS8(0x3c4d0).b1 = 1;
    }
    split_and_or_bytes_to_globals();
  }
  else {
    dispatch_nibble_table_entries();
  }
  return;
}

/* @k10d split_and_or_bytes_to_globals @ 0x000f641a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) split_and_or_bytes_to_globals(void)

{
  ushort uVar1;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_18;
    int iStack_14;
    int iStack_10;
    int iStack_c;
  } frame_;
  if ((DAT_0003c392 == '\x02') && ((DAT_0003c391 & 8) == 0)) {
    if (DAT_0003c4a5 == '\0') {
      read_ram_and_or_to_globals();
    }
    else {
      divide_and_or_digits_to_globals();
    }
  }
  else if ((DAT_0003c393 & 0x40) == 0) {
    if (((DAT_0003c410 & 0x80) != 0) && ((DAT_0003c410 & 1) != 0)) {
      if ((DAT_0003c4dd & 0x80) == 0) {
        DAT_0003c4bc = DAT_0003c4bc | 4;
        DAT_0003c4b0 = DAT_0003c4b0 | 0x51;
      }
      else {
        uVar1 = _DAT_0003c398;
        if (((DAT_0003c030 & 1) == 0) && (DAT_0003c3af == '\x01')) {
          uVar1 = (ushort)DAT_0003c39b;
        }
        split_value_into_digits(uVar1,&frame_.iStack_18,(DAT_0003c4d0 & 3) >> 1);
        or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faa82)[frame_.iStack_18],((uint8_t *)&DAT_000faa91)[frame_.iStack_18],
                     ((uint8_t *)&DAT_000faaa0)[frame_.iStack_18],((uint8_t *)&DAT_000faaaf)[frame_.iStack_18]);
        or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faabe)[frame_.iStack_14],((uint8_t *)&DAT_000faacd)[frame_.iStack_14],
                     ((uint8_t *)&DAT_000faadc)[frame_.iStack_14],((uint8_t *)&DAT_000faaeb)[frame_.iStack_14]);
        or_bytes_into_four_globals_1(((uint8_t *)&DAT_000faafa)[frame_.iStack_10],((uint8_t *)&DAT_000fab09)[frame_.iStack_10],
                     ((uint8_t *)&DAT_000fab18)[frame_.iStack_10],((uint8_t *)&DAT_000fab27)[frame_.iStack_10]);
        or_bytes_into_four_globals_1(((uint8_t *)&DAT_000fab36)[frame_.iStack_c],((uint8_t *)&DAT_000fab45)[frame_.iStack_c],((uint8_t *)&DAT_000fab54)[frame_.iStack_c],
                     ((uint8_t *)&DAT_000fab63)[frame_.iStack_c]);
      }
    }
  }
  else {
    DAT_0003c4bc = DAT_0003c4bc | 4;
    DAT_0003c4b0 = DAT_0003c4b0 | 0x51;
  }
  return;
}

/* @k10d split_value_into_digits @ 0x000f6522
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Decomposes a clamped integer into four digit components stored in an output array.
 * summary:
 *   The function takes an input value (param_1) and an output array (param_2). If the input
 *   is 0xffff, it fills the array with 10s. Otherwise, it clamps the input to 9999 and uses
 *   helper functions divide_two_integers and compute_modulo to extract the
 *   thousands, hundreds, tens, and ones digits, storing them in param_2[3] through
 *   param_2[0]. It applies specific logic to replace zero digits with 10 under certain
 *   conditions and checks a global flag DAT_0003c028 to potentially reset all digits to 10.
 * @end */
void __attribute__((noinline, noipa)) split_value_into_digits(int param_1,uint32_t *param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_1 == 0xffff) {
    *param_2 = 10;
    param_2[1] = 10;
    param_2[2] = 10;
    param_2[3] = 10;
  }
  else {
    if (9999 < param_1) {
      param_1 = 9999;
    }
    uVar1 = divide_two_integers(param_1,1000);
    param_2[3] = uVar1;
    uVar1 = divide_two_integers(param_1 + param_2[3] * -1000,100);
    param_2[2] = uVar1;
    uVar1 = divide_two_integers(param_1 + param_2[3] * -1000 + param_2[2] * -100,10);
    param_2[1] = uVar1;
    uVar1 = compute_modulo(param_1,10);
    *param_2 = uVar1;
    if (param_2[3] == 0) {
      param_2[3] = 10;
    }
    if ((param_1 < 1000) && (param_2[2] == 0)) {
      param_2[2] = 10;
    }
    if ((param_1 < 100) && (param_2[1] == 0)) {
      param_2[1] = 10;
    }
    if (((BITS8(0x3c028).b1 == 0)) && (param_3 == 1)) {
      *param_2 = 10;
      param_2[1] = 10;
      param_2[2] = 10;
      param_2[3] = 10;
    }
  }
  return;
}

/* @k10d update_status_byte_flags_1 @ 0x000f661c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates three global byte fields based on bit tests of two other global status words.
 * summary:
 *   The function reads DAT_0003c4b7 and DAT_0003c4bf, then conditionally modifies them and
 *   DAT_0003c4b3 depending on bits 4, 3, 2, 1, and 0 of DAT_0003c02f and bit 4 of
 *   DAT_0003c003. It performs bitwise AND/OR operations to set or clear specific bits in
 *   the target bytes. No MMIO writes or function calls are observed.
 * @end */
void __attribute__((noinline, noipa)) update_status_byte_flags_1(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x3c4b7);
  bVar2 = IO8(0x3c4bf);
  if ((BITS8(0x3c003).b4 != 0)) {
    if ((BITS8(0x3c02f).b3 == 0)) {
      if ((BITS8(0x3c02f).b2 == 0)) {
        if ((BITS8(0x3c02f).b1 == 0)) {
          if ((BITS8(0x3c02f).b0 != 0)) {
            IO8(0x3c4b3) = IO8(0x3c4b3) & 0xfc;
            bVar1 = IO8(0x3c4b7) & 0xfe | 4;
            bVar2 = IO8(0x3c4bf) | 1;
            if ((BITS8(0x3c028).b1 == 0)) {
              bVar1 = IO8(0x3c4b7) & 0xfa;
              bVar2 = IO8(0x3c4bf) & 0xfe;
            }
          }
        }
        else {
          BITS8(0x3c4b3).b0 = 0;
          bVar1 = IO8(0x3c4b7) & 0xfe | 4;
          bVar2 = IO8(0x3c4bf) | 1;
        }
      }
      else {
        BITS8(0x3c4b3).b0 = 0;
        bVar1 = IO8(0x3c4b7) | 5;
        bVar2 = IO8(0x3c4bf) | 1;
      }
    }
    else {
      BITS8(0x3c4b3).b0 = 1;
      bVar1 = IO8(0x3c4b7) | 5;
      bVar2 = IO8(0x3c4bf) | 1;
    }
  }
  IO8(0x3c4bf) = bVar2;
  IO8(0x3c4b7) = bVar1;
  return;
}

/* @k10d read_ram_and_or_to_globals @ 0x000f667c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) read_ram_and_or_to_globals(void)

{
  if (IO8(0x3c392) == '\x01') {
    BITS8(0x3c4bf).b3 = 0;
  }
  or_bytes_into_four_globals_1(0x10,0x10,0x20,0x30);
  or_bytes_into_four_globals_1(0x40,0xc0,0,0);
  return;
}
