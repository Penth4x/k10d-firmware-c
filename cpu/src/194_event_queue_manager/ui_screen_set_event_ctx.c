/* @k10d ui_screen_set_event_ctx @ 0x10491ef6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ui_screen_set_event_ctx(void *obj, void *value)

{
  *(void **)((char *)obj + 0x10) = value;
  return;
}
