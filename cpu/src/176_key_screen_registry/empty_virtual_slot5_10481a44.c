/* @k10d empty_virtual_slot5_10481a44 @ 0x10481a44
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Empty virtual method that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_105ab50c (object size 0x18, derives from cls_1059e380). No callees, no memory
 *   accesses, and no observable behavior are present in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot5_10481a44(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
