/* @k10d FUN_000c9bb8 @ 0x000c9bb8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9bb8(void)
{
  byte bVar1;
  
  if (IO8(0x3c284) != 0xff) {
    IO8(0x3c442) = IO8(0x3c284);
    IO8(0x3c412) = IO8(0x3c412) | 2;
  }
  if (IO8(0x3c285) == 0xff) {
    if (IO8(0x3c47f) == '\0') {
      IO8(0x3c47f) = '|';
      IO8(0x3c41a) = IO8(0x3c41a) | 4;
    }
  }
  else {
    IO8(0x3c47f) = IO8(0x3c285);
    IO8(0x3c41a) = IO8(0x3c41a) | 4;
  }
  if (IO8(0x3c286) == 0xff) {
    if (IO8(0x3c482) == '\0') {
      IO8(0x3c482) = 't';
      IO8(0x3c41a) = IO8(0x3c41a) | 8;
    }
  }
  else {
    IO8(0x3c482) = IO8(0x3c286);
    IO8(0x3c490) = IO8(0x3c287);
    IO8(0x3c41a) = IO8(0x3c41a) | 8;
  }
  if (IO8(0x3c288) != 0xff) {
    IO8(0x3c48c) = IO8(0x3c288);
    IO8(0x3c418) = IO8(0x3c418) | 0x40;
  }
  if (IO8(0x3c289) != 0xff) {
    IO8(0x3c489) = IO8(0x3c289);
    IO8(0x3c418) = IO8(0x3c418) | 0x20;
  }
  if (IO8(0x3c28a) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c28a);
    IO8(0x3c417) = IO8(0x3c417) | 0x20;
  }
  IO8(0x3c454) = IO8(0x3c28b);
  bVar1 = IO8(0x3c417) | 0x40;
  if (IO8(0x3c28c) != 0xff) {
    IO8(0x3c458) = IO8(0x3c28c);
    bVar1 = IO8(0x3c417) | 0xc0;
  }
  IO8(0x3c417) = bVar1;
  update_camera_state_flags();
  return;
}
