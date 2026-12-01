/* @k10d read_array_element_bounded @ 0x1036c7c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t read_array_element_bounded(uint32_t *array_base,int index)

{
  uint32_t element;

  if (index < 0x10) {          /* 0x10: table holds 16 entries */
    element = array_base[index];
  }
  else {
    element = 0;
  }
  return element;
}
