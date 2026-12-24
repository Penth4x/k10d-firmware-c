/* @k10d FUN_000f002a @ 0x000f002a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

bool FUN_000f002a(void)

{
  byte bVar1;
  undefined1 uVar2;
  bool bVar3;
  
  uVar2 = IO8(0x3c007);
  write_masked_field_and_call_two_routines(6,1);
  cc_call_d5678_with_0x14();
  write_nibble_to_ram_region(0);
  write_masked_field_and_call_two_routines(6,uVar2);
  bVar1 = IO8(0x1);
  bVar3 = (bVar1 & 4) != 0;
  if (((BITS8(0x3c391).b2 == 0)) && ((BITS8(0x3c000).b3 == 0))) {
    bVar3 = true;
  }
  if ((BITS8(0x3c32c).b1 != 0)) {
    bVar3 = true;
  }
  return bVar3;
}
