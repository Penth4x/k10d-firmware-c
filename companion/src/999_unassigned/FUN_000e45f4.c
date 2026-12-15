/* @k10d FUN_000e45f4 @ 0x000e45f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e45f4(void)

{
  BITS8(0x3c07f).b7 = 0;
  if (((((BITS8(0x3c00b).b6 == 0)) && ((BITS8(0x3c02f).b0 == 0))) && ((BITS8(0x3c066).b6 == 0)))
     && ((((update_status_flags_000e62f4(), (IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) == 0)) &&
          ((IO8(0x3c066) & 0x20) == 0)) ||
         ((((IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) != 0)) &&
          (((BITS8(0x3c000).b3 != 0) && ((IO8(0x3c030) & 1) == 0)))))))) {
    BITS8(0x3c067).b4 = 0;
    update_status_flag_bits_000e7ade();
    if (((BITS8(0x3f3e1).b7 == 0)) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      IO8(0x3c07f) = IO8(0x3c07f) | 0x80;
      conditional_call_sequence();
      if ((BITS8(0x3c020).b4 != 0)) {
        IO8(0x48c) = 0;
      }
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  return;
}
