/* @k10d factory_test_host_poll_rdy_edge @ 0x10471b58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Polls a state function and a condition function, calling a delay and a dispatch helper
 *   based on specific state/condition combinations.
 * summary:
 *   The function calls factory_test_host_get_rdy_state to get a state value. If the state is 0 and
 *   factory_test_host_read_rdy_pin returns non-zero, it calls
 *   factory_test_host_led_on with 1000, re-checks
 *   factory_test_host_read_rdy_pin, and if still non-zero, calls
 *   factory_test_host_set_rdy_state with 1. It then repeats a similar check for state 1, where
 *   if factory_test_host_read_rdy_pin returns 0, it calls
 *   factory_test_host_led_on with 1000, re-checks, and if still 0,
 *   calls factory_test_host_set_rdy_state with 2. The specific camera subsystem is not
 *   identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_poll_rdy_edge(int param_1)

{
  int iVar1;
  
  iVar1 = factory_test_host_get_rdy_state(param_1);
  if ((iVar1 == 0) && (iVar1 = factory_test_host_read_rdy_pin(param_1), iVar1 != 0)) {
    factory_test_host_led_on((FactoryTestHost *)(uintptr_t)(param_1),1000);
    iVar1 = factory_test_host_read_rdy_pin(param_1);
    if (iVar1 != 0) {
      factory_test_host_set_rdy_state(param_1,1);
    }
  }
  iVar1 = factory_test_host_get_rdy_state(param_1);
  if ((iVar1 == 1) && (iVar1 = factory_test_host_read_rdy_pin(param_1), iVar1 == 0)) {
    factory_test_host_led_on((FactoryTestHost *)(uintptr_t)(param_1),1000);
    iVar1 = factory_test_host_read_rdy_pin(param_1);
    if (iVar1 == 0) {
      factory_test_host_set_rdy_state(param_1,2);
    }
  }
  return;
}
