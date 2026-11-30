/* @k10d loop_call_helper_with_offset @ 0x100f0c20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper once, then loops param_2 times calling another helper with an
 *   incrementing offset.
 * summary:
 *   First calls validate_index_against_limit with all four parameters. If that returns -1,
 *   returns 0xffffffff. Otherwise, if param_2 is non-zero, enters a loop that calls
 *   check_and_apply_param_if_idle with param_1, 1, and param_3. Each iteration increments
 *   param_3 by 0x200 and param_1 by 1. Returns 0 on success, 0xffffffff if any helper call
 *   fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t loop_call_helper_with_offset(uint start_index, uint count, int base_offset, uint *out_ptr)

{
  int ret;
  uint32_t result;
  uint iter;

  ret = validate_index_against_limit(start_index, count, base_offset, out_ptr);
  if (ret == -1) {
    result = 0xffffffff;
  }
  else {
    iter = 0;
    if (count != 0) {
      do {
        ret = check_and_apply_param_if_idle(start_index, 1, base_offset);
        if (ret == -1) {
          return 0xffffffff;
        }
        base_offset += 0x200;
        iter++;
        start_index++;
      } while (iter < count);
    }
    result = 0;
  }
  return result;
}
