/* @k10d toggle_bit0_in_object_field @ 0x1044ae1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

void toggle_bit0_in_object_field(uint32_t *param_1,int param_2)

{
  byte bVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)param_1);
  DAT_00000300 = 0;
  if (param_2 == 0) {
    bVar1 = *(byte *)(param_1[2] + 0x28) & 0xfe;
  }
  else {
    bVar1 = *(byte *)(param_1[2] + 0x28) | 1;
  }
  DAT_00000300 = 0;
  *(byte *)(param_1[2] + 0x28) = bVar1;
  rtos_mutex_unlock((RtosMutex *)(void *)param_1);
  return;
}
