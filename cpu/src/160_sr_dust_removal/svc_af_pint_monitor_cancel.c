/* @k10d svc_af_pint_monitor_cancel @ 0x1046ffc2
 * Service diagnostics: cancel AF PINT OFFSET monitor (sets +0x12 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_af_pint_monitor_cancel(int param_1)

{
  svc_obj_set_af_pint_cancel(param_1, 1);
}
