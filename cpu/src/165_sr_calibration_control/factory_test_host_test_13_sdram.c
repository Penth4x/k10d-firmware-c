/* @k10d factory_test_host_test_13_sdram @ 0x10471f08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration records to a device via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data. The first call
 *   uses a static data pointer and fixed parameters. The second call constructs a 3-byte
 *   payload on the stack (values 6, 0xff, 0) and passes it to the same helper. It also
 *   queries a state via factory_test_host_run_sdram_selftest and passes a boolean result to
 *   factory_test_host_wait_rdy_pulse.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_test_13_sdram(int param_1)

{
  int iVar1;
  uint8_t *puVar2;
  uint16_t *puVar2_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar2 = (uint8_t *)auStackY_20;
  
  puVar2_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c34/*ROM*/,6,0xff,'\0');
  iVar1 = factory_test_host_run_sdram_selftest(param_1);
  factory_test_host_wait_rdy_pulse(param_1,iVar1 == 7);
  puVar2_h[1] = 6;
  puVar2_h[3] = 0xff;
  puVar2[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c40/*ROM*/,puVar2_h[1],puVar2_h[3],
               puVar2[0xb]);
  return;
}
