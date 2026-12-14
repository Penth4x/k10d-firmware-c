/* @k10d FUN_000c9cc4 @ 0x000c9cc4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9cc4(void)
{
  IO8(0x3c030) = IO8(0x3c284);
  IO8(0x3c080) = IO8(0x3c285);
  IO8(0x3c000) = IO8(0x3c286);
  IO8(0x3c035) = IO8(0x3c287);
  IO8(0x3c036) = IO8(0x3c288);
  IO8(0x3c037) = IO8(0x3c289);
  IO8(0x3c043) = IO8(0x3c28b);
  IO8(0x3c044) = IO8(0x3c28c);
  IO8(0x3c41a) = IO8(0x3c41a) | 1;
  update_camera_state_flags();
  return;
}
