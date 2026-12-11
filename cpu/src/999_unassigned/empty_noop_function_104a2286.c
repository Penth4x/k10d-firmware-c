/* @k10d empty_noop_function_104a2286 @ 0x104a2286
 * name: model (proposed by the local model from the decompile, confidence 1.00)
 * purpose:
 *   Returns immediately without performing any operation.
 * summary:
 *   The function contains only a return statement and no executable logic. It has no
 *   callees and does not access any memory or registers. It serves as a placeholder or
 *   stub.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_noop_function_104a2286(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
