/* @k10d rom_info_get_device_type @ 0x1045934e
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_device_type(); fidelity via asmdiff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rom_info_get_device_type()
{
  return 0x1000008f;
}
