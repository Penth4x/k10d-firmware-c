/* @k10d eeprom_svc_check_body_integrity @ 0x1046da54
 * name: verified (ROM-verified: Check body EEPROM/settings flash integrity)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Checks body EEPROM/settings flash integrity via *(uint32_t*)(self+0x14).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

bool eeprom_svc_check_body_integrity(int param_1)

{
  return verify_settings_flash_integrity(svc_obj_get_integrity_flag(param_1)) != 0;
}
