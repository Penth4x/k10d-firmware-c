/* @k10d empty_virtual_slot5_104224d0 @ 0x104224d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 098_settings_manager (unit names are model-proposed)
 * purpose:
 *   Empty virtual method that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_1059d568, which derives from cls_1059e380. No callees are invoked and no memory is
 *   accessed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot5_104224d0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
