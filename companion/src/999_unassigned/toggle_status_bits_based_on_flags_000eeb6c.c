/* @k10d toggle_status_bits_based_on_flags_000eeb6c @ 0x000eeb6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets and clears specific bits in three global variables based on the state of bits in
 *   DAT_0003c036.
 * summary:
 *   The function first calls configure_timer_channels. It then iterates through bits 0-7 of
 *   DAT_0003c036, setting corresponding bits in DAT_00000004, DAT_00000001, or bRam00000000
 *   if the source bit is 0 or 1 (depending on the specific bit). It calls
 *   busy_wait_on_mode_flag(0x1ea), then clears the same bits it previously set, and finally
 *   calls busy_wait_on_mode_flag(0x104). The logic appears to pulse specific status flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void toggle_status_bits_based_on_flags_000eeb6c(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((BITS8(0x3c036).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((BITS8(0x3c036).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((BITS8(0x3c036).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((BITS8(0x3c036).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((BITS8(0x3c036).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  if ((BITS8(0x3c036).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(0x1ea);
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b1 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((BITS8(0x3c036).b2 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((BITS8(0x3c036).b3 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((BITS8(0x3c036).b4 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((BITS8(0x3c036).b5 != 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((BITS8(0x3c036).b6 == 0)) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  if ((BITS8(0x3c036).b7 != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x104);
  return;
}
