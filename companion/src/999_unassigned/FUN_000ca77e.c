/* @k10d FUN_000ca77e @ 0x000ca77e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca77e(void)

{
  IO8(0x3c410) = IO8(0x3c410) & 0xfb;
  update_camera_state_flags();
  if ((((IO8(0x3c022) & 1) == 0) || (IO8(0x3c440) != '\x11')) || ((IO8(0x3c4de) & 1) != 0)) {
    IO8(0x3c410) = IO8(0x3c410) | 4;
  }
  return;
}
