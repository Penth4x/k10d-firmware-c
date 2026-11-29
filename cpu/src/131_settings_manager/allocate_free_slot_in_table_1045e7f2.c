/* @k10d allocate_free_slot_in_table_1045e7f2 @ 0x1045e7f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Finds the first zero entry in a bounded array of 32-bit slots and writes a value into
 *   it.
 * summary:
 *   Takes a base pointer, a count (capped at 0x19), and a value. It scans up to 16 slots
 *   starting at offset 0x1ac from the base pointer. If a slot is zero, it writes the value
 *   into that slot and returns 1. If no free slot is found or the count is too small, it
 *   returns 0. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t allocate_free_slot_in_table_1045e7f2(void *table_base, int group, uint32_t value)

{
  uint32_t *slots;
  int slot;

  slots = (uint32_t *)((int)table_base + 0x1ac);

  if (group < 0x19) {
    for (slot = 0; slot < 4; slot++) {
      if (slots[group * 4 + slot] == 0) {
        slots[group * 4 + slot] = value;
        return 1;
      }
    }
  }
  return 0;
}
