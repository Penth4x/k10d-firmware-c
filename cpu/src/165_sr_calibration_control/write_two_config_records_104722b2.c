/* @k10d write_two_config_records_104722b2 @ 0x104722b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 6-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice to write data blocks. The
 *   first call uses a static data pointer (DAT_105a9d9c) and hardcoded values (length 6,
 *   value 0xff, terminator 0). The second call uses a different static data pointer
 *   (DAT_105a9dac) and values stored in a local stack buffer (length 6, value 0xff,
 *   terminator 0). It also calls wait_for_state_two_with_optional_delay with the target
 *   object and 0 between the writes. The specific subsystem is not identifiable from the
 *   provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void write_two_config_records_104722b2(int param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9d9c/*ROM*/,6,0xff,'\0');
  wait_for_state_two_with_optional_delay(param_1,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9dac/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}
