/* @k10d konami_s0_new @ 0x1048957c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b3850; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3850 (vtable 0x105b3850, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b3850; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b3830 * konami_s0_new(cls_105b3850 *param_1)

{
  if ((param_1 != (cls_105b3850 *)0x0) ||
     (param_1 = (cls_105b3850 *)heap_alloc((void *)4), param_1 != (cls_105b3850 *)0x0)) {
    konami_state_new((cls_105b3830 *)param_1);
    ((cls_105b3830 *)param_1)->field_0x0 = (uint32_t)&DAT_105b3850/*ROM*/;
  }
  return (cls_105b3830 *)param_1;
}
