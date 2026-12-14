/* @k10d FUN_000ea526 @ 0x000ea526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ea526(void)

{
  bool bVar1;
  
  bVar1 = false;
  write_nibble_to_ram_region(0x13);
  if ((IO8(0x3c1f4) & 1) == 0) {
    if ((IO8(0x3c003) & 0x40) == 0) {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
      IO16(0x3c1f8) = 500;
    }
  }
  else if ((IO8(0x3c003) & 0x40) != 0) {
    if (IO8(0x3c1f5) == '\0') {
      IO8(0x3c1f4) = IO8(0x3c1f4) + 1;
    }
    else {
      IO8(0x3c1f5) = IO8(0x3c1f5) + -1;
      bVar1 = true;
    }
  }
  if (!bVar1) {
    IO8(0x3c1f5) = '\x04';
  }
  return;
}
