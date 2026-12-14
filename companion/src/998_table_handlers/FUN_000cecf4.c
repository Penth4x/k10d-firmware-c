/* @k10d FUN_000cecf4 @ 0x000cecf4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cecf4(void)
{
  if ((IO8(0x3c335) & 0x80) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fe);
    initialize_state_and_call_routines();
    IO8(0x3c335) = IO8(0x3c335) & 0x7f;
    call_single_argument_function_000d620c();
  }
  return;
}
