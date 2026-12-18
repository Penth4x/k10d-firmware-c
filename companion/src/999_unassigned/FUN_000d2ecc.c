/* @k10d FUN_000d2ecc @ 0x000d2ecc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d2ecc(void)

{
  IO8(0x3cd63) = IO8(0x3c108);
  IO8(0x3cd62) = 0x12;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0fe);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == '\b') {
    if (IO8(0x3c109) == '8') {
      IO8(0x3c12b) = '\x03';
    }
    else if (IO8(0x3c109) == '(') {
      IO8(0x3c12b) = '\x04';
    }
  }
  return;
}
