/* @k10d copy_rgb_triplets_from_struct @ 0x10428f3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x10428f4a) overlaps instruction at (ram,0x10428f48)
    */

/* Deinterleaves one colour channel from packed RGB rows into a flat buffer.
 * channel 0: R bytes at src+0x128, channel 1: G at src+0x1a8, channel 2: B at src+0x228.
 * Each channel byte sits at offset 0x98 within a 0x80-byte RGB row. */
void copy_rgb_triplets_from_struct(uint8_t *rgb_row_base, uint8_t *channel_out,
                                   int row_count, int channel_sel)
{
  int src_off;
  int dst_off;
  int rem;

  if (channel_sel == 0) {
    if (0 < row_count) {
      dst_off = 0;
      src_off = 0x128;
      rem = row_count - 3;
      if (2 < rem) {
        do {
          channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
          channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
          channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
          dst_off += 3;
          rem     -= 3;
          src_off += 3;
        } while (-1 < rem);
      }
      for (rem += 2; -1 < rem; rem--) {
        channel_out[dst_off] = rgb_row_base[src_off + 0x98];
        dst_off++;
        src_off++;
      }
    }
  }
  else if (channel_sel == 1) {
    dst_off = 0;
    if (0 < row_count) {
      src_off = 0x1a8;
      rem = row_count - 3;
      if (2 < rem) {
        do {
          channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
          channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
          channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
          dst_off += 3;
          rem     -= 3;
          src_off += 3;
        } while (-1 < rem);
      }
      for (rem += 2; -1 < rem; rem--) {
        channel_out[dst_off] = rgb_row_base[src_off + 0x98];
        dst_off++;
        src_off++;
      }
    }
  }
  else if ((channel_sel == 2) && (dst_off = 0, 0 < row_count)) {
    src_off = 0x228;
    rem = row_count - 3;
    if (2 < rem) {
      do {
        channel_out[dst_off]     = rgb_row_base[src_off + 0x98];
        channel_out[dst_off + 1] = rgb_row_base[src_off + 0x99];
        channel_out[dst_off + 2] = rgb_row_base[src_off + 0x9a];
        dst_off += 3;
        rem     -= 3;
        src_off += 3;
      } while (-1 < rem);
    }
    for (rem += 2; -1 < rem; rem--) {
      channel_out[dst_off] = rgb_row_base[src_off + 0x98];
      dst_off++;
      src_off++;
    }
  }
  return;
}
