/* @k10d set_ram_flags_and_counters @ 0x000e0dd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in two RAM flags and initializes several adjacent RAM variables to
 *   fixed values.
 * summary:
 *   The function performs a series of direct writes to RAM addresses. It sets bit 6 of
 *   bRam00000000 and bits 0 and 2 of DAT_00000400. It then zeroes DAT_00000420,
 *   DAT_00000067, and DAT_00000060, while setting DAT_00000062 to 0x10 and DAT_00000063 to
 *   0xb2. No MMIO operations or function calls are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_ram_flags_and_counters(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 4;
  IO8(0x420) = 0;
  IO8(0x67) = 0;
  IO8(0x62) = 0x10;
  IO8(0x63) = 0xb2;
  IO8(0x60) = 0;
  return;
}
