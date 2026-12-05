/* @k10d format_and_render_menu_item_10389774 @ 0x10389774
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats a status message based on two integer parameters and sends it to a fixed SDRAM
 *   buffer.
 * summary:
 *   The function initializes a local structure, calls compute_aspect_ratio_components to
 *   compute two values (ppuStack_c and ppuStack_10) from param_2 and param_3. It then
 *   selects a string pointer from a table at 0x10559830 based on the values of these two
 *   computed integers. The selected string and the computed values are passed to
 *   format_string_to_buffer_10545140 to write into a buffer at 0x800197a4. Finally, it
 *   calls menu_item_register and glyph_draw to process the buffer, likely for transmission
 *   or display.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void format_and_render_menu_item_10389774(int menu_item_id, uint status_code, uint ***status_detail)

{
  int buf_len;
  void *glyph_handle;
  char *fmt_string;
  uint ***fmt_arg2;
  int *pair_addr_slot;
  uint8_t pair_addr_buf[4];
  uint8_t heap_flag;
  uint **ratio_b;
  uint **ratio_a;

  pair_addr_slot = (int *)pair_addr_buf;
  alloc_one_byte_if_null_10409cf6(&heap_flag);
  ratio_b = (uint **)0x0;
  ratio_a = (uint **)0x0;
  fmt_arg2 = &ratio_b;
  *pair_addr_slot = (int)&ratio_a;
  compute_aspect_ratio_components(&heap_flag, status_code, (uint)status_detail,
                                  (uint *)fmt_arg2, (uint *)*pair_addr_slot);
  if (((uint ***)ratio_a == (uint ***)0x0) ||
     (fmt_arg2 = (uint ***)ratio_b, (uint ***)ratio_b == (uint ***)0x0)) {
    fmt_string = (char *)0x10559830/*ROM*/;
  }
  else if ((uint ***)ratio_a == (uint ***)0x1) {
    if (ratio_b < (uint ***)0x186a0) {
      fmt_string = (char *)0x10559840/*ROM*/;
      status_detail = (uint ***)ratio_b;
    }
    else {
      fmt_string = (char *)0x10559838/*ROM*/;
    }
  }
  else if ((uint ***)ratio_a == (uint ***)0xa) {
    if ((uint ***)ratio_b == (uint ***)0x1) {
      fmt_string = (char *)0x10559844/*ROM*/;
    }
    else {
      fmt_string = (char *)0x1055984c/*ROM*/;
      status_detail = (uint ***)((uint)ratio_b / 10);
      fmt_arg2 = (uint ***)((uint)ratio_b % 10);
    }
  }
  else {
    if ((uint ***)ratio_b != (uint ***)0x1) goto LAB_10389882;
    if (ratio_a < (uint ***)0x2710) {
      fmt_string = (char *)0x1055985c/*ROM*/;
      status_detail = (uint ***)ratio_a;
    }
    else {
      fmt_string = (char *)0x10559854/*ROM*/;
    }
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197a4/*SDRAM*/, fmt_string, status_detail, fmt_arg2);
LAB_10389882:
  buf_len = count_string_bytes((char *)0x800197a4/*SDRAM*/);
  copy_string_with_limit((char *)0x800197a4/*SDRAM*/, (void *)0x10559864/*ROM*/, 6 - buf_len);
  glyph_handle = (void *)menu_item_register(menu_item_id,0x3100013);
  glyph_draw(glyph_handle, (byte *)0x800197a4/*SDRAM*/);
  free_heap_if_flagged_10409d0a(&heap_flag, 2);
  return;
}
