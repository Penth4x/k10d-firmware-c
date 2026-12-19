/* @k10d zero_init_six_bytes @ 0x1047e5a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void zero_init_six_bytes(void *param_1)

{
  uint8_t *bytes;

  if ((param_1 != (void *)0x0) ||
     (param_1 = heap_alloc((void *)6), param_1 != (void *)0x0)) {
    bytes = (uint8_t *)param_1;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    bytes[4] = 0;
    bytes[5] = 0;
  }
  return;
}
