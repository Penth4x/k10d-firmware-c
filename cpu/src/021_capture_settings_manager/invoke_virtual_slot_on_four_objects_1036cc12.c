/* @k10d invoke_virtual_slot_on_four_objects_1036cc12 @ 0x1036cc12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 021_capture_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_on_four_objects_1036cc12(cls_10557d80 *obj)
{
  /* MI virtual dispatch: invoke vtable entry[9] on each of four sub-objects
   * at offsets 0x74, 0xe4, 0x170, 0x21c.  The this-pointer passed is
   * (obj + field_offset + adj) where adj is the signed 16-bit this-adjustment. */

  ((vtbl_entry *)(obj->field_0x74))[9].fn(
      (int)&obj->field_0x74 + (int)((vtbl_entry *)(obj->field_0x74))[9].adj);

  ((vtbl_entry *)(obj->field_0xe4))[9].fn(
      (int)&obj->field_0xe4 + (int)((vtbl_entry *)(obj->field_0xe4))[9].adj);

  ((vtbl_entry *)(obj->field_0x170))[9].fn(
      (int)&obj->field_0x170 + (int)((vtbl_entry *)(obj->field_0x170))[9].adj);

  /* NOTE: this call uses pointer arithmetic (&field + adj) rather than
   * (int)&field + adj, so the offset is scaled by sizeof(uint32_t). */
  ((vtbl_entry *)(*(int *)&obj->field_0x21c))[9].fn(
      (uint8_t *)&obj->field_0x21c + ((vtbl_entry *)(*(int *)&obj->field_0x21c))[9].adj);
}
