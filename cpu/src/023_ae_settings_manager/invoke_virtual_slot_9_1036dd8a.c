/* @k10d invoke_virtual_slot_9_1036dd8a @ 0x1036dd8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_9_1036dd8a(cls_10557ecc *obj)
{
  /* vtable entry 9: adj is 16-bit sign-extended, fn at +4 */
  int16_t adj = (int16_t)((vtbl_entry *)(obj->field_0x18))[9].adj;
  ((vtbl_entry *)(obj->field_0x18))[9].fn((int)&obj->field_0x18 + (int)adj);
}
