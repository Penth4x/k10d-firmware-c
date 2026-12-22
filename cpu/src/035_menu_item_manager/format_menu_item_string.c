/* @k10d format_menu_item_string @ 0x1038b440
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Builds two formatted message strings in SDRAM by selecting ROM templates based on input
 *   flags and appending retrieved values.
 * summary:
 *   The function retrieves several values from param_3 via small accessor functions
 *   (read_first_word_1045c66c, read_byte_at_offset_two, etc.) and selects one of multiple
 *   string templates located in ROM (0x10559984-0x105599fc) based on param_2, param_4, and
 *   param_5. It uses format_string_to_buffer_10545140 to write the formatted result to two
 *   SDRAM buffers (0x800197d8 and 0x800197e3). Finally, it passes these buffers to
 *   gui_glyph_text_draw via a handle obtained from menu_item_register, likely for display or
 *   transmission.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void format_menu_item_string(int item_data_base,int item_index,uint16_t *config_block,uint status_word,char has_suffix)

{
  uint16_t *first_word;
  uint16_t *fmt_arg2;
  uint16_t *byte_at_3;
  int reg_1045c808;
  uint reg_1045c808_masked;
  uint16_t *fmt_arg2_suffix;
  uint16_t *fmt_arg3_suffix;
  void *glyph_handle;
  char *template_ptr;
  uint16_t *fmt_arg1;
  uint16_t *status_word_as_ptr;
  uint *scratch_word;
  uint32_t scratch_buf [1];
  uint8_t suffix_buf [3];
  byte byte_val;
  byte byte_at_6;

  scratch_word = (uint *)scratch_buf;
  *scratch_word = 0;
  fmt_arg1 = config_block;
  status_word_as_ptr = (uint16_t *)status_word;
  first_word = (uint16_t *)(uintptr_t)read_first_word_1045c66c(config_block);
  byte_val = read_byte_at_offset_two(config_block);
  fmt_arg2 = (uint16_t *)(uint)byte_val;
  byte_val = read_byte_at_offset_three(config_block);
  byte_at_3 = (uint16_t *)(uint)byte_val;
  byte_val = read_byte_at_offset_5(config_block);
  reg_1045c808 = FUN_1045c808((int)(config_block));
  if (reg_1045c808 == 0) {
    reg_1045c808_masked = 0xc;
  }
  else {
    reg_1045c808_masked = FUN_1045c808((int)(config_block));
  }
  fmt_arg2_suffix = (uint16_t *)(reg_1045c808_masked & 0xff);
  byte_at_6 = read_byte_at_offset_six(config_block);
  fmt_arg3_suffix = (uint16_t *)(uint)byte_at_6;
  reg_1045c808 = FUN_1045c816((int)(config_block));
  if (status_word == 0) {
    if (item_index == 0) {
      template_ptr = (char *)0x10559984/*ROM*/;
      fmt_arg2 = status_word_as_ptr;
    }
    else {
      template_ptr = (char *)0x10559990/*ROM*/;
      *scratch_word = (uint)byte_at_3;
      fmt_arg1 = first_word;
    }
  }
  else if (status_word == 1) {
    if (item_index == 0) {
      template_ptr = (char *)0x105599a0/*ROM*/;
      fmt_arg2 = status_word_as_ptr;
    }
    else {
      template_ptr = (char *)0x105599ac/*ROM*/;
      *scratch_word = (uint)first_word;
      fmt_arg1 = fmt_arg2;
      fmt_arg2 = byte_at_3;
    }
  }
  else if (item_index == 0) {
    template_ptr = (char *)0x105599bc/*ROM*/;
    fmt_arg2 = status_word_as_ptr;
  }
  else {
    template_ptr = (char *)0x105599c8/*ROM*/;
    *scratch_word = (uint)first_word;
    fmt_arg1 = byte_at_3;
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197d8/*SDRAM*/,template_ptr,fmt_arg1,fmt_arg2,*scratch_word);
  if (has_suffix == '\0') {
    if (item_index == 0) {
      template_ptr = (char *)0x105599d8/*ROM*/;
      fmt_arg2_suffix = fmt_arg1;
      fmt_arg3_suffix = fmt_arg2;
    }
    else {
      template_ptr = (char *)0x105599e0/*ROM*/;
      fmt_arg2_suffix = (uint16_t *)(uint)byte_val;
    }
  }
  else {
    if (reg_1045c808 == 0) {
      template_ptr = (char *)0x105599ec/*ROM*/;
    }
    else {
      template_ptr = (char *)0x105599f0/*ROM*/;
    }
    format_string_to_buffer_10545140(suffix_buf,template_ptr,fmt_arg1,fmt_arg2);
    if (item_index == 0) {
      template_ptr = (char *)0x105599f4/*ROM*/;
      fmt_arg2_suffix = fmt_arg1;
      fmt_arg3_suffix = fmt_arg2;
    }
    else {
      template_ptr = (char *)0x105599fc/*ROM*/;
      *scratch_word = (uint)suffix_buf;
    }
  }
  format_string_to_buffer_10545140((uint8_t *)0x800197e3/*SDRAM*/,template_ptr,fmt_arg2_suffix,fmt_arg3_suffix,*scratch_word);
  glyph_handle = (void *)menu_item_register(item_data_base,0x3100051);
  gui_glyph_text_draw(glyph_handle,(byte *)0x800197d8/*SDRAM*/);
  glyph_handle = (void *)menu_item_register(item_data_base,0x3100052);
  gui_glyph_text_draw(glyph_handle,(byte *)0x800197e3/*SDRAM*/);
  return;
}
