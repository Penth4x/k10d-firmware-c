/* @k10d toggle_bit_18_in_dat_00000061 @ 0x000dae44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Waits for two bits in DAT_00000060, then clears bit 18 of DAT_00000061.
 * summary:
 *   Calls write_initial_state_to_dat_block, then busy-waits until bit 3 (value 8) and bit 4
 *   (value 0x10) of DAT_00000060 are set. It then clears bit 18 of DAT_00000061 by ANDing
 *   with 0xfffcffff. The function also performs a byte swap between DAT_0003c217 and
 *   DAT_0003c215, though the final state of DAT_0003c217 is overwritten by the value of
 *   DAT_00000061.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_bit_18_in_dat_00000061(void)

{
  byte bVar1;
  
  write_initial_state_to_dat_block();
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 | 1;
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 | 2;
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 & 0xfe;
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 & 0xfd;
  return;
}
