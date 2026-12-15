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
    BITS8(0x3c412).b1 = 1;
  }
  if (IO8(0x3c285) == 0xff) {
    if (IO8(0x3c47f) == '\0') {
      IO8(0x3c47f) = '|';
      BITS8(0x3c41a).b2 = 1;
    }
  }
  else {
    IO8(0x3c47f) = IO8(0x3c285);
    BITS8(0x3c41a).b2 = 1;
  }
  if (IO8(0x3c286) == 0xff) {
    if (IO8(0x3c482) == '\0') {
      IO8(0x3c482) = 't';
      BITS8(0x3c41a).b3 = 1;
    }
  }
  else {
    IO8(0x3c482) = IO8(0x3c286);
    IO8(0x3c490) = IO8(0x3c287);
    BITS8(0x3c41a).b3 = 1;
  }
  if (IO8(0x3c288) != 0xff) {
    IO8(0x3c48c) = IO8(0x3c288);
    BITS8(0x3c418).b6 = 1;
  }
  if (IO8(0x3c289) != 0xff) {
    IO8(0x3c489) = IO8(0x3c289);
    BITS8(0x3c418).b5 = 1;
  }
  if (IO8(0x3c28a) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c28a);
    BITS8(0x3c417).b5 = 1;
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
