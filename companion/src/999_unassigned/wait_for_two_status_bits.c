/* @k10d wait_for_two_status_bits @ 0x000dfc42
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Polls a status register until two specific bits are set, saving and restoring a related
 *   value.
 * summary:
 *   The function saves the value of DAT_0003c215 into DAT_00000061. It then enters a busy-
 *   wait loop checking if bit 3 (0x8) of DAT_00000060 is set. After that bit is set, it
 *   updates DAT_00000061 with the value of DAT_0003c217 and busy-waits for bit 4 (0x10) of
 *   DAT_00000060 to be set. No other functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void wait_for_two_status_bits(void)

{
  byte bVar1;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  return;
}
