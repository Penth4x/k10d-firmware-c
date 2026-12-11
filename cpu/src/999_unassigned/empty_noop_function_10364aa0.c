/* @k10d empty_noop_function_10364aa0 @ 0x10364aa0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately without performing any operation.
 * summary:
 *   The function contains only a return statement and executes no logic, memory access, or
 *   calls. It serves as a placeholder or stub in the firmware.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_noop_function_10364aa0(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
