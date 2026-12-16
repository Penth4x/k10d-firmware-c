/* @k10d forward_three_args_to_helper_10459edc @ 0x10459edc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Forwards its three arguments to settings_init with a zero inserted as the second
 *   parameter.
 * summary:
 *   A thin one-call wrapper that passes param_1, a literal 0, param_2, and param_3 to
 *   settings_init and returns. It is referenced as virtual method slot 2 by several classes
 *   and by two verified constructors, but the callee's role is unknown, so no subsystem can
 *   be inferred.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void forward_three_args_to_helper_10459edc(uint32_t *sem_id_out, uint32_t sem_type, uint32_t sem_init_val)

{
  settings_init((int *)sem_id_out, 0, sem_type, sem_init_val);
  return;
}
