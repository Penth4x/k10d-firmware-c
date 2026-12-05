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

void format_and_register_menu_item_103898da(int menu_id, uint value, void *value_ptr, void *reserved_ptr)

{
  uint pair_diff;
  void *fmt_arg;
  char *fmt_str;
  byte zero_flag;
  byte null_flag;
  uint64_t float_hi;
  byte local_byte;

  alloc_one_byte_if_null_10409cf6(&local_byte);
  fmt_arg = value_ptr;
  pair_diff = compute_pair_difference_10409f4a(&local_byte, value, (uint)value_ptr);
  if (value == 0) {
    fmt_str = (char *)0x1055986c/*ROM*/;
  }
  else {
    zero_flag = 0;
    null_flag = value_ptr == 0;
    if ((bool)null_flag) {
      fmt_str = (char *)0x10559874/*ROM*/;
    }
    else {
      pack_lens_fw_update_word(pair_diff, 0x461c3c00);
      if ((zero_flag | null_flag) == 1) {
        float_hi = convert_signed_byte_to_unsigned(pair_diff);
        fmt_arg = (void *)0x3fb99999;
        reserved_ptr = (void *)0x9999999a;
        compute_lens_fw_block_offset_10544502((uint)((ulonglong)float_hi >> 0x20), (void *)float_hi, 0x3fb99999);
        if (zero_flag == 0) {
          pack_lens_fw_update_word(pair_diff, 0x41200000);
          if (zero_flag == 0) {
            fmt_arg = (void *)count_leading_zeros(pair_diff);
            fmt_str = (char *)0x10559898/*ROM*/;
          }
          else {
            fmt_arg = (void *)count_leading_zeros(pair_diff);
            pair_diff = compute_float_division(pair_diff, 0x41200000);
            pair_diff = count_leading_zeros(pair_diff);
            reserved_ptr = (void *)(pair_diff % 10);
            fmt_str = (char *)0x1055988c/*ROM*/;
          }
        }
        else {
          fmt_str = (char *)0x10559884/*ROM*/;
        }
      }
      else {
        fmt_str = (char *)0x1055987c/*ROM*/;
      }
    }
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197ab/*SDRAM*/, fmt_str, fmt_arg, reserved_ptr);
  fmt_arg = (void *)menu_item_register(menu_id,0x3100014);
  glyph_draw(fmt_arg, (byte *)0x800197ab/*SDRAM*/);
  set_struct_fields_and_flag(fmt_arg, 0x90, 2);
  free_heap_if_flagged_10409d0a(&local_byte, 2);
  return;
}
