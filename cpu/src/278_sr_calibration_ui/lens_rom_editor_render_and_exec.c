/* @k10d lens_rom_editor_render_and_exec @ 0x1051fa1e
 * Render LENS ROM READ/WRITE Hex Editor: display ADDR/DATA/READ/WRITE rows,
 * execute EEPROM read/write if armed.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

int * lens_rom_editor_render_and_exec(int *raw_self)

{
  LensRomEditor *self = (LensRomEditor *)(void *)raw_self;
  struct {   /* the stock frame: SP-0xc8 .. SP+0x0, every local at its stock offset */
    uint8_t style_buf[12];
    uint8_t _pad_c[68];
    uint16_t highlight_tbl[16]; /* stock 0x1051fa28..0x1051fa7c (FP-0x70..-0x50): 4x4 bg-color highlight table */
    uint8_t text_buf[80];
    uint8_t _pad_c0[8];
  } _frm;
  uint16_t bg_color;
  uint active_row;
  int addr_col;
  int data_col;
  int exec_armed;
  uint row_idx;
  uint row_iter;
  int row_off;
  uint8_t *style_bytes;
  uint16_t *style_words;

  style_bytes = _frm.style_buf;
  style_words = (uint16_t *)_frm.style_buf;
  /* Stock 0x1051fa28..0x1051fa7c (dropped by Ghidra due to extsb+addn r14 addressing): */
  _frm.highlight_tbl[0] = 0xff;
  _frm.highlight_tbl[1] = 1;
  _frm.highlight_tbl[2] = 1;
  _frm.highlight_tbl[3] = 1;
  _frm.highlight_tbl[4] = 1;
  _frm.highlight_tbl[5] = 0xff;
  _frm.highlight_tbl[6] = 1;
  _frm.highlight_tbl[7] = 1;
  _frm.highlight_tbl[8] = 1;
  _frm.highlight_tbl[9] = 1;
  _frm.highlight_tbl[10] = 0xff;
  _frm.highlight_tbl[11] = 1;
  _frm.highlight_tbl[12] = 1;
  _frm.highlight_tbl[13] = 1;
  _frm.highlight_tbl[14] = 1;
  _frm.highlight_tbl[15] = 0xff;

  active_row = *(uint *)(self->cursor_row * 4 + LENS_ROM_ROW_TABLE);
  addr_col = (int)self->addr_col;
  data_col = (int)self->data_col;
  exec_armed = lens_rom_editor_is_exec_armed((int)raw_self);
  if (exec_armed != 0) {
    trigger_sr_cal_transfer_104867c0((int)raw_self);
    self->xfer_offset = (self->addr_nibbles[3] & 0xfU) << 12 |
                        (self->addr_nibbles[2] & 0xffU) << 8 |
                        (self->addr_nibbles[1] & 0xfffU) << 4 |
                        (self->addr_nibbles[0] & 0xffffU);
    self->xfer_size = 1;
    self->xfer_buf_ptr = (uint32_t)(uintptr_t)&self->xfer_byte;
    if (active_row == 6) {
      svc_eeprom_raw_read((ServiceCtrl *)(uintptr_t)((int)self->svc_ctx), &self->xfer_offset, 1);
      self->data_nibbles[1] = (uint32_t)self->xfer_byte >> 4;
      self->data_nibbles[0] = (uint32_t)self->xfer_byte & 0xfU;
    }
    else if (active_row == 7) {
      self->xfer_byte = (uint8_t)((self->data_nibbles[1] << 4) | self->data_nibbles[0]);
      svc_eeprom_raw_write((ServiceCtrl *)(uintptr_t)((int)self->svc_ctx), &self->xfer_offset, 1);
    }
  }

  for (row_iter = 0; row_iter < 5; row_iter++) {
    row_idx = *(uint *)(row_iter * 4 + LENS_ROM_ROW_TABLE);
    style_words[1] = 7;
    style_words[3] = 0xff;
    style_bytes[0xb] = 0;
    build_and_dispatch_draw_params((int)raw_self, (uint32_t)(row_idx & 0xffff), 0, (byte *)(0x105d6fe8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  }
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, (uint32_t)(active_row & 0xffff), 0, (byte *)(0x105d6fec/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 3, 0x12, (byte *)(0x105d6ff0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 3, (uint32_t)(0x15U - (uint)addr_col & 0xffff), (byte *)(0x105d6ff8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 5, 0x12, (byte *)(0x105d6ffc/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 5, (uint32_t)(0x13U - (uint)data_col & 0xffff), (byte *)(0x105d7000/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 0;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 1, 3, (byte *)(0x105d7004/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7018/*ROM*/, (void *)0x3, (void *)0x105d7004/*ROM*/);
  row_off = (int)(active_row * 2);
  bg_color = *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7020/*ROM*/, (void *)self->addr_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 12] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7028/*ROM*/, (void *)self->addr_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 8] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7030/*ROM*/, (void *)self->addr_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 4] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7038/*ROM*/, (void *)self->addr_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7040/*ROM*/, (void *)0x15, _frm.text_buf);
  bg_color = *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7048/*ROM*/, (void *)self->data_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 4] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7050/*ROM*/, (void *)self->data_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e40/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 6, 2, (byte *)(0x105d7058/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e54/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 7, 2, (byte *)(0x105d7060/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 8, 2, (byte *)(0x105d7068/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 8, 8, (byte *)(0x105d7070/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  lens_rom_editor_clear_exec_armed(raw_self);
  return raw_self;
}
