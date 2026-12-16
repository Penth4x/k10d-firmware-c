/* @k10d copy_1096_bytes_to_sram @ 0x100f0066
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_1096_bytes_to_sram(void)
{
  int i;
  uint8_t *dst = (uint8_t *)0x80000000;
  const uint8_t *src = (const uint8_t *)0x100f03c0/*ROM*/;

  for (i = 0x447; i >= 0; i--) {
    dst[i] = src[i];
  }
}
