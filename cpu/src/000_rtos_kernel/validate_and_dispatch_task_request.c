/* @k10d validate_and_dispatch_task_request @ 0x10011860
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and request parameters, then dispatches to a handler or
 *   initialization routine.
 * summary:
 *   Checks if param_1 is within the range defined by DAT_10011d4a and validates fields in
 *   the param_2 structure (flags, indices, alignment). If valid, it checks a status word at
 *   an offset from param_1; if -2, it calls allocate_kernel_memory_block and
 *   initialize_task_control_block, or cre_tsk_insert_setup based on a flag bit. Returns
 *   specific error codes (0xffffffee, 0xffffffef, etc.) for various validation failures.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t validate_and_dispatch_task_request(int task_index, ushort *req)

{
  int table_offset;
  uint32_t result;
  int alloc_ret;
  uint32_t task_handle;

  if ((task_index < 1) || (DAT_10011d4a/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else if ((*req & 0xfffd) == 0) {
    if (((((short)req[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)req[6])) ||
        (task_handle = *(uint *)(req + 10), (task_handle & 3) != 0)) ||
       ((*(uint *)(req + 8) < 0x60 || ((*(uint *)(req + 8) & 3) != 0)))) {
      result = E_PAR;
    }
    else {
      /* 16-bit table stride: (short)task_index * 0x44, truncated to 16 bits by mulh/MDL */
      table_offset = (short)task_index * 0x44;
      if (*(short *)(table_offset + 0x6a001be8) == -2) {
        if ((task_handle == 0) &&
            (alloc_ret = allocate_kernel_memory_block(*(uint *)(req + 8), &task_handle),
             alloc_ret != 1)) {
          result = E_NOMEM;
        }
        else {
          initialize_task_control_block((short)task_index, req, task_handle);
          if ((*req & 2) == 0) {
            *(uint8_t *)(table_offset + 0x6a001c06) = 0x10;
            result = 0;
          }
          else {
            cre_tsk_insert_setup(task_index, task_handle);
            result = 0;
          }
        }
      }
      else {
        result = E_OBJ;
      }
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}
