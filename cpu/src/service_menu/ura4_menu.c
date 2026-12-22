/* ---------------------------------------------------------------------------
 * ura4_menu.c — Ura4MenuScreen — URA4 Service Menu Page 4 (Unit 278)
 *
 * Methods (in ROM address order):
 *   ura4_menu_render_and_exec  @ 0x1051f260
 *   ura4_menu_set_exec_armed   @ 0x1051f5f4
 *   ura4_menu_is_exec_armed    @ 0x1051f5fc
 *   ura4_menu_clear_exec_armed @ 0x1051f602
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "capture_param_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "svc_screen_base.h"
#include "ura4_menu.h"
#include "camera_mode_ops_b.h"

/* @k10d ura4_menu_render_and_exec @ 0x1051f260
 * URA4 Service Menu Page 4: render menu rows + execute selected action.
 * Rows: 2=LENS ROM LOAD, 3=LENS ROM SAVE, 4=LENS ROM READ/WRITE, 5=BOARD VER,
 * 6=DUST REDUCTION TEST, 7=DSP CHIP VER.
 * @end */
Ura4MenuScreen * ura4_menu_render_and_exec(Ura4MenuScreen *self, uint32_t unused_2, uint32_t unused_3, void *fmt_arg4)

{
  uint16_t bg_color;
  char exec_armed;
  void *board_ver;
  uint row;
  uint selected_row;
  int row_off;
  uint8_t *style_bytes;
  uint16_t *style_words;
  /* stock frame offsets 0x88..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t style_raw[3];
    uint8_t pad_0_[24];
    int reserved_64;
    uint8_t pad_1_[8];
    uint8_t text_buf[80];
  } frame_;

  (void)unused_2;
  (void)unused_3;
  style_bytes = (uint8_t *)frame_.style_raw;
  style_words = (uint16_t *)frame_.style_raw;
  selected_row = self->cursor_row;
  exec_armed = (char)ura4_menu_is_exec_armed(self);
  if (exec_armed != '\0') {
    svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
    if (selected_row == URA4_ROW_LENS_LOAD) {
      eeprom_svc_save_lens_csv(self->svc_ctx, (void *)(0x105d6e3c/*ROM*/));
      eeprom_svc_load_verify_lens_csv(self->svc_ctx, (void *)(0x105d6e4c/*ROM*/));
    }
    else if (selected_row == URA4_ROW_LENS_SAVE) {
      eeprom_svc_save_lens_csv(self->svc_ctx, (void *)(0x105d6e5c/*ROM*/));
    }
    else if (selected_row == URA4_ROW_BOARD_VER) {
      board_ver = (void *)(uintptr_t)get_cached_high_nibble();
      format_string_to_buffer_10545140(frame_.text_buf, (char *)0x105d6e6c/*ROM*/, board_ver, fmt_arg4);
      style_words[1] = 7;
      style_words[3] = 0xff;
      style_bytes[0xb] = 0;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 2, frame_.text_buf, style_words[1], style_words[3], (char)style_bytes[0xb]);
      check_kernel_call_success_10459fea(0x7d0);
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
    }
    else if (selected_row == URA4_ROW_DUST_TEST) {
      style_words[1] = 0;
      style_words[3] = 0xff;
      style_bytes[0xb] = 0xd;
      svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 2, (byte *)(0x105d6e80/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
      row_off = cpucom_cam_ctrl_mgr_instance();
      init_and_start_timer_object(*(uint32_t *)(row_off + 8));
    }
    else if (selected_row == URA4_ROW_DSP_VER) {
      svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)self));
      svc_menu_display_dispatch(self->svc_ctx, 3, 0, __frv_reg_unset(7));
      check_kernel_call_success_10459fea(0x7d0);
    }
  }
  for (row = URA4_ROW_LENS_LOAD; row <= URA4_ROW_DSP_VER; row++) {
    style_words[1] = 7;
    style_words[3] = 0xff;
    style_bytes[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(row & 0xffff), 0, (byte *)(0x105d6e9c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  }
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), (uint32_t)(selected_row & 0xffff), 0, (byte *)(0x105d6ea0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0xd;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 1, 7, (byte *)(0x105d6ea4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  row_off = (int)(selected_row * 2);
  bg_color = *(uint16_t *)(DAT_105b2df0/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 2, 2, (byte *)(0x105d6eb4/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  bg_color = *(uint16_t *)(DAT_105b2e04/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 3, 2, (byte *)(0x105d6ed0/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  bg_color = *(uint16_t *)(DAT_105b2e18/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 4, 2, (byte *)(0x105d6eec/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  bg_color = *(uint16_t *)(DAT_105b2e2c/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 5, 2, (byte *)(0x105d6f08/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  bg_color = *(uint16_t *)(DAT_105b2e40/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 6, 2, (byte *)(0x105d6f24/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  bg_color = *(uint16_t *)(DAT_105b2e54/*ROM*/ + row_off);
  style_words[1] = 7;
  style_words[3] = bg_color;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 7, 2, (byte *)(0x105d6f40/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 2, (byte *)(0x105d6f5c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 8, (byte *)(0x105d6f64/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 1;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 0x12, (byte *)(0x105d6f6c/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  style_words[1] = 7;
  style_words[3] = 0xff;
  style_bytes[0xb] = 0;
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)self), 8, 0x16, (byte *)(0x105d6f74/*ROM*/), style_words[1], style_words[3], (char)style_bytes[0xb]);
  ura4_menu_clear_exec_armed(self);
  return self;
}

/* @k10d ura4_menu_set_exec_armed @ 0x1051f5f4
 * URA4 menu: set exec_armed flag at +0x50 to 1.
 * @end */
void ura4_menu_set_exec_armed(Ura4MenuScreen *self)

{
  self->exec_armed = 1;
}

/* @k10d ura4_menu_is_exec_armed @ 0x1051f5fc
 * URA4 menu: read exec_armed flag at +0x50.
 * @end */
uint8_t ura4_menu_is_exec_armed(Ura4MenuScreen *self)

{
  return self->exec_armed;
}

/* @k10d ura4_menu_clear_exec_armed @ 0x1051f602
 * URA4 menu: clear exec_armed flag at +0x50 to 0.
 * @end */
void ura4_menu_clear_exec_armed(Ura4MenuScreen *self)

{
  self->exec_armed = 0;
}
