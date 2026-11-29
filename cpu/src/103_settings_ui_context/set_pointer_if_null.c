/* @k10d set_pointer_if_null @ 0x10426ff0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 103_settings_ui_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool set_pointer_if_null(void *obj, void *value)

{
  void **field_0x38 = (void **)((int)obj + 0x38);
  bool was_null;

  was_null = *field_0x38 == 0;
  if (was_null) {
    *field_0x38 = value;
  }
  return was_null;
}
