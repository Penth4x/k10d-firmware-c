/* @k10d ui_screen_mgr_new @ 0x10492a74
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b42fc; returns param_1)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b42fc (vtable 0x105b42fc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b42fc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_1059e380 * ui_screen_mgr_new(cls_105b42fc *obj)

{
  if ((obj != (cls_105b42fc *)0x0) ||
     (obj = (cls_105b42fc *)heap_alloc((void *)4), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105b42fc/*ROM*/;
  }
  return (cls_1059e380 *)obj;
}
