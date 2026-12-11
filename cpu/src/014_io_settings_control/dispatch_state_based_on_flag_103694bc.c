/* @k10d dispatch_state_based_on_flag_103694bc @ 0x103694bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 014_io_settings_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_state_based_on_flag_103694bc(cls_10557b38 *obj)

{
  uint32_t singleton;
  int array_val;
  int status;
  int state;

  singleton = get_or_create_singleton_object_1036c796();
  array_val = read_array_element_bounded((uint32_t *)singleton, 2);
  status = ((uint32_t (*)())FUN_1036e97c)();
  state = obj->field_0x2ac;
  if (state == 0) {
    if (status == 3) {
      store_value_and_dispatch_callback((cls_10557f3c *)array_val, 0);
    }
  }
  else if (state == 1) {
    store_value_and_dispatch_callback((cls_10557f3c *)array_val, 3);
  }
  return;
}
