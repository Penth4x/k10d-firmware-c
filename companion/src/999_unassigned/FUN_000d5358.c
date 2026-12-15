/* @k10d FUN_000d5358 @ 0x000d5358
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t FUN_000d5358(void)

{
  undefined4 uVar1;
  
  uVar1 = 2;
  if (((((BITS8(0x3ce01).b5 == 0)) || ((BITS8(0x3f259).b0 != 0))) && ((BITS8(0x3ce06).b3 == 0))) &&
     ((((BITS8(0x3cb80).b2 != 0) && (initialize_state_flags_and_buffers(), (IO8(0x3cb80) & 0x40) == 0)) &&
      (((IO8(0x3cb80) & 0x80) == 0 && ((IO8(0x3cb80) & 2) != 0)))))) {
    uVar1 = FUN_000d539c();
  }
  return uVar1;
}
