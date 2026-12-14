/* @k10d wait_for_flag_and_set_bits @ 0x000daf30
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Writes configuration values to DAT_00000050-0x56, polls DAT_000000cf for bit 2, then
 *   sets bit 0 in two registers.
 * summary:
 *   Calls write_byte_to_ram_and_call_two_routines with a computed value derived from
 *   DAT_0003c00d. Sets DAT_00000050=0xff, DAT_00000056=0x82, DAT_000000c8=0x62,
 *   DAT_000000ce=2. Busy-waits until bit 2 of DAT_000000cf is set. Then sets bit 0 of
 *   DAT_00000057 and DAT_000000cf. Finally computes a 16-bit complement of half of
 *   DAT_00000052 into DAT_0003c57a. The role of these DAT globals is not determinable from
 *   the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wait_for_flag_and_set_bits(void)

{
  ushort uVar1;
  byte bVar2;
  
  write_byte_to_ram_and_call_two_routines(0xc,IO8(0x3c00d) & 0x7c | 0x81);
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0xc82;
  IO16(0xc8) = 0x262;
  IO16(0xce) = 0x1802;
  bVar2 = IO8(0xcf);
  IO8(0xcf) = bVar2 | 1;
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 | 1;
  bVar2 = IO8(0xcf);
  while ((bVar2 & 4) == 0) {
    bVar2 = IO8(0xcf);
  }
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 & 0xfd;
  bVar2 = IO8(0xcf);
  IO8(0xcf) = bVar2 & 0xfd;
  uVar1 = IO16(0x52);
  IO16(0x3c57a) = (short)(0xffff - uVar1 >> 1);
  return;
}
