/* @k10d FUN_000ce4da @ 0x000ce4da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ce4da(void)

{
  byte bVar1;
  
  if (((IO8(0x3c21f) ^ 0xff) & 1) == 0) {
    BITS8(0x3ce02).b2 = 0;
  }
  else {
    BITS8(0x3ce02).b2 = 1;
  }
  if (IO16(0x3ce40) == 0xff) {
    sm_clear_bit1_of_dat_0003ce01();
  }
  else {
    BITS8(0x3ce06).b3 = 1;
    sm_reset_two_word_state();
  }
  if ((BITS8(0x3c128).b6 == 0)) {
    if ((IO8(0x3ce01) & 7) != 0) {
      bVar1 = IO8(0x1);
      while (((bVar1 & 1) != 0 && ((IO8(0x3ce01) & 7) != 0))) {
        bVar1 = IO8(0x1);
      }
    }
  }
  else {
    do {
      check_and_update_byte_flag();
      check_status_and_return_code();
      if ((IO8(0x3ce01) & 7) == 0) break;
      bVar1 = IO8(0x1);
    } while ((bVar1 & 1) != 0);
  }
  if (-1 < IO16(0x3ce40)) {
    reset_state_flags_and_call_initializers_000cd9de();
  }
  return;
}
