/* @k10d FUN_000e33b0 @ 0x000e33b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* stock 0xe33b0: strobe port 0x0 bit 6 low, wait (the NOP run at 0xe33c4), high again -- atomic bit
   instructions in stock (bandh/borh), so BITS8 here */
void FUN_000e33b0(void)
{
  BITS8(0x0).b6 = 0;
  empty_stub_000e33c4();
  BITS8(0x0).b6 = 1;
}
