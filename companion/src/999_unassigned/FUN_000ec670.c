/* @k10d FUN_000ec670 @ 0x000ec670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ec670(void)

{
  byte bVar1;
  
  FUN_000da752();
  call_e31d6_with_0x1b_and_low_nibble();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xfd;
  FUN_000d5642(4);
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xfe;
  return;
}
