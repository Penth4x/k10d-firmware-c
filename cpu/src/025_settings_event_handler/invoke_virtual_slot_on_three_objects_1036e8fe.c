/* @k10d invoke_virtual_slot_on_three_objects_1036e8fe @ 0x1036e8fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 025_settings_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_on_three_objects_1036e8fe(cls_10557f3c *obj)

{
  /* Slot 1: vtable at obj+0x30, entry[9] (offset 0x48: 16-bit adj + 32-bit fn) */
  (((vtbl_entry *)(obj->field_0x30))[9].fn)
      ((int)&obj->field_0x30 + (int)((vtbl_entry *)(obj->field_0x30))[9].adj);

  /* Slot 2: vtable at obj+0x58, entry[9] */
  (((vtbl_entry *)(*(int *)&obj->field_0x58))[9].fn)
      ((uint8_t *)&obj->field_0x58 + ((vtbl_entry *)(*(int *)&obj->field_0x58))[9].adj);

  /* Slot 3: vtable at obj+0x80, entry[9] */
  (((vtbl_entry *)(*(int *)&obj->field_0x80))[9].fn)
      ((uint8_t *)&obj->field_0x80 + ((vtbl_entry *)(*(int *)&obj->field_0x80))[9].adj);

  return;
}
