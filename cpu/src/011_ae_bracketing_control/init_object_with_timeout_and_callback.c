/* @k10d init_object_with_timeout_and_callback @ 0x10368512
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 011_ae_bracketing_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by zeroing fields, setting a timeout, and registering a callback.
 * summary:
 *   The function clears several fields in the object pointed to by param_1. It calls
 *   query_state_and_flag_range and dispatch_event_and_return_offset, and if successful,
 *   copies two 16-bit values from a result pointer. It then calls a virtual method (slot 2)
 *   on a sub-object at offset 0x46 with a timeout of 10000. On failure or specific
 *   conditions, it calls other initialization or cleanup routines and returns either the
 *   original object or a new pointer from read_array_element_bounded.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map2.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

cls_10557a18 * init_object_with_timeout_and_callback(cls_10557a18 *obj)

{
  int status;
  uint32_t singleton_id;
  cls_10557a18 *result;
  int event_offset;

  obj->field_0x14 = 0;
  obj->field_0x15 = 0;
  obj->field_0x114 = 0;
  status = query_state_and_flag_range(&obj->base_10557c88, (uint32_t *)0x0);
  if (status == 0) {
    event_offset = 0;
    status = dispatch_event_and_return_offset(&obj->base_10557c88, &event_offset, 0xffffffff);
    if ((status == 1) && (event_offset != 0)) {
      obj->field_0x16 = *(uint16_t *)(event_offset + 4);
      *(uint16_t *)&obj->field_0x18 = *(uint16_t *)(event_offset + 6);
      status = cluster_map2_alloc((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&obj->field_0x118), 0, 10000);
      if (status != 0) {
        cluster_map2_clear((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&obj->field_0x118));
        allocate_and_init_buffer_1036bd76(obj, 0, &obj->field_0x1c);
        status = check_and_get_value_if_ready(obj);
        if (status != 0) {
          call_helper_on_struct_field_1036c46c();
          call_helper_on_struct_field_1036c41a(obj, &obj->field_0x6c, 1);
          if (obj->field_0x15 == '\0') {
            return obj;
          }
          forward_param_to_global_offset(obj, _DAT_105bb5ac/*ROM*/);
          return obj;
        }
        (((vtbl_entry *)(obj->field_0x0))[10].fn)
                  ((int)&obj->field_0x0 + (int)((vtbl_entry *)(obj->field_0x0))[10].adj);
      }
    }
  }
  singleton_id = get_or_create_singleton_object_1036c796();
  result = (cls_10557a18 *)read_array_element_bounded((uint32_t *)singleton_id, 1);
  return result;
}
