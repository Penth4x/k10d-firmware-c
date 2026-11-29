/* @k10d check_task_timeout_queue @ 0x1000e020
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Instruction at (ram,0x1000e104) overlaps instruction at (ram,0x1000e102)
    */

uint32_t check_task_timeout_queue(void)

{
  int queue_node_ptr;
  byte task_state;
  bool queue_was_scanned;
  int task_rec_offset;
  uint32_t return_code;
  int task_index;
  uint16_t task_index_u16;
  uint32_t task_index_raw;
  short task_index_short;
  int *queue_base_ptr;

  task_index_short = (short)task_index_raw;
  task_rec_offset = task_index_short * 0x44;

  if (*(short *)(task_rec_offset + 0x6a001be8) == -2) {
    return_code = E_NOEXS;
  }
  else {
    if (task_index == 0) {
      task_index = (int)*(short *)(task_rec_offset + 0x6a001c02);
    }
    else if ((task_index < 1) || (DAT_10011d4c/*ROM*/ < task_index)) {
      return E_PAR;
    }

    task_state = *(byte *)(task_rec_offset + 0x6a001c06);

    if (((((task_state & 4) == 0) || (*(char *)(task_rec_offset + 0x6a001c07) != '\a')) ||
        (queue_node_ptr = *queue_base_ptr + *(short *)(task_rec_offset + 0x6a001c08) * 0xe,
         *(short *)(queue_node_ptr + -6) != 3)) ||
        (*(short *)(queue_node_ptr + -4) <= task_index)) {

      queue_node_ptr = (int)*(short *)(task_rec_offset + 0x6a001bf0);
      queue_was_scanned = false;
      if (queue_node_ptr != -1) {
        queue_was_scanned = true;
        do {
          queue_node_ptr = DAT_10011d04/*ROM*/ + queue_node_ptr * 0xe;
          if ((*(short *)(queue_node_ptr + -6) == 3) && (task_index < *(short *)(queue_node_ptr + -4))) {
            return E_ILUSE;
          }
          queue_node_ptr = (int)*(short *)(queue_node_ptr + -10);
        } while (queue_node_ptr != -1);
      }

      if (task_state == 0x10) {
        return_code = E_OBJ;
      }
      else {
        task_index_u16 = (uint16_t)task_index;

        if (task_state == 2) {
          *(uint16_t *)(task_rec_offset + 0x6a001c04) = task_index_u16;
          if ((!queue_was_scanned) || (task_index < *(short *)(task_rec_offset + 0x6a001c00))) {
            ready_list_unlink(task_index_short);
            *(uint16_t *)(task_rec_offset + 0x6a001c00) = task_index_u16;
            ready_list_insert(task_index_short);
          }
        }
        else if (task_state == 8) {
          *(uint16_t *)(task_rec_offset + 0x6a001c04) = task_index_u16;
          if (queue_was_scanned) {
            if (task_index < *(short *)(task_rec_offset + 0x6a001c00)) {
              *(uint16_t *)(task_rec_offset + 0x6a001c00) = task_index_u16;
            }
          }
          else {
            *(uint16_t *)(task_rec_offset + 0x6a001c00) = task_index_u16;
          }
        }
        else if ((task_state == 4) || (task_state == 0xc)) {
          *(uint16_t *)(task_rec_offset + 0x6a001c04) = task_index_u16;
          if (queue_was_scanned) {
            if (task_index < *(short *)(task_rec_offset + 0x6a001c00)) {
              *(uint16_t *)(task_rec_offset + 0x6a001c00) = task_index_u16;
            }
          }
          else {
            *(uint16_t *)(task_rec_offset + 0x6a001c00) = task_index_u16;
          }
          queue_node_ptr = test_task_state_bit((int)*(short *)(task_rec_offset + 0x6a001c08),
                                       *(uint8_t *)(task_rec_offset + 0x6a001c07));
          if (queue_node_ptr == 1) {
            remove_node_from_queue((int)*(short *)(task_rec_offset + 0x6a001c08), task_index_raw, 1);
          }
          if (*(char *)(task_rec_offset + 0x6a001c07) == '\a') {
            (*(code *)PTR_FUN_10011c78)();
          }
        }
        return_code = 0;
      }
    }
    else {
      return_code = E_ILUSE;
    }
  }
  return return_code;
}
