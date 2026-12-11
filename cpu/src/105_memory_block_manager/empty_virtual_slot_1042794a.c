/* @k10d empty_virtual_slot_1042794a @ 0x1042794a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 105_memory_block_manager (unit names are model-proposed)
 * purpose:
 *   An empty virtual method that immediately returns.
 * summary:
 *   The function body consists solely of a return statement. It is shared by 26 vtable
 *   slots, consistent with a default or inherited no-op implementation in a C++ class
 *   hierarchy. No side effects, memory accesses, or calls are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot_1042794a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
