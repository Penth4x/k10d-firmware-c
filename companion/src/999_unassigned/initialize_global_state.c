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
  IO8(0x481) = 0x11;
  IO8(0x486) = 1;
  IO8(0x487) = 0xf0;
  IO8(0x48a) = 0;
  initialize_ram_control_words();
  FUN_000e5524();
  IO16(0x64) = 3;
  IO8(0x67) = 2;
  IO16(0x62) = 0x10b2;
  IO8(0x60) = 0;
  IO16(0x72) = 0x10b2;
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  IO16(0x96) = 0;
  IO16(0x92) = 0;
  IO8(0x42d) = 0;
  IO16(0x4e) = 0;
  IO16(0x56) = 0;
  IO16(0x5e) = 0;
  IO16(0xce) = 0;
  IO8(0xd7) = 0x10;
  IO8(0xdb) = 0x10;
  IO16(0xee) = 0;
  IO16(0xec) = 0;
  IO8(0xe3) = 0;
  if ((IO8(0x3c05d) & 0x40) == 0) {
    IO16(0x126) = 0;
    IO16(0x12e) = 0;
    IO16(0x136) = 0;
  }
  IO16(0x13e) = 0x200;
  IO16(0x146) = 0;
  if ((IO8(0x3c066) & 1) == 0) {
    IO16(0x14e) = 0;
  }
  IO16(0x118) = 0;
  IO16(0x11a) = 0;
  IO16(0x13a) = 0x3c0;
  IO16(0x13c) = 0x2f;
  IO8(0xb7) = 0;
  IO8(0xbb) = 0;
  IO16(0xb0) = 0;
  IO16(0xb4) = 0x800;
  IO16(0xb8) = 0x800;
  IO16(0x42) = 0;
  IO16(0xd2) = 2;
  IO8(0x466) = 0x14;
  IO8(0x45d) = 0x10;
  IO8(0x449) = 0x10;
  IO8(0x460) = 0x14;
  IO8(0x461) = 0x13;
  IO8(0x46e) = 0x14;
  IO8(0x46b) = 0x14;
  IO8(0x46c) = 0x14;
  IO8(0x45a) = 0x14;
  IO8(0x440) = 0x15;
  IO8(0x441) = 0x15;
  IO8(0x442) = 0x15;
  IO8(0x443) = 0x15;
  IO8(0x445) = 0x15;
  IO8(0x455) = 0x10;
  IO8(0x444) = 0x15;
  IO8(0x446) = 0x15;
  IO8(0x462) = 0x1f;
  IO8(0x463) = 0x1f;
  if ((IO8(0x3c066) & 1) == 0) {
    clear_bit_flags_in_dat_block();
  }
  return;
}
