/* @k10d FUN_000f6e4c @ 0x000f6e4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint FUN_000f6e4c(void)

{
  if (((BITS8(0x3c128).b6 != 0)) && ((BITS8(0x3ce01).b0 != 0))) {
    poll_keypad_with_retry(0x80,0x12);
  }
  return (IO8(0x3c128) & 0x7f) >> 6;
}
