/* @k10d append_to_bounded_array @ 0x10527f1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 284_event_display_buffer (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void append_to_bounded_array(void *container, int value)

{
  uint32_t *arr;

  arr = (uint32_t *)container;
  if ((int)arr[0x83] < 0x10 && value != 0) {
    arr[0x85 + arr[0x83]] = value;
    arr[0x83] = arr[0x83] + 1;
  }
  return;
}
