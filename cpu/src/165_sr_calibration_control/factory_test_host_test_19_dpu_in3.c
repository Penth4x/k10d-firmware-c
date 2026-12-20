/* @k10d factory_test_host_test_19_dpu_in3 @ 0x1047214a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data blocks of length
 *   6. The first call uses a static data pointer (DAT_105a9d0c) and a value of 0xff. The
 *   second call uses a different static data pointer (DAT_105a9d1c) and values stored on
 *   the stack (6, 0xff, 0). It also calls factory_test_host_wait_rdy_pulse with the
 *   first parameter and 0 in between the two writes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_test_19_dpu_in3(int param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9d0c/*ROM*/,6,0xff,'\0');
  factory_test_host_wait_rdy_pulse(param_1,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9d1c/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}
