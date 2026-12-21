/* @k10d store_value_and_set_flag_1041b06c @ 0x1041b06c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void store_value_and_set_flag_1041b06c(cls_1059d1d8 *param_1,uint32_t param_2)

{
  param_1->field_0x50 = param_2;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x7c), 0x40);
  return;
}
