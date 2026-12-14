/* @k10d write_three_bytes_to_low_memory @ 0x000ece20
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes the constants 0xd0 and 0x12 to addresses 0x50 and 0x56, and sets bit 0 of the
 *   byte at 0x57.
 * summary:
 *   The function performs three simple memory operations: stores 0xd0 at DAT_00000050,
 *   stores 0x12 at DAT_00000056, and ORs 1 into DAT_00000057. It has no callees and no
 *   arguments. The role of these specific low-memory locations is not determinable from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_three_bytes_to_low_memory(void)

{
  byte bVar1;
  
  IO16(0x56) = 0;
  IO16(0x50) = 2000;
  IO16(0x56) = 0x412;
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 | 1;
  return;
}
