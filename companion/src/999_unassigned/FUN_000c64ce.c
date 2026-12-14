/* @k10d FUN_000c64ce @ 0x000c64ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c64ce(void)

{
  undefined1 uVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = add_signed_offset_by_mode(IO8(0x3c564),0);
    IO8(0x3c480) = add_signed_offset_by_mode(IO8(0x3c565),0);
  }
  else {
    uVar1 = add_byte_offset_by_mode(IO8(0x3c564),0);
    IO8(0x3c480) = add_byte_offset_by_mode(IO8(0x3c565),0);
  }
  IO8(0x3c47d) = uVar1;
  IO8(0x3c47e) = uVar1;
  IO8(0x3c564) = uVar1;
  IO8(0x3c481) = IO8(0x3c480);
  IO8(0x3c565) = IO8(0x3c480);
  return;
}
