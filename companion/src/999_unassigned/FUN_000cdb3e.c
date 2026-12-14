/* @k10d FUN_000cdb3e @ 0x000cdb3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000cdb3e(void)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  
  uVar6 = 8;
  iVar4 = process_status_update(1);
  if (iVar4 == 0) {
    sVar1 = IO16(0x5a);
    IO16(0x3ce2c) = (IO16(0x3cc6a) - sVar1) + IO16(0x3ce2c);
    clamp_product_to_16bit_000d1ef8();
    adjust_gain_parameter();
    IO16(0x3ce1e) = IO16(0x3cc6a);
    uVar2 = IO16(0x5a);
    if ((-1 < (int)((uint)IO16(0x3ce1c) - (uint)uVar2)) && (bVar3 = IO8(0x5f), (bVar3 & 4) == 0))
    {
      uVar5 = (uint)IO16(0x3cc6a) - ((uint)IO16(0x3ce1c) - (uint)uVar2);
      if (((IO8(0x3ce03) & 0x80) != 0) && ((int)uVar5 < 1)) {
        uVar5 = 1;
      }
      if (0 < (int)uVar5) {
        if ((((IO8(0x3ce03) & 0x80) == 0) || (uVar5 < IO8(0x3ce20))) || ((IO8(0x3f280) & 8) == 0)) {
          if ((((IO8(0x3f285) & 0x20) == 0) || ((IO8(0x3cf0f) & 0xf) < 2)) ||
             (IO16(0x3cc6a) < IO16(0x3ce1c))) {
            IO16(0x3ce5e) = IO16(0x3cc6a);
            IO16(0x3cc6a) = (ushort)uVar5;
            update_state_flags_and_offset(__frv_reg_unset(4));
            uVar6 = 6;
          }
          else {
            uVar6 = 6;
          }
        }
        else {
          clear_bit1_of_dat_0003ce01();
          uVar6 = 5;
          IO16(0x3cc6a) = (ushort)uVar5;
        }
      }
    }
  }
  else {
    uVar6 = 6;
  }
  return uVar6;
}
