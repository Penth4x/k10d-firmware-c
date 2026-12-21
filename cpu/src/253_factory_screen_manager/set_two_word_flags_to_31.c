/* @k10d set_two_word_flags_to_31 @ 0x104e722a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"

uint32_t set_two_word_flags_to_31(cls_105c1344 *param_1)

{
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x2c, 1, 0x1f);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x34, 1, 0x1f);
  return 1;
}
