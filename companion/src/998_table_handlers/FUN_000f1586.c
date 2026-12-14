/* @k10d FUN_000f1586 @ 0x000f1586
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1586(void)
{
  if (IO8(0x3c284) == '\0') {
    IO8(0x3f388) = IO8(0x3c285);
    IO8(0x3f38a) = IO8(0x3c286);
    IO8(0x3f38c) = IO8(0x3c287);
  }
  if (IO8(0x3c284) == '\x01') {
    IO8(0x3f389) = IO8(0x3c285);
    IO8(0x3f38b) = IO8(0x3c286);
    IO8(0x3f38d) = IO8(0x3c287);
  }
  return;
}
