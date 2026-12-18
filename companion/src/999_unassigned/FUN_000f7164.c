/* @k10d FUN_000f7164 @ 0x000f7164
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f7164(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    if ((BITS8(0x3ce01).b0 != 0)) {
      process_status_update(1);
    }
    if ((BITS8(0x3ce01).b0 == 0)) {
      FUN_000f7078();
    }
    else {
      poll_input_and_fill_buffer(0x82,0x15,(volatile void *)&DAT_0003c13c,2);
    }
    IO16(0x3ce1c) = IO16(0x3c13c);
  }
  return;
}
