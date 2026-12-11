/* @k10d empty_virtual_slot_51_104dd96a @ 0x104dd96a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 247_menu_string_builder (unit names are model-proposed)
 * purpose:
 *   An empty virtual method slot that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is called as virtual method
 *   slot 51 of class cls_105ba1b8. No registers are modified, no memory is accessed, and no
 *   callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot_51_104dd96a(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
