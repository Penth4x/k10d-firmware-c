/* @k10d fat_formatter_reset_geometry @ 0x1047e898
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_formatter_reset_geometry(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0xc) = 0;
  *(uint16_t *)((int)param_1 + 0x10) = 0;
  *(uint16_t *)((int)param_1 + 0x12) = 0;
  *(uint32_t *)((int)param_1 + 0x14) = 0;
  *(uint32_t *)((int)param_1 + 0x18) = 0;
  *(uint8_t *)((int)param_1 + 0x1c) = 0;
  *(uint8_t *)((int)param_1 + 0x1d) = 0;
  *(uint16_t *)((int)param_1 + 0x1e) = 0;
  *(uint8_t *)((int)param_1 + 0x20) = 0;
  *(uint16_t *)((int)param_1 + 0x22) = 0;
  *(uint32_t *)((int)param_1 + 0x24) = 0;
  *(uint16_t *)((int)param_1 + 0x28) = 0;
  *(uint32_t *)((int)param_1 + 0x2c) = 0;
  return;
}
