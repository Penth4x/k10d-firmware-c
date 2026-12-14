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
  call_d5678_with_0x14();
  write_nibble_to_ram_region(0);
  write_masked_field_and_call_two_routines(6,uVar2);
  bVar1 = IO8(0x1);
  bVar3 = (bVar1 & 4) != 0;
  if (((IO8(0x3c391) & 4) == 0) && ((IO8(0x3c000) & 8) == 0)) {
    bVar3 = true;
  }
  if ((IO8(0x3c32c) & 2) != 0) {
    bVar3 = true;
  }
  return bVar3;
}
