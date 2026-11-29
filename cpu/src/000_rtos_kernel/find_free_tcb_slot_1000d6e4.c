/* @k10d find_free_tcb_slot_1000d6e4 @ 0x1000d6e4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Scans a TCB array for the first zeroed entry and dispatches the found index to a
 *   helper.
 * summary:
 *   Validates that the low 12 bits of the header word in param_1 are zero and that the
 *   field at offset 24 is non-zero. It then iterates over DAT_10011d38 entries in the array
 *   at DAT_10011cf4 (stride 0x1c) to find the first slot where the first int is zero. If a
 *   free slot is found, it calls insert_into_timeout_queue_1000f6b4 with the slot index and
 *   param_1; otherwise it returns -0x22. Returns -0x11 if the offset-24 field is zero, and
 *   -0xb if the header validation fails. The 0x1c stride and zero-check pattern are
 *   consistent with searching a task-control-block pool in a µITRON-style kernel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_tcb_slot_1000d6e4(ushort *tcb_ptr)

{
  int slot_idx;
  int result;

  /* bit 3 of the 16-bit status word is the "in-use" flag; mask it out and require zero */
  if ((*tcb_ptr & 0xfff9) == 0) {
    /* word at byte offset 12 must be non-zero for the TCB to be valid */
    if (*(int *)(tcb_ptr + 6) == 0) {
      result = E_PAR;
    }
    else {
      slot_idx = 0;
      if (0 < DAT_10011d38/*ROM*/) {
        do {
          if (*(int *)(slot_idx * 0x1c + DAT_10011cf4/*ROM*/) == 0) {
            result = (int)(short)((short)slot_idx + 1);
            break;
          }
          slot_idx = (int)(short)((short)slot_idx + 1);
        } while (slot_idx < DAT_10011d38/*ROM*/);
      }
      if (slot_idx < DAT_10011d38/*ROM*/) {
        insert_into_timeout_queue_1000f6b4((short)result, tcb_ptr);
      }
      else {
        result = E_NOID;
      }
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}
