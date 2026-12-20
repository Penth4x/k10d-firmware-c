/* @k10d format_and_register_menu_item_1038ac7e @ 0x1038ac7e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Selects a string pointer based on a threshold comparison of param_2 and writes it to
 *   SDRAM via a helper.
 * summary:
 *   The function compares param_2 against NULL and 0x2710 to choose one of three hardcoded
 *   string pointers (0x10559958, 0x10559968, or 0x10559960). It calls
 *   format_string_to_buffer_10545140 to write the selected string and parameters to the
 *   SDRAM address 0x800197cd. It then calls menu_item_register with param_1 and passes the
 *   result to gui_glyph_text_draw along with the SDRAM address. The specific role of the strings and
 *   the SDRAM location is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_and_register_menu_item_1038ac7e(int menu_item_id, void *field_value, uint32_t unused_param, void *format_arg)

{
  void *registered_handle;
  char *selected_string;

  if (field_value == 0) {
    selected_string = (char *)0x10559958/*ROM*/;
  }
  else if (field_value < (void *)0x2710) {
    selected_string = (char *)0x10559968/*ROM*/;
  }
  else {
    selected_string = (char *)0x10559960/*ROM*/;
  }

  format_string_to_buffer_10545140((uint8_t *)0x800197cd/*SDRAM*/, selected_string, field_value, format_arg);
  registered_handle = (void *)menu_item_register(menu_item_id,0x3100041);
  gui_glyph_text_draw(registered_handle, (byte *)0x800197cd/*SDRAM*/);
  return;
}
