/* @k10d format_and_register_menu_item_103898da @ 0x103898da
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats a numeric parameter into a string and writes it to a fixed SDRAM address.
 * summary:
 *   The function initializes a local buffer, converts the input parameters into a formatted
 *   string (handling zero, null, and floating-point cases), and writes the result to SDRAM
 *   at 0x800197ab. It then calls helper functions to process the written data. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lib911_fcmp.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_and_register_menu_item_103898da(int menu_id, uint value, void *value_ptr, void *reserved_ptr)

{
  uint pair_diff;
  void *fmt_arg;
  char *fmt_str;
  byte local_byte;

  alloc_one_byte_if_null_10409cf6(&local_byte);
  fmt_arg = value_ptr;
  pair_diff = compute_pair_difference_10409f4a(&local_byte, value, (uint)value_ptr);
  /* stock branches on the condition codes __cmpf/__cmpd leave (C = a < b, Z = a == b) */
  if (value == 0) {
    fmt_str = (char *)0x1055986c/*ROM*/;
  }
  else if (value_ptr == 0) {
    fmt_str = (char *)0x10559874/*ROM*/;
  }
  else if (lib911_fcmp(pair_diff, 0x461c3c00) > 0) {          /* > 9999.0: bls not taken */
    fmt_str = (char *)0x1055987c/*ROM*/;
  }
  else {
    union { uint32_t u; float f; } fv;
    fv.u = pair_diff;
    if ((double)fv.f < 0.1) {                                    /* stock: __ftod; __cmpd vs 0x3fb999999999999a; bnc */
      fmt_str = (char *)0x10559884/*ROM*/;                      /* < 0.1: bnc not taken */
    }
    else if (lib911_fcmp(pair_diff, 0x41200000) < 0) {         /* < 10.0: one decimal */
      fmt_arg = (void *)count_leading_zeros(pair_diff);         /* __ftoi */
      reserved_ptr = (void *)((uint)count_leading_zeros(compute_float_division(pair_diff, 0x41200000)) % 10);  /* __mulf */
      fmt_str = (char *)0x1055988c/*ROM*/;
    }
    else {
      fmt_arg = (void *)count_leading_zeros(pair_diff);
      fmt_str = (char *)0x10559898/*ROM*/;
    }
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197ab/*SDRAM*/, fmt_str, fmt_arg, reserved_ptr);
  fmt_arg = (void *)menu_item_register(menu_id,0x3100014);
  gui_glyph_text_draw(fmt_arg, (byte *)0x800197ab/*SDRAM*/);
  gui_glyph_text_set_mode_and_flag(fmt_arg, 0x90, 2);
  free_heap_if_flagged_10409d0a(&local_byte, 2);
  return;
}
