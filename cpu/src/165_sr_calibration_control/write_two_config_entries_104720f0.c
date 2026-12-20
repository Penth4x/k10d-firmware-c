/* @k10d write_two_config_entries_104720f0 @ 0x104720f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Writes two 4-byte configuration records to a target object via a helper function.
 * summary:
 *   The function calls factory_test_host_draw_text twice with different data pointers
 *   (DAT_105a9ce8 and DAT_105a9cf8) and identical parameters (4, 2). It also calls
 *   wait_for_state_two_with_optional_delay with a zero argument between the two writes. The
 *   second write uses values stored on the stack (6, 0xff, 0) which match the constants
 *   used in the first call's data pointer context, suggesting a structured initialization
 *   or update of two related fields.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void write_two_config_entries_104720f0(int param_1)

{
  uint8_t *puVar1;
  uint16_t *puVar1_h;
  uint32_t auStackY_20[3];   /* grown: written through an alias up to +12 */
  
  puVar1 = (uint8_t *)auStackY_20;
  
  puVar1_h = (uint16_t *)auStackY_20;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9ce8/*ROM*/,6,0xff,'\0');
  wait_for_state_two_with_optional_delay(param_1,0);
  puVar1_h[1] = 6;
  puVar1_h[3] = 0xff;
  puVar1[0xb] = 0;
  factory_test_host_draw_text((FactoryTestHost *)(uintptr_t)(param_1),4,2,&DAT_105a9cf8/*ROM*/,puVar1_h[1],puVar1_h[3],
               puVar1[0xb]);
  return;
}
