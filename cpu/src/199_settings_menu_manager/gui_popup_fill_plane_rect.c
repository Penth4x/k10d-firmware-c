/* @k10d gui_popup_fill_plane_rect @ 0x104952ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_popup_fill_plane_rect(uint32_t raw_self, int fb_offset, int width, int height, ushort stride, byte fill_byte)
{
  int words_per_row;
  uint fill_u32;
  int col_byte;
  int row_off;
  int row_count;
  int dst_base;

  if (width == 0) {
    console_printf((void *)0x105b4ed8/*ROM*/, (void *)fb_offset, (void *)0x0, (void *)height);
  }
  fill_u32 = (uint)fill_byte;
  if (0 < height) {
    words_per_row = (int)(((uint)(width >> 1) >> 0x1e) + width) >> 2;
    row_count = 0;
    row_off = 0;
    do {
      if (0 < words_per_row) {
        col_byte = 0;
        do {
          dst_base = fb_offset + col_byte;
          col_byte = col_byte + 4;
          *(uint *)(dst_base + row_off) = fill_u32 | fill_u32 << 8 | fill_u32 << 0x10 | fill_u32 << 0x18;
        } while (col_byte < words_per_row * 4);
      }
      row_count = row_count + 4;
      row_off = row_off + (stride & 0xfffffffc);
    } while (row_count < height * 4);
  }
}
