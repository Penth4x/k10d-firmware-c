/* @k10d format_two_menu_items @ 0x1038a7ce
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats two signed integer parameters into fixed-length strings using a helper
 *   function.
 * summary:
 *   The function validates and normalizes two integer inputs (param_2 and param_3),
 *   handling negative values and out-of-range cases by selecting specific string pointers
 *   and adjusting the value. It calls format_string_to_buffer_10545140 twice to write the
 *   formatted results to memory locations 0x800197c2 and 0x800197c5, then updates state via
 *   menu_item_register and gui_glyph_text_draw. The logic suggests a display or logging routine for
 *   two numeric values, possibly related to camera settings or status indicators.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_two_menu_items(int menu_id, void *first_value, void *second_value, void *format_arg)

{
  void *register_result;
  char *format_string;
  void *format_value;

  /* Normalize first_value: 1..7 -> identity, -7..-1 -> negate, else -> pass second_value */
  if (((int)first_value < 1) || (7 < (int)first_value)) {
    if (((int)first_value < -7) || (first_value < (void *)0x80000000)) {
      format_string = (char *)0x10559920;
      format_value = second_value;
    }
    else {
      format_string = (char *)0x10559918;
      format_value = (void *)-(int)first_value;
    }
  }
  else {
    format_string = (char *)0x10559910;
    format_value = first_value;
  }

  format_string_to_buffer_10545140((uint8_t *)0x800197c2, format_string, format_value, format_arg);
  register_result = (void *)menu_item_register(menu_id,0x3100038);
  gui_glyph_text_draw(register_result, (byte *)0x800197c2);

  /* Normalize second_value: 1..7 -> identity, -7..-1 -> negate, else -> retain prior format_value */
  if (((int)second_value < 1) || (7 < (int)second_value)) {
    if (((int)second_value < -7) || (second_value < (void *)0x80000000)) {
      format_string = (char *)0x10559934;
    }
    else {
      format_string = (char *)0x1055992c;
      format_value = (void *)-(int)second_value;
    }
  }
  else {
    format_string = (char *)0x10559924;
    format_value = second_value;
  }

  format_string_to_buffer_10545140((uint8_t *)0x800197c5, format_string, format_value, format_arg);
  register_result = (void *)menu_item_register(menu_id,0x3100039);
  gui_glyph_text_draw(register_result, (byte *)0x800197c5);
  return;
}
