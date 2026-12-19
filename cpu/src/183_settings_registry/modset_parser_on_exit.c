/* @k10d modset_parser_on_exit @ 0x10487330
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 4 — on-exit handler)
 * unit: 183_settings_registry
 * purpose:
 *   Virtual method (slot 4) for class cls_105b2fd8 (MODSET.TXT Parser).
 *   Calls trigger_sr_cal_transfer and call_helper_with_second_field in sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void modset_parser_on_exit(int param_1)

{
  trigger_sr_cal_transfer_104867c0(param_1);
  call_helper_with_second_field_104867ae(param_1);
  return;
}
