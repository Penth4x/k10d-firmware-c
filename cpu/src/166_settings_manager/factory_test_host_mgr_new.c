/* @k10d factory_test_host_mgr_new @ 0x10473266
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa2f4; returns param_1)
 * unit: 166_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa2f4 (vtable 0x105aa2f4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa2f4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * factory_test_host_mgr_new(cls_105aa2f4 *obj)

{
  if ((obj != (cls_105aa2f4 *)0x0) ||
     (obj = (cls_105aa2f4 *)heap_alloc((void *)8), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380 *base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0 = (uint32_t)&DAT_105aa2f4/*ROM*/;
    base->field1_0x4 = 0;
  }
  return (cls_1059e380 *)obj;
}
