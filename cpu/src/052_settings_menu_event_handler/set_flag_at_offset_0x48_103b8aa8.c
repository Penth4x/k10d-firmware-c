/* @k10d set_flag_at_offset_0x48_103b8aa8 @ 0x103b8aa8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 052_settings_menu_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void set_flag_at_offset_0x48_103b8aa8(cls_10594c54 *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x48), 0x1);
  return;
}
