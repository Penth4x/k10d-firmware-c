/* @k10d body_eeprom_editor_render_and_exec @ 0x1048a0ec
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, draws "EEPROM READ/WRITE" title + cursor)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Renders and executes the URA3 Body EEPROM Hex Editor screen.
 *   Draws the title "EEPROM READ/WRITE" (0x105b3a00) and "*" cursor cells (0x105b39e0..0x105b39fc).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_ctrl.h"
#include "lens_rom_ui.h"

int * body_eeprom_editor_render_and_exec(int *raw_self)

{
  BodyEepromEditor *self = (BodyEepromEditor *)(void *)raw_self;
  struct {   /* the stock frame: SP-0xc4 .. SP+0x0, every local at its stock offset */
    uint8_t style_buf[12];
    uint8_t _pad_c[64];
    uint16_t highlight_tbl[16];
    uint8_t text_buf[80];
    uint8_t _pad_bc[8];
  } _frm;
  uint active_row;
  int addr_col;
  int data_col;
  char exec_armed;
  uint row_idx;
  uint16_t bg_color;
  uint row_iter;
  int row_off;
  uint8_t *style_bytes;
  uint16_t *style_words;

  style_bytes = _frm.style_buf;
  style_words = (uint16_t *)_frm.style_buf;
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

  active_row = *(uint *)(self->cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
  addr_col = (int)self->addr_col;
  data_col = (int)self->data_col;
  exec_armed = (char)body_eeprom_editor_is_exec_armed(raw_self);
  if (exec_armed != '\0') {
    trigger_sr_cal_transfer_104867c0((int)raw_self);
    self->xfer_offset = (self->addr_nibbles[3] & 0xfU) << 12 |
                        (self->addr_nibbles[2] & 0xffU) << 8 |
                        (self->addr_nibbles[1] & 0xfffU) << 4 |
                        (self->addr_nibbles[0] & 0xffffU);
    self->xfer_size = 2;
    self->xfer_buf_ptr = (uint32_t)(uintptr_t)self->xfer_buf;
    if (active_row == 6) {
      svc_eeprom_raw_read((ServiceCtrl *)(uintptr_t)((int)self->svc_ctx), &self->xfer_offset, 0);
      self->data_nibbles[3] = (uint32_t)self->xfer_buf[0] >> 4;
      self->data_nibbles[2] = (uint32_t)self->xfer_buf[0] & 0xfU;
      self->data_nibbles[1] = (uint32_t)self->xfer_buf[1] >> 4;
      self->data_nibbles[0] = (uint32_t)self->xfer_buf[1] & 0xfU;
    }
    else if (active_row == 7) {
      self->xfer_buf[0] = (uint8_t)((self->data_nibbles[3] << 4) | self->data_nibbles[2]);
      self->xfer_buf[1] = (uint8_t)((self->data_nibbles[1] << 4) | self->data_nibbles[0]);
      svc_eeprom_raw_write((ServiceCtrl *)(uintptr_t)((int)self->svc_ctx), &self->xfer_offset, 0);
      svc_eeprom_commit_reload((ServiceCtrl *)(uintptr_t)((int)self->svc_ctx));
    }
  }

  for (row_iter = 0; row_iter < 5; row_iter++) {
    row_idx = *(uint *)(row_iter * 4 + BODY_EEPROM_ROW_TABLE);
    style_words[1] = 7;
    style_words[3] = 0xff;
    style_bytes[0xb] = 0;
    build_and_dispatch_draw_params((int)raw_self, (uint32_t)(row_idx & 0xffff), 0, (byte *)(0x105b39e0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  }
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, (uint32_t)(active_row & 0xffff), 0, (byte *)(0x105b39e4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 3, 0x12, (byte *)(0x105b39e8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 3, (uint32_t)(0x15U - (uint)addr_col & 0xffff), (byte *)(0x105b39f0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 5, 0x12, (byte *)(0x105b39f4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 5, (uint32_t)(0x15U - (uint)data_col & 0xffff), (byte *)(0x105b39fc/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 0;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 1, 5, (byte *)(0x105b3a00/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a14/*ROM*/, (void *)0x5, (void *)0x105b3a00/*ROM*/);
  row_off = (int)(active_row * 2);
  bg_color = *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a1c/*ROM*/, (void *)self->addr_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 12] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a24/*ROM*/, (void *)self->addr_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 8] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a2c/*ROM*/, (void *)self->addr_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 4] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a34/*ROM*/, (void *)self->addr_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 2, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a3c/*ROM*/, (void *)0x15, _frm.text_buf);
  bg_color = *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a44/*ROM*/, (void *)self->data_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 12] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a4c/*ROM*/, (void *)self->data_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 8] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a54/*ROM*/, (void *)self->data_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 4] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a5c/*ROM*/, (void *)self->data_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 4, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e40/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 6, 2, (byte *)(0x105b3a64/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e54/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 7, 2, (byte *)(0x105b3a6c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 8, 2, (byte *)(0x105b3a74/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  build_and_dispatch_draw_params((int)raw_self, 8, 8, (byte *)(0x105b3a7c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  body_eeprom_editor_clear_exec_armed(raw_self);
  return raw_self;
}
