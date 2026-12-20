/* @k10d format_and_log_buffer_state @ 0x10389a84
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats a status message based on buffer pointers and logs it to a fixed SDRAM
 *   location.
 * summary:
 *   The function initializes a local structure and calls
 *   compute_division_quotient_remainder to populate it with data from param_3. It then
 *   selects a string pointer from a set of constants (0x105598a0-0x105598c8) based on the
 *   values of the populated pointers. It calls format_string_to_buffer_10545140 to write
 *   this message to the SDRAM address 0x800197b2, followed by copy_string_with_limit to
 *   append a length or terminator. Finally, it retrieves an object via menu_item_register
 *   and passes the SDRAM buffer to gui_glyph_text_draw, likely for further processing or
 *   transmission.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_and_log_buffer_state(int menu_item_id, uint divisor, void *source_ptr)

{
  int str_len;
  void *fmt_arg3;
  char *msg_str;
  void **fmt_arg4;
  int *slot_ptr;
  uint8_t slot_buf[4];
  uint8_t alloc_flag;
  void *quot_out;
  void **rem_out;

  slot_ptr = (int *)slot_buf;
  alloc_one_byte_if_null_10409cf6(&alloc_flag);
  quot_out = (void *)0x0;
  rem_out = (void **)0x0;
  fmt_arg4 = &quot_out;
  *slot_ptr = (int)&rem_out;
  fmt_arg3 = source_ptr;
  compute_division_quotient_remainder(&alloc_flag, divisor, (uint)source_ptr,
                                      (uint *)fmt_arg4, (uint *)*slot_ptr);
  if (source_ptr == 0) {
    msg_str = (char *)0x105598a0/*ROM*/;
  }
  else {
    fmt_arg3 = quot_out;
    if ((quot_out == 0) && (rem_out == (void **)0x0)) {
      msg_str = (char *)0x105598a8/*ROM*/;
    }
    else if (quot_out < (void *)0xa) {
      msg_str = (char *)0x105598b0/*ROM*/;
      fmt_arg4 = rem_out;
    }
    else if (quot_out < (void *)0x3e8) {
      msg_str = (char *)0x105598c4/*ROM*/;
    }
    else {
      msg_str = (char *)0x105598bc/*ROM*/;
    }
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197b2/*SDRAM*/, msg_str, fmt_arg3, fmt_arg4);
  str_len = count_string_bytes((char *)0x800197b2/*SDRAM*/);
  copy_string_with_limit((char *)0x800197b2/*SDRAM*/, (void *)0x105598c8/*ROM*/, 4 - str_len);
  fmt_arg3 = (void *)menu_item_register(menu_item_id,0x3100015);
  gui_glyph_text_draw(fmt_arg3, (byte *)0x800197b2/*SDRAM*/);
  free_heap_if_flagged_10409d0a(&alloc_flag, 2);
  return;
}
