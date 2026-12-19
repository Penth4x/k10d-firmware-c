/* @k10d glyph_draw @ 0x10492fde
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed render_char_sequence)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Iterates a null-terminated byte sequence, maps each byte to a table entry, and passes
 *   it to a per-item draw routine.
 * summary:
 *   Calls ptr_vec_clear on param_1+0x18 to prepare the context. For each non-
 *   zero byte in param_2, it computes a pointer into the table at DAT_80048f7c (base +
 *   4*(byte-0x20)) and passes it to ptr_vec_push_back. Finally, it sets the
 *   byte at param_1+9 to 1. The specific nature of the table entries and the draw routine
 *   is not determinable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void glyph_draw(void *ctx, byte *glyph_str)
{
  byte cur_glyph;
  uint glyph_code;
  int offset_steps;
  void *table_entry;

  ptr_vec_clear((PtrVec *)((int)ctx + 0x18));
  if (glyph_str != (byte *)0x0) {
    cur_glyph = *glyph_str;
    while (glyph_code = (uint)cur_glyph, glyph_code != 0) {
      offset_steps = 0;
      table_entry = (void *)((uintptr_t)(_DAT_80048f7c/*SDRAM*/));
      if (0x20 < glyph_code) {
        do {
          offset_steps = offset_steps + 1;
          table_entry = (void *)((int)table_entry + 4);
        } while (offset_steps < (int)(glyph_code - 0x20));
      }
      ptr_vec_push_back((PtrVec *)((int)ctx + 0x18), table_entry);
      glyph_str = glyph_str + 1;
      if (glyph_str == (byte *)0x0) break;
      cur_glyph = *glyph_str;
    }
  }
  *(uint8_t *)((int)ctx + 9) = 1;
  return;
}
