/* @k10d svc_lens_comm_check_cancel @ 0x1046fe2a
 * Service diagnostics: cancel LENS COMUNICATION CHECK (sets +0x11 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_lens_comm_check_cancel(int param_1)

{
  *(volatile uint8_t *)(param_1 + 0x11) = 1;
}
