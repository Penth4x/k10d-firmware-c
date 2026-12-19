/* @k10d svc_af_pint_monitor_cancel @ 0x1046ffc2
 * Service diagnostics: cancel AF PINT OFFSET monitor (sets +0x12 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_af_pint_monitor_cancel(int param_1)

{
  *(volatile uint8_t *)(param_1 + 0x12) = 1;
}
