/* @k10d dequeue_timeout_entry @ 0x1000deec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes a timeout entry from the kernel's timeout queue and updates the linked list
 *   pointers.
 * summary:
 *   The function takes an index into a timeout queue array (DAT_10011d04) and retrieves the
 *   entry ID. It calls insert_into_timeout_queue_1000fc60 and
 *   remove_task_from_timeout_queue_1001166c, likely for internal bookkeeping or
 *   notification. It then manipulates a linked list of timeout objects (size 0x44) located
 *   in SDRAM (0x6a001c00), updating the 'next' pointer (offset 0x1be8) to bypass the
 *   removed entry. It also updates a status byte at offset 0x1c06, toggling between values
 *   2 and 8, and calls ready_list_insert if the status was not 8. This behavior is
 *   consistent with removing a node from a timeout queue in a µITRON/REALOS kernel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

void dequeue_timeout_entry(short slot_idx)

{
  int slot_byte_off;
  short entry_id;
  short next_id;
  int slot_ptr;
  int entry_off;
  int next_link_addr;

  /* B-9: DAT_10011d04 holds a POINTER to the timeout-slot array base.
   * Original: ldi:32 0x10011d04,r9 / ld @r9,r0 -> r0 = *(int*)0x10011d04 */
  int queue_base = DAT_10011d04;
  slot_byte_off = slot_idx * 0xe;
  entry_id = *(short *)(queue_base + slot_byte_off - 0xe);
  entry_off = (int)entry_id;
  if (entry_off != -1) {
    *(short *)(queue_base + slot_byte_off - 2) = entry_id;
    insert_into_timeout_queue_1000fc60(entry_id, slot_idx);
    slot_ptr = queue_base + slot_byte_off;
    if ((*(short *)(slot_ptr - 6) == 3) &&
       (*(short *)(slot_ptr - 4) < *(short *)(entry_off * 0x44 + 0x6a001c00))) {
      *(uint16_t *)(entry_off * 0x44 + 0x6a001c00) = *(uint16_t *)(slot_ptr - 4);
    }
    remove_task_from_timeout_queue_1001166c(entry_id);
    entry_off = entry_off * 0x44;
    next_id = *(short *)(entry_off + 0x6a001be8);
    if (next_id == -1) {
      slot_ptr = queue_base + slot_byte_off;
      next_link_addr = -0xc;
    }
    else {
      slot_ptr = 0;
      next_link_addr = next_id * 0x44 + 0x6a001be8;
    }
    *(uint16_t *)(next_link_addr + slot_ptr) = 0xffff;
    *(short *)(queue_base + slot_byte_off - 0xe) = next_id;
    if ((*(byte *)(entry_off + 0x6a001c06) & 8) == 0) {
      *(uint8_t *)(entry_off + 0x6a001c06) = 2;
      ready_list_insert(entry_id);
    }
    else {
      *(uint8_t *)(entry_off + 0x6a001c06) = 8;
    }
  }
  return;
}
