/* @k10d set_flag_at_offset_0xc4_1041da40 @ 0x1041da40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void set_flag_at_offset_0xc4_1041da40(cls_1059d1d8 *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0xc4), 0x1);
  return;
}
