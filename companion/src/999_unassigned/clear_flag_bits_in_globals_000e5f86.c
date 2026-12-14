/* @k10d clear_flag_bits_in_globals_000e5f86 @ 0x000e5f86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and zeroes a small block of
 *   related globals.
 * summary:
 *   The function performs bitwise AND/OR operations on DAT_00000503, DAT_00000003,
 *   DAT_00000403, DAT_000000b5, DAT_000000b9, and DAT_0003c021 to modify specific flag
 *   bits. It then sets DAT_0003c043, DAT_0003c044, DAT_0003c04e, DAT_0003c04f,
 *   DAT_000000b4, DAT_000000b7, DAT_000000b8, and DAT_000000bb to zero. No callees are
 *   invoked, and the role of these specific global variables is not determinable from the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_bits_in_globals_000e5f86(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 & 0x93;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xf7;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 8;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfb;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 4;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xbf;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x40;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xdf;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 0x20;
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
  IO16(0xb4) = 0x800;
  IO8(0xb7) = 0;
  IO16(0xb8) = 0x800;
  IO8(0xbb) = 0;
  return;
}
