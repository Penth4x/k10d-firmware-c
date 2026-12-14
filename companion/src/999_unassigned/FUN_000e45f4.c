/* @k10d FUN_000e45f4 @ 0x000e45f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e45f4(void)

{
  IO8(0x3c07f) = IO8(0x3c07f) & 0x7f;
  if (((((IO8(0x3c00b) & 0x40) == 0) && ((IO8(0x3c02f) & 1) == 0)) && ((IO8(0x3c066) & 0x40) == 0))
     && ((((update_status_flags_000e62f4(), (IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) == 0)) &&
          ((IO8(0x3c066) & 0x20) == 0)) ||
         ((((IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) != 0)) &&
          (((IO8(0x3c000) & 8) != 0 && ((IO8(0x3c030) & 1) == 0)))))))) {
    IO8(0x3c067) = IO8(0x3c067) & 0xef;
    update_status_flag_bits_000e7ade();
    if (((IO8(0x3f3e1) & 0x80) == 0) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      IO8(0x3c07f) = IO8(0x3c07f) | 0x80;
      conditional_call_sequence();
      if ((IO8(0x3c020) & 0x10) != 0) {
        IO8(0x48c) = 0;
      }
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  return;
}
