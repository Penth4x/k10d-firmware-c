/* @k10d alloc_and_zero_16_bytes_1047f12a @ 0x1047f12a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_and_zero_16_bytes_1047f12a(uint8_t *buf)

{
  if ((buf != (uint8_t *)0x0) ||
     (buf = (uint8_t *)heap_alloc((void *)0x10), buf != (uint8_t *)0x0)) {
    buf[0]  = 0;
    buf[1]  = 0;
    buf[2]  = 0;
    buf[3]  = 0;
    buf[4]  = 0;
    buf[5]  = 0;
    buf[6]  = 0;
    buf[7]  = 0;
    buf[8]  = 0;
    buf[9]  = 0;
    buf[10] = 0;
    buf[11] = 0;
    buf[12] = 0;
    buf[13] = 0;
    buf[14] = 0;
    buf[15] = 0;
  }
  return;
}
