/* @k10d allocate_and_init_object_1052ba8e @ 0x1052ba8e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte object on the heap, initializes its first field to zero, and
 *   constructs a sub-object at offset 4.
 * summary:
 *   The function either uses the provided pointer or allocates 12 bytes via heap_alloc. It
 *   sets the first 4 bytes to 0, calls cls_105a2be0_new on the second field, and then
 *   copies a value from osd_blitter_get_sensor into the first field. Finally, it calls
 *   forward_three_args_to_helper_10459d64 with arguments 1 and 0x1f on the second field.
 *   The role of the specific object being created is not determinable from the provided
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "osd_blitter.h"

uint32_t * allocate_and_init_object_1052ba8e(uint32_t *obj_buf)

{
  uint32_t sensor_ptr;

  if ((obj_buf != (uint32_t *)0x0) ||
     (obj_buf = (uint32_t *)heap_alloc((void *)0xc), obj_buf != (uint32_t *)0x0)) {
    obj_buf[0] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj_buf + 1)));
    sensor_ptr = osd_blitter_get_sensor();
    obj_buf[0] = ((uint32_t *)sensor_ptr)[1];
    rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj_buf + 1)), 1, 0x1f);
  }
  return obj_buf;
}
