/* @k10d initialize_global_state @ 0x000e534c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a large set of constant values to global data variables and calls two helper
 *   functions.
 * summary:
 *   The function sets numerous DAT_ globals to specific constants, including zeros and
 *   small integers. It calls initialize_ram_control_words and FUN_000e5524 early in the
 *   sequence. It conditionally calls clear_bit_flags_in_dat_block based on a bit in
 *   DAT_0003c066.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void initialize_global_state(void)

{
  DAT_00000481 = 0x11;
  DAT_00000486 = 1;
  DAT_00000487 = 0xf0;
  DAT_0000048a = 0;
  initialize_ram_control_words();
  FUN_000e5524();
  DAT_00000064 = 3;
  DAT_00000067 = 2;
  IO16(0x62) = 0x10b2;
  DAT_00000060 = 0;
  IO16(0x72) = 0x10b2;
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0x0;
  IO16(0x86) = 0x8223;
  IO16(0x96) = 0x0;
  IO16(0x92) = 0x0;
  DAT_0000042d = 0;
  DAT_0000004e = 0;
  DAT_00000056 = 0;
  DAT_0000005e = 0;
  DAT_000000ce = 0;
  DAT_000000d7 = 0x10;
  DAT_000000db = 0x10;
  DAT_000000ee = 0;
  DAT_000000ec = 0;
  DAT_000000e3 = 0;
  if ((DAT_0003c05d & 0x40) == 0) {
    IO16(0x126) = 0x0;
    IO16(0x12e) = 0x0;
    IO16(0x136) = 0x0;
  }
  IO16(0x13e) = 0x200;
  DAT_00000146 = 0;
  if ((DAT_0003c066 & 1) == 0) {
    DAT_0000014e = 0;
  }
  DAT_00000118 = 0;
  DAT_0000011a = 0;
  IO16(0x13a) = 0x3c0;
  DAT_0000013c = 0x2f;
  DAT_000000b7 = 0;
  DAT_000000bb = 0;
  DAT_000000b0 = 0;
  IO16(0xb4) = 0x800;
  IO16(0xb8) = 0x800;
  DAT_00000042 = 0;
  IO16(0xd2) = 0x2;
  DAT_00000466 = 0x14;
  DAT_0000045d = 0x10;
  DAT_00000449 = 0x10;
  DAT_00000460 = 0x14;
  DAT_00000461 = 0x13;
  DAT_0000046e = 0x14;
  DAT_0000046b = 0x14;
  DAT_0000046c = 0x14;
  DAT_0000045a = 0x14;
  DAT_00000440 = 0x15;
  DAT_00000441 = 0x15;
  DAT_00000442 = 0x15;
  DAT_00000443 = 0x15;
  DAT_00000445 = 0x15;
  DAT_00000455 = 0x10;
  DAT_00000444 = 0x15;
  DAT_00000446 = 0x15;
  DAT_00000462 = 0x1f;
  DAT_00000463 = 0x1f;
  if ((DAT_0003c066 & 1) == 0) {
    clear_bit_flags_in_dat_block();
  }
  return;
}
