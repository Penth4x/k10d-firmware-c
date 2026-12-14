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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_sign_and_zero_flags(int param_1)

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
  if ((IO8(0x3f363) & 0x80) == 0) {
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
    bVar1 = IO8(0x136);
    IO8(0x136) = bVar1 | 2;
  }
  else {
    bVar1 = IO8(0x136);
    IO8(0x136) = bVar1 & 0xfd;
  }
  if ((IO8(0x3f36d) & 1) != 0) {
    iVar2 = 0;
  }
  IO16(0x134) = (short)iVar2;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xdf | (local_5 & 1) << 5;
  return;
}
