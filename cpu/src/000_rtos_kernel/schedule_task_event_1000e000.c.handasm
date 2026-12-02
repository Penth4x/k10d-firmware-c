/* @k10d schedule_task_event_1000e000 @ 0x1000e000
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates and dispatches a task event based on priority and state flags.
 * summary:
 *   The function takes a task index (in_r0) and an event/priority value (unaff_r8). It
 *   validates the index against a limit (DAT_10011d4a) and checks the task state at
 *   0x6a001be8. It traverses a linked list of task descriptors (stride 0xe) to check for
 *   conflicts or higher priority tasks. Depending on a mode byte (bVar2), it updates the
 *   task's priority field and calls helper functions (ready_list_unlink, ready_list_insert,
 *   test_task_state_bit) to modify the ready list or trigger specific actions. Returns 0 on
 *   success or negative error codes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Instruction at (ram,0x1000e104) overlaps instruction at (ram,0x1000e102)
    */

uint32_t schedule_task_event_1000e000(void)

{
  int task_off;
  byte mode_byte;
  bool head_valid;
  int task_index;
  int node_off;
  uint32_t result;
  int event_priority;
  uint16_t priority16;
  short task_index16;
  int *ready_head_ptr;

  if ((task_index < 0) || (DAT_10011d4a/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else {
    task_index16 = (short)task_index;
    task_off = task_index16 * 0x44;
    if (*(short *)(task_off + 0x6a001be8) == -2) {
      result = E_NOEXS;
    }
    else {
      if (event_priority == 0) {
        event_priority = (int)*(short *)(task_off + 0x6a001c02);
      }
      else if ((event_priority < 1) || (DAT_10011d4c/*ROM*/ < event_priority)) {
        return E_PAR;
      }
      mode_byte = *(byte *)(task_off + 0x6a001c06);
      if (((((mode_byte & 4) == 0) || (*(char *)(task_off + 0x6a001c07) != '\a')) ||
          (node_off = *ready_head_ptr + *(short *)(task_off + 0x6a001c08) * 0xe,
           *(short *)(node_off + -6) != 3))
         || (*(short *)(node_off + -4) <= event_priority)) {
        node_off = (int)*(short *)(task_off + 0x6a001bf0);
        head_valid = false;
        if (node_off != -1) {
          head_valid = true;
          do {
            node_off = DAT_10011d04/*ROM*/ + node_off * 0xe;
            if ((*(short *)(node_off + -6) == 3) && (event_priority < *(short *)(node_off + -4))) {
              return E_ILUSE;
            }
            node_off = (int)*(short *)(node_off + -10);
          } while (node_off != -1);
        }
        if (mode_byte == 0x10) {
          result = E_OBJ;
        }
        else {
          priority16 = (uint16_t)event_priority;
          if (mode_byte == 2) {
            *(uint16_t *)(task_off + 0x6a001c04) = priority16;
            if ((!head_valid) || (event_priority < *(short *)(task_off + 0x6a001c00))) {
              ready_list_unlink(task_index16);
              *(uint16_t *)(task_off + 0x6a001c00) = priority16;
              ready_list_insert(task_index16);
            }
          }
          else if (mode_byte == 8) {
            *(uint16_t *)(task_off + 0x6a001c04) = priority16;
            if (head_valid) {
              if (event_priority < *(short *)(task_off + 0x6a001c00)) {
                *(uint16_t *)(task_off + 0x6a001c00) = priority16;
              }
            }
            else {
              *(uint16_t *)(task_off + 0x6a001c00) = priority16;
            }
          }
          else if ((mode_byte == 4) || (mode_byte == 0xc)) {
            *(uint16_t *)(task_off + 0x6a001c04) = priority16;
            if (head_valid) {
              if (event_priority < *(short *)(task_off + 0x6a001c00)) {
                *(uint16_t *)(task_off + 0x6a001c00) = priority16;
              }
            }
            else {
              *(uint16_t *)(task_off + 0x6a001c00) = priority16;
            }
            node_off = test_task_state_bit((int)*(short *)(task_off + 0x6a001c08),
                                 *(uint8_t *)(task_off + 0x6a001c07));
            if (node_off == 1) {
              remove_node_from_queue((int)*(short *)(task_off + 0x6a001c08),task_index,1);
            }
            if (*(char *)(task_off + 0x6a001c07) == '\a') {
              (*(code *)PTR_FUN_10011c78)();
            }
          }
          result = 0;
        }
      }
      else {
        result = E_ILUSE;
      }
    }
  }
  return result;
}
