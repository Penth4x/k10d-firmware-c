/* @k10d clear_entry_flags_in_table @ 0x104820e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t clear_entry_flags_in_table(void *registry, uint8_t *entry_key)

{
  int entry_index;
  uint32_t found;

  entry_index = screen_key_find(registry, entry_key);
  if ((entry_index < 0) || (*(int *)((int)registry + 0x14) <= entry_index)) {
    found = 0;
  }
  else {
    /* two separate word-loads of the entry-array base, matching the original */
    *(uint8_t *)(*(int *)((int)registry + 0xc) + entry_index * 8 + 7) = 0;
    *(uint8_t *)(*(int *)((int)registry + 0xc) + entry_index * 8 + 6) = 0;
    found = 1;
  }
  return found;
}
