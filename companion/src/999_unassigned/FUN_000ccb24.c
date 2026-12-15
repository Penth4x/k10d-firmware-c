/* @k10d FUN_000ccb24 @ 0x000ccb24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ccb24(void)

{
  if ((((IO8(0x3f2c4) != '\0') && (IO16(0x3cc6a) != 0)) && ((BITS8(0x3ce01).b0 == 0))) &&
     ((((IO8(0x3ce02) & 3) != 0 || ((BITS8(0x3ce04).b3 != 0))) && ((BITS8(0x3ce01).b3 != 0))))) {
    BITS8(0x3ce03).b6 = 1;
    compute_index_with_offset();
    process_state_transition_000ccbc6(IO16(0x3ce2c));
    IO8(0x3ce03) = IO8(0x3ce03) & 0xbf;
  }
  return;
}
