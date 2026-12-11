/* @k10d empty_virtual_slot_51_104dd9c6 @ 0x104dd9c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   An empty virtual method that returns immediately with no side effects.
 * summary:
 *   The function contains only a return statement and performs no operations. It is called
 *   as virtual method slot 51 of class cls_105ba1b8. No callees or memory accesses are
 *   present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot_51_104dd9c6(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
