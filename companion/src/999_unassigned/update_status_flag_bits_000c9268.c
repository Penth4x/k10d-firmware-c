/* @k10d update_status_flag_bits_000c9268 @ 0x000c9268
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in a status byte based on conditions from multiple input flag bytes.
 * summary:
 *   The function reads several global flag bytes (DAT_0003c581, DAT_0003c580, etc.) and
 *   conditionally sets bits 0 through 7 in the global byte DAT_0003c383. It also performs a
 *   comparison between DAT_0003c575 and DAT_0003c576 to influence bit 7. Finally, it
 *   conditionally copies DAT_0003c48a to DAT_0003c37f if a specific bit in DAT_0003c4de is
 *   clear. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000c9268(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c581).b1 != 0)) || ((BITS8(0x3c581).b0 != 0))) {
    BITS8(0x3c383).b0 = 1;
  }
  if ((BITS8(0x3c580).b3 != 0)) {
    BITS8(0x3c383).b1 = 1;
  }
  if ((BITS8(0x3c580).b2 != 0)) {
    BITS8(0x3c383).b2 = 1;
  }
  if ((((BITS8(0x3c022).b1 == 0)) && ((BITS8(0x3c4d1).b0 != 0))) && ((BITS8(0x3c4d1).b3 != 0))) {
    BITS8(0x3c383).b3 = 1;
  }
  if ((BITS8(0x3c4d0).b6 != 0)) {
    BITS8(0x3c383).b3 = 1;
  }
  if ((BITS8(0x3c58b).b0 != 0)) {
    BITS8(0x3c383).b4 = 1;
  }
  if ((BITS8(0x3c4db).b3 != 0)) {
    BITS8(0x3c383).b6 = 1;
  }
  bVar1 = IO8(0x3c575);
  if (IO8(0x3c575) < IO8(0x3c576)) {
    bVar1 = IO8(0x3c576);
  }
  if ((IO8(0x3c565) <= bVar1) &&
     ((((IO8(0x3c118) & 0x20) == 0x20 && (IO8(0x3c565) < 0x75)) ||
      (((BITS8(0x3c582).b0 != 0) || ((BITS8(0x3c582).b1 != 0))))))) {
    BITS8(0x3c383).b7 = 1;
  }
  if ((BITS8(0x3c4de).b5 == 0)) {
    IO8(0x3c37f) = IO8(0x3c48a);
  }
  return;
}
