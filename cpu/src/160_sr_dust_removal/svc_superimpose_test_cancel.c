/* @k10d svc_superimpose_test_cancel @ 0x10470040
 * Service diagnostics: cancel SUPERIMPOSE ALL ON test (sets +0x13 = 1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_superimpose_test_cancel(int param_1)

{
  *(volatile uint8_t *)(param_1 + 0x13) = 1;
}
