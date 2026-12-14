/* @k10d check_and_update_flag_bits @ 0x000ce780
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks bits 0 and 2 of DAT_0003c330 to conditionally clear or set bit 6 of DAT_0003c06e
 *   and returns a boolean status.
 * summary:
 *   The function reads DAT_0003c330 and tests if both bit 0 and bit 2 are clear. If so, it
 *   clears bit 6 (0x40) of DAT_0003c06e and returns 0 if DAT_00000001 is 0, otherwise 1. If
 *   either bit is set, it sets bit 6 of DAT_0003c06e and returns 0. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t check_and_update_flag_bits(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  if (((IO8(0x3c330) & 1) == 0) && ((IO8(0x3c330) & 4) == 0)) {
    IO8(0x3c06e) = IO8(0x3c06e) & 0xbf;
    bVar1 = IO8(0x1);
    if ((bVar1 & 1) == 0) {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    IO8(0x3c06e) = IO8(0x3c06e) | 0x40;
  }
  return uVar2;
}
