/* @k10d factory_test_host_wait_rdy_pulse @ 0x10471bba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_wait_rdy_pulse(int param_1,int param_2)

{
  int iVar1;
  
  factory_test_host_set_rdy_state(param_1,0);
  factory_test_host_led_off((FactoryTestHost *)(uintptr_t)(param_1),5);
  factory_test_host_set_ack_pin(param_1);
  iVar1 = factory_test_host_get_rdy_state(param_1);
  while (iVar1 != 2) {
    factory_test_host_poll_rdy_edge(param_1);
    if (param_2 != 0) {
      factory_test_host_set_result_pin(param_1);
      factory_test_host_led_on((FactoryTestHost *)(uintptr_t)(param_1),500);
      factory_test_host_clear_result_pin(param_1);
      factory_test_host_led_on((FactoryTestHost *)(uintptr_t)(param_1),500);
    }
    iVar1 = factory_test_host_get_rdy_state(param_1);
  }
  return;
}
