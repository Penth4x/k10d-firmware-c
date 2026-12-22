/* ---------------------------------------------------------------------------
 * lens_rom_editor.c — LensRomEditor — URA4 LENS ROM READ/WRITE hex editor (Unit 278)
 *
 * Methods (in ROM address order):
 *   lens_rom_editor_new              @ 0x1051f60a
 *   lens_rom_editor_delete           @ 0x1051f682
 *   lens_rom_editor_get_instance     @ 0x1051f6ba
 *   lens_rom_editor_handle_input     @ 0x1051f6ec
 *   lens_rom_editor_on_enter         @ 0x1051f9d2
 *   lens_rom_editor_on_exit          @ 0x1051fa00
 *   lens_rom_editor_render_and_exec  @ 0x1051fa1e
 *   lens_rom_editor_set_exec_armed   @ 0x1051ff6e
 *   lens_rom_editor_is_exec_armed    @ 0x1051ff76
 *   lens_rom_editor_clear_exec_armed @ 0x1051ff7c
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "svc_screen_base.h"
#include "lens_rom_editor.h"

/* @k10d lens_rom_editor_new @ 0x1051f60a
 * name: verified (ROM-verified: Lens ROM Editor constructor, vtable 0x105d6fa0, 0x88 bytes)
 * unit: 278_sr_calibration_ui
 * purpose:
 *   Constructor of class cls_105d6fa0 (Lens ROM Editor).
 *   Heap-allocates the object when this is NULL, initializes it, returns it.
 * @end */
int lens_rom_editor_new(LensRomEditor *self)

{
  if ((self != (LensRomEditor *)0x0) ||
     (self = (LensRomEditor *)heap_alloc((void *)0x88), self != (LensRomEditor *)0x0)) {

    svc_screen_base_new((SvcScreenBase *)(uintptr_t)((cls_105b2e98 *)self));
    self->vtable = 0x105d6fa0u;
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
    self->field_7c = 0;
    self->field_7d = 0;
    self->field_7e = 0;
    self->field_80 = 0;
    self->xfer_byte = 0;
  }
  return (int)self;
}

/* @k10d lens_rom_editor_delete @ 0x1051f682
 * name: verified (ROM-verified: Lens ROM Editor destructor, vtable 0x105d6fa0)
 * unit: 278_sr_calibration_ui
 * purpose:
 *   Deleting destructor of class cls_105d6fa0 (Lens ROM Editor).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
void lens_rom_editor_delete(LensRomEditor *self, uint flags)

{

  if (self != (LensRomEditor *)0x0) {
    self->vtable = 0x105d6fa0u;
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d lens_rom_editor_get_instance @ 0x1051f6ba
 * Get or create singleton LENS ROM READ/WRITE Hex Editor instance (cls_105d6fa0).
 * @end */
uint32_t lens_rom_editor_get_instance(void)

{
  if (iRam8005a2b8 == 0) {
    iRam8005a2b8 = 1;
     lens_rom_editor_new((LensRomEditor *)0x8005a230/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800133e4/*SDRAM*/);
  }
  return 0x8005a230/*SDRAM*/;
}

/* @k10d lens_rom_editor_handle_input @ 0x1051f6ec
 * Handle input for LENS ROM READ/WRITE Hex Editor: OK/MENU/e-dial navigation.
 * @end */
int lens_rom_editor_handle_input(LensRomEditor *self, int event_type, int *input_evt)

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
              state_result = get_or_create_singleton_1051f11c();
              *(uint32_t *)(state_result + 0x44) = 4;
              return state_result;
            }

            int dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
            if (dial_delta < 1) {
              dial_delta = input_evt_dial_delta(input_evt, DIAL_MAIN);
              if (-1 < dial_delta) {
                return (int)self;
              }

              row_table_val = *(int *)(cursor_row * 4 + LENS_ROM_ROW_TABLE);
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
              row_table_val = *(int *)(cursor_row * 4 + LENS_ROM_ROW_TABLE);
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
            row_table_val = *(int *)(cursor_row * 4 + LENS_ROM_ROW_TABLE);
            if ((row_table_val != 6) && (row_table_val != 7)) {
              return (int)self;
            }
            lens_rom_editor_set_exec_armed(self);
          }
        } else {
          row_table_val = *(int *)(cursor_row * 4 + LENS_ROM_ROW_TABLE);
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
              self->data_col = 1;
            } else {
              self->data_col = data_col + -1;
            }
          }
        }
      } else {
        row_table_val = *(int *)(cursor_row * 4 + LENS_ROM_ROW_TABLE);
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
          if (data_col < 1) {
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

  state_result = (uint32_t)(lens_rom_editor_render_and_exec(self));
  return state_result;
}

/* @k10d lens_rom_editor_on_enter @ 0x1051f9d2
 * Initialize LENS ROM READ/WRITE Hex Editor on enter: set fields, enable display,
 * clear exec_armed, zero cursor_row, render.
 * @end */
int lens_rom_editor_on_enter(LensRomEditor *self)

{

  svc_screen_reset_repeat((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_enable_display((SvcScreenBase *)(uintptr_t)(self));
  lens_rom_editor_clear_exec_armed(self);
  self->cursor_row = 0;
  lens_rom_editor_render_and_exec(self);
  return (int)self;
}

/* @k10d lens_rom_editor_on_exit @ 0x1051fa00
 * LENS ROM READ/WRITE Hex Editor on exit: trigger SR cal transfer, call helper.
 * @end */
void lens_rom_editor_on_exit(LensRomEditor *self)

{
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)self));
}

/* @k10d lens_rom_editor_render_and_exec @ 0x1051fa1e
 * Render LENS ROM READ/WRITE Hex Editor: display ADDR/DATA/READ/WRITE rows,
 * execute EEPROM read/write if armed.
 * @end */
LensRomEditor * lens_rom_editor_render_and_exec(LensRomEditor *self)

{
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
  exec_armed = lens_rom_editor_is_exec_armed(self);
  if (exec_armed != 0) {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
    self->xfer_offset = (self->addr_nibbles[3] & 0xfU) << 12 |
                        (self->addr_nibbles[2] & 0xffU) << 8 |
                        (self->addr_nibbles[1] & 0xfffU) << 4 |
                        (self->addr_nibbles[0] & 0xffffU);
    self->xfer_size = 1;
    self->xfer_buf_ptr = (uint32_t)(uintptr_t)&self->xfer_byte;
    if (active_row == 6) {
      svc_eeprom_raw_read(self->svc_ctx, &self->xfer_offset, 1);
      self->data_nibbles[1] = (uint32_t)self->xfer_byte >> 4;
      self->data_nibbles[0] = (uint32_t)self->xfer_byte & 0xfU;
    }
    else if (active_row == 7) {
      self->xfer_byte = (uint8_t)((self->data_nibbles[1] << 4) | self->data_nibbles[0]);
      svc_eeprom_raw_write(self->svc_ctx, &self->xfer_offset, 1);
    }
  }

  for (row_iter = 0; row_iter < 5; row_iter++) {
    row_idx = *(uint *)(row_iter * 4 + LENS_ROM_ROW_TABLE);
    style_words[1] = 7;
    style_words[3] = 0xff;
    style_bytes[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(row_idx & 0xffff), 0, (byte *)(0x105d6fe8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  }
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(active_row & 0xffff), 0, (byte *)(0x105d6fec/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 3, 0x12, (byte *)(0x105d6ff0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 3, (uint32_t)(0x15U - (uint)addr_col & 0xffff), (byte *)(0x105d6ff8/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 5, 0x12, (byte *)(0x105d6ffc/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 5, (uint32_t)(0x13U - (uint)data_col & 0xffff), (byte *)(0x105d7000/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 0;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 1, 3, (byte *)(0x105d7004/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7018/*ROM*/, (void *)0x3, (void *)0x105d7004/*ROM*/);
  row_off = (int)(active_row * 2);
  bg_color = *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7020/*ROM*/, (void *)self->addr_nibbles[3], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 12] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7028/*ROM*/, (void *)self->addr_nibbles[2], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 8] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7030/*ROM*/, (void *)self->addr_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col + 4] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x14, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7038/*ROM*/, (void *)self->addr_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 2) ? _frm.highlight_tbl[addr_col] : *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 0x15, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7040/*ROM*/, (void *)0x15, _frm.text_buf);
  bg_color = *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 2, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7048/*ROM*/, (void *)self->data_nibbles[1], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col + 4] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x12, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  format_string_to_buffer_10545140(_frm.text_buf, (char *)0x105d7050/*ROM*/, (void *)self->data_nibbles[0], _frm.text_buf);
  bg_color = (active_row == 4) ? _frm.highlight_tbl[data_col] : *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 0x13, _frm.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e40/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 6, 2, (byte *)(0x105d7058/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  bg_color = *(uint16_t *)(DAT_105b2e54/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 7, 2, (byte *)(0x105d7060/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 2, (byte *)(0x105d7068/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 8, (byte *)(0x105d7070/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);

  lens_rom_editor_clear_exec_armed(self);
  return self;
}

/* @k10d lens_rom_editor_set_exec_armed @ 0x1051ff6e
 * LENS ROM READ/WRITE Hex Editor: set exec_armed flag at +0x58 to 1.
 * @end */
void lens_rom_editor_set_exec_armed(LensRomEditor *self)

{
  self->exec_armed = 1;
}

/* @k10d lens_rom_editor_is_exec_armed @ 0x1051ff76
 * LENS ROM READ/WRITE Hex Editor: read exec_armed flag at +0x58.
 * @end */
uint8_t lens_rom_editor_is_exec_armed(LensRomEditor *self)

{
  return self->exec_armed;
}

/* @k10d lens_rom_editor_clear_exec_armed @ 0x1051ff7c
 * LENS ROM READ/WRITE Hex Editor: clear exec_armed flag at +0x58 to 0.
 * @end */
void lens_rom_editor_clear_exec_armed(LensRomEditor *self)

{
  self->exec_armed = 0;
}
