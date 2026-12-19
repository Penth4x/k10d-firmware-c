/* @k10d cls_105b4254_new @ 0x10492108
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b4254; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4254 (vtable 0x105b4254, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b4254; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_event_mgr.h"

uint32_t * cls_105b4254_new(uint32_t *obj)

{
  uint32_t singleton_handle;

  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x20), obj != (uint32_t *)0x0)) {
    cls_105b51ec_new((void *)obj);
    cls_1059e4e0_new(obj + 1);
    cls_1059e458_new((cls_1059e458 *)((obj + 2)));
    obj[0] = (uint32_t)&DAT_105b4254/*ROM*/;
    obj[1] = (uint32_t)&DAT_105b42b4/*ROM*/;
    obj[2] = (uint32_t)&DAT_105b42dc/*ROM*/;
    obj[3] = 0;
    obj[4] = 0;
    obj[5] = 0;
    obj[6] = 0;
    *(uint8_t *)(obj + 7) = 1;
    *(uint8_t *)((int)obj + 0x1d) = 0;
    singleton_handle = osd_event_mgr_get_instance();
    obj[3] = singleton_handle;
  }
  return obj;
}
