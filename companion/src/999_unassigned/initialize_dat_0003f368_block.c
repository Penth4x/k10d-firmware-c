/* @k10d initialize_dat_0003f368_block @ 0x000dd36c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a fixed set of constant values to a contiguous block of DAT_0003f3xx globals.
 * summary:
 *   The function performs a series of direct stores to globals in the 0x0003f368-0x0003f3bf
 *   range, setting specific byte, short, and word values. It has no callees and no
 *   parameters, acting as a pure initialization routine for this memory region. The caller
 *   is write_config_constants_and_call_helper, but the specific role of these globals is
 *   not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_dat_0003f368_block(void)

{
  IO8(0x3f368) = 0x40;
  IO16(0x3f37e) = 0x219;
  IO16(0x3f390) = 0x40;
  IO16(0x3f392) = 0x80;
  IO16(0x3f394) = 0x100;
  IO16(0x3f396) = 0x40;
  IO16(0x3f398) = 0x80;
  IO16(0x3f39a) = 0x100;
  IO16(0x3f39c) = 0x200;
  IO16(0x3f39e) = 0x400;
  IO16(0x3f3b6) = 2000;
  IO16(0x3f3b8) = 0x23a;
  IO16(0x3f3b2) = 0x800;
  IO16(0x3f3b4) = 0x800;
  IO8(0x3f36e) = 0x3c;
  IO8(0x3f36f) = 5;
  IO16(0x3f36a) = 0xd00;
  IO8(0x3f3bc) = 0;
  IO8(0x3f3bd) = 0x16;
  IO8(0x3f3be) = 0;
  IO8(0x3f3bf) = 0x12;
  return;
}
