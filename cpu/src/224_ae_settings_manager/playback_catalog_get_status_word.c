/* @k10d playback_catalog_get_status_word @ 0x104bcebc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t playback_catalog_get_status_word(int param_1)

{
  return *(uint32_t *)(param_1 + 0x2c);
}
