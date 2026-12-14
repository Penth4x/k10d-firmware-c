/* @k10d write_ram_config_bytes @ 0x000f30e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes a fixed set of values to low RAM globals and adjusts two bit flags.
 * summary:
 *   Sets DAT_00000063, DAT_00000062, DAT_00000060, DAT_00000420, and DAT_00000067 to
 *   constants. Sets _DAT_00000064 to 0x1f or 3 based on bits 0-1 of DAT_00000484. Clears
 *   bit 2 of DAT_00000400 and bit 6 of bRam00000000. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_ram_config_bytes(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x1f;
  }
  else {
    IO16(0x64) = 3;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 4;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 & 0xfe;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  return;
}
