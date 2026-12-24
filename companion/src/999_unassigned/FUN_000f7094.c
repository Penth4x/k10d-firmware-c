/* @k10d FUN_000f7094 @ 0x000f7094
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f7094(void)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  bool bVar4;
  
  if ((BITS8(0x3c128).b6 != 0)) {
    bVar4 = (IO16(0x3ce24) & 0x8000) == 0x8000;
    if (bVar4) {
      IO16(0x3ce24) = IO16(0x3ce24) & 0x7fff;
    }
    if ((BITS8(0x3ce01).b0 == 0)) {
      uVar1 = compute_clamped_delta_value(IO16(0x3ce30),IO16(0x3ce18));
      uVar1 = uVar1 & 0xffff;
      uVar2 = af_safox_clamp_product_to_16bit((uint)IO16(0x3ce18),(uint)IO16(0x3ce30),uVar1);
      IO16(0x3cc6a) = IO16(0x3ce2c) + (short)uVar2 + IO16(0x3cc6a);
      uVar3 = clamp_shifted_value_to_16_bits((uint)IO16(0x3cc6a));
      IO16(0x3cc30) = (short)uVar3;
    }
    else {
      uVar1 = (uint)IO16(0x3ce24);
    }
    clamp_product_to_16bit_000ce692(IO16(0x3ce0e),uVar1);
    uVar1 = clamp_shifted_value_to_16_bits(0x400);
    IO16(0x3c13c) = (ushort)uVar1;
    if (bVar4) {
      IO16(0x3c13c) = (ushort)uVar1 | 0x8000;
    }
    send_two_byte_command_with_payload(0x89,0x14,(volatile void *)&DAT_0003c13c,2);
  }
  return;
}
