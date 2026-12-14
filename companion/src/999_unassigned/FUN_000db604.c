/* @k10d FUN_000db604 @ 0x000db604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000db604(void)

{
  byte bVar1;
  
  if ((IO8(0x3c000) & 0x40) == 0) {
    bVar1 = IO8(0x3f50a) << 4;
  }
  else {
    bVar1 = (IO8(0x3f50a) & 0xf) << 3;
  }
  if (((IO8(0x3ce62) & 2) == 0) || ((IO8(0x3f50c) & 0xf) == 0)) {
    if (IO8(0x3c199) < (IO8(0x3f50a) & 0xf0)) {
      if ((bVar1 <= IO8(0x3c199)) && (((IO8(0x3f50d) & 2) != 0 || ((IO8(0x3c198) & 1) == 0)))) {
        IO8(0x3c193) = IO8(0x3c193) | 0x10;
        IO8(0x3c02f) = IO8(0x3c02f) | 2;
      }
    }
    else {
      if ((IO8(0x3c198) & 1) == 0) {
        IO8(0x3c198) = IO8(0x3c198) | 0x10;
      }
      IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
      clear_flag_and_reset_state();
    }
  }
  else if ((byte)((IO8(0x3f50c) & 0xf) * '\x04') <= IO8(0x3c199)) {
    IO8(0x3ce62) = IO8(0x3ce62) & 0xfd | 4;
    if (((IO8(0x3f50c) & 0x40) != 0) && ((IO8(0x3c198) & 2) == 0)) {
      IO8(0x3c193) = IO8(0x3c193) | 0x10;
      IO8(0x3c02f) = IO8(0x3c02f) | 2;
    }
    clear_flag_and_reset_state();
  }
  return;
}
