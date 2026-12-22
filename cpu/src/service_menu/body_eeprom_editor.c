/* ---------------------------------------------------------------------------
 * body_eeprom_editor.c — BodyEepromEditor — URA3 Body EEPROM READ/WRITE hex editor (Units 185+186)
 *
 * Methods (in ROM address order):
 *   body_eeprom_editor_new              @ 0x10489cd4
 *   body_eeprom_editor_delete           @ 0x10489d50
 *   body_eeprom_editor_get_instance     @ 0x10489d88
 *   body_eeprom_editor_handle_input     @ 0x10489dba
 *   body_eeprom_editor_on_enter         @ 0x1048a0a0
 *   body_eeprom_editor_on_exit          @ 0x1048a0ce
 *   body_eeprom_editor_render_and_exec  @ 0x1048a0ec
 *   body_eeprom_editor_set_exec_armed   @ 0x1048a70c
 *   body_eeprom_editor_is_exec_armed    @ 0x1048a714
 *   body_eeprom_editor_clear_exec_armed @ 0x1048a71a
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "ura3_menu_screen.h"
#include "body_eeprom_editor.h"

/* @k10d body_eeprom_editor_new @ 0x10489cd4
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller constructor, vtable 0x105b3998, 0x88 bytes)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Constructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Heap-allocates the object when this is NULL, initializes all fields to 0, returns it.
 * @end */
int body_eeprom_editor_new(BodyEepromEditor *self)

{
  if ((self != (BodyEepromEditor *)0x0) ||
     (self = (BodyEepromEditor *)heap_alloc((void *)0x88), self != (BodyEepromEditor *)0x0)) {

    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)self));
    self->vtable = 0x105b3998u;
    self->xfer_offset = 0;
    self->xfer_size = 0;
    self->xfer_buf_ptr = 0;
    self->exec_armed = 0;
    self->cursor_row = 0;
    self->addr_col = 0;
    self->data_col = 0;
    self->addr_nibbles[0] = 0;
    self->addr_nibbles[1] = 0;
    self->addr_nibbles[2] = 0;
    self->addr_nibbles[3] = 0;
    self->data_nibbles[0] = 0;
    self->data_nibbles[1] = 0;
    self->data_nibbles[2] = 0;
    self->data_nibbles[3] = 0;
    self->xfer_buf[0] = 0;
    self->xfer_buf[1] = 0;
  }
  return (int)self;
}

/* @k10d body_eeprom_editor_delete @ 0x10489d50
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor controller destructor, vtable 0x105b3998)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Deleting destructor of class cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void body_eeprom_editor_delete(BodyEepromEditor *self, uint flags)

{

  if (self != (BodyEepromEditor *)0x0) {
    self->vtable = 0x105b3998u;
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d body_eeprom_editor_get_instance @ 0x10489d88
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, get-or-create singleton at 0x80048d44)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Get-or-create singleton instance of cls_105b3998 (URA3 Body EEPROM Hex Editor controller) at 0x80048d44.
 * @end */
uint32_t body_eeprom_editor_get_instance(void)

{
  if (iRam80048d44 == 0) {
    iRam80048d44 = 1;
    body_eeprom_editor_new((BodyEepromEditor *)0x80048cbc/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010400/*SDRAM*/);
  }
  return 0x80048cbc/*SDRAM*/;
}

/* @k10d body_eeprom_editor_handle_input @ 0x10489dba
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, handles key/dial input + state transitions)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   Handles input for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Processes key/dial events, updates state counters, renders the screen.
 * @end */
int body_eeprom_editor_handle_input(BodyEepromEditor *self, int event_type, int *input_evt)

{
  int state_result;
  int row_table_val;
  uint32_t cursor_row;
  uint32_t addr_col;
  uint32_t data_col;

  if (event_type != 2) {
    if (event_type != 1) {
      return (int)self;
    }
    return 0;
  }

  cursor_row = self->cursor_row;
  addr_col = self->addr_col;
  data_col = self->data_col;

  state_result = svc_screen_key_repeat_14((SvcScreenBase *)(uintptr_t)((int)self), input_evt);
  if (state_result == 0) {
    state_result = svc_screen_key_repeat_13((SvcScreenBase *)(uintptr_t)((int)self), input_evt);
    if (state_result == 0) {
      state_result = svc_screen_key_repeat_12((SvcScreenBase *)(uintptr_t)((int)self), input_evt);
      if (state_result == 0) {
        state_result = svc_screen_key_repeat_11((SvcScreenBase *)(uintptr_t)((int)self), input_evt);
        if (state_result == 0) {
          state_result = input_evt_key_pressed(input_evt, KEY_OK);
          if (state_result == 0) {
            state_result = input_evt_key_pressed(input_evt, KEY_MENU);
            if (state_result != 0) {
              state_result = (int)(uintptr_t)ura3_menu_get_instance();
              *(uint32_t *)(state_result + 0x44) = 4;
              return state_result;
            }

            int dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
            if (dial_delta < 1) {
              dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
              if (-1 < dial_delta) {
                return (int)self;
              }

              row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
              if (row_table_val == 2) {
                if (addr_col == 2) {
                  if ((int)self->addr_nibbles[2] < 1) {
                    self->addr_nibbles[2] = 3;
                  } else {
                    self->addr_nibbles[2] = self->addr_nibbles[2] + -1;
                  }
                } else if ((int)self->addr_nibbles[addr_col] < 1) {
                  self->addr_nibbles[addr_col] = 0xf;
                } else {
                  self->addr_nibbles[addr_col] = self->addr_nibbles[addr_col] + -1;
                }
              } else {
                if (row_table_val != 4) {
                  return (int)self;
                }
                if ((int)self->data_nibbles[data_col] < 1) {
                  self->data_nibbles[data_col] = 0xf;
                } else {
                  self->data_nibbles[data_col] = self->data_nibbles[data_col] + -1;
                }
              }
            } else {
              row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
              if (row_table_val == 2) {
                if (addr_col == 2) {
                  if ((int)self->addr_nibbles[2] < 3) {
                    self->addr_nibbles[2] = self->addr_nibbles[2] + 1;
                  } else {
                    self->addr_nibbles[2] = 0;
                  }
                } else if ((int)self->addr_nibbles[addr_col] < 0xf) {
                  self->addr_nibbles[addr_col] = self->addr_nibbles[addr_col] + 1;
                } else {
                  self->addr_nibbles[addr_col] = 0;
                }
              } else {
                if (row_table_val != 4) {
                  return (int)self;
                }
                if ((int)self->data_nibbles[data_col] < 0xf) {
                  self->data_nibbles[data_col] = self->data_nibbles[data_col] + 1;
                } else {
                  self->data_nibbles[data_col] = 0;
                }
              }
            }
          } else {
            row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
            if ((row_table_val != 6) && (row_table_val != 7)) {
              return (int)self;
            }
            body_eeprom_editor_set_exec_armed(self);
          }
        } else {
          row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
          if (row_table_val == 2) {
            if (addr_col < 1) {
              self->addr_col = 2;
            } else {
              self->addr_col = addr_col + -1;
            }
          } else {
            if (row_table_val != 4) {
              return (int)self;
            }
            if (data_col < 1) {
              self->data_col = 3;
            } else {
              self->data_col = data_col + -1;
            }
          }
        }
      } else {
        row_table_val = *(int *)(cursor_row * 4 + BODY_EEPROM_ROW_TABLE);
        if (row_table_val == 2) {
          if (addr_col < 2) {
            self->addr_col = addr_col + 1;
          } else {
            self->addr_col = 0;
          }
        } else {
          if (row_table_val != 4) {
            return (int)self;
          }
          if (data_col < 3) {
            self->data_col = data_col + 1;
          } else {
            self->data_col = 0;
          }
        }
      }
    }
    else if (cursor_row < 3) {
      self->cursor_row = cursor_row + 1;
    } else {
      self->cursor_row = 0;
    }
  }
  else if (cursor_row < 1) {
    self->cursor_row = 3;
  } else {
    self->cursor_row = cursor_row + -1;
  }

  state_result = (uint32_t)(body_eeprom_editor_render_and_exec(self));
  return state_result;
}

/* @k10d body_eeprom_editor_on_enter @ 0x1048a0a0
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, on_enter — clears exec_armed + renders screen)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   On-enter handler for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Clears exec_armed flag, enables display output, renders the screen.
 * @end */
int body_eeprom_editor_on_enter(BodyEepromEditor *self)

{

  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(self));
  body_eeprom_editor_clear_exec_armed(self);
  self->cursor_row = 0;
  body_eeprom_editor_render_and_exec(self);
  return (int)self;
}

/* @k10d body_eeprom_editor_on_exit @ 0x1048a0ce
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, on_exit — triggers SR cal transfer + cleanup)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   On-exit handler for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Triggers SR cal transfer + cleanup helper.
 * @end */
void body_eeprom_editor_on_exit(BodyEepromEditor *self)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)self));
}

/* @k10d body_eeprom_editor_render_and_exec @ 0x1048a0ec
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, draws "EEPROM READ/WRITE" title + cursor)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Renders and executes the URA3 Body EEPROM Hex Editor screen.
 *   Draws the title "EEPROM READ/WRITE" (0x105b3a00) and "*" cursor cells (0x105b39e0..0x105b39fc).
 * @end */
BodyEepromEditor * body_eeprom_editor_render_and_exec(BodyEepromEditor *self)

{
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
  exec_armed = (char)body_eeprom_editor_is_exec_armed(self);
  if (exec_armed != '\0') {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
    self->xfer_offset = (self->addr_nibbles[3] & 0xfU) << 12 |
                        (self->addr_nibbles[2] & 0xffU) << 8 |
                        (self->addr_nibbles[1] & 0xfffU) << 4 |
                        (self->addr_nibbles[0] & 0xffffU);
    self->xfer_size = 2;
    self->xfer_buf_ptr = (uint32_t)(uintptr_t)self->xfer_buf;
    if (active_row == 6) {
      svc_eeprom_raw_read(self->svc_ctx, &self->xfer_offset, 0);
      self->data_nibbles[3] = (uint32_t)self->xfer_buf[0] >> 4;
      self->data_nibbles[2] = (uint32_t)self->xfer_buf[0] & 0xfU;
      self->data_nibbles[1] = (uint32_t)self->xfer_buf[1] >> 4;
      self->data_nibbles[0] = (uint32_t)self->xfer_buf[1] & 0xfU;
    }
    else if (active_row == 7) {
      self->xfer_buf[0] = (uint8_t)((self->data_nibbles[3] << 4) | self->data_nibbles[2]);
      self->xfer_buf[1] = (uint8_t)((self->data_nibbles[1] << 4) | self->data_nibbles[0]);
      svc_eeprom_raw_write(self->svc_ctx, &self->xfer_offset, 0);
      svc_eeprom_commit_reload(self->svc_ctx);
    }
  }

  for (row_iter = 0; row_iter < 5; row_iter++) {
    row_idx = *(uint *)(row_iter * 4 + BODY_EEPROM_ROW_TABLE);
    style_words[1] = 7;
    style_words[3] = 0xff;
    style_bytes[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(row_idx & 0xffff), 0, (byte *)(0x105b39e0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  }
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(active_row & 0xffff), 0, (byte *)(0x105b39e4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 3, 0x12, (byte *)(0x105b39e8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 3, (uint32_t)(0x15U - (uint)addr_col & 0xffff), (byte *)(0x105b39f0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 5, 0x12, (byte *)(0x105b39f4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 5, (uint32_t)(0x15U - (uint)data_col & 0xffff), (byte *)(0x105b39fc/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 0;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 1, 5, (byte *)(0x105b3a00/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a14/*ROM*/, (void *)0x5, (void *)0x105b3a00/*ROM*/);
  row_off = (int)(active_row * 2);
  bg_color = *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a1c/*ROM*/, (void *)self->addr_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 12] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a24/*ROM*/, (void *)self->addr_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 8] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a2c/*ROM*/, (void *)self->addr_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 4] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a34/*ROM*/, (void *)self->addr_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a3c/*ROM*/, (void *)0x15, _frm.text_buf);
  bg_color = *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a44/*ROM*/, (void *)self->data_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 12] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a4c/*ROM*/, (void *)self->data_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 8] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a54/*ROM*/, (void *)self->data_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 4] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105b3a5c/*ROM*/, (void *)self->data_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e40/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 6, 2, (byte *)(0x105b3a64/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e54/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 7, 2, (byte *)(0x105b3a6c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 2, (byte *)(0x105b3a74/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 8, (byte *)(0x105b3a7c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  body_eeprom_editor_clear_exec_armed(self);
  return self;
}

/* @k10d body_eeprom_editor_set_exec_armed @ 0x1048a70c
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, sets exec_armed flag at +0x58 = 1)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Sets the exec_armed flag at offset +0x58 to 1 for the URA3 Body EEPROM Hex Editor.
 * @end */
void body_eeprom_editor_set_exec_armed(BodyEepromEditor *self)

{
  self->exec_armed = 1;
}

/* @k10d body_eeprom_editor_is_exec_armed @ 0x1048a714
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, reads exec_armed flag at +0x58)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Reads the exec_armed flag at offset +0x58 for the URA3 Body EEPROM Hex Editor.
 * @end */
uint8_t body_eeprom_editor_is_exec_armed(BodyEepromEditor *self)

{
  return self->exec_armed;
}

/* @k10d body_eeprom_editor_clear_exec_armed @ 0x1048a71a
 * name: verified (ROM-verified: URA3 Body EEPROM Hex Editor, clears exec_armed flag at +0x58 = 0)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Clears the exec_armed flag at offset +0x58 to 0 for the URA3 Body EEPROM Hex Editor.
 * @end */
void body_eeprom_editor_clear_exec_armed(BodyEepromEditor *self)

{
  self->exec_armed = 0;
}
