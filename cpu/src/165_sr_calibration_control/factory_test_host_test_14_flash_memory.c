/* @k10d factory_test_host_test_14_flash_memory @ 0x10471f74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Sends two 6-byte configuration blocks to a peripheral via a shared write helper.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first three
 *   arguments (param_1, 4, 2) but different data pointers and trailing parameters. The
 *   first call uses a static data pointer and fixed values 6, 0xff, and 0. The second call
 *   constructs a small local struct on the stack with values 6, 0xff, and 0, and passes
 *   those to the same helper. It also calls service_ctrl_mgr_get_instance and
 *   check_flag_at_offset_0x14 to retrieve a value that is passed to
 *   factory_test_host_wait_rdy_pulse, which likely performs a related state update or
 *   transmission.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl_mgr.h"
#include "factory_test_host.h"
#include "service_ctrl.h"

void factory_test_host_test_14_flash_memory(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint8_t *puVar3;
  uint16_t *puVar3_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar3 = (uint8_t *)auStackY_20;
  
  puVar3_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c54/*ROM*/,6,0xff,'\0');
  iVar1 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  uVar2 = eeprom_svc_check_body_integrity((ServiceCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)));
  factory_test_host_wait_rdy_pulse(param_1,uVar2);
  puVar3_h[1] = 6;
  puVar3_h[3] = 0xff;
  puVar3[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c68/*ROM*/,puVar3_h[1],puVar3_h[3],
               puVar3[0xb]);
  return;
}
