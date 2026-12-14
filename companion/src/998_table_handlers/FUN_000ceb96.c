/* @k10d FUN_000ceb96 @ 0x000ceb96
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ceb96(void)
{
  if ((IO8(0x3c335) & 4) != 0) {
    IO16(0x3ce40) = 0;
    initialize_state_and_call_routines();
    IO16(0x3cc6a) = IO16(0x3c400);
    update_sign_flag_and_dispatch();
    IO8(0x3ce09) = IO8(0x3ce09) & 0xbf;
    IO16(0x3c404) = IO16(0x3ce40);
    IO8(0x3c2ca) = IO8(0x3c122);
    if ((IO8(0x3c122) == '\0') && (IO16(0x3ce40) < 0)) {
      IO8(0x3c2ca) = -1;
    }
    if (((IO8(0x3c128) & 0x40) == 0) && (((IO8(0x3ce04) & 0x80) != 0 || ((IO8(0x3ce04) & 8) != 0))))
    {
      IO8(0x3c2ca) = -1;
    }
    IO8(0x3c335) = IO8(0x3c335) & 0xfb;
    call_subroutine_with_arg_0x92();
  }
  return;
}
