/* @k10d toggle_status_bits_based_on_flags_000ee5d4 @ 0x000ee5d4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three RAM variables based on the state of bits in
 *   DAT_0003c000.
 * summary:
 *   The function reads DAT_0003c000 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the previously set bits, and calls busy_wait_on_mode_flag with 0x104. The specific
 *   roles of the RAM variables and the meaning of the bit patterns are not determinable
 *   from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void toggle_status_bits_based_on_flags_000ee5d4(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c000).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c000).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c000).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c000).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c000).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c000).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c000).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c000).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c000).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c000).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c000).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c000).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c000).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c000).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x104);
  return;
}
