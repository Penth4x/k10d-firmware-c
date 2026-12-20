/* @k10d rtc_clock_get_unix_sec @ 0x1046cab2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a small local struct to zero and passes it to two helper functions along
 *   with the input parameters.
 * summary:
 *   The function sets up a 6-byte local structure (auStack_10/uStack_c) with zero values.
 *   It then calls rtc_clock_rtos_get_tim with param_1 and the zeroed struct, followed by
 *   rtc_clock_ms48_to_sec with param_1, param_2, and the struct. The role of the helpers
 *   and the specific data being manipulated is not determinable from the provided
 *   pseudocode and unknown callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rtc_clock_get_unix_sec(uint32_t param_1,void *param_2)

{
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;
  
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  rtc_clock_rtos_get_tim(param_1,_cfg_10.auStack_10);
  return (uint32_t)rtc_clock_ms48_to_sec(param_1,param_2,_cfg_10.auStack_10);
}
