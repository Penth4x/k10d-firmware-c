/* @k10d empty_virtual_slot5_104a7a66 @ 0x104a7a66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   An empty virtual method (slot 5) that performs no operation and returns immediately.
 * summary:
 *   The function body consists solely of a return statement, indicating it is a no-op
 *   virtual method. It is slot 5 of class cls_105b6980, which derives from cls_1059e380. No
 *   side effects, memory accesses, or calls are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot5_104a7a66(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
