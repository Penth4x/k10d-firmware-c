/* @k10d factory_test_host_init_jig_pins @ 0x1047176c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 165_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of seven helper functions, passing param_1 to most of them.
 * summary:
 *   The function first calls factory_test_host_cfg_bus_input with no arguments. It then calls
 *   cpucom_poll_timeout_req_low with the value at offset 0x1c of param_1. Finally, it calls
 *   six other functions (factory_test_host_clear_ack_pin through
 *   factory_test_host_cfg_result_output), each passing param_1 as an argument. The specific
 *   roles of these callees are unknown, so the function acts as a dispatcher or initializer
 *   sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

void factory_test_host_init_jig_pins(int param_1)

{
  factory_test_host_cfg_bus_input((uint32_t)param_1);
  cpucom_poll_timeout_req_low((CpucomPollTimeout *)(uintptr_t)(*(uint32_t *)(param_1 + 0x1c)));
  factory_test_host_clear_ack_pin(param_1);
  factory_test_host_cfg_ack_output(param_1);
  factory_test_host_clear_rdy_pin(param_1);
  factory_test_host_cfg_rdy_input(param_1);
  factory_test_host_clear_result_pin(param_1);
  factory_test_host_cfg_result_output(param_1);
  return;
}
