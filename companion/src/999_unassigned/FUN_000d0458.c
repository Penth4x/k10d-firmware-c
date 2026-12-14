/* @k10d FUN_000d0458 @ 0x000d0458
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000d0458(void)

{
  int iVar1;
  
  iVar1 = poll_event_and_dispatch_000cbe84(0x11,1);
  while( true ) {
    if (iVar1 != 0) {
      return 0;
    }
    if (IO8(0x3ce17) == '\0') break;
    iVar1 = poll_event_and_dispatch_000cbe84(0x11,1);
  }
  IO8(0x3ce08) = IO8(0x3ce08) & 0xfd;
  FUN_000d04ba(1);
  if ((IO8(0x3c18d) & 0x40) == 0) {
    IO8(0x3c180) = IO8(0x3c180) & 0xf7;
    IO8(0x3ce01) = IO8(0x3ce01) & 0x7f;
    IO8(0x3ce10) = 1;
    return 0;
  }
  IO8(0x3ce01) = IO8(0x3ce01) | 0x20;
  return 0x10;
}
