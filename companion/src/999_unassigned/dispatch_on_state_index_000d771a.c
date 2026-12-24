/* @k10d dispatch_on_state_index_000d771a @ 0x000d771a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Switches on the value of DAT_0003c3f6 and calls one of eight handler functions.
 * summary:
 *   Reads the global DAT_0003c3f6 and branches on its value (0-7) to invoke a corresponding
 *   callee from me_set_f_b3 through me_write_5_5. No arguments are passed to the callees
 *   and no return value is used. The role of DAT_0003c3f6 and the specific behavior of each
 *   callee are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_on_state_index_000d771a(void)

{
  switch(IO8(0x3c3f6)) {
  case 0:
    me_set_f_b3();
    break;
  case 1:
    me_write_5_1();
    break;
  case 2:
    me_write_5_2();
    break;
  case 3:
    clear_bit_23_after_call();
    break;
  case 4:
    me_write_f_1();
    break;
  case 5:
    me_write_5_3();
    break;
  case 6:
    me_write_5_4();
    break;
  case 7:
    me_write_5_5();
  }
  return;
}
