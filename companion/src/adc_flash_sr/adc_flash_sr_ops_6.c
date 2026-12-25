/* adc_flash_sr_ops_6.c - Companion ADC/Flash/SR Part 6 (0xdd63a..0xdf0f8)
 * Consolidated from 26 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d update_bitmask_from_params @ 0x000dd63a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in DAT_00000009 based on param_2 and param_3, then sets bit 0.
 * summary:
 *   The function iterates 16 times, clearing bits 1 and 2 of DAT_00000009 conditionally
 *   based on the bit at position (param_3 * 8 + param_2) in a 16-bit value. It also clears
 *   the upper two bits of DAT_00000008 and sets bit 0 of DAT_00000009. No callees are
 *   invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_update_bitmask_from_params(uint32_t param_1,int param_2,int param_3)

{
  byte bVar1;
  uint uVar2;
  
  BITS8(0x8).b7 = 0;
  BITS8(0x8).b6 = 0;
  BITS8(0x9).b0 = 1;
  BITS8(0x9).b1 = 0;
  uVar2 = 0;
  do {
    BITS8(0x9).b0 = 0;
    if ((param_3 * 8 + param_2 & 0x8000 >> (uVar2 & 0x1f)) == 0) {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 & 0xfd;
    }
    else {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 | 2;
    }
    bVar1 = IO8(0x9);
    IO8(0x9) = bVar1 | 1;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x10);
  if (param_1 == 0) {
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 | 0x80;
  }
  else {
    bVar1 = IO8(0x8);
    IO8(0x8) = bVar1 | 0x40;
  }
  BITS8(0x8).b7 = 0;
  BITS8(0x8).b6 = 0;
  BITS8(0x9).b0 = 1;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xfd;
  return;
}


/* @k10d compute_position_deltas @ 0x000dd68c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Reads 16-bit position ae_values, applies scaling and sign corrections, and stores the
 *   resulting deltas relative to reference ae_values.
 * summary:
 *   The function polls status bits in DAT_00000079 and DAT_00000085 to synchronize with a
 *   hardware state change. It reads 16-bit ae_values from DAT_0000008a-0x90, optionally
 *   scaling them via unsigned_divide. It then calculates differences between current ae_values
 *   and reference ae_values stored in DAT_0003f370-0x7c, applying sign flips based on flags in
 *   DAT_0003f363. Finally, it applies a linear transformation using coefficients in
 *   DAT_0003f374 and DAT_0003f376 to the first two deltas before returning.
 * @end */
void __attribute__((noinline, noipa)) afs_compute_position_deltas(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  byte bVar5;
  undefined2 uVar6;
  uint uVar7;
  byte bVar12;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  int iVar8;
  signed char cVar13;
  uint uVar14;
  int iVar15;
  signed char cVar16;
  uint uVar17;
  uint uVar18;
  uint uStack_28;
  short sStack_1c;
  short sStack_1a;
  
  uVar2 = IO16(0x78);
  uVar3 = IO16(0x7a);
  uVar4 = IO16(0x84);
  uVar6 = IO16(0x86);
  IO16(0x78) = 0x80;
  IO16(0x84) = 0x1180;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  bVar12 = IO8(0x42c);
  IO8(0x42c) = bVar12 | 0xe1;
  BITS8(0x85).b1 = 1;
  BITS8(0x9).b2 = 1;
  BITS8(0x9).b3 = 0;
  BITS8(0x79).b1 = 1;
  bVar12 = IO8(0x79);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x79);
  }
  BITS8(0x79).b6 = 0;
  sStack_1a = IO16(0x7c);
  BITS8(0x9).b2 = 0;
  BITS8(0x9).b3 = 1;
  cc_busy_wait_on_mode_flag(5);
  BITS8(0x79).b1 = 1;
  bVar12 = IO8(0x79);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x79);
  }
  BITS8(0x79).b6 = 0;
  sStack_1c = IO16(0x7c);
  BITS8(0x9).b3 = 0;
  BITS8(0x9).b2 = 1;
  bVar12 = IO8(0x85);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x85);
  }
  bVar12 = IO8(0x85);
  IO8(0x85) = bVar12 & 0xbf;
  uVar9 = IO16(0x8a);
  uVar17 = (uint)uVar9;
  uVar10 = IO16(0x8c);
  uStack_28 = (uint)uVar10;
  uVar11 = IO16(0x8e);
  uVar18 = (uint)uVar11;
  bVar12 = 0;
  if (((BITS8(0x3f55e).b0 != 0)) && (IO8(0x3f54f) != 0)) {
    if (IO8(0x3f54f) != 0) {
      do {
        BITS8(0x85).b1 = 1;
        bVar5 = IO8(0x85);
        while ((bVar5 & 0x40) == 0) {
          bVar5 = IO8(0x85);
        }
        bVar5 = IO8(0x85);
        IO8(0x85) = bVar5 & 0xbf;
        uVar9 = IO16(0x8a);
        uVar10 = IO16(0x8c);
        uVar11 = IO16(0x8e);
        uVar17 = uVar17 + uVar9;
        uStack_28 = uStack_28 + uVar10;
        uVar18 = uVar18 + uVar11;
        bVar12 = bVar12 + 1;
      } while (bVar12 < IO8(0x3f54f));
    }
    uVar14 = IO8(0x3f54f) + 1;
    uVar7 = uVar14 >> 1;
    uVar9 = unsigned_divide(uVar17 + uVar7,uVar14);   /* stock: r5 = count + 1, as below */
    uVar10 = unsigned_divide(uStack_28 + uVar7,uVar14);
    uVar11 = unsigned_divide(uVar18 + uVar7,uVar14);
  }
  if (((BITS8(0x3c804).b2 != 0)) && ((BITS8(0x3c802).b7 == 0))) {
    cVar13 = IO8(0x3f3bb);
    cVar16 = IO8(0x3f3ba);
    if ((BITS8(0x3c003).b4 == 0)) {
      cVar13 = IO8(0x3f3b1);
      cVar16 = IO8(0x3f3b0);
    }
    iVar15 = (int)cVar16;
    iVar8 = (int)cVar13;
    if (iVar15 < 0) {
      iVar15 = iVar15 * IO16(0x3c89c) + -0x800;
      sVar1 = (short)cVar16 - (short)((int)(iVar15 + ((uint)(iVar15 >> 0xb) >> 0x14)) >> 0xc);
    }
    else {
      iVar15 = iVar15 * IO16(0x3c89c) + 0x800;
      sVar1 = (short)cVar16 - (short)((int)(iVar15 + ((uint)(iVar15 >> 0xb) >> 0x14)) >> 0xc);
    }
    sStack_1a = sStack_1a + sVar1;
    if (iVar8 < 0) {
      iVar8 = iVar8 * IO16(0x3c89c) + -0x800;
      sStack_1c = sStack_1c +
                  ((short)cVar13 - (short)((int)(iVar8 + ((uint)(iVar8 >> 0xb) >> 0x14)) >> 0xc));
    }
    else {
      iVar8 = iVar8 * IO16(0x3c89c) + 0x800;
      sStack_1c = sStack_1c +
                  ((short)cVar13 - (short)((int)(iVar8 + ((uint)(iVar8 >> 0xb) >> 0x14)) >> 0xc));
    }
  }
  if ((BITS8(0x3f363).b0 == 0)) {
    IO16(0x3c810) = sStack_1a - IO16(0x3f370);
  }
  else {
    IO16(0x3c810) = IO16(0x3f370) - sStack_1a;
  }
  if ((BITS8(0x3f363).b1 == 0)) {
    IO16(0x3c812) = sStack_1c - IO16(0x3f372);
  }
  else {
    IO16(0x3c812) = IO16(0x3f372) - sStack_1c;
  }
  if ((BITS8(0x3f363).b2 == 0)) {
    IO16(0x3c814) = uVar9 - IO16(0x3f378);
  }
  else {
    IO16(0x3c814) = IO16(0x3f378) - uVar9;
  }
  if ((BITS8(0x3f363).b3 == 0)) {
    IO16(0x3c816) = uVar11 - IO16(0x3f37a);
  }
  else {
    IO16(0x3c816) = IO16(0x3f37a) - uVar11;
  }
  if ((BITS8(0x3f363).b4 == 0)) {
    IO16(0x3c818) = uVar10 - IO16(0x3f37c);
  }
  else {
    IO16(0x3c818) = IO16(0x3f37c) - uVar10;
  }
  IO16(0x78) = uVar2;
  IO16(0x7a) = uVar3;
  IO16(0x84) = uVar4;
  IO16(0x86) = uVar6;
  iVar8 = (int)IO16(0x3c810);
  IO16(0x3c810) =
       IO16(0x3c810) -
       (short)((int)IO16(0x3f374) * (int)IO16(0x3c812) +
               ((uint)((int)IO16(0x3f374) * (int)IO16(0x3c812) >> 7) >> 0x18) >> 8);
  IO16(0x3c812) =
       IO16(0x3c812) -
       (short)(IO16(0x3f376) * iVar8 + ((uint)(IO16(0x3f376) * iVar8 >> 7) >> 0x18) >> 8);
  return;
}


/* @k10d toggle_bit0_from_bit1 @ 0x000dd9ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets or clears bit 0 of DAT_0003c804 based on the inverted value of bit 1 of
 *   DAT_0003c07e.
 * summary:
 *   Reads bit 1 of the global DAT_0003c07e. If that bit is 0, it clears bit 0 of
 *   DAT_0003c804; if that bit is 1, it sets bit 0 of DAT_0003c804. The function has no
 *   callees and only modifies the low bit of the target global.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_bit0_from_bit1(void)

{
  if ((((IO8(0x3c07e) & 3) >> 1 ^ 0xffffffff) & 1) == 0) {
    BITS8(0x3c804).b0 = 0;
  }
  else {
    BITS8(0x3c804).b0 = 1;
  }
  return;
}


/* @k10d set_bit_1_and_5_in_three_flags @ 0x000dda0e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bits 1 and 5 (0x42) in three consecutive 16-bit flag words at 0x126, 0x12e, and
 *   0x136.
 * summary:
 *   The function performs a bitwise OR of 0x42 with three global variables: DAT_00000126,
 *   DAT_0000012e, and DAT_00000136. It has no callees and no other side effects. The
 *   specific meaning of these flags is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_set_bit_1_and_5_in_three_flags(void)

{
  byte bVar1;
  
  BITS8(0x126).b1 = 1;
  BITS8(0x12e).b1 = 1;
  BITS8(0x136).b1 = 1;
  BITS8(0x126).b6 = 1;
  BITS8(0x12e).b6 = 1;
  bVar1 = IO8(0x136);
  IO8(0x136) = bVar1 | 0x40;
  return;
}


/* @k10d dispatch_three_subcalls @ 0x000dda28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls three unnamed helper functions in sequence, passing param_2 and param_3 to the
 *   second and third.
 * summary:
 *   The function takes three parameters but only forwards param_2 and param_3 to its
 *   callees. It invokes update_global_flag_bytes with no arguments, then
 *   clamp_value_and_set_flags_000ddace with param_2, and finally update_sign_and_zero_flags
 *   with param_3. No local state is modified and no return value is produced.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_three_subcalls(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  afs_update_global_flag_bytes(param_1);
  afs_clamp_value_and_set_flags(param_2);
  afs_update_sign_and_zero_flags(param_3);
  return;
}


/* @k10d update_global_flag_bytes @ 0x000dda44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates three global flag bytes based on the sign and clamped magnitude of the input
 *   parameter.
 * summary:
 *   The function takes an integer parameter, clamps its absolute value against a global
 *   limit (DAT_0003f37e), and uses the result to set or clear bit 1 of DAT_00000126. It
 *   computes a sign-related bit based on the parameter's sign and bit 5 of DAT_0003f363,
 *   storing it in bit 3 of DAT_00000008. It also stores a value in DAT_00000124 that is
 *   zeroed if bit 0 of DAT_0003f36d is set. No MMIO or complex logic is present.
 * @end */
void __attribute__((noinline, noipa)) afs_update_global_flag_bytes(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 local_5;
  
  iVar2 = param_1;
  if (param_1 < 0) {
    iVar2 = (int)(short)-(short)param_1;
  }
  if (IO16(0x3f37e) < iVar2) {
    iVar2 = (int)IO16(0x3f37e);
  }
  if ((BITS8(0x3f363).b5 == 0)) {
    if (param_1 < 0) {
      local_5 = 1;
    }
    else {
      local_5 = 0;
    }
  }
  else if (param_1 < 0) {
    local_5 = 0;
  }
  else {
    local_5 = 1;
  }
  if (iVar2 == 0) {
    bVar1 = IO8(0x126);
    IO8(0x126) = bVar1 | 2;
  }
  else {
    bVar1 = IO8(0x126);
    IO8(0x126) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3f36d).b0 != 0)) {
    iVar2 = 0;
  }
  IO16(0x124) = (short)iVar2;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xf7 | (local_5 & 1) << 3;
  return;
}


/* @k10d clamp_value_and_set_flags_000ddace @ 0x000ddace
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps a signed input against a global limit and updates several global flag bytes.
 * summary:
 *   The function takes a signed integer, clamps its absolute value against DAT_0003f37e,
 *   and derives a sign bit from the input and DAT_0003f363. It sets or clears bit 1 of
 *   DAT_0000012e based on whether the clamped value is zero, stores a derived value in
 *   DAT_0000012c, and updates bit 4 of DAT_00000008 with the sign bit. No callees are
 *   invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_value_and_set_flags(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 local_5;
  
  iVar2 = param_1;
  if (param_1 < 0) {
    iVar2 = (int)(short)-(short)param_1;
  }
  if (IO16(0x3f37e) < iVar2) {
    iVar2 = (int)IO16(0x3f37e);
  }
  if ((BITS8(0x3f363).b6 == 0)) {
    if (param_1 < 0) {
      local_5 = 1;
    }
    else {
      local_5 = 0;
    }
  }
  else if (param_1 < 0) {
    local_5 = 0;
  }
  else {
    local_5 = 1;
  }
  if (iVar2 == 0) {
    bVar1 = IO8(0x12e);
    IO8(0x12e) = bVar1 | 2;
  }
  else {
    bVar1 = IO8(0x12e);
    IO8(0x12e) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3f36d).b0 != 0)) {
    iVar2 = 0;
  }
  IO16(0x12c) = (short)iVar2;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xef | (local_5 & 1) << 4;
  return;
}


/* @k10d update_sign_and_zero_flags @ 0x000ddb58
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * purpose:
 *   Normalizes a signed value, clamps it to a limit, and sets sign/zero/overflow bits in
 *   global flag words.
 * summary:
 *   Takes param_1, computes its absolute value (two's complement negation if negative) and
 *   clamps it to _DAT_0003f37e. Derives a sign bit (local_5) based on param_1's sign and
 *   bit 7 of DAT_0003f363. Sets bit 1 of DAT_00000136 when the clamped value is zero, and
 *   stores the clamped value (or 0 if DAT_0003f36d bit 0 is set) into DAT_00000134. Finally
 *   updates bit 5 of DAT_00000008 with the sign bit. No callees; all effects are writes to
 *   four global flag/state words.
 * @end */
void __attribute__((noinline, noipa)) afs_update_sign_and_zero_flags(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 local_5;
  
  iVar2 = param_1;
  if (param_1 < 0) {
    iVar2 = (int)(short)-(short)param_1;
  }
  if (IO16(0x3f37e) < iVar2) {
    iVar2 = (int)IO16(0x3f37e);
  }
  if ((BITS8(0x3f363).b7 == 0)) {
    if (param_1 < 0) {
      local_5 = 1;
    }
    else {
      local_5 = 0;
    }
  }
  else if (param_1 < 0) {
    local_5 = 0;
  }
  else {
    local_5 = 1;
  }
  if (iVar2 == 0) {
    bVar1 = IO8(0x136);
    IO8(0x136) = bVar1 | 2;
  }
  else {
    bVar1 = IO8(0x136);
    IO8(0x136) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3f36d).b0 != 0)) {
    iVar2 = 0;
  }
  IO16(0x134) = (short)iVar2;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xdf | (local_5 & 1) << 5;
  return;
}


/* @k10d increment_capped_counter @ 0x000ddbee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Increments a 16-bit counter, caps it at 0xffff, and sets a flag if it exceeds a
 *   threshold.
 * summary:
 *   The function checks if bit 5 of DAT_0003c804 is clear. If so, it adds the value at
 *   _DAT_0003c884 to _DAT_0003c88e, clamping the result to 0xffff. It then sets bit 5 of
 *   DAT_0003c804 if the new counter value is greater than the value at _DAT_0003f3b6.
 *   Finally, it clears _DAT_0003c806. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_increment_capped_counter(void)

{
  uint uVar1;
  
  if ((BITS8(0x3c804).b5 == 0)) {
    uVar1 = (uint)IO16(0x3c88e) + (uint)IO16(0x3c884);
    if (0xffff < uVar1) {
      uVar1 = 0xffff;
    }
    IO16(0x3c88e) = (ushort)uVar1;
    if ((uint)IO16(0x3f3b6) < (uVar1 & 0xffff)) {
      BITS8(0x3c804).b5 = 1;
    }
    IO16(0x3c806) = 0;
  }
  return;
}


/* @k10d toggle_bit6_based_on_counter @ 0x000ddc2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Modifies bits 5 and 6 of DAT_0003c804 based on a comparison between DAT_0003f3b8 and
 *   DAT_0003c806.
 * summary:
 *   The function compares two global variables. If DAT_0003f3b8 is less than DAT_0003c806,
 *   it sets bit 6 (0x40) in DAT_0003c804; if bit 5 (0x20) is already set, it also sets bit
 *   7 (0x80) and returns early. Otherwise, it clears bit 6. The final value is masked with
 *   0x7f, clearing bit 7. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_bit6_based_on_counter(void)

{
  byte bVar1;
  
  if (IO16(0x3f3b8) < IO16(0x3c806)) {
    bVar1 = IO8(0x3c804) | 0x40;
    if ((BITS8(0x3c804).b5 != 0)) {
      IO8(0x3c804) = IO8(0x3c804) | 0xc0;
      return;
    }
  }
  else {
    bVar1 = IO8(0x3c804) & 0xbf;
  }
  IO8(0x3c804) = bVar1 & 0x7f;
  return;
}


/* @k10d call_three_times_with_constants @ 0x000ddc54
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Invokes update_bitmask_from_params three times with fixed integer arguments and
 *   DAT_0003f38x pointers.
 * summary:
 *   The function makes three sequential calls to update_bitmask_from_params. The first call
 *   uses arguments 0, 1, and DAT_0003f38b. The second uses 0, 3, and DAT_0003f38d. The
 *   third uses 1, 1, and DAT_0003f389. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_call_three_times_with_constants(void)

{
  afs_update_bitmask_from_params(0,1,IO8(0x3f38b));
  afs_update_bitmask_from_params(0,3,IO8(0x3f38d));
  afs_update_bitmask_from_params(1,1,IO8(0x3f389));
  return;
}


/* @k10d FUN_000ddc7e @ 0x000ddc7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_update_bitmask_and_notify_2(void)

{
  afs_update_bitmask_from_params(0,2,IO8(0x3f38a));
  afs_update_bitmask_from_params(0,4,IO8(0x3f38c));
  afs_update_bitmask_from_params(1,2,IO8(0x3f388));
  return;
}


/* @k10d run_four_timed_actuation_loops @ 0x000ddcba
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Executes four sequential timed loops that toggle a state flag and issue movement
 *   commands with alternating directions.
 * summary:
 *   The function reads two signed 16-bit ae_values from DAT_0003c816 and DAT_0003c818 to
 *   determine a direction flag (uVar4). It then performs four sequential loops (65, 50, 50,
 *   and 50 iterations) that call FUN_000d5642, compute_position_deltas,
 *   step_3d_offset_by_table, and clamp_and_flag_range_limits. The second, third, and fourth
 *   loops also call accumulate_three_fixed_point_values and dispatch_three_subcalls with
 *   the direction flag, negating it in the third loop. The pattern of repeated actuation
 *   with direction changes is consistent with a mechanical movement routine, but the
 *   specific subsystem is not identifiable from the code.
 * @end */
void __attribute__((noinline, noipa)) afs_run_four_timed_actuation_loops(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  
  uVar4 = 0x219;
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  afs_compute_position_deltas();
  sVar3 = IO16(0x3c816);
  if (IO16(0x3c816) < 0) {
    sVar3 = -IO16(0x3c816);
  }
  sVar2 = IO16(0x3c818);
  if (IO16(0x3c818) < 0) {
    sVar2 = -IO16(0x3c818);
  }
  if (sVar3 < sVar2) {
    if (IO16(0x3c818) < 0) {
      uVar4 = 0xfffffde7;
    }
  }
  else if (IO16(0x3c816) < 0) {
    uVar4 = 0xfffffde7;
  }
  afs_set_bit_1_and_5_in_three_flags();
  cc_wait_for_mode_flag_and_toggle(5);
  bVar1 = false;
  sVar3 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    sVar3 = sVar3 + 1;
  } while (sVar3 < 0x41);
  bVar1 = false;
  sVar3 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_accumulate_three_fixed_point_values();
    afs_dispatch_three_subcalls((int)IO16(0x3c81a),uVar4,uVar4);
    sVar3 = sVar3 + 1;
  } while (sVar3 < 0x32);
  bVar1 = false;
  sVar3 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_accumulate_three_fixed_point_values();
    afs_dispatch_three_subcalls((int)IO16(0x3c81a),(int)(short)-(short)uVar4,(int)(short)-(short)uVar4);
    sVar3 = sVar3 + 1;
  } while (sVar3 < 0x32);
  bVar1 = false;
  sVar3 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_accumulate_three_fixed_point_values();
    afs_dispatch_three_subcalls((int)IO16(0x3c81a),uVar4,uVar4);
    sVar3 = sVar3 + 1;
  } while (sVar3 < 0x32);
  afs_dispatch_three_subcalls(0,0,0);
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  return;
}


/* @k10d FUN_000ddea0 @ 0x000ddea0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_clear_state_block_and_dispatch(void)

{
  afs_write_config_constants_and_call_helper();
  afs_write_three_pair_values_to_dat_block();
  afs_clear_flags_and_set_bits();
  afs_update_bitmask_and_notify();
  afs_set_bit_1_and_5_in_three_flags();
  afs_set_bit7_and_notify();
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  IO8(0x3c800) = 0;
  IO8(0x3c801) = 0;
  IO16(0x3c88e) = 0;
  IO8(0x3c804) = IO8(0x3c804) & 3;
  IO8(0x3f55e) = IO8(0x3f55e) & 0xcf;
  IO8(0x3f55f) = 0;
  IO8(0x3f54e) = 0;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xcf;
  afs_toggle_bit0_from_bit1();
  return;
}


/* @k10d FUN_000ddf3a @ 0x000ddf3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_mode_machine_and_toggle(int param_1)

{
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  afs_increment_capped_counter();
  afs_toggle_bit6_based_on_counter();
  afs_toggle_bit0_from_bit1();
  IO8(0x3c800) = 1;
  afs_dispatch_state_machine();
  return;
}


/* @k10d update_state_flags_and_status_byte @ 0x000ddf86
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a global flag word and a status byte based on input parameters and other global
 *   conditions.
 * summary:
 *   The function modifies the global flag word at DAT_0003c804 by setting or clearing bits
 *   0, 3, and 4 depending on the state of other globals like DAT_0003c8c8 and DAT_0003f5d4.
 *   It calculates a value for DAT_0003c800 (a status byte) using logic involving
 *   DAT_0003f55e, DAT_0003c394, and DAT_0003c07e, and calls several subroutines
 *   (clear_state_block, dispatch_state_machine_000de49c, etc.) to propagate these state
 *   changes.
 * @end */
void __attribute__((noinline, noipa)) afs_update_state_flags_and_status_byte(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  if ((BITS8(0x3c804).b4 == 0)) {
    IO16(0x3c884) = IO16(0x3f54c);
    BITS8(0x3c804).b4 = 1;
  }
  else {
    IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  }
  afs_increment_capped_counter();
  afs_toggle_bit6_based_on_counter();
  if ((IO8(0x3c804) & 8) == 0) {
    IO16(0x3c884) = 1;
    IO8(0x3c804) = IO8(0x3c804) | 8;
    IO8(0x3f5d4) = '\0';
    afs_clear_state_block();
    afs_clear_six_word_globals();
    afs_clear_tenth_global_words();
    IO8(0x3c800) = 0;
    IO8(0x3c801) = 0;
    IO8(0x3c804) = IO8(0x3c804) & 0xfb;
    IO16(0x3c806) = 0;
  }
  if (IO8(0x3c8c8) == '\x01') {
    if (IO8(0x3f5d4) == '\0') {
      IO8(0x3c804) = IO8(0x3c804) | 1;
      IO8(0x3c80e) = 0;
      IO8(0x3f5d4) = '\x01';
      afs_clear_state_block();
      afs_clear_six_word_globals();
      afs_clear_tenth_global_words();
      IO8(0x3c800) = 0;
      afs_dispatch_state_machine();
    }
    else {
      afs_update_status_flags_and_counters(param_1);
    }
  }
  else {
    IO8(0x3f5d4) = '\0';
    afs_toggle_bit0_from_bit1();
    if ((((BITS8(0x3c030).b0 == 0)) || (IO8(0x3c8c8) == '\x02')) || ((BITS8(0x3c330).b6 != 0))) {
      uVar2 = (uint)IO16(0x3c806) + (uint)IO16(0x3c884);
      if (0xffff < uVar2) {
        uVar2 = 0xffff;
      }
      IO16(0x3c806) = (ushort)uVar2;
      if ((BITS8(0x3f55e).b4 == 0)) {
        IO8(0x3c800) = 2;
      }
      else if (((BITS8(0x3c394).b0 == 0)) && ((BITS8(0x3c07e).b6 == 0))) {
        IO8(0x3c800) = 0x22;
      }
      else {
        IO8(0x3c800) = 0x82;
      }
    }
    else {
      IO16(0x3c806) = 0;
      if ((BITS8(0x3f55e).b4 == 0)) {
        IO8(0x3c800) = 1;
      }
      else if (((BITS8(0x3c394).b0 == 0)) && ((BITS8(0x3c07e).b6 == 0))) {
        IO8(0x3c800) = 0x21;
      }
      else {
        IO8(0x3c800) = 0x81;
      }
    }
    if ((IO8(0x3c804) & 0x20) == 0) {
      IO8(0x3c800) = IO8(0x3c800) & 0xfd | 1;
    }
    afs_dispatch_state_machine();
    if (((((BITS8(0x3ce01).b0 == 0)) && ((BITS8(0x3ce01).b2 == 0))) && ((BITS8(0x3ce01).b1 == 0))) &&
       (bVar1 = IO8(0x1), (bVar1 & 2) != 0)) {
      afs_update_range_overflow_flags();
    }
    IO8(0x3f562) = IO8(0x3ce88);
  }
  return;
}


/* @k10d initialize_state_block @ 0x000de17e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Initializes a block of state variables and calls setup routines based on a mode flag.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1 and stores the result in
 *   DAT_0003c884. It then calls two initialization functions (increment_capped_counter,
 *   toggle_bit6_based_on_counter) and clears DAT_0003c89e. Depending on the value of
 *   DAT_0003c8c8, it either calls update_status_flags_and_counters_000de274 or performs a
 *   series of state updates involving bit manipulations on DAT_0003c80f and DAT_0003c800,
 *   followed by calls to clamp_and_store_short_value, compute_scaled_values,
 *   toggle_bit0_from_bit1, dispatch_state_machine_000de49c, and
 *   copy_three_words_if_flag_clear.
 * @end */
void __attribute__((noinline, noipa)) afs_initialize_state_block(int param_1)

{
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  afs_increment_capped_counter();
  afs_toggle_bit6_based_on_counter();
  IO16(0x3c89e) = 0;
  if (IO8(0x3c8c8) == '\x01') {
    afs_update_status_flags_and_counters(param_1);
  }
  else {
    IO16(0x3c80c) = IO16(0x3c806);
    afs_clamp_and_store_short_value();
    if ((BITS8(0x3c396).b7 != 0)) {
      IO16(0x3c808) = 100;
    }
    IO8(0x3c80f) = IO8(0x3c80f) & 0xfc | IO8(0x3c3a5) & 3;
    afs_compute_scaled_values();
    IO8(0x3c80e) = 0;
    afs_toggle_bit0_from_bit1();
    if ((BITS8(0x3f55e).b4 == 0)) {
      IO8(0x3c800) = 2;
    }
    else if (((BITS8(0x3c394).b0 == 0)) && ((BITS8(0x3c07e).b6 == 0))) {
      IO8(0x3c800) = 0x22;
    }
    else {
      IO8(0x3c800) = 0x82;
    }
    if ((BITS8(0x3c804).b5 == 0)) {
      IO8(0x3c800) = IO8(0x3c800) & 0xfd | 1;
    }
    afs_dispatch_state_machine();
    afs_copy_three_words_if_flag_clear();
  }
  return;
}


/* @k10d update_status_flags_and_counters_000de274 @ 0x000de274
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a set of global status flags and counters based on threshold comparisons and
 *   bit tests.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1, then invokes
 *   increment_capped_counter and toggle_bit6_based_on_counter. It manipulates bits in
 *   DAT_0003c804 and DAT_0003c80f, and increments counters DAT_0003f55f and DAT_0003f54e if
 *   they are below thresholds stored in DAT_0003f3bd, DAT_0003f3bc, DAT_0003f3be, and
 *   DAT_0003f3bf. It also updates DAT_0003c800 based on DAT_0003c80e and DAT_0003f368, and
 *   calls clear_seven_byte_block and dispatch_state_machine_000de49c.
 * @end */
void __attribute__((noinline, noipa)) afs_update_status_flags_and_counters(int param_1)

{
  byte bVar1;
  
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  afs_increment_capped_counter();
  afs_toggle_bit6_based_on_counter();
  BITS8(0x3f55e).b0 = 1;
  bVar1 = IO8(0x3c804) | 4;
  if (IO16(0x3c89e) < 10) {
    bVar1 = IO8(0x3c804) & 0xfb;
  }
  IO8(0x3c804) = bVar1;
  if (IO16(0x3c89e) != 0xffff) {
    IO16(0x3c89e) = IO16(0x3c89e) + 1;
  }
  if ((BITS8(0x3c1ed).b1 == 0)) {
    IO8(0x3f55f) = 0;
    IO8(0x3c80f) = IO8(0x3c80f) & 0xdf;
  }
  else if (IO8(0x3f3bd) < IO8(0x3f55f)) {
    IO8(0x3c80f) = IO8(0x3c80f) & 0xdf;
  }
  else {
    IO8(0x3f55f) = IO8(0x3f55f) + 1;
    if (IO8(0x3f3bc) <= IO8(0x3f55f)) {
      IO8(0x3c80f) = IO8(0x3c80f) | 0x20;
    }
  }
  bVar1 = IO8(0x2);
  if ((bVar1 & 1) == 0) {
    if (IO8(0x3f3bf) < IO8(0x3f54e)) {
      IO8(0x3c80f) = IO8(0x3c80f) & 0xef;
    }
    else {
      IO8(0x3f54e) = IO8(0x3f54e) + 1;
      if (IO8(0x3f3be) < IO8(0x3f54e)) {
        IO8(0x3c80f) = IO8(0x3c80f) | 0x10;
      }
    }
  }
  else {
    IO8(0x3f54e) = 0;
    IO8(0x3c80f) = IO8(0x3c80f) & 0xef;
  }
  if (IO8(0x3f368) < IO8(0x3c80e)) {
    if ((IO8(0x3c804) & 1) == 0) {
      IO8(0x3c800) = 0x12;
    }
    else {
      IO8(0x3c800) = 0x82;
    }
  }
  else {
    IO8(0x3c80e) = IO8(0x3c80e) + 1;
    IO8(0x3c800) = 0x82;
    afs_clear_seven_byte_block();
  }
  if ((IO8(0x3c804) & 0x20) == 0) {
    IO8(0x3c800) = IO8(0x3c800) & 0xf9 | 1;
  }
  afs_dispatch_state_machine();
  BITS8(0x3f55e).b0 = 0;
  IO8(0x3c804) = IO8(0x3c804) & 0xf9;
  return;
}


/* @k10d update_global_state_flags @ 0x000de3ce
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates multiple global flag variables and calls helper functions based on the input
 *   parameter and current state.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1, then invokes two
 *   unnamed helpers. It modifies several global flag variables (DAT_0003c804, DAT_0003f55e,
 *   DAT_0003c07e) based on bit tests. Depending on the value of DAT_0003c8c8, it either
 *   calls update_status_flags_and_counters_000de274 or sets DAT_0003c800 to one of three
 *   ae_values (0x42, 0x22, 0x82) and calls dispatch_state_machine_000de49c. Finally, it clears
 *   several other global variables.
 * @end */
void __attribute__((noinline, noipa)) afs_update_global_state_flags(int param_1)

{
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  afs_increment_capped_counter();
  afs_toggle_bit6_based_on_counter();
  if ((IO8(0x3c804) & 2) == 0) {
    IO8(0x3c804) = IO8(0x3c804) | 2;
    if ((IO8(0x3f55e) & 8) == 0) {
      IO8(0x3f55e) = IO8(0x3f55e) & 0xcf;
    }
    else {
      IO8(0x3f55e) = IO8(0x3f55e) | 0x10;
      BITS8(0x3c07e).b6 = 1;
    }
  }
  if (IO8(0x3c8c8) == '\x01') {
    afs_update_status_flags_and_counters(param_1);
  }
  else {
    if ((IO8(0x3f55e) & 0x10) == 0) {
      IO8(0x3c800) = 0x42;
    }
    else if (((BITS8(0x3c394).b0 == 0)) && ((BITS8(0x3c07e).b6 == 0))) {
      IO8(0x3c800) = 0x22;
    }
    else {
      IO8(0x3c800) = 0x82;
    }
    if ((IO8(0x3c804) & 0x20) == 0) {
      IO8(0x3c800) = IO8(0x3c800) & 0xfd | 1;
    }
    afs_dispatch_state_machine();
  }
  IO8(0x3f55f) = 0;
  IO8(0x3f54e) = 0;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xf;
  return;
}


/* @k10d dispatch_state_machine_000de49c @ 0x000de49c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Processes a multi-bit state machine by branching on status flags and invoking specific
 *   handler functions.
 * summary:
 *   The function reads two byte-sized state variables (DAT_0003c800 and DAT_0003c801) and
 *   uses a nested if-else structure to determine the current operational mode. Based on
 *   specific bit combinations, it updates the state flags and calls various unverified
 *   handler functions (e.g., clear_state_block, step_linear_interpolation). It also manages
 *   a counter (_DAT_0003c89c) and conditionally invokes a final set of functions
 *   (write_two_halfwords_to_array, etc.) if specific conditions are met.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_state_machine(void)

{
  if (IO8(0x3c800) == 0) {
    if (IO8(0x3c801) != 0) {
      IO8(0x3c801) = 0;
      afs_set_bit_1_and_5_in_three_flags();
      afs_set_bit7_and_notify();
    }
  }
  else {
    afs_compute_position_deltas();
    if ((IO8(0x3c800) & 1) == 0) {
      if ((IO8(0x3c800) & 2) == 0) {
        if ((IO8(0x3c800) & 4) == 0) {
          if ((((IO8(0x3c801) & 1) != 0) || ((IO8(0x3c801) & 2) != 0)) || ((IO8(0x3c801) & 4) != 0))
          {
            IO8(0x3c801) = IO8(0x3c801) & 0xf8;
          }
        }
        else {
          if ((IO8(0x3c801) & 4) == 0) {
            IO8(0x3c801) = IO8(0x3c801) & 0xfc | 4;
            afs_clear_bit7_and_notify();
          }
          afs_update_pid_loops_and_store();
        }
      }
      else {
        if ((IO8(0x3c801) & 2) == 0) {
          if ((IO8(0x3c801) & 4) == 0) {
            afs_clear_state_block();
            if ((BITS8(0x3f55e).b4 == 0)) {
              afs_clear_six_word_globals();
              afs_clear_tenth_global_words();
            }
            afs_clear_bit7_and_notify();
          }
          IO8(0x3c80f) = IO8(0x3c80f) & 0x3f;
          BITS8(0x3c805).b6 = 1;
          IO8(0x3c801) = IO8(0x3c801) & 0xfa | 2;
        }
        afs_update_pid_loops_and_store();
      }
    }
    else {
      if ((IO8(0x3c801) & 1) == 0) {
        IO8(0x3c801) = IO8(0x3c801) & 0xf9 | 1;
        afs_clear_state_block();
        if ((BITS8(0x3f55e).b4 == 0)) {
          afs_clear_six_word_globals();
          afs_clear_tenth_global_words();
        }
        afs_set_bit7_and_notify();
        IO8(0x3c80f) = IO8(0x3c80f) & 0x3f;
        BITS8(0x3c805).b6 = 1;
      }
      afs_update_pid_loops_and_store();
    }
    if ((IO8(0x3c800) & 8) == 0) {
      if ((IO8(0x3c800) & 0x80) == 0) {
        if ((IO8(0x3c800) & 0x10) == 0) {
          if ((IO8(0x3c800) & 0x20) == 0) {
            if ((IO8(0x3c800) & 0x40) == 0) {
              if ((((IO8(0x3c801) & 0x10) != 0) || ((IO8(0x3c801) & 8) != 0)) ||
                 (((IO8(0x3c801) & 0x40) != 0 ||
                  (((IO8(0x3c801) & 0x20) != 0 || ((IO8(0x3c801) & 0x80) != 0)))))) {
                afs_set_bit_1_and_5_in_three_flags();
                IO8(0x3c801) = IO8(0x3c801) & 7;
              }
            }
            else {
              if ((IO8(0x3c801) & 0x40) == 0) {
                IO8(0x3c801) = IO8(0x3c801) & 0x47 | 0x40;
                afs_step_linear_interpolation(0,(int)IO16(0x3f558),(int)IO16(0x3f55a),(int)IO16(0x3f55c));
              }
              afs_step_linear_interpolation(1,(int)IO16(0x3f558),(int)IO16(0x3f55a),(int)IO16(0x3f55c));
              afs_call_two_unnamed_helpers();
            }
          }
          else {
            if ((IO8(0x3c801) & 0x20) == 0) {
              IO8(0x3c801) = IO8(0x3c801) & 0x27 | 0x20;
              afs_apply_fixed_point_transform(0,(int)IO16(0x3f558),(int)IO16(0x3f55a),(int)IO16(0x3f55c));
            }
            afs_apply_fixed_point_transform(1,(int)IO16(0x3f558),(int)IO16(0x3f55a),(int)IO16(0x3f55c));
            afs_call_two_unnamed_helpers();
          }
        }
        else {
          if ((IO8(0x3c801) & 0x10) == 0) {
            IO8(0x3c801) = IO8(0x3c801) & 0x17 | 0x10;
            afs_clear_six_word_globals();
            afs_shift_two_globals_left_eight();
            afs_compute_pid_loop_and_store();
            IO16(0x3c89c) = 0;
          }
          afs_clamp_accumulated_values();
          afs_update_two_offset_values();
          afs_clamp_and_flag_range_limits();
          afs_update_flag_and_counters();
          if ((((BITS8(0x3c805).b5 != 0)) || ((BITS8(0x3c805).b4 != 0))) &&
              ((BITS8(0x3f362).b2 != 0)) && ((BITS8(0x3c396).b7 == 0))) {
            afs_dispatch_three_subcalls(0,0,0);
          }
          else {
            afs_call_two_unnamed_helpers();
          }
          if (IO16(0x3c89c) < 0x800) {
            IO16(0x3c89c) = IO16(0x3c89c) + 1;
          }
          if (IO16(0x3c89c) < 0x200) {
            afs_copy_three_values_by_index((int)IO16(0x3c89c));
          }
        }
      }
      else {
        if ((IO8(0x3c801) & 0x80) == 0) {
          IO8(0x3c801) = IO8(0x3c801) & 0x87 | 0x80;
          afs_step_3d_offset_by_table(0,0,0,0);
        }
        afs_step_3d_offset_by_table(1,0,0,0);
        afs_call_two_unnamed_helpers();
      }
    }
    else {
      if ((IO8(0x3c801) & 8) == 0) {
        IO8(0x3c801) = IO8(0x3c801) & 0xf | 8;
        afs_step_toward_target_values(0,0,0,0);
      }
      afs_step_toward_target_values(1,0,0,0);
      afs_call_two_unnamed_helpers();
    }
    if (((((BITS8(0x3f284).b3 != 0)) && ((IO8(0x3c80f) & 8) != 0)) && ((BITS8(0x3c804).b2 != 0))) &&
       (IO16(0x3c89e) < 0x512)) {
      write_two_halfwords_to_array((int)(short)IO16(0x3c89e));
      write_three_words_to_buffer((int)(short)IO16(0x3c89e));
      clamp_and_store_two_values_1((int)(short)IO16(0x3c89e));
    }
  }
  return;
}


/* @k10d store_three_short_values @ 0x000df02e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Saves three 16-bit ae_values from a parameter-derived buffer into global variables.
 * summary:
 *   The function takes a parameter, doubles it, and uses it as a base address to read three
 *   16-bit ae_values at offsets 0x3d000, 0x3d400, and 0x3d800. Each value is left-shifted by 8
 *   bits and stored into the global variables _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880 respectively. The original 16-bit ae_values are also written back to the
 *   same buffer locations from the constants _DAT_0003c814, _DAT_0003c816, and
 *   _DAT_0003c818.
 * @end */
void __attribute__((noinline, noipa)) afs_store_three_short_values(int param_1)

{
  param_1 = param_1 * 2;
  IO32(0x3c830) = (int)*(short *)(param_1 + 0x3d000) << 8;
  *(short *)(param_1 + 0x3d000) = IO16(0x3c814);
  IO32(0x3c834) = (int)*(short *)(param_1 + 0x3d400) << 8;
  *(short *)(param_1 + 0x3d400) = IO16(0x3c816);
  IO32(0x3c880) = (int)*(short *)(param_1 + 0x3d800) << 8;
  *(short *)(param_1 + 0x3d800) = IO16(0x3c818);
  return;
}


/* @k10d write_three_halfwords_to_buffer @ 0x000df092
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes three 16-bit constants from a global table into a caller-provided buffer at
 *   fixed offsets.
 * summary:
 *   The function takes a pointer in param_1, doubles it to get a byte address, and stores
 *   three 16-bit ae_values (_DAT_0003c81a, _DAT_0003c81c, _DAT_0003c81e) at offsets 0x3dc00,
 *   0x3e000, and 0x3e400 relative to that base. There are no callees, and the role of the
 *   target buffer or the constants is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_write_three_halfwords_to_buffer(int param_1)

{
  param_1 = param_1 * 2;
  *(undefined2 *)(param_1 + 0x3dc00) = IO16(0x3c81a);
  *(undefined2 *)(param_1 + 0x3e000) = IO16(0x3c81c);
  *(undefined2 *)(param_1 + 0x3e400) = IO16(0x3c81e);
  return;
}


/* @k10d read_short_from_table_000df0ce @ 0x000df0ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the 16-bit value at an offset computed from param_1 times 2 plus a fixed base.
 * summary:
 *   The function multiplies param_1 by 2 and adds 0x3d000 to form an address, then
 *   dereferences it as a short and returns the value. No callees are invoked and no side
 *   effects are visible. The base address 0x3d000 is not identified in the provided brief,
 *   so the table's purpose is unknown.
 * @end */
int __attribute__((noinline, noipa)) afs_read_short_from_table(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d000);
}


/* @k10d read_short_from_table_000df0dc @ 0x000df0dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the 16-bit value at an index into a fixed table.
 * summary:
 *   The function takes an index in param_1, doubles it, adds the base offset 0x3d400, and
 *   dereferences the result as a signed short. It performs no other operations and has no
 *   callees. The contents and purpose of the table at 0x3d400 are not determinable from
 *   this code alone.
 * @end */
int __attribute__((noinline, noipa)) afs_read_short_from_table_1(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d400);
}


/* @k10d read_short_from_table_000df0ea @ 0x000df0ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the 16-bit value stored at an index into a fixed table in ROM.
 * summary:
 *   The function takes an index in param_1, doubles it, adds the base offset 0x3d800, and
 *   dereferences the result as a signed 16-bit value. It performs no other operations and
 *   has no callees. The table location is not identified by the available evidence.
 * @end */
int __attribute__((noinline, noipa)) afs_read_short_from_table_2(int param_1)

{
  return (int)*(short *)(param_1 * 2 + 0x3d800);
}


/* @k10d write_three_words_to_buffer_000df0f8 @ 0x000df0f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes three 16-bit constants from a data table into a buffer at offsets 0x3d000,
 *   0x3d400, and 0x3d800.
 * summary:
 *   The function takes a base pointer (param_1), doubles it, and writes three specific
 *   16-bit ae_values (_DAT_0003c814, _DAT_0003c816, _DAT_0003c818) to fixed offsets within the
 *   resulting address space. No other operations or side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) afs_write_three_words_to_buffer(int param_1)

{
  param_1 = param_1 * 2;
  *(undefined2 *)(param_1 + 0x3d000) = IO16(0x3c814);
  *(undefined2 *)(param_1 + 0x3d400) = IO16(0x3c816);
  *(undefined2 *)(param_1 + 0x3d800) = IO16(0x3c818);
  return;
}

