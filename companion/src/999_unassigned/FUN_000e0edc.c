/* @k10d FUN_000e0edc @ 0x000e0edc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e0edc(void)

{
  initialize_unknown_state_flags();
  call_subroutine_with_0x1e();
  fill_buffer_with_repeated_byte((volatile void *)&DAT_0003c140,8);
  return;
}
