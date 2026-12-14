/* @k10d initialize_state_variables_000cef92 @ 0x000cef92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets several global state variables and calls four initialization routines.
 * summary:
 *   The function calls FUN_000d0720, dispatch_param_to_callees, FUN_000d084e, and
 *   clear_flag_if_bit6_set. It sets _DAT_0003cf00 to 0, sets bit 0 of DAT_0003ce06, and
 *   writes 0xff and 0x13 to DAT_00000048 and DAT_0000004e respectively. It also copies
 *   values between several _DAT_ globals.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_state_variables_000cef92(void)

{
  FUN_000d0720();
  dispatch_param_to_callees(_DAT_0003f250);
  _DAT_0003cf00 = 0;
  FUN_000d084e();
  DAT_0003ce06 = DAT_0003ce06 | 1;
  IO16(0x48) = 0xffff;
  IO16(0x4e) = 0x813;
  _DAT_0003ce34 = _DAT_0003ce18;
  _DAT_0003ce1c = IO16(0x5a);
  clear_flag_if_bit6_set();
  _DAT_0003cd60 = _DAT_0003c134;
  return;
}
