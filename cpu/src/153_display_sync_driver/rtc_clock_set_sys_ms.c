/* @k10d rtc_clock_set_sys_ms @ 0x1046c9cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions sequentially, passing param_1 and param_2 along with a
 *   zero-initialized local.
 * summary:
 *   The function initializes a local variable to 0 and passes its address as the second
 *   argument to rtc_clock_ms48_to_sec. It then calls rtc_clock_rtos_set_tim with
 *   the original param_1 and param_2. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void rtc_clock_set_sys_ms(uint32_t param_1,ushort *param_2)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtc_clock_ms48_to_sec(param_1,&uStack_c,param_2);
  rtc_clock_rtos_set_tim(param_1,param_2);
  return;
}
