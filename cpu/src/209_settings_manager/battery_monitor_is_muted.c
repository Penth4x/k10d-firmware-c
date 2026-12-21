/* @k10d read_byte_at_offset_0x18_104aa6f0 @ 0x104aa6f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 209_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t battery_monitor_is_muted(int param_1)

{
  return *(uint8_t *)(param_1 + 0x18);
}
