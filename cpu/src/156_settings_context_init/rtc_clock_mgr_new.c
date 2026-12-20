/* @k10d rtc_clock_mgr_new @ 0x1046d2ee
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a9000; returns param_1)
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a9000 (vtable 0x105a9000, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a9000; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * rtc_clock_mgr_new(cls_105a9000 *obj)

{
  if ((obj != NULL) ||
     (obj = (cls_105a9000 *)heap_alloc((void *)8), obj != NULL)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105a9000/*ROM*/;
    ((cls_1059e380 *)obj)->field1_0x4 = 0;
  }
  return (cls_1059e380 *)obj;
}
