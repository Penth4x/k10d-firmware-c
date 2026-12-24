/* @k10d check_condition_flag @ 0x000cc3aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if a specific combination of bit flags in DAT_0003ce01 and DAT_0003ce05 is
 *   met, otherwise 0.
 * summary:
 *   The function evaluates a complex boolean condition involving bits 0 and 4 of
 *   DAT_0003ce01, bit 0 of DAT_0003ce05, and the value of _DAT_0003ce38. If the initial
 *   condition is true, it checks bit 6 of DAT_0003c128. If that bit is clear, it compares
 *   the sum of DAT_0003ce20 and _DAT_0003f47c against _DAT_0000005a. If bit 6 is set, it
 *   calls check_byte_flag_condition(0). The result is returned in r4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_condition_flag(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((((BITS8(0x3ce01).b0 != 0)) && ((BITS8(0x3ce01).b4 == 0))) &&
     (((BITS8(0x3ce05).b0 == 0) || (IO16(0x3ce38) == 0)))) {
    if ((BITS8(0x3c128).b6 == 0)) {
      uVar1 = IO16(0x5a);
      if ((uint)IO8(0x3ce20) + (uint)IO16(0x3f47c) <= (uint)uVar1) {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = check_byte_flag_condition(0);
    }
  }
  return uVar2;
}
