/* @k10d remove_entry_from_array_1052b11c @ 0x1052b11c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void remove_entry_from_array_1052b11c(void *state_block,int match_key)

{
  bool entry_found;
  int dst_byte_off;
  uint32_t *dst_entry;
  int src_byte_off;
  int entry_idx;
  uint32_t *src_entry;

  entry_idx = 0;
  entry_found = false;
  if (0 < *(int *)((int)state_block + 0x16c)) {
    dst_byte_off = 0;
    do {
      if (*(int *)((int)state_block + dst_byte_off + 0x170) == match_key) {
        dst_entry = (uint32_t *)((int)state_block + entry_idx * 0xc + 0x170);
        *dst_entry = 0xffff;
        dst_entry[1] = 0;
        dst_entry[2] = 0;
        entry_found = true;
        break;
      }
      entry_idx = entry_idx + 1;
      dst_byte_off = dst_byte_off + 0xc;
    } while (entry_idx < *(int *)((int)state_block + 0x16c));
  }
  if (entry_found) {
    if (entry_idx < *(int *)((int)state_block + 0x16c) + -1) {
      dst_byte_off = entry_idx * 0xc;
      src_byte_off = (entry_idx + 1) * 0xc;
      do {
        src_entry = (uint32_t *)((int)state_block + src_byte_off + 0x170);
        dst_entry = (uint32_t *)((int)state_block + dst_byte_off + 0x170);
        *dst_entry = *src_entry;
        src_byte_off = src_byte_off + 0xc;
        dst_entry[1] = src_entry[1];
        dst_byte_off = dst_byte_off + 0xc;
        dst_entry[2] = src_entry[2];
        entry_idx = entry_idx + 1;
      } while (entry_idx < *(int *)((int)state_block + 0x16c) + -1);
    }
    *(int *)((int)state_block + 0x16c) = *(int *)((int)state_block + 0x16c) + -1;
  }
  return;
}
