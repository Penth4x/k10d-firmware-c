/* @k10d factory_test_host_test_33_sric_in2 @ 0x10472660
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two configuration records to a target object via a helper function.
 * summary:
 *   Calls factory_test_host_draw_text twice with different data pointers (DAT_105a9f04
 *   and DAT_105a9f14) and parameters. Calls factory_test_host_wait_rdy_pulse in
 *   between. The second call uses values stored on the stack (6, 0xff, 0).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_test_33_sric_in2(int param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,(void *)&DAT_105a9f04/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(param_1,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,(void *)&DAT_105a9f14/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}
