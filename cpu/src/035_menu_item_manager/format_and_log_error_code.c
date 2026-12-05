/* @k10d format_and_log_error_code @ 0x1038e2ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Formats a status code into a message string and logs it to a buffer and object.
 * summary:
 *   The function calls compute_aspect_ratio_components to retrieve two status values
 *   (ppuStack_c and ppuStack_10) based on param_2 and param_3. It then selects a specific
 *   error message string from a table (0x10559f4c-0x10559f84) based on the values of these
 *   status codes, using arithmetic (division/modulo by 10) for one case. It formats this
 *   message into a local buffer using format_string_to_buffer_10545140, appends a second
 *   fixed message, and then writes the combined result to a global buffer at 0x8001981c.
 *   Finally, it retrieves an object via menu_item_register, updates it with the buffer
 *   content via glyph_draw, and makes a virtual call on that object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void format_and_log_error_code(int menu_item_id, uint status_code, uint ***sub_status)

{
  int buf_len;
  void *menu_item;
  char *msg_str;
  uint ***out_second;
  int *out_first_addr;
  uint8_t out_first_slot[4];
  char msg_buf[10];
  uint8_t alloc_flag;
  uint **out_second_val;
  uint **out_first_val;

  out_first_addr = (int *)out_first_slot;
  alloc_one_byte_if_null_10409cf6(&alloc_flag);
  out_second_val = (uint **)0x0;
  out_first_val = (uint **)0x0;
  out_second = &out_second_val;
  *out_first_addr = (int)&out_first_val;
  compute_aspect_ratio_components(&alloc_flag, status_code, (uint)sub_status,
                                  (uint *)out_second, (uint *)*out_first_addr);
  if (((uint ***)out_first_val == (uint ***)0x0) ||
     (out_second = (uint ***)out_second_val, (uint ***)out_second_val == (uint ***)0x0)) {
    msg_str = (char *)0x10559f4c/*ROM*/;
  }
  else if ((uint ***)out_first_val == (uint ***)0x1) {
    if (out_second_val < (uint ***)0x186a0) {
      msg_str = (char *)0x10559f5c/*ROM*/;
      sub_status = (uint ***)out_second_val;
    }
    else {
      msg_str = (char *)0x10559f54/*ROM*/;
    }
  }
  else if ((uint ***)out_first_val == (uint ***)0xa) {
    if ((uint ***)out_second_val == (uint ***)0x1) {
      msg_str = (char *)0x10559f60/*ROM*/;
    }
    else {
      msg_str = (char *)0x10559f68/*ROM*/;
      sub_status = (uint ***)((uint)out_second_val / 10);
      out_second = (uint ***)((uint)out_second_val % 10);
    }
  }
  else {
    if ((uint ***)out_second_val != (uint ***)0x1) goto LAB_1038e3fa;
    if (out_first_val < (uint ***)0x2710) {
      msg_str = (char *)0x10559f78/*ROM*/;
      sub_status = (uint ***)out_first_val;
    }
    else {
      msg_str = (char *)0x10559f70/*ROM*/;
    }
  }
  format_string_to_buffer_10545140(msg_buf, msg_str, sub_status, out_second);
LAB_1038e3fa:
  format_string_to_buffer_10545140((uint8_t *)0x8001981c/*SDRAM*/, (char *)0x10559f80/*ROM*/,
                                   sub_status, out_second);
  buf_len = count_string_bytes(msg_buf);
  copy_string_with_limit((char *)0x8001981c/*SDRAM*/, msg_buf, buf_len);
  buf_len = count_string_bytes(msg_buf);
  copy_string_with_limit((char *)0x8001981c/*SDRAM*/, (void *)0x10559f84/*ROM*/, 6 - buf_len);
  menu_item = (void *)menu_item_register(menu_item_id,0x3130011);
  glyph_draw(menu_item, (byte *)0x8001981c/*SDRAM*/);
  {
    int vtbl_base = *(int *)((int)menu_item + 0xc);
    int this_adj = *(short *)(vtbl_base + 8);  /* 16-bit this-adjustment, sign-extended */
    ((vtbl_entry *)vtbl_base)[1].fn((int)menu_item + this_adj, 1);
  }
  free_heap_if_flagged_10409d0a(&alloc_flag, 2);
  return;
}
