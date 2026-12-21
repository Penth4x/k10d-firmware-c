/* @k10d set_flag_on_two_event_ids_1050aa30 @ 0x1050aa30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t set_flag_on_two_event_ids_1050aa30(cls_105d5470 *param_1,int param_2)

{
  if (param_2 == 0x300001) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x1);
  }
  if (param_2 == 0x300002) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x28), 0x2);
  }
  return 0;
}
