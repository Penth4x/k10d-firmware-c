/* @k10d update_viewfinder_overlay_params @ 0x10369b8c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Updates viewfinder overlay parameters based on a status code and current camera state.
 * summary:
 *   The function reads a status code from 0x800158d4 and maps it to a value (1, 5, 10, 13,
 *   or 16) stored at param_1+0x2b0. It then initializes a local structure and, depending on
 *   flags at 0x80015b08 and 0x80015d00, either calculates and writes overlay coordinates
 *   and a type via dispatch_six_param_object_ops/transform_and_store_value, or updates
 *   fields at param_1+0x74 and param_1+0x78. The use of a lookup table at 0x10557b14 and
 *   the specific parameter offsets suggest this is related to OSD (On-Screen Display) or
 *   viewfinder information rendering.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void update_viewfinder_overlay_params(cls_10557b38 *obj)

{
  uint16_t lookup_half;
  uint8_t overlay_code;
  int status_code;
  uint coord_a;
  uint coord_b;
  uint pair_word0;
  uint32_t pair_word1;
  uint32_t *pair_ptr;
  int loop_idx;
  int loop_prev;
  uint8_t scratch_buf[8];
  uint32_t pair_buf[3];
  uint8_t copy_dst[16];

  status_code = get_setting_0xce_with_refresh((int *)0x800158d4/*SDRAM*/);
  if (status_code == 0) {
    overlay_code = 1;
  }
  else if (status_code == 1) {
    overlay_code = 5;
  }
  else if (status_code == 2) {
    overlay_code = 10;
  }
  else if (status_code == 3) {
    overlay_code = 0xd;
  }
  else if (status_code == 4) {
    overlay_code = 0x10;
  }
  else {
    overlay_code = 1;
  }
  *(uint8_t *)((int)obj + 0x2b0) = overlay_code;
  pair_ptr = pair_buf + 1;
  alloc_two_word_pair_1045c3dc(pair_ptr, 0, 0);
  if ((iRam80015b08 == 2) && (cRam80015d00 != '\0')) {
    copy_two_words_from_param2((int)copy_dst, -0x7ffea510);
    loop_idx = 8;
    do {
      loop_prev = loop_idx - 4;
      *(uint32_t *)((int)pair_buf + loop_idx) = *(uint32_t *)((int)pair_buf + loop_idx + 8);
      loop_idx = loop_prev;
    } while (loop_prev != 0);
    free_heap_if_flagged_1045c402(copy_dst, 2);
    if (DAT_800043a0/*SDRAM*/ == '\0') {
      pair_buf[0] = 5;
    }
    else {
      pair_buf[0] = read_struct_field_at_index_104c2890((void *)0x80015b24/*SDRAM*/, 0);
    }
    coord_a = return_first_word_1045c514((uint32_t *)0x80018058/*SDRAM*/);
    coord_b = read_struct_field_at_offset_4((void *)0x80018058/*SDRAM*/);
    pair_word0 = return_first_word_1045c514(pair_ptr);
    pair_word1 = read_struct_field_at_offset_4(pair_ptr);
    lookup_half = *(uint16_t *)((uint)*(uint8_t *)((int)obj + 0x2b0) * 2 + 0x10557b14/*ROM*/);
    *(uint16_t *)(scratch_buf + 2) = (uint16_t)pair_word1;
    *(uint16_t *)(scratch_buf + 6) = lookup_half;
    dispatch_six_param_object_ops((void *)&obj->field_0x3c, coord_a & 0xffff, coord_b & 0xffff,
                                  pair_word0 & 0xffff,
                                  *(uint16_t *)(scratch_buf + 2), *(uint16_t *)(scratch_buf + 6));
    transform_and_store_value((void *)&obj->field_0x3c, pair_buf[0]);
  }
  else {
    loop_idx = 8;
    do {
      loop_prev = loop_idx - 4;
      *(uint32_t *)((int)pair_buf + loop_idx) = *(uint32_t *)(loop_idx - 0x7ffe7fac);
      loop_idx = loop_prev;
    } while (loop_prev != 0);
    coord_a = return_first_word_1045c514(pair_ptr);
    *(uint32_t *)((int)obj + 0x74) = coord_a >> 1;
    coord_a = read_struct_field_at_offset_4(pair_ptr);
    *(uint32_t *)((int)obj + 0x78) = coord_a >> 1;
  }
  free_heap_if_flagged_1045c402(pair_ptr, 2);
  return;
}
