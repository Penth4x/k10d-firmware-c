/* @k10d validate_and_store_task_params @ 0x1000d100
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a parameter structure and stores it into a global state block or task slot.
 * summary:
 *   Checks param_1 against a global ID or index range. If valid, it verifies fields in
 *   param_2 (including alignment and range checks) and calls allocate_kernel_memory_block
 *   for potential transformation. It then writes the validated data to either a global
 *   block (DAT_6a00375c+) or a per-task slot at 0x6a001be8, setting status flags in
 *   DAT_6a003aa5.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t validate_and_store_task_params(uint task_id, ushort *task_params)

{
  int alloc_result;
  uint32_t result;
  int alloc_result_2;
  int caller_frame;
  uint32_t *saved_params_slot;
  uint params_field_20;

  if (task_id == 0) {
    return E_ID;
  }
  if ((_DAT_6a003758 == task_id) && ((*(byte *)(caller_frame + 0x4f) & 0x20) == 0)) {
    if (((DAT_6a003aa5 & 0x10) == 0) && ((DAT_6a003aa4 & 0x10) != 0)) {
      if ((((task_params[6] != 0) && ((int)(uint)task_params[6] <= _DAT_10011d4c/*ROM*/)) &&
          ((*(uint *)(task_params + 10) & 3) == 0)) &&
         ((0x5f < *(uint *)(task_params + 8) && ((*(uint *)(task_params + 8) & 3) == 0)))) {
        if (*(int *)(task_params + 10) == 0) {
          saved_params_slot = (uint32_t *)&stack0xfffffff8;
          alloc_result = allocate_kernel_memory_block(0, (uint32_t *)task_params);
          task_params = (ushort *)*saved_params_slot;
          if (alloc_result != 1) {
            return E_NOMEM;
          }
        }
        if (*task_params == 2) {
          DAT_6a003aa5 = DAT_6a003aa5 | 0x40;
        }
        DAT_6a003aa5 = DAT_6a003aa5 | 0x10;
        _DAT_6a00375c = *task_params;
        _DAT_6a003760 = *(uint32_t *)(task_params + 2);
        _DAT_6a003764 = *(uint32_t *)(task_params + 4);
        _DAT_6a003768 = task_params[6];
        _DAT_6a00376c = *(uint32_t *)(task_params + 8);
        _DAT_6a003770 = *(uint32_t *)(task_params + 10);
        return 0;
      }
      return E_PAR;
    }
    return E_OBJ;
  }
  if (((int)task_id < 1) || ((int)DAT_10011d4a/*ROM*/ < (int)task_id)) {
    result = E_ID;
  }
  else if ((*task_params & 0xfffd) == 0) {
    if (((((short)task_params[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)task_params[6])) ||
        (params_field_20 = *(uint *)(task_params + 10), (params_field_20 & 3) != 0)) ||
       ((*(uint *)(task_params + 8) < 0x60 || ((*(uint *)(task_params + 8) & 3) != 0)))) {
      result = E_PAR;
    }
    else {
      alloc_result = (short)task_id * 0x44;
      if (*(short *)(alloc_result + 0x6a001be8) == -2) {
        if ((params_field_20 == 0) &&
            (alloc_result_2 = allocate_kernel_memory_block(*(uint *)(task_params + 8),
                                                          &params_field_20),
             alloc_result_2 != 1)) {
          result = E_NOMEM;
        }
        else {
          initialize_task_control_block((short)task_id, task_params, params_field_20);
          if ((*task_params & 2) == 0) {
            *(uint8_t *)(alloc_result + 0x6a001c06) = 0x10;
            result = 0;
          }
          else {
            cre_tsk_insert_setup(task_id, params_field_20);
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
