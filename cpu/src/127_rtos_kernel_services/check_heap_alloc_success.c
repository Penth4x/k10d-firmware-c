/* @k10d check_heap_alloc_success @ 0x10459400
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Validates that a heap allocation request is positive and returns true if the underlying
 *   allocator succeeds.
 * summary:
 *   Checks that both the pointer to the size and the size itself are positive. If valid, it
 *   calls store_value_in_kernel_table_slot with the size (cast to short) and returns true
 *   if the callee returns 0. Given the module context (rtos_wrappers_and_heap), this is
 *   likely a wrapper around a heap allocation or memory check routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

bool check_heap_alloc_success(int *count_ptr, int timeout)

{
  int result;

  result = -3; /* 0xfd sign-extended: initial failure code when validation fails */
  if ((0 < *count_ptr) && (0 < timeout)) {
    /* sign-extend the 16-bit count to int before passing to the kernel trap */
    result = __trap_store_value_in_kernel_table_slot((int)(short)*count_ptr, timeout);
  }
  return result == 0;
}
