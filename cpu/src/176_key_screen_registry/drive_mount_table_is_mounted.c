/* @k10d drive_mount_table_is_mounted @ 0x10482120
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_entry_enable_byte)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns the 8th byte of a table entry identified by an index from a helper function.
 * summary:
 *   Calls drive_mount_table_find_slot to obtain an index. If the index is negative or exceeds the count
 *   stored at offset 0x14 of the object, returns 0. Otherwise, dereferences the base
 *   pointer at offset 0xc, adds the index multiplied by 8 plus 7, and returns the byte at
 *   that location. The structure appears to be an array of 8-byte entries.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t drive_mount_table_is_mounted(void *registry, uint8_t *key)

{
  int index;
  uint8_t *entry_base;
  uint8_t result;

  index = drive_mount_table_find_slot(registry, key);
  if ((index < 0) || (*(int *)((int)registry + 0x14) <= index)) {
    result = 0;
  }
  else {
    entry_base = (uint8_t *)*(int *)((int)registry + 0xc);
    result = entry_base[index * 8 + 7];
  }
  return result;
}
