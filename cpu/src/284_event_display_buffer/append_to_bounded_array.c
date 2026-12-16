/* @k10d append_to_bounded_array @ 0x10527f1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void append_to_bounded_array(uint32_t *container, int value)

{
  if ((int)container[0x83] < 0x10 && value != 0) {
    container[0x85 + container[0x83]] = value;
    container[0x83] = container[0x83] + 1;
  }
  return;
}
