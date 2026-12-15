/* @k10d FUN_000e035c @ 0x000e035c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e035c(void)

{
  bool bVar1;
  
  bVar1 = false;
  if (((BITS8(0x3c127).b5 == 0)) && ((BITS8(0x3c127).b7 == 0))) {
    if ((((BITS8(0x3c127).b3 != 0)) || ((BITS8(0x3c126).b1 != 0))) &&
       (((BITS8(0x3f505).b0 != 0) && ((BITS8(0x3f505).b1 != 0))))) {
      bVar1 = true;
    }
  }
  else if ((BITS8(0x3f505).b1 == 0)) {
    if ((((BITS8(0x3f505).b0 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c128).b2 != 0))) {
      bVar1 = true;
    }
  }
  else if (((BITS8(0x3c128).b2 != 0)) ||
          (((BITS8(0x3c127).b5 != 0) && ((BITS8(0x3c128).b7 == 0))))) {
    bVar1 = true;
  }
  if ((bVar1) && ((BITS8(0x3c02f).b0 == 0))) {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
      IO8(0x3c1ec) = IO8(0x3c1ec) | 2;
      update_state_flags_and_dispatch();
      IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfd;
    }
    if ((BITS8(0x3c02f).b0 == 0)) {
      run_gated_polling_loop();
    }
  }
  return;
}
