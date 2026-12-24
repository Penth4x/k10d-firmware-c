/* @k10d dispatch_state_machine_000e8df4 @ 0x000e8df4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Routes execution to one of five handlers based on the value of global state variable
 *   _DAT_0003c21e.
 * summary:
 *   Checks the integer value of _DAT_0003c21e and calls a specific handler function for
 *   values 4 through 7. For value 8, it updates _DAT_0003c21e by calling
 *   check_and_run_two_routines with _DAT_0003c21a and 8 as arguments. The function acts as
 *   a simple switch statement dispatcher for a state machine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_state_machine_000e8df4(void)

{
  if (IO16(0x3c21e) == 4) {
    me_write_f_1();
  }
  else if (IO16(0x3c21e) == 5) {
    me_write_5_3();
  }
  else if (IO16(0x3c21e) == 6) {
    me_write_5_4();
  }
  else if (IO16(0x3c21e) == 7) {
    me_write_5_5();
  }
  else if (IO16(0x3c21e) == 8) {
    IO16(0x3c21e) = check_and_run_two_routines(IO16(0x3c21a),8);
  }
  return;
}
