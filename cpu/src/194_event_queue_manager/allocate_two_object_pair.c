/* @k10d allocate_two_object_pair @ 0x104917a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * allocate_two_object_pair(uint32_t *pair_buf)

{
  cls_105b4160 *obj_105b4160;
  cls_105b4130 *obj_105b4130;

  if ((pair_buf != (uint32_t *)0x0) ||
     (pair_buf = (uint32_t *)heap_alloc((void *)8), pair_buf != (uint32_t *)0x0)) {
    *pair_buf = 0;
    pair_buf[1] = 0;
    obj_105b4160 = (cls_105b4160 *)heap_alloc((void *)0x1c);
    if (obj_105b4160 == (cls_105b4160 *)0x0) {
      *pair_buf = 0;
    }
    else {
      cls_105b4160_new(obj_105b4160);
      *pair_buf = (uint32_t)(uintptr_t)obj_105b4160;
    }
    obj_105b4130 = (cls_105b4130 *)heap_alloc((void *)0x1c);
    if (obj_105b4130 == (cls_105b4130 *)0x0) {
      obj_105b4130 = (cls_105b4130 *)0x0;
    }
    else {
      cls_105b4130_new(obj_105b4130);
    }
    pair_buf[1] = (uint32_t)(uintptr_t)obj_105b4130;
  }
  return pair_buf;
}
