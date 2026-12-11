/* @k10d empty_kernel_stub_10011a1e @ 0x10011a1e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return instruction. It performs no memory
 *   access, no MMIO writes, and calls no other functions. Located within the rtos_kernel
 *   module, it likely serves as a placeholder or no-op entry point in the kernel service
 *   table.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_kernel_stub_10011a1e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
