/* @k10d format_and_register_menu_item_10382b60 @ 0x10382b60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats the hundreds and tens digits of param_2 into a buffer at 0x8001959c using
 *   string templates.
 * summary:
 *   The function extracts the hundreds digit (clamped to 0x63) and tens digit from param_2.
 *   It selects a base string pointer (0x105590a4 or 0x105590ac) based on whether the tens
 *   digit is zero, then calls format_string_to_buffer_10545140 to write the components into
 *   the buffer. It subsequently calls count_string_bytes and copy_string_with_limit to
 *   adjust the buffer content, and finally passes the buffer to gui_glyph_text_draw via a handle
 *   from menu_item_register.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_and_register_menu_item_10382b60(int menu_id, int value)

{
  int str_len;
  char *fmt_str;
  int hundreds_digit;
  int tens_digit;

  /* hundreds digit: (value / 100) & 0xffff, clamped to 99 */
  hundreds_digit = (value / 100) & 0xffff;
  if (hundreds_digit > 99) {
    hundreds_digit = 99;
  }

  /* tens digit: (value % 100 & 0xffff) / 10 */
  tens_digit = ((value % 100) & 0xffff) / 10;

  /* select format string based on whether tens digit is zero */
  if (tens_digit == 0) {
    fmt_str = (char *)0x105590ac/*ROM*/;
  }
  else {
    fmt_str = (char *)0x105590a4/*ROM*/;
  }

  format_string_to_buffer_10545140((uint8_t *)0x8001959c/*SDRAM*/, fmt_str,
                                   (void *)hundreds_digit, (void *)tens_digit);

  str_len = count_string_bytes((char *)0x8001959c/*SDRAM*/);
  copy_string_with_limit((char *)0x8001959c/*SDRAM*/, (void *)0x105590b0/*ROM*/, 5 - str_len);

  {
    void *handle = (void *)menu_item_register(menu_id,0x3090007);
    gui_glyph_text_draw(handle, (byte *)0x8001959c/*SDRAM*/);
  }
}
