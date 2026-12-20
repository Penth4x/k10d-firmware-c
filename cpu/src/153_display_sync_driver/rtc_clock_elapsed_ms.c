/* @k10d rtc_clock_elapsed_ms @ 0x1046cc48
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a local struct to zero, passes it to a helper, then processes it with a
 *   second parameter.
 * summary:
 *   The function sets up a 4-byte local structure (auStack_10) with zero values. It calls
 *   rtc_clock_rtos_get_tim with the first argument and this local structure, likely to
 *   populate or initialize it. It then calls rtc_clock_diff_ms with the first
 *   argument, the local structure, and the second argument, returning the result of this
 *   second call. The specific roles of the callees are unknown, so the function acts as a
 *   wrapper for this two-step initialization and processing sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rtc_clock_elapsed_ms(uint32_t param_1,void *param_2)

{
  uint32_t uVar1;
  struct {   /* stock frame layout: the callee reads past auStack_10 */
    uint16_t auStack_10[2];
    uint32_t uStack_c;
  } _cfg_10;
  
  _cfg_10.auStack_10[0] = 0;
  _cfg_10.uStack_c = 0;
  rtc_clock_rtos_get_tim(param_1,_cfg_10.auStack_10);
  uVar1 = rtc_clock_diff_ms(param_1,_cfg_10.auStack_10,param_2);
  return uVar1;
}
