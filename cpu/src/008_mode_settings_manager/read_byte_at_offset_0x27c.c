/* @k10d read_byte_at_offset_0x27c @ 0x103674be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t read_byte_at_offset_0x27c(cls_105577f8 *mode_obj)

{
  /* byte at offset 0x27c: 0x20c into the 0x70..0x280 pad region */
  return mode_obj->_pad_0x70[0x20c];
}
