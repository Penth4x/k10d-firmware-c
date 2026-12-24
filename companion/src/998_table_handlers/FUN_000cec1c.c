/* @k10d FUN_000cec1c @ 0x000cec1c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cec1c(void)
{
  if ((IO8(0x3c335) & 8) != 0) {
    IO16(0x3ce24) = IO16(0x3c402);
    sm_write_hw_ports_and_update_flags();
    IO8(0x3c335) = IO8(0x3c335) & 0xf7;
    FUN_000d61e4();
  }
  return;
}
