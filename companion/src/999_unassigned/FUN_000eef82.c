/* @k10d FUN_000eef82 @ 0x000eef82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000eef82(void)

{
  byte bVar1;
  
  configure_timer_channels();
  if ((IO8(0x3c037) & 1) != 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 | 0x10;
  }
  if ((IO8(0x3c037) & 2) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 1;
  }
  if ((IO8(0x3c037) & 4) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 2;
  }
  if ((IO8(0x3c037) & 8) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 8;
  }
  if ((IO8(0x3c037) & 0x10) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x10;
  }
  if ((IO8(0x3c037) & 0x20) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x40;
  }
  if ((IO8(0x3c037) & 0x40) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 | 0x80;
  }
  busy_wait_on_mode_flag(0x1ea);
  if ((IO8(0x3c037) & 1) != 0) {
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xef;
  }
  if ((IO8(0x3c037) & 2) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfe;
  }
  if ((IO8(0x3c037) & 4) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xfd;
  }
  if ((IO8(0x3c037) & 8) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xf7;
  }
  if ((IO8(0x3c037) & 0x10) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xef;
  }
  if ((IO8(0x3c037) & 0x20) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
  }
  if ((IO8(0x3c037) & 0x40) != 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x7f;
  }
  busy_wait_on_mode_flag(0x104);
  return;
}
