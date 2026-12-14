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
  
  if (((IO8(0x3c581) & 2) != 0) || ((IO8(0x3c581) & 1) != 0)) {
    IO8(0x3c383) = IO8(0x3c383) | 1;
  }
  if ((IO8(0x3c580) & 8) != 0) {
    IO8(0x3c383) = IO8(0x3c383) | 2;
  }
  if ((IO8(0x3c580) & 4) != 0) {
    IO8(0x3c383) = IO8(0x3c383) | 4;
  }
  if ((((IO8(0x3c022) & 2) == 0) && ((IO8(0x3c4d1) & 1) != 0)) && ((IO8(0x3c4d1) & 8) != 0)) {
    IO8(0x3c383) = IO8(0x3c383) | 8;
  }
  if ((IO8(0x3c4d0) & 0x40) != 0) {
    IO8(0x3c383) = IO8(0x3c383) | 8;
  }
  if ((IO8(0x3c58b) & 1) != 0) {
    IO8(0x3c383) = IO8(0x3c383) | 0x10;
  }
  if ((IO8(0x3c4db) & 8) != 0) {
    IO8(0x3c383) = IO8(0x3c383) | 0x40;
  }
  bVar1 = IO8(0x3c575);
  if (IO8(0x3c575) < IO8(0x3c576)) {
    bVar1 = IO8(0x3c576);
  }
  if ((IO8(0x3c565) <= bVar1) &&
     ((((IO8(0x3c118) & 0x20) == 0x20 && (IO8(0x3c565) < 0x75)) ||
      (((IO8(0x3c582) & 1) != 0 || ((IO8(0x3c582) & 2) != 0)))))) {
    IO8(0x3c383) = IO8(0x3c383) | 0x80;
  }
  if ((IO8(0x3c4de) & 0x20) == 0) {
    IO8(0x3c37f) = IO8(0x3c48a);
  }
  return;
}
