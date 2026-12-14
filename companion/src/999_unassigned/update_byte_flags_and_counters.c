/* @k10d update_byte_flags_and_counters @ 0x000cc996
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates several byte-sized global variables by clamping a counter and manipulating
 *   specific bit flags.
 * summary:
 *   The function clamps the global _DAT_0003ce24 to a minimum of 0xf. It stores param_1
 *   into _DAT_000000d4 and computes a sum into DAT_000000e6. It then performs a series of
 *   bitwise operations on DAT_000000ef and DAT_000000d7, clearing and setting specific bits
 *   based on the state of _DAT_0003ce01. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_byte_flags_and_counters(uint16_t param_1)

{
  short sVar1;
  byte bVar2;
  
  if (IO16(0x3ce24) < 0xf) {
    IO16(0x3ce24) = 0xf;
  }
  bVar2 = IO8(0xd7);
  IO8(0xd7) = bVar2 | 0x10;
  IO16(0xd4) = param_1;
  sVar1 = IO16(0xd4);
  IO16(0xe6) = sVar1 + IO16(0x3ce24);
  IO16(0xe4) = IO16(0x3ce2a);
  bVar2 = IO8(0xef);
  IO8(0xef) = bVar2 & 0xbf;
  if (((IO8(0x3ce01) & 2) == 0) ||
     (bVar2 = IO8(0xef), IO8(0xef) = bVar2 & 0x7f, (IO8(0x3ce01) & 4) != 0)) {
    bVar2 = IO8(0xef);
    IO8(0xef) = bVar2 | 2;
    bVar2 = IO8(0xd7);
    IO8(0xd7) = bVar2 & 0xef;
  }
  else {
    bVar2 = IO8(0xd7);
    IO8(0xd7) = bVar2 & 0xef;
  }
  return;
}
