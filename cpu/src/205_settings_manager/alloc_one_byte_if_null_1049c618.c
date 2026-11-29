/* @k10d alloc_one_byte_if_null_1049c618 @ 0x1049c618
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_one_byte_if_null_1049c618(int buffer_ptr)

{
  if (buffer_ptr == 0) {
    heap_alloc((void *)1);
  }
  return;
}
