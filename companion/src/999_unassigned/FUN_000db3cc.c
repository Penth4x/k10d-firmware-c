/* @k10d FUN_000db3cc @ 0x000db3cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000db3cc(void)

{
  int iVar1;
  
  if ((IO8(0x3c198) & 4) == 0) {
    if ((((IO8(0x3c198) & 8) == 0) && ((IO8(0x3c214) & 1) == 0)) &&
       (((IO8(0x3ce62) & 2) == 0 || ((IO8(0x3f50c) & 0x80) != 0)))) {
      call_subroutine_with_arg_9();
      iVar1 = update_state_flags_and_dispatch();
      if (iVar1 == 1) {
        FUN_000db802();
        return;
      }
    }
    FUN_000ce05a();
    dispatch_state_transition_000db42a();
    if (((IO8(0x3c198) & 8) == 0) || ((IO8(0x3c198) & 4) != 0)) {
      set_flag_bit3_clear_counter();
      IO8(0x3ce62) = IO8(0x3ce62) & 0xfb;
    }
    else {
      FUN_000db604();
    }
  }
  else {
    clear_flag_and_reset_state();
  }
  return;
}
