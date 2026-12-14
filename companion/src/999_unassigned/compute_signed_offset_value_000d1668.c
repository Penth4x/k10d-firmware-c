/* @k10d compute_signed_offset_value_000d1668 @ 0x000d1668
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes and returns a signed offset value based on flag bits and a call to
 *   extract_and_pass_nibble.
 * summary:
 *   The function manipulates flag bits in DAT_0003ce05 (bits 3, 1, and 2) based on
 *   comparisons with DAT_0003ce12 and DAT_0003ce02. It calls FUN_000f7164 and
 *   extract_and_pass_nibble, using the return value of the latter to determine the final
 *   returned value, which is derived from differences between DAT_0003ce1a, DAT_0003ce1c,
 *   and DAT_0003ce32. The function updates DAT_0003ce32 with the value of DAT_0003cc6a
 *   (negated if bit 2 of DAT_0003ce05 is set) before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint compute_signed_offset_value_000d1668(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = 0;
  if ((ushort)((ushort)IO8(0x3ce12) << 1) < IO16(0x3cc30)) {
    IO8(0x3ce05) = IO8(0x3ce05) & 0xf7;
  }
  else {
    IO8(0x3ce05) = IO8(0x3ce05) | 8;
  }
  uVar2 = (uint)IO16(0x3cc6a);
  if (((IO8(0x3ce05) & 2) != 0) || ((IO8(0x3ce02) & 0x80) != 0)) {
    FUN_000f7164();
    iVar1 = (uint)IO16(0x3ce1a) - (uint)IO16(0x3ce1c);
    iVar3 = iVar1;
    if (-1 < iVar1) {
      iVar3 = iVar1 - (uint)IO16(0x3ce32);
      iVar1 = extract_and_pass_nibble();
    }
    if (iVar1 == 0) {
      IO8(0x3ce05) = IO8(0x3ce05) & 0xfb;
      uVar2 = uVar2 + iVar3;
    }
    else if ((iVar1 == 3) && (IO8(0x3ce05) = IO8(0x3ce05) | 4, (IO8(0x3ce06) & 0x20) != 0)) {
      uVar2 = iVar3 - uVar2;
    }
    else {
      iVar1 = -1;
      uVar2 = 0xffffffff;
    }
  }
  if (-1 < iVar1) {
    IO16(0x3ce32) = IO16(0x3cc6a);
    if ((IO8(0x3ce05) & 4) != 0) {
      IO16(0x3ce32) = -IO16(0x3cc6a);
    }
    if (((int)uVar2 < 1) && ((IO8(0x3ce02) & 0x10) != 0)) {
      uVar2 = 0;
    }
  }
  return uVar2;
}
