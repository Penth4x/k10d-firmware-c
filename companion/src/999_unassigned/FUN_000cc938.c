/* @k10d FUN_000cc938 @ 0x000cc938
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000cc938(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    IO8(0xd7) = 0x17;
    IO16(0xee) = 0x31;
    if (((BITS8(0x3ce05).b0 != 0)) && (IO16(0x3ce24) = IO16(0x3ce30), (BITS8(0x3ce05).b4 != 0))) {
      IO16(0x3ce24) = IO16(0x3ce30) >> 2;
    }
    if ((BITS8(0x3ce01).b2 == 0)) {
      IO16(0x3ce2a) = extract_shifted_nibble();
    }
    update_byte_flags_and_counters(0);
    BITS8(0xd0).b5 = 0;
    bVar1 = IO8(0xd1);
    IO8(0xd1) = bVar1 | 0x20;
    BITS8(0x3ce03).b2 = 1;
  }
  return;
}
