/* @k10d call_helper_on_struct_field_1043d81e @ 0x1043d81e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

void call_helper_on_struct_field_1043d81e(void *param_1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(*(uint32_t **)((int)param_1 + 0x128)));
  return;
}
