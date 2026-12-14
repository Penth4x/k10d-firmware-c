/* @k10d clear_and_reset_flag_bytes @ 0x000e5eea
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Clears specific bits in several global flag bytes, zeroes a small block of globals, and
 *   sets two bytes to 0x80.
 * summary:
 *   The function performs bitwise AND/OR operations on multiple DAT_000000xx and
 *   DAT_0003c0xx globals to clear or set individual bits, then zeroes four consecutive
 *   bytes at 0x0003c043-0x0003c04f. It calls call_d5678_with_0x14 and
 *   busy_wait_on_mode_flag twice with arguments 100 and 300, whose roles are unknown.
 *   Finally it sets DAT_000000b7 and DAT_000000bb to 0x80 and clears DAT_000000b4 and
 *   DAT_000000b8. The specific meaning of these globals is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_and_reset_flag_bytes(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xb7);
  IO8(0xb7) = bVar1 & 0x7f;
  bVar1 = IO8(0xbb);
  IO8(0xbb) = bVar1 & 0x7f;
  bVar1 = IO8(0xb5);
  IO8(0xb5) = bVar1 & 0xf7;
  bVar1 = IO8(0xb9);
  IO8(0xb9) = bVar1 & 0xf7;
  IO8(0x3c021) = IO8(0x3c021) & 0xdf;
  IO8(0x3c043) = 0;
  IO8(0x3c044) = 0;
  IO8(0x3c04e) = 0;
  IO8(0x3c04f) = 0;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0xf7;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0xfb;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0xbf;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 & 0xdf;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x6c;
  call_d5678_with_0x14();
  busy_wait_on_mode_flag(100);
  busy_wait_on_mode_flag(300);
  IO16(0xb4) = 0x800;
  IO8(0xb7) = 0x80;
  IO16(0xb8) = 0x800;
  IO8(0xbb) = 0x80;
  return;
}
