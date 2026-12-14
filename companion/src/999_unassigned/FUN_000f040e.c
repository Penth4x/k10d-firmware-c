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
  if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((IO8(0x3c395) & 0x20) == 0)) {
    if (((IO8(0x3c330) & 2) != 0) || ((IO8(0x3c330) & 4) != 0)) {
      if ((IO8(0x3c330) & 0x10) == 0) {
        IO8(0x3c330) = IO8(0x3c330) & 0xf9;
      }
      bVar1 = true;
    }
    call_subroutine_with_0x40();
    if (bVar1) {
      call_d5afc_with_0x79();
    }
    if ((IO8(0x3c02f) & 1) != 0) {
      if (IO8(0x3c060) == '\x02') {
        IO8(0x3c064) = 1;
      }
      else {
        IO8(0x3c065) = 1;
      }
      IO8(0x3c067) = IO8(0x3c067) | 2;
      IO8(0x3c072) = 0;
      IO8(0x3c073) = 0;
      IO8(0x3c074) = 0;
      FUN_000d5ff0();
    }
  }
  else {
    IO8(0x3c330) = IO8(0x3c330) & 200;
    IO8(0x3c038) = IO8(0x3c038) & 0xfb;
  }
  return;
}
