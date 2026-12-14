/* @k10d FUN_000e3ba8 @ 0x000e3ba8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e3ba8(void)

{
  if ((IO8(0x3c3a7) == '\0') && ((IO8(0x3c396) & 1) == 0)) {
    if ((IO8(0x3c008) & 1) == 0) {
      IO8(0x3c021) = IO8(0x3c021) | 4;
    }
    toggle_state_bit_and_call_handler();
  }
  return;
}
