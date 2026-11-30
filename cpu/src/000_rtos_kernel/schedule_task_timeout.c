/* @k10d schedule_task_timeout @ 0x1000e002
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates and updates a task's timeout or priority state within the RTOS kernel
 *   scheduler.
 * summary:
 *   The function checks bounds on an index (r10) and a value (r8) against kernel limits
 *   (DAT_10011d4a/c). It accesses a task control block structure at 0x6a001be8 +
 *   index*0x44, checking status flags (byte at offset 0x06) and linked list pointers.
 *   Depending on the flag value (2, 4, 8, 0xc, 0x10), it updates fields at offsets 0x00 and
 *   0x04 and calls helper functions (ready_list_unlink, ready_list_insert,
 *   test_task_state_bit, remove_node_from_queue) to modify scheduler state or ready lists.
 *   Returns error codes (0xffffffee, 0xffffffd6, etc.) on invalid input or state conflicts.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Instruction at (ram,0x1000e104) overlaps instruction at (ram,0x1000e102)
    */

uint32_t schedule_task_timeout(void)

{
  int tcb_offset;
  byte state_flags;
  bool link_found;
  int link_offset;
  uint32_t result;
  int new_timeout;
  uint16_t timeout_half;
  int task_index;
  short index_half;
  int *queue_head_ptr;

  if ((task_index < 0) || (DAT_10011d4a/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else {
    index_half = (short)task_index;
    tcb_offset = index_half * 0x44;
    if (*(short *)(tcb_offset + 0x6a001be8) == -2) {
      result = E_NOEXS;
    }
    else {
      if (new_timeout == 0) {
        new_timeout = (int)*(short *)(tcb_offset + 0x6a001c02);
      }
      else if ((new_timeout < 1) || (DAT_10011d4c/*ROM*/ < new_timeout)) {
        return E_PAR;
      }
      state_flags = *(byte *)(tcb_offset + 0x6a001c06);
      if (((((state_flags & 4) == 0) || (*(char *)(tcb_offset + 0x6a001c07) != '\a')) ||
          (link_offset = *queue_head_ptr + *(short *)(tcb_offset + 0x6a001c08) * 0xe,
           *(short *)(link_offset + -6) != 3))
         || (*(short *)(link_offset + -4) <= new_timeout)) {
        link_offset = (int)*(short *)(tcb_offset + 0x6a001bf0);
        link_found = false;
        if (link_offset != -1) {
          link_found = true;
          do {
            link_offset = DAT_10011d04/*ROM*/ + link_offset * 0xe;
            if ((*(short *)(link_offset + -6) == 3) && (new_timeout < *(short *)(link_offset + -4))) {
              return E_ILUSE;
            }
            link_offset = (int)*(short *)(link_offset + -10);
          } while (link_offset != -1);
        }
        if (state_flags == 0x10) {
          result = E_OBJ;
        }
        else {
          timeout_half = (uint16_t)new_timeout;
          if (state_flags == 2) {
            *(uint16_t *)(tcb_offset + 0x6a001c04) = timeout_half;
            if ((!link_found) || (new_timeout < *(short *)(tcb_offset + 0x6a001c00))) {
              ready_list_unlink(index_half);
              *(uint16_t *)(tcb_offset + 0x6a001c00) = timeout_half;
              ready_list_insert(index_half);
            }
          }
          else if (state_flags == 8) {
            *(uint16_t *)(tcb_offset + 0x6a001c04) = timeout_half;
            if (link_found) {
              if (new_timeout < *(short *)(tcb_offset + 0x6a001c00)) {
                *(uint16_t *)(tcb_offset + 0x6a001c00) = timeout_half;
              }
            }
            else {
              *(uint16_t *)(tcb_offset + 0x6a001c00) = timeout_half;
            }
          }
          else if ((state_flags == 4) || (state_flags == 0xc)) {
            *(uint16_t *)(tcb_offset + 0x6a001c04) = timeout_half;
            if (link_found) {
              if (new_timeout < *(short *)(tcb_offset + 0x6a001c00)) {
                *(uint16_t *)(tcb_offset + 0x6a001c00) = timeout_half;
              }
            }
            else {
              *(uint16_t *)(tcb_offset + 0x6a001c00) = timeout_half;
            }
            link_offset = test_task_state_bit((int)*(short *)(tcb_offset + 0x6a001c08),
                                     *(uint8_t *)(tcb_offset + 0x6a001c07));
            if (link_offset == 1) {
              remove_node_from_queue((int)*(short *)(tcb_offset + 0x6a001c08),task_index,1);
            }
            if (*(char *)(tcb_offset + 0x6a001c07) == '\a') {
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
