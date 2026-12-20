/* @k10d rtc_clock_set_unix_sec @ 0x1046c9a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a local 4-byte zeroed pair and passes it to two consecutive helper
 *   functions.
 * summary:
 *   The function sets up a local 4-byte structure (auStack_10/uStack_c) to zero. It then
 *   calls rtc_clock_sec_to_ms48 with param_1, the zeroed structure, and param_2.
 *   Finally, it calls rtc_clock_rtos_set_tim with param_1 and the same structure.
 *   The role of the helpers is unknown, so the function acts as a wrapper for this specific
 *   sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void rtc_clock_set_unix_sec(uint32_t param_1,uint32_t param_2)

{
  /* improper-split-buffer FIX (d329): the decompiler split ONE 8-byte buffer into auStack_10[2]
   * (address-taken) + uStack_c (NOT address-taken; written =0 then never read IN C, because the
   * real consumer rtc_clock_sec_to_ms48 writes it through the auStack_10 pointer at +4). The
   * compiler dead-eliminated uStack_c, shrinking the frame, so that +4 write overflowed onto the
   * saved frame pointer -> wild sp -> ret-to-0 (MENU LAYER-5). Merge into one addressable 8-byte
   * buffer the callees write/read whole, so nothing is dead-eliminated. */
  uint16_t auStack_10 [4];

  auStack_10[0] = 0;
  *(uint32_t *)(auStack_10 + 2) = 0;
  rtc_clock_sec_to_ms48(param_1,auStack_10,param_2);
  rtc_clock_rtos_set_tim(param_1,auStack_10);
  return;
}
