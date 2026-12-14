/* @k10d FUN_000ce05a @ 0x000ce05a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ce05a(void)

{
  byte bVar1;
  
  if ((((IO8(0x3f2d9) & 0x40) != 0) && ((IO8(0x3ce00) & 0xe0) != 0)) &&
     (bVar1 = IO8(0xed), (bVar1 & 0x20) == 0)) {
    process_state_transition_flags();
    update_status_flags_and_dispatch_000cd4ac();
    if ((IO8(0x3ce07) & 0x80) != 0) {
      reset_state_flags_and_call_initializers_000cd9de();
    }
  }
  return;
}
