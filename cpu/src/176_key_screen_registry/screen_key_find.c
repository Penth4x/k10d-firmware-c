/* @k10d screen_key_find @ 0x1048204a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed find_entry_by_hash)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Linearly searches an array of 8-byte entries for one whose 5th byte matches a hash of
 *   param_2.
 * summary:
 *   Calls normalize_ascii_letter on *param_2 to obtain a byte value. Iterates over the
 *   count stored at param_1+0x14, comparing each entry's byte at offset 4 (base
 *   param_1+0xc) against that value. Returns the zero-based index on match, or -1 if not
 *   found. The specific meaning of the hash and the entries is not determinable from this
 *   code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int screen_key_find(void *registry, uint8_t *key)

{
  int entry_index;
  int byte_off;
  uint key_val;

  key_val = normalize_ascii_letter(*key);
  entry_index = 0;
  if (0 < *(int *)((int)registry + 0x14)) {
    byte_off = 0;
    do {
      if (key_val == ((uint8_t *)(*(int *)((int)registry + 0xc)))[byte_off + 4]) {
        return entry_index;
      }
      entry_index = entry_index + 1;
      byte_off = byte_off + 8;
    } while (entry_index < *(int *)((int)registry + 0x14));
  }
  return -1;
}
