/* @k10d cls_10557c88_new @ 0x1036b304
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x10557c88; returns param_1)
 * unit: 018_settings_block_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_10557c88 (vtable 0x10557c88, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x10557c88; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
uint32_t * cls_10557c88_new(cls_10557c88 *_self_p1)

{
  uint32_t *obj = (uint32_t *)(void *)_self_p1;
  if ((obj != 0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x14), obj != 0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(obj));
    *obj = (uint32_t)&DAT_10557c88/*ROM*/;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    ((uint8_t *)obj)[16] = 1;
  }
  return obj;
}
