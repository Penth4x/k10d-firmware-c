/* @k10d ptr_vec_push_back @ 0x1045cb1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Passes a struct pointer and its second field to a helper, returning the helper's
 *   result.
 * summary:
 *   This is a thin wrapper that extracts param_1[1] and calls ptr_vec_insert
 *   with param_1, that extracted value, and param_2. It returns the callee's return value
 *   unchanged. No other side effects are visible in this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ptr_vec_push_back(int *entry, void *aux_ptr)
{
  /* entry[1] (offset +4) is forwarded by value as the helper's 2nd arg. */
  return ptr_vec_insert(entry, (uint32_t *)entry[1], aux_ptr);
}
