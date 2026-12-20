/* @k10d write_two_config_entries_10471fe2 @ 0x10471fe2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 3-byte configuration entries to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with the same first argument
 *   (param_1) and fixed parameters (4, 2), but different data pointers (&DAT_105a9c7c and
 *   &DAT_105a9c8c). It also calls wait_for_state_two_with_optional_delay with param_1 and 0
 *   in between. The second call to factory_test_host_draw_text uses values (6, 0xff, 0)
 *   that are also stored on the stack, suggesting these are specific configuration values
 *   being written. The exact nature of the configuration (e.g., camera settings,
 *   calibration data) is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void write_two_config_entries_10471fe2(int param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c7c/*ROM*/,6,0xff,'\0');
  wait_for_state_two_with_optional_delay(param_1,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9c8c/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}
