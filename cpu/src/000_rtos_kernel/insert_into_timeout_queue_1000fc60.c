/* @k10d insert_into_timeout_queue_1000fc60 @ 0x1000fc60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_into_timeout_queue_1000fc60(short entry_id, short slot_index)

{
  short *entry = (short *)(0x6a001be8 + entry_id * 0x44);
  int slot_base;
  short prev_slot_off;

  if (entry[4] == -1) {
    /* firmware stores slot_index * 0xe (byte-offset form) into entry field 4 */
    entry[4] = slot_index * 0xe;
    prev_slot_off = -1;
    slot_base = DAT_10011d04/*ROM*/ + slot_index * 0xe;
  }
  else {
    /* patch the previous slot's "next" field with this slot's byte-offset */
    *(short *)(DAT_10011d04/*ROM*/ + entry[5] * 0xe - 10) = slot_index;
    prev_slot_off = entry[5];
    slot_base = slot_index * 0xe + DAT_10011d04/*ROM*/;
  }
  /* new slot: prev = prev_slot_off, next = -1 (sentinel) */
  *(short *)(slot_base - 8) = prev_slot_off;
  *(short *)(DAT_10011d04/*ROM*/ + slot_index * 0xe - 10) = -1;
  entry[5] = slot_index;
  return;
}
