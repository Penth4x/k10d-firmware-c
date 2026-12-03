/* @k10d decrement_counter_and_raise_irq @ 0x1000d234
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void decrement_counter_and_raise_irq(void)

{
  int caller_r14;
  
  if (*(short *)(caller_r14 + 0x2c) != 0) {
    *(short *)(caller_r14 + 0x2c) = *(short *)(caller_r14 + 0x2c) + -1;
    bRam6a003aa6 = bRam6a003aa6 | 0x80;
  }
  _DAT_6a003aa4 = 0x8000;
  reschedule_raise_dicr();
  return;
}
