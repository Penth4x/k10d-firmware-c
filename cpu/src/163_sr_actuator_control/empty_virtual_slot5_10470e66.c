/* @k10d empty_virtual_slot5_10470e66 @ 0x10470e66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   No-op virtual method (slot 5) of cls_105a97bc that returns immediately.
 * summary:
 *   The function body contains only a return statement with no instructions, memory
 *   accesses, or callees. It is virtual slot 5 of class cls_105a97bc (vtable 0x105a97bc),
 *   which derives from cls_1059e380. Without additional context on the class hierarchy or
 *   callers, the specific camera subsystem role cannot be determined from this empty stub
 *   alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot5_10470e66(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
