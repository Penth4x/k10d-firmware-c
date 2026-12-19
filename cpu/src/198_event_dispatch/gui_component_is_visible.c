/* @k10d gui_component_is_visible @ 0x10493d8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t gui_component_is_visible(int param_1)

{
  return *(uint8_t *)(param_1 + 8);
}
