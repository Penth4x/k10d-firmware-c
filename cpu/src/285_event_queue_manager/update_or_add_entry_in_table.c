/* @k10d update_or_add_entry_in_table @ 0x1052b07a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 285_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Updates the value at offset 0x174 for a matching key at 0x170, or appends a new entry
 *   if the key is absent and capacity allows.
 * summary:
 *   The function treats param_1 as a structure containing a count at offset 0x16c and an
 *   array of 12-byte entries starting at 0x170. It iterates through existing entries to
 *   find one where the first field matches param_2; if found, it updates the second field
 *   (offset 0x174) to param_3 (clamped to a minimum of 0x80). If no match is found and the
 *   count is less than 15, it appends a new entry with param_2 and param_3, and sets a
 *   third field (offset 0x178) to param_3 + 0x200. Returns 1 on success (update or add), 0
 *   if no match and table is full.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int update_or_add_entry_in_table(void *table,int key,uint value)

{
  int found;
  int entry_idx;
  int entry_off;

  found = 0;
  if (value < 0x80) {
    value = 0x80;
  }
  entry_idx = 0;
  if (0 < *(int *)((int)table + 0x16c)) {
    entry_off = 0;
    do {
      if (*(int *)((int)table + entry_off + 0x170) == key) {
        *(uint *)((int)table + entry_idx * 0xc + 0x174) = value;
        found = 1;
        break;
      }
      entry_idx = entry_idx + 1;
      entry_off = entry_off + 0xc;
    } while (entry_idx < *(int *)((int)table + 0x16c));
  }
  if ((found == 0) && (*(int *)((int)table + 0x16c) < 0xf)) {
    *(int *)((int)table + *(int *)((int)table + 0x16c) * 0xc + 0x170) = key;
    *(uint *)((int)table + *(int *)((int)table + 0x16c) * 0xc + 0x174) = value;
    entry_off = *(int *)((int)table + 0x16c) * 0xc;
    *(int *)((int)table + entry_off + 0x178) = *(int *)((int)table + entry_off + 0x174) + 0x200;
    found = 1;
    *(int *)((int)table + 0x16c) = *(int *)((int)table + 0x16c) + 1;
  }
  return found;
}
