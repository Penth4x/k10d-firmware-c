/* @k10d update_two_counter_deltas @ 0x000e60b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes deltas between two RAM counters and their stored baselines, setting a flag bit
 *   if non-zero.
 * summary:
 *   The function calculates the difference between bRam000000b6 and DAT_0003c04e, and
 *   between DAT_000000b5 and DAT_0003c04f, storing the results divided by 2 into
 *   DAT_0003c043 and DAT_0003c044. If either delta is non-zero, it sets bit 5 (0x20) in
 *   DAT_0003c021. It then conditionally updates the baseline values (DAT_0003c04e and
 *   DAT_0003c04f) based on the LSB of the source counters and specific bits in
 *   DAT_00000003, potentially resetting associated control bytes (DAT_000000b5/b7 and
 *   DAT_000000b9/bb).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_two_counter_deltas(void)

{
  byte bVar1;
  signed char cVar2;
  
  cVar2 = IO8(0xb3);
  IO8(0x3c043) = (signed char)(cVar2 - IO8(0x3c04e)) / '\x02';
  cVar2 = IO8(0xb2);
  IO8(0x3c044) = (signed char)(cVar2 - IO8(0x3c04f)) / '\x02';
  if ((IO8(0x3c043) != '\0') || (IO8(0x3c044) != '\0')) {
    IO8(0x3c021) = IO8(0x3c021) | 0x20;
  }
  cVar2 = IO8(0xb3);
  if (IO8(0x3c04e) != cVar2) {
    bVar1 = IO8(0xb3);
    if ((bVar1 & 1) == 0) {
      IO8(0x3c04e) = IO8(0xb3);
    }
    else {
      bVar1 = IO8(0x3);
      if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x3), (bVar1 & 8) != 0)) {
        bVar1 = IO8(0xb7);
        IO8(0xb7) = bVar1 & 0x7f;
        bVar1 = IO8(0xb5);
        IO8(0xb5) = bVar1 & 0xf7;
        bVar1 = IO8(0xb7);
        IO8(0xb7) = bVar1 | 0x80;
        IO8(0x3c043) = '\0';
        IO8(0x3c04e) = '\0';
      }
    }
  }
  cVar2 = IO8(0xb2);
  if (IO8(0x3c04f) != cVar2) {
    bVar1 = IO8(0xb2);
    if ((bVar1 & 1) == 0) {
      IO8(0x3c04f) = IO8(0xb2);
    }
    else {
      bVar1 = IO8(0x3);
      if (((bVar1 & 0x20) != 0) && (bVar1 = IO8(0x3), (bVar1 & 0x40) != 0)) {
        bVar1 = IO8(0xbb);
        IO8(0xbb) = bVar1 & 0x7f;
        bVar1 = IO8(0xb9);
        IO8(0xb9) = bVar1 & 0xf7;
        bVar1 = IO8(0xbb);
        IO8(0xbb) = bVar1 | 0x80;
        IO8(0x3c044) = '\0';
        IO8(0x3c04f) = '\0';
      }
    }
  }
  return;
}
