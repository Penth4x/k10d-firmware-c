/* @k10d kernel_sched_setup @ 0x1000e59c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_kernel_dispatch_state)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Sets a global flag and initializes a memory region by writing zeros to a calculated
 *   number of slots.
 * summary:
 *   The function sets DAT_6a003aa8 to 1, then calls set_byte_at_offset_0x2f and
 *   clear_kernel_flag. It calculates a count based on DAT_10011d4a and uses
 *   store_word_to_pointer_1000d41a to write zeros to memory starting at 0x6a003778,
 *   effectively clearing a queue or buffer structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void kernel_sched_setup(void)

{
  int slot_count;
  int byte_offset;

  DAT_6a003aa8 = 1;
  set_byte_at_offset_0x2f();
  clear_kernel_flag();

  /* slot_count = (int16_t)DAT_10011d4a; slot_count = (slot_count+1)*8+3; then round-toward-zero /4 */
  slot_count = (DAT_10011d4a/*ROM*/ + 1) * 8 + 3;
  slot_count = (int)(((uint)(slot_count >> 1) >> 0x1e) + slot_count) >> 2;

  if (-1 < slot_count) {
    slot_count = slot_count - 2;
    byte_offset = 0;
    if (2 < slot_count) {
      do {
        store_word_to_pointer_1000d41a((uint32_t *)(byte_offset + 0x6a003778), 0);
        store_word_to_pointer_1000d41a((uint32_t *)(byte_offset + 0x6a00377c), 0);
        store_word_to_pointer_1000d41a((uint32_t *)(byte_offset + 0x6a003780), 0);
        slot_count = slot_count - 3;
        byte_offset = byte_offset + 0xc;
      } while (-1 < slot_count);
    }
    for (slot_count = slot_count + 2; -1 < slot_count; slot_count = slot_count - 1) {
      store_word_to_pointer_1000d41a((uint32_t *)(byte_offset + 0x6a003778), 0);
      byte_offset = byte_offset + 4;
    }
  }
  return;
}
