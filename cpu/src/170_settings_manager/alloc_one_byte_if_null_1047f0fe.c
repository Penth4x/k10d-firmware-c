/* @k10d alloc_one_byte_if_null_1047f0fe @ 0x1047f0fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_one_byte_if_null_1047f0fe(int ptr)

{
  if (ptr == 0) {
    heap_alloc((void *)1);
  }
  return;
}
