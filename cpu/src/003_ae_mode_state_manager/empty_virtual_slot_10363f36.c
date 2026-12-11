/* @k10d empty_virtual_slot_10363f36 @ 0x10363f36
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body contains only a return statement. It is called as virtual method slot
 *   10 of class cls_105575b0, suggesting it serves as a no-op or unimplemented virtual
 *   method in the object's interface. No memory accesses, MMIO operations, or kernel calls
 *   are present.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_slot_10363f36(uint32_t obj)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)obj;
}
