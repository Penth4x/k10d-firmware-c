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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clamp_value_and_set_flags_000ddace(int param_1)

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
  if ((IO8(0x3f363) & 0x40) == 0) {
    if (param_1 < 0) {
      local_5 = local_5 | 1;
    }
    else {
      local_5 = 0;
    }
  }
  else if (param_1 < 0) {
    local_5 = 0;
  }
  else {
    local_5 = local_5 | 1;
  }
  if (iVar2 == 0) {
    bVar1 = IO8(0x12e);
    IO8(0x12e) = bVar1 | 2;
  }
  else {
    bVar1 = IO8(0x12e);
    IO8(0x12e) = bVar1 & 0xfd;
  }
  if ((IO8(0x3f36d) & 1) != 0) {
    iVar2 = 0;
  }
  IO16(0x12c) = (short)iVar2;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xef | (local_5 & 1) << 4;
  return;
}
