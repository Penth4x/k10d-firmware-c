/* @k10d FUN_000e06f6 @ 0x000e06f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint FUN_000e06f6(void)

{
  byte bVar1;
  
  if (((IO8(0x3c126) & 0x20) != 0) && ((IO8(0x3c143) & 0x40) != 0)) {
    if ((IO8(0x3c02f) & 1) == 0) {
      poll_byte_until_change();
      bVar1 = IO8(0x8);
      if ((bVar1 & 2) == 0) {
        if ((IO8(0x3f3f2) & 2) == 0) {
          dispatch_on_state_flags_000e223e();
        }
      }
      else {
        bVar1 = IO8(0x8);
        if ((bVar1 & 4) != 0) {
          clear_flag_bit1_in_global();
        }
      }
    }
    else {
      clear_flag_bit1_in_global();
    }
  }
  bVar1 = IO8(0x8);
  return (bVar1 & 3) >> 1;
}
