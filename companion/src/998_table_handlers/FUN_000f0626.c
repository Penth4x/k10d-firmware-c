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
  
  if ((BITS8(0x3c020).b0 == 0)) {
    if ((BITS8(0x3c020).b2 == 0)) {
      if ((BITS8(0x3c020).b3 == 0)) {
        if ((BITS8(0x3c020).b4 == 0)) {
          if ((BITS8(0x3c020).b5 == 0)) {
            if ((BITS8(0x3c020).b6 == 0)) {
              if ((BITS8(0x3c020).b7 != 0)) {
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
  if ((IO8(0x3c447) == '\x02') && ((BITS8(0x3c023).b0 != 0))) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xd;
  }
  if ((BITS8(0x3c021).b4 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 0xe;
  }
  if ((BITS8(0x3c1eb).b5 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 7;
  }
  if ((BITS8(0x3c02b).b4 != 0)) {
    IO8(0x3c06c) = IO8(0x3c06c) & 0xf0 | 8;
  }
  if ((BITS8(0x3c193).b7 == 0)) {
    BITS8(0x3c06c).b4 = 0;
  }
  else {
    BITS8(0x3c06c).b4 = 1;
  }
  if ((BITS8(0x3ce00).b6 == 0)) {
    BITS8(0x3c06c).b5 = 0;
  }
  else {
    BITS8(0x3c06c).b5 = 1;
  }
  BITS8(0x3c06c).b6 = 0;
  bVar1 = IO8(0xb);
  if ((bVar1 & 4) != 0) {
    BITS8(0x3c06c).b6 = 1;
  }
  BITS8(0x3c06c).b7 = 0;
  if ((BITS8(0x3c022).b0 != 0)) {
    BITS8(0x3c06c).b7 = 1;
  }
  BITS8(0x3c06d).b0 = 0;
  if ((BITS8(0x3c000).b3 == 0)) {
    BITS8(0x3c06d).b0 = 1;
  }
  if ((BITS8(0x3c02f).b0 == 0)) {
    BITS8(0x3c06d).b1 = 0;
  }
  else {
    BITS8(0x3c06d).b1 = 1;
  }
  BITS8(0x3c06d).b2 = 0;
  if (((BITS8(0x3c07e).b6 != 0)) || ((BITS8(0x3c07f).b4 != 0))) {
    BITS8(0x3c06d).b2 = 1;
  }
  if ((BITS8(0x3c05d).b4 == 0)) {
    BITS8(0x3c06d).b3 = 0;
  }
  else {
    BITS8(0x3c06d).b3 = 1;
  }
  if ((BITS8(0x3c038).b5 == 0)) {
    BITS8(0x3c06d).b4 = 0;
  }
  else {
    BITS8(0x3c06d).b4 = 1;
  }
  if ((BITS8(0x3f55e).b4 == 0)) {
    BITS8(0x3c06d).b5 = 0;
  }
  else {
    BITS8(0x3c06d).b5 = 1;
  }
  BITS8(0x3c06e).b3 = 0;
  if ((BITS8(0x3c330).b1 != 0)) {
    BITS8(0x3c06e).b3 = 1;
  }
  if ((BITS8(0x3c022).b4 == 0)) {
    BITS8(0x3c06e).b4 = 0;
  }
  else {
    BITS8(0x3c06e).b4 = 1;
  }
  if ((BITS8(0x3c021).b1 == 0)) {
    BITS8(0x3c06e).b5 = 0;
  }
  else {
    BITS8(0x3c06e).b5 = 1;
  }
  BITS8(0x3c06e).b7 = 0;
  if ((BITS8(0x3c330).b4 != 0)) {
    BITS8(0x3c06e).b7 = 1;
  }
  IO8(0x3c2ca) = IO8(0x3c06c);
  IO8(0x3c2cb) = IO8(0x3c06d);
  IO8(0x3c2cc) = IO8(0x3c06e);
  IO8(0x3c2cd) = IO8(0x3c395);
  return;
}
