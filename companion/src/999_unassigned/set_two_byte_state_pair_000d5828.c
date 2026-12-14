/* @k10d set_two_byte_state_pair_000d5828 @ 0x000d5828
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a conditional byte to DAT_00000050 and a constant 0x13 to DAT_00000056.
 * summary:
 *   Checks if the lower two bits of DAT_00000484 equal 2. If true, sets DAT_00000050 to
 *   0xdb (0x24 - 1); otherwise sets it to 0x76 ('w' - 1). Always sets DAT_00000056 to 0x13.
 *   No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void set_two_byte_state_pair_000d5828(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    uVar2 = 0x813;
    sVar3 = 0x5dc;
  }
  else {
    uVar2 = 0x413;
    sVar3 = 0x177;
  }
  IO16(0x50) = sVar3 + -1;
  IO16(0x56) = 0;
  IO16(0x56) = uVar2;
  return;
}
