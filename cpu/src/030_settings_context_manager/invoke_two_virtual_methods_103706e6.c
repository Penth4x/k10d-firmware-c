/* @k10d invoke_two_virtual_methods_103706e6 @ 0x103706e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 030_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_two_virtual_methods_103706e6(cls_10557fec *obj)

{
  /* Virtual call on sub-object at offset 0x18: entry[12] (vtable offset 0x60) */
  ((vtbl_entry *)(obj->field_0x18))[12].fn(
      (int)&obj->field_0x18 + (int)((vtbl_entry *)(obj->field_0x18))[12].adj);

  /* Virtual call on sub-object at offset 0x40: entry[12] (vtable offset 0x60) */
  ((vtbl_entry *)(obj->field_0x40))[12].fn(
      (int)&obj->field_0x40 + (int)((vtbl_entry *)(obj->field_0x40))[12].adj);
}
