/* @k10d toggle_bit7_and_check_state @ 0x000db764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Toggles bit 7 of DAT_0003c193, sets bit 1 of DAT_0000000b, and returns whether bit 7
 *   was previously clear.
 * summary:
 *   The function reads bit 7 of DAT_0003c193, calls call_e7714_with_arg_e, then sets bit 7
 *   in DAT_0003c193. It also sets bit 1 of DAT_0000000b and clears DAT_000013e. If the sign
 *   bit of DAT_0003c193 is set (negative), it calls check_two_bit_condition. Returns true
 *   if bit 7 was originally 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

bool toggle_bit7_and_check_state(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  
  bVar2 = IO8(0x3c193) & 0x80;
  call_e7714_with_arg_e();
  bVar1 = IO8(0x3c193) | 0x80;
  bVar3 = IO8(0xb);
  IO8(0xb) = bVar3 & 0xfe;
  bVar3 = IO8(0xb);
  IO8(0xb) = bVar3 | 2;
  IO16(0x13e) = 0xc000;
  bVar4 = -1 < (signed char)IO8(0x3c193);
  IO8(0x3c193) = bVar1;
  if (bVar4) {
    check_two_bit_condition();
  }
  return bVar2 == 0;
}
