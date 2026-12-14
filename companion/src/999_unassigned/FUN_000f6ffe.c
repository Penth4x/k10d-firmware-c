/* @k10d FUN_000f6ffe @ 0x000f6ffe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f6ffe(void)

{
  int iVar1;
  
  if ((((IO8(0x3c128) & 0x40) != 0) && ((IO8(0x3ce06) & 2) == 0)) &&
     (((IO8(0x3ce00) & 0x20) == 0 || ((IO8(0x3cb80) & 1) != 0)))) {
    check_and_update_byte_flag();
    iVar1 = call_with_low_two_bits();
    if (iVar1 == 0) {
      FUN_000cc4cc();
      IO8(0x3ce01) = IO8(0x3ce01) & 0xfe;
      IO8(0x3ce04) = IO8(0x3ce04) | 0x80;
      process_state_flags_and_dispatch_000cc870();
    }
  }
  return;
}
