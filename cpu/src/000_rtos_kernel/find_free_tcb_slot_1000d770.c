/* @k10d find_free_tcb_slot_1000d770 @ 0x1000d770
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_tcb_slot_1000d770(ushort *tcb_ptr)

{
  int slot_idx;
  int ret_code;

  if ((*tcb_ptr & 0xfff8) == 0) {
    slot_idx = 0;
    if (0 < DAT_10011d46/*ROM*/) {
      do {
        if (*(short *)((int)DAT_10011d10/*ROM*/ + slot_idx * 0xc) == -2) {
          ret_code = (int)(short)((short)slot_idx + 1);
          break;
        }
        slot_idx = (int)(short)((short)slot_idx + 1);
      } while (slot_idx < DAT_10011d46/*ROM*/);
    }
    if (slot_idx < DAT_10011d46/*ROM*/) {
      write_timeout_queue_node((short)ret_code, tcb_ptr);
    }
    else {
      ret_code = E_NOID;
    }
  }
  else {
    ret_code = E_RSATR;
  }
  return ret_code;
}
