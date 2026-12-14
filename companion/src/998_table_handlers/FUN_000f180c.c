/* @k10d FUN_000f180c @ 0x000f180c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f180c(void)
{
  IO8(0x3c8aa) = IO8(0x3c284);
  IO8(0x3c8ab) = IO8(0x3c285);
  IO16(0x3f544) = IO16(0x3c286);
  IO16(0x3f546) = IO16(0x3c286);
  IO16(0x3f364) = IO16(0x3c288);
  IO16(0x3f366) = IO16(0x3c28a);
  return;
}
