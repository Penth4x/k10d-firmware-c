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
  if (((IO8(0x3c127) & 0x20) == 0) && ((IO8(0x3c127) & 0x80) == 0)) {
    if ((((IO8(0x3c127) & 8) != 0) || ((IO8(0x3c126) & 2) != 0)) &&
       (((IO8(0x3f505) & 1) != 0 && ((IO8(0x3f505) & 2) != 0)))) {
      bVar1 = true;
    }
  }
  else if ((IO8(0x3f505) & 2) == 0) {
    if ((((IO8(0x3f505) & 1) != 0) && ((IO8(0x3c128) & 0x80) != 0)) && ((IO8(0x3c128) & 4) != 0)) {
      bVar1 = true;
    }
  }
  else if (((IO8(0x3c128) & 4) != 0) ||
          (((IO8(0x3c127) & 0x20) != 0 && ((IO8(0x3c128) & 0x80) == 0)))) {
    bVar1 = true;
  }
  if ((bVar1) && ((IO8(0x3c02f) & 1) == 0)) {
    if ((IO8(0x3c00f) & 0x40) == 0) {
      call_subroutine_with_arg_9();
      IO8(0x3c1ec) = IO8(0x3c1ec) | 2;
      update_state_flags_and_dispatch();
      IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfd;
    }
    if ((IO8(0x3c02f) & 1) == 0) {
      run_gated_polling_loop();
    }
  }
  return;
}
