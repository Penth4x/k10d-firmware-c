/* @k10d FUN_000f02d2 @ 0x000f02d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f02d2(void)

{
  ushort uVar1;
  
  if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
     (uVar1 = IO16(0xd4), IO32(0x3c268) = (uint)uVar1 << 2, 999 < IO32(0x3c268))) {
    set_two_byte_state_pair_000ecd6c();
    initialize_state_block(IO32(0x3c268));
  }
  return;
}
