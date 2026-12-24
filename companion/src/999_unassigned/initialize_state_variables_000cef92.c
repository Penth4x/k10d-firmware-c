/* @k10d initialize_state_variables_000cef92 @ 0x000cef92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets several global state variables and calls four initialization routines.
 * summary:
 *   The function calls af_safox_read_3cf04, dispatch_param_to_callees, af_safox_write_3cf0a, and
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
  af_safox_read_3cf04();
  dispatch_param_to_callees(IO16(0x3f250));
  IO32(0x3cf00) = 0;
  af_safox_write_3cf0a();
  BITS8(0x3ce06).b0 = 1;
  IO16(0x48) = 0xffff;
  IO16(0x4e) = 0x813;
  IO16(0x3ce34) = IO16(0x3ce18);
  IO16(0x3ce1c) = IO16(0x5a);
  clear_flag_if_bit6_set();
  IO16(0x3cd60) = IO16(0x3c134);
  return;
}
