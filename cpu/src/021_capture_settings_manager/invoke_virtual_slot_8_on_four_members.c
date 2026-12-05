/* @k10d invoke_virtual_slot_8_on_four_members @ 0x1036cf38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 021_capture_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_8_on_four_members(cls_10557d80 *self)

{
  /* Each sub-object field holds a vtable pointer; dispatch slot 8 (offset 0x40)
   * with a 16-bit signed this-adjustment and a zero second argument. */

  ((vtbl_entry *)(self->field_0x74))[8].fn(
      (int)&self->field_0x74 + (int)((vtbl_entry *)(self->field_0x74))[8].adj, 0);

  ((vtbl_entry *)(self->field_0xe4))[8].fn(
      (int)&self->field_0xe4 + (int)((vtbl_entry *)(self->field_0xe4))[8].adj, 0);

  ((vtbl_entry *)(self->field_0x170))[8].fn(
      (int)&self->field_0x170 + (int)((vtbl_entry *)(self->field_0x170))[8].adj, 0);

  /* B-9: original uses raw byte addition (addn r0,r4); the pointer form
   * &self->field_0x21c + adj would scale adj by 4.  Kept as-is for fidelity. */
  ((vtbl_entry *)(*(int *)&self->field_0x21c))[8].fn(
      (uint8_t *)&self->field_0x21c + ((vtbl_entry *)(*(int *)&self->field_0x21c))[8].adj, 0);

  return;
}
