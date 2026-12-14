/* @k10d FUN_000f0626 @ 0x000f0626
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0626(void)
{
  byte bVar1;
  
  if ((IO8(0x3c020) & 1) == 0) {
    if ((IO8(0x3c020) & 4) == 0) {
      if ((IO8(0x3c020) & 8) == 0) {
        if ((IO8(0x3c020) & 0x10) == 0) {
          if ((IO8(0x3c020) & 0x20) == 0) {
            if ((IO8(0x3c020) & 0x40) == 0) {
              if ((IO8(0x3c020) & 0x80) != 0) {
                IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 6;
              }
            }
            else {
              IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 5;
            }
          }
          else {
            IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 4;
          }
        }
        else {
          IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 3;
        }
      }
      else {
        IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 2;
      }
    }
    else {
      IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 1;
    }
  }
  else {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0;
  }
  if ((IO8(0x3c447) == '\x02') && ((IO8(0x3c023) & 1) != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xd;
  }
  if ((IO8(0x3c021) & 0x10) != 0) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xe;
  }
  if ((IO8(0x3c1eb) & 0x20) != 0) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 7;
  }
  if ((IO8(0x3c02b) & 0x10) != 0) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 8;
  }
  if ((IO8(0x3c193) & 0x80) == 0) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xef;
  }
  else {
    IO8(0x3c06c) = IO8(0x3c06c) | 0x10;
  }
  if ((IO8(0x3ce00) & 0x40) == 0) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xdf;
  }
  else {
    IO8(0x3c06c) = IO8(0x3c06c) | 0x20;
  }
  IO8(0x3c06c) = IO8(0x3c06c) & 0xbf;
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) != 0) {
    IO8(0x3c06c) = IO8(0x3c06c) | 0x40;
  }
  IO8(0x3c06c) = IO8(0x3c06c) & 0x7f;
  if ((IO8(0x3c022) & 1) != 0) {
    IO8(0x3c06c) = IO8(0x3c06c) | 0x80;
  }
  IO8(0x3c06d) = IO8(0x3c06d) & 0xfe;
  if ((IO8(0x3c000) & 8) == 0) {
    IO8(0x3c06d) = IO8(0x3c06d) | 1;
  }
  if ((IO8(0x3c02f) & 1) == 0) {
    IO8(0x3c06d) = IO8(0x3c06d) & 0xfd;
  }
  else {
    IO8(0x3c06d) = IO8(0x3c06d) | 2;
  }
  IO8(0x3c06d) = IO8(0x3c06d) & 0xfb;
  if (((IO8(0x3c07e) & 0x40) != 0) || ((IO8(0x3c07f) & 0x10) != 0)) {
    IO8(0x3c06d) = IO8(0x3c06d) | 4;
  }
  if ((IO8(0x3c05d) & 0x10) == 0) {
    IO8(0x3c06d) = IO8(0x3c06d) & 0xf7;
  }
  else {
    IO8(0x3c06d) = IO8(0x3c06d) | 8;
  }
  if ((IO8(0x3c038) & 0x20) == 0) {
    IO8(0x3c06d) = IO8(0x3c06d) & 0xef;
  }
  else {
    IO8(0x3c06d) = IO8(0x3c06d) | 0x10;
  }
  if ((IO8(0x3f55e) & 0x10) == 0) {
    IO8(0x3c06d) = IO8(0x3c06d) & 0xdf;
  }
  else {
    IO8(0x3c06d) = IO8(0x3c06d) | 0x20;
  }
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf7;
  if ((IO8(0x3c330) & 2) != 0) {
    IO8(0x3c06e) = IO8(0x3c06e) | 8;
  }
  if ((IO8(0x3c022) & 0x10) == 0) {
    IO8(0x3c06e) = IO8(0x3c06e) & 0xef;
  }
  else {
    IO8(0x3c06e) = IO8(0x3c06e) | 0x10;
  }
  if ((IO8(0x3c021) & 2) == 0) {
    IO8(0x3c06e) = IO8(0x3c06e) & 0xdf;
  }
  else {
    IO8(0x3c06e) = IO8(0x3c06e) | 0x20;
  }
  IO8(0x3c06e) = IO8(0x3c06e) & 0x7f;
  if ((IO8(0x3c330) & 0x10) != 0) {
    IO8(0x3c06e) = IO8(0x3c06e) | 0x80;
  }
  IO8(0x3c2ca) = IO8(0x3c06c);
  IO8(0x3c2cb) = IO8(0x3c06d);
  IO8(0x3c2cc) = IO8(0x3c06e);
  IO8(0x3c2cd) = IO8(0x3c395);
  return;
}
