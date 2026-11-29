/* @k10d allocate_kernel_task_slot_1000dac0 @ 0x1000dac0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task creation request and allocates a free slot from the kernel task table.
 * summary:
 *   Checks the task ID and priority fields in param_1 against kernel limits (DAT_10011d4c)
 *   and alignment. Scans the task table at 0x6a001be8 for a slot marked -2 (free). Calls
 *   allocate_kernel_memory_block to initialize the slot and initialize_task_control_block
 *   to finalize the task structure. Returns the slot index or a negative error code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_kernel_task_slot_1000dac0(ushort *req)

{
  int slot_offset;
  int slot_index;
  int result;
  uint saved_stack_ptr;

  if ((*req & 0xfffd) == 0) {
    if (((((short)req[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)req[6])) ||
        (saved_stack_ptr = *(uint *)(req + 10), (saved_stack_ptr & 3) != 0)) ||
       ((*(uint *)(req + 8) < 0x60 || ((*(uint *)(req + 8) & 3) != 0)))) {
      result = E_PAR;
    }
    else {
      slot_index = 1;
      if (0 < DAT_10011d4a/*ROM*/) {
        slot_offset = 0x44;
        do {
          if (*(short *)(slot_offset + 0x6a001be8) == -2) {
            result = (int)(short)slot_index;
            break;
          }
          slot_offset = slot_offset + 0x44;
          slot_index = slot_index + 1;
        } while (slot_offset <= DAT_10011d4a/*ROM*/ * 0x44);
      }
      if (DAT_10011d4a/*ROM*/ < slot_index) {
        result = E_NOID;
      }
      else if ((saved_stack_ptr == 0) &&
              (slot_index = allocate_kernel_memory_block(*(uint *)(req + 8), &saved_stack_ptr),
               slot_index != 1)) {
        result = E_NOMEM;
      }
      else {
        initialize_task_control_block((short)result, req, saved_stack_ptr);
        if ((*req & 2) == 0) {
          *(uint8_t *)(result * 0x44 + 0x6a001c06) = 0x10;
        }
        else {
          cre_tsk_insert_setup(result, saved_stack_ptr);
        }
      }
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}
