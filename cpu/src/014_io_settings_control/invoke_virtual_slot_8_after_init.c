/* @k10d invoke_virtual_slot_8_after_init @ 0x1036a6c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 014_io_settings_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_8_after_init(cls_10557b38 *obj)

{
  vtbl_entry *vtbl;

  toggle_flag_at_offset_0x2ac((uint32_t)obj);
  vtbl = (vtbl_entry *)obj->field_0x0;
  vtbl[8].fn((int)vtbl[8].adj + (int)obj);
  return;
}
