/* @k10d FUN_000e3ba8 @ 0x000e3ba8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e3ba8(void)

{
  if ((IO8(0x3c3a7) == '\0') && ((BITS8(0x3c396).b0 == 0))) {
    if ((BITS8(0x3c008).b0 == 0)) {
      BITS8(0x3c021).b2 = 1;
    }
    toggle_state_bit_and_call_handler();
  }
  return;
}
