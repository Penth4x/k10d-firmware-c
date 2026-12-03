/* @k10d kernel_wai_flg_svc @ 0x100112a4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_event_flag)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Waits for specific bits in a kernel event flag object with an optional timeout.
 * summary:
 *   Validates the event flag ID and wait pattern, then checks the flag state. If the
 *   required bits are not set, it blocks the task using a timeout mechanism (param_5) or
 *   polls if timeout is 0. On success, it clears the flag bits if the 'clear on wait'
 *   attribute is set and returns the previous flag value in param_4. Returns kernel error
 *   codes (e.g., 0xffffffee for invalid ID) on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t kernel_wai_flg_svc(int flag_id, uint wait_mask, uint clear_mask,
                            uint32_t *prev_flag_out, int timeout_ticks)
{
  int dispatch_ok;
  uint32_t ret_code;
  int elem_base;

  dispatch_ok = rtos_can_dispatch();
  if (dispatch_ok == 0) {
    if ((flag_id < 1) || (DAT_10011d46/*ROM*/ < flag_id)) {
      ret_code = E_ID;
    }
    else if (((wait_mask == 0) || ((clear_mask & 0xfffffffe) != 0)) || (timeout_ticks < -1)) {
      ret_code = E_PAR;
    }
    else {
      elem_base = (short)flag_id * 0xc;
      if (*(short *)(DAT_10011d10/*ROM*/ + elem_base - 0xc) == -2) {
        ret_code = E_NOEXS;
      }
      else if (((*(ushort *)(DAT_10011d10/*ROM*/ + elem_base - 8) & 2) == 0) &&
               (*(short *)(DAT_10011d10/*ROM*/ + elem_base - 0xc) != -1)) {
        ret_code = E_ILUSE;
      }
      else {
        int overlap = check_bitmask_overlap(*(uint *)(DAT_10011d10/*ROM*/ + elem_base - 4),
                                            wait_mask, clear_mask);
        if (overlap == 0) {
          if (timeout_ticks == -1) {
            *(uint32_t *)(_DAT_6a003758 * 0x44 + 0x6a001c1c) = 0xffffffff;
          }
          else {
            if (timeout_ticks == 0) {
              return E_TMOUT;
            }
            subtract_timeout_from_queue(timeout_ticks);
          }
          schedule_task_event_10011714((short)flag_id, wait_mask, (char)clear_mask,
                                       prev_flag_out);
          ret_code = 0;
        }
        else {
          *prev_flag_out = *(uint32_t *)(DAT_10011d10/*ROM*/ + elem_base - 4);
          if ((*(ushort *)(DAT_10011d10/*ROM*/ + elem_base - 8) & 4) != 0) {
            *(uint32_t *)(DAT_10011d10/*ROM*/ + elem_base - 4) = 0;
          }
          ret_code = 0;
        }
      }
    }
  }
  else {
    ret_code = E_CTX;
  }
  return ret_code;
}
