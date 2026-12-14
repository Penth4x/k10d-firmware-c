/* @k10d toggle_status_bits_based_on_flags_000eecd2 @ 0x000eecd2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets and clears specific bits in three RAM variables based on the state of bits in
 *   DAT_0003c036.
 * summary:
 *   The function reads DAT_0003c036 and conditionally sets bits in DAT_00000004,
 *   DAT_00000001, and bRam00000000. It then calls busy_wait_on_mode_flag with 0x1ea, clears
 *   the previously set bits, and calls busy_wait_on_mode_flag with 0x104. The specific
 *   roles of the RAM variables and the callees are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void toggle_status_bits_based_on_flags_000eecd2(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((IO8(0x3c036) & 1) != 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((IO8(0x3c036) & 2) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((IO8(0x3c036) & 4) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((IO8(0x3c036) & 8) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((IO8(0x3c036) & 0x10) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((IO8(0x3c036) & 0x20) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((IO8(0x3c036) & 0x40) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((IO8(0x3c036) & 0x80) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(0x1ea);
  if ((IO8(0x3c036) & 1) != 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((IO8(0x3c036) & 2) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((IO8(0x3c036) & 4) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((IO8(0x3c036) & 8) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((IO8(0x3c036) & 0x10) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((IO8(0x3c036) & 0x20) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((IO8(0x3c036) & 0x40) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((IO8(0x3c036) & 0x80) == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x104);
  return;
}
