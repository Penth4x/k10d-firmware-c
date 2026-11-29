/* @k10d check_task_state_transition @ 0x1000d540
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task ID and checks state flags to permit a state change, setting a pending
 *   flag on success.
 * summary:
 *   The function takes a task ID (param_1) and validates it against a global limit
 *   (DAT_10011d4a) and a specific task table entry at 0x6a001be8. It checks various status
 *   bits in DAT_6a003aa4 and DAT_6a003aa5 to determine if a transition is allowed. If
 *   valid, it sets bit 0x80 in DAT_6a003aa5 and stores a value in _DAT_6a003aa0. The module
 *   context suggests this is a kernel service routine for task management.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* B-3: the real syscall takes a SECOND register arg in r5 (the task start-arg), which the
 * decompiler dropped and read as the uninitialised `extraout_r5`. Declared here as param_2 so
 * callers pass it in r5. (This recompiled copy is dead — the int #0x40 trap runs ROM 0x1000d540 —
 * but the honest signature keeps the tree correct and matches the __trap_ declaration arity.) */
uint32_t check_task_state_transition(uint task_id, uint32_t task_arg)

{
  int table_offset;
  uint32_t result;
  int frame_base;

  if (task_id == 0) {
    return E_ID;
  }
  if (_DAT_6a003758 != task_id) {
    if (((int)task_id < 1) || ((int)DAT_10011d4a/*ROM*/ < (int)task_id)) {
      result = E_ID;
    }
    else {
      table_offset = (short)task_id * 0x44;
      if (*(short *)(table_offset + 0x6a001be8) == -2) {
        result = E_NOEXS;
      }
      else if (*(char *)(table_offset + 0x6a001c06) == '\x10') {
        cre_tsk_insert_setup(task_id, 0);
        result = 0;
      }
      else {
        result = E_OBJ;
      }
    }
    return result;
  }
  if ((((*(byte *)(frame_base + 0x4f) & 0x20) != 0) ||
      (mask_26bit(task_id), *(short *)(frame_base + 0x2c) != 0)) || ((DAT_6a003aa5 & 0xc0) != 0)) {
    return E_OBJ;
  }
  if ((DAT_6a003aa5 & 0x10) == 0) {
    if ((DAT_6a003aa4 & 0x10) != 0) {
      return E_NOEXS;
    }
    if ((DAT_6a003aa4 & 0xc0) == 0) {
      return E_OBJ;
    }
  }
  DAT_6a003aa5 = DAT_6a003aa5 | 0x80;
  _DAT_6a003aa0 = task_arg;
  return 0;
}
