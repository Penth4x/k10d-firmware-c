/* @k10d validate_and_store_task_param @ 0x1000e2b0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and parameter flags, then stores a value into a task control
 *   block field.
 * summary:
 *   Checks that param_1 is within the range defined by DAT_10011d42 and that the low bits
 *   of *param_2 are zero. If valid, it accesses an entry in an array at DAT_10011d08
 *   (stride 0x10) and checks a status field at offset -0x10 for the value -2. If the status
 *   is -2 and bit 1 of *param_2 is set, it stores param_2[1] into the field at offset -0x10
 *   after checking it is >= 1. Finally, it calls initialize_timeout_queue_node_1000f778
 *   with the original arguments. Returns specific error codes (0xffffffee, 0xffffffef,
 *   0xffffffd7, 0xfffffff5) for various validation failures.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t validate_and_store_task_param(int task_index, ushort *flags_and_value)
{
  uint32_t result;
  int tcb_entry;

  if ((task_index < 1) || (DAT_10011d42/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else if ((*flags_and_value & 0xfffc) == 0) {
    tcb_entry = DAT_10011d08/*ROM*/ + task_index * 0x10;
    if (*(short *)(tcb_entry + -0x10) == -2) {
      if ((*flags_and_value & 2) != 0) {
        if ((short)flags_and_value[1] < 1) {
          return E_PAR;
        }
        *(ushort *)(tcb_entry + -10) = flags_and_value[1];
      }
      initialize_timeout_queue_node_1000f778(task_index, flags_and_value);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}
