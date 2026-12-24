/* @k10d FUN_000f040e @ 0x000f040e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f040e(void)

{
  bool bVar1;
  
  bVar1 = false;
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    if (((BITS8(0x3c330).b1 != 0)) || ((BITS8(0x3c330).b2 != 0))) {
      if ((BITS8(0x3c330).b4 == 0)) {
        IO8(0x3c330) = IO8(0x3c330) & 0xf9;
      }
      bVar1 = true;
    }
    cc_call_subroutine_with_0x40();
    if (bVar1) {
      cc_call_d5afc_with_0x79();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      if (IO8(0x3c060) == '\x02') {
        IO8(0x3c064) = 1;
      }
      else {
        IO8(0x3c065) = 1;
      }
      BITS8(0x3c067).b1 = 1;
      IO8(0x3c072) = 0;
      IO8(0x3c073) = 0;
      IO8(0x3c074) = 0;
      cc_toggle_bit_and_dispatch_c();
    }
  }
  else {
    IO8(0x3c330) = IO8(0x3c330) & 200;
    BITS8(0x3c038).b2 = 0;
  }
  return;
}
