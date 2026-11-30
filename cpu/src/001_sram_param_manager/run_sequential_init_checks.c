/* @k10d run_sequential_init_checks @ 0x100f0db8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of eight initialization functions and returns 0 only if all succeed,
 *   otherwise returns -1.
 * summary:
 *   The function invokes eight callees in a fixed order, checking each return value for -1.
 *   If any callee fails, it immediately returns 0xffffffff. If all eight succeed, it calls
 *   call_handler_with_two_state_toggles with a local stack variable (initialized to 0) as
 *   an argument and returns 0. The pattern suggests a multi-stage initialization or setup
 *   routine where each step must complete successfully before proceeding to the next.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t run_sequential_init_checks(void)

{
  int check_ret;
  uint32_t result;
  uint16_t init_word;

  init_word = 0;
  check_ret = check_two_calls_for_error();
  if (check_ret == -1) {
    result = 0xffffffff;
  }
  else {
    check_ret = wait_for_flag_with_timeout_100f0e2c();
    if (check_ret == -1) {
      result = 0xffffffff;
    }
    else {
      check_ret = retry_acquire_resource_0x209();
      if (check_ret == -1) {
        result = 0xffffffff;
      }
      else {
        check_ret = check_then_fetch_value();
        if (check_ret == -1) {
          result = 0xffffffff;
        }
        else {
          check_ret = check_five_conditions();
          if (check_ret == -1) {
            result = 0xffffffff;
          }
          else {
            check_ret = check_two_conditions_sequentially();
            if (check_ret == -1) {
              result = 0xffffffff;
            }
            else {
              check_ret = check_and_init_state_flag();
              if (check_ret == -1) {
                result = 0xffffffff;
              }
              else {
                check_ret = calculate_exposure_time_us(&init_word);
                if (check_ret == -1) {
                  result = 0xffffffff;
                }
                else {
                  call_handler_with_two_state_toggles(init_word);
                  result = 0;
                }
              }
            }
          }
        }
      }
    }
  }
  return result;
}
