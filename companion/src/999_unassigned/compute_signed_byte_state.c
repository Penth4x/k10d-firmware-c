/* @k10d compute_signed_byte_state @ 0x000c1f18
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a signed byte value into DAT_0003c579 based on several state flags and
 *   arithmetic on DAT_0003c560/0x561/0x565.
 * summary:
 *   The function branches on DAT_0003c129 bit 0. In the zero case it checks combinations of
 *   DAT_0003c440 (values 2,4,8,7) against DAT_0003c480 and DAT_0003c565 relative to
 *   DAT_0003c576, often zeroing DAT_0003c579. Otherwise it computes iVar1 from
 *   DAT_0003f323, DAT_0003c565, DAT_0003c560, and DAT_0003c561, clamps a derived uVar2
 *   using DAT_000f9dde, and stores the sum as a char into DAT_0003c579. In the non-zero
 *   case it sets DAT_0003c579 to 0 or -1 based on DAT_0003c440==0x11 or DAT_0003c127 bit 0.
 *   No callees are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_signed_byte_state(void)

{
  int iVar1;
  uint uVar2;
  
  if ((BITS8(0x3c129).b0 == 0)) {
    if (((((IO8(0x3c440) == '\x02') || (IO8(0x3c440) == '\x04')) || (IO8(0x3c440) == '\b')) &&
        (IO8(0x3c480) == IO8(0x3c576))) || (IO8(0x3c565) == IO8(0x3c576))) {
      IO8(0x3c579) = '\0';
    }
    else if (((IO8(0x3c440) == '\a') && (IO8(0x3c480) == IO8(0x3c576))) ||
            (IO8(0x3c565) == IO8(0x3c576))) {
      IO8(0x3c579) = '\0';
    }
    else {
      iVar1 = ((IO8(0x3f323) + -0x4e + (uint)IO8(0x3c565)) - (int)IO8(0x3c560)) + (uint)IO8(0x3c561)
      ;
      if (iVar1 < 1) {
        IO8(0x3c579) = '\0';
      }
      else {
        if (iVar1 < 0x11) {
          uVar2 = 0x10U - iVar1 >> 1;
          if (DAT_000f9dde < uVar2) {
            uVar2 = (uint)DAT_000f9dde;
          }
        }
        else {
          uVar2 = 0;
        }
        IO8(0x3c579) = (signed char)iVar1 + (signed char)uVar2;
      }
    }
  }
  else {
    IO8(0x3c579) = '\0';
    if ((IO8(0x3c440) == '\x11') || ((BITS8(0x3c127).b0 != 0))) {
      IO8(0x3c579) = -1;
    }
  }
  return;
}
