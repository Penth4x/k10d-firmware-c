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
  
  if ((((BITS8(0x3c128).b6 != 0)) && ((BITS8(0x3ce06).b1 == 0))) &&
     (((BITS8(0x3ce00).b5 == 0) || ((BITS8(0x3cb80).b0 != 0))))) {
    check_and_update_byte_flag();
    iVar1 = call_with_low_two_bits();
    if (iVar1 == 0) {
      FUN_000cc4cc();
      BITS8(0x3ce01).b0 = 0;
      BITS8(0x3ce04).b7 = 1;
      process_state_flags_and_dispatch_000cc870();
    }
  }
  return;
}
