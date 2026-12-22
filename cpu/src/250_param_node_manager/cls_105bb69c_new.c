/* @k10d cls_105bb69c_new @ 0x104df68a
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105bb69c; returns param_1)
 * unit: 250_param_node_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105bb69c (vtable 0x105bb69c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105bb69c; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "core_descriptor_ops.h"

/* WARNING: Instruction at (ram,0x104df6a4) overlaps instruction at (ram,0x104df6a2)
    */

uint32_t * cls_105bb69c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    cls_1059e87c_new(param_1,2,3);
    *param_1 = 0x105bb69c/*ROM*/;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return param_1;
}
