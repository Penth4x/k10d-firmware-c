/* @k10d dispatch_mode_change_event_10368890 @ 0x10368890
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

/* WARNING: Instruction at (ram,0x103688a2) overlaps instruction at (ram,0x103688a0)
    */

uint32_t dispatch_mode_change_event_10368890(cls_10557a18 *_self_p1, uint32_t event_id)

{
  cls_10558e74 *ctx = (cls_10558e74 *)(void *)_self_p1;
  bool cond_ok;
  char byte_4c;
  char byte_before;
  int alloc_result;
  uint32_t seq_result;
  cls_10558e74 *sub_ctx;
  uint8_t byte_after;

  switch (event_id) {
  case 0:
    sub_ctx = (cls_10558e74 *)((int)ctx + 0x1c);
    cond_ok = compare_bytes_at_offsets_1051e968((int)sub_ctx);
    if (!cond_ok) {
      return 1;
    }
    byte_before = read_byte_at_offset_five_1051e924((int)sub_ctx);
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 3, sub_ctx);
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)sub_ctx);
    if (byte_4c == '\0') {
      byte_4c = read_byte_at_offset_five_1051e924((int)sub_ctx);
      if (byte_before == byte_4c) {
        return 1;
      }
      goto dispatch_and_init;
    }
    break;
  case 1:
    sub_ctx = (cls_10558e74 *)((int)ctx + 0x1c);
    cond_ok = check_byte_range_condition_1051e97a((int)sub_ctx);
    if (!cond_ok) {
      return 1;
    }
    byte_before = read_byte_at_offset_five_1051e924((int)sub_ctx);
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 4, sub_ctx);
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)sub_ctx);
    if (byte_4c == '\0') {
      byte_4c = read_byte_at_offset_five_1051e924((int)sub_ctx);
      if (byte_before == byte_4c) {
        return 1;
      }
      goto dispatch_and_init;
    }
    break;
  case 2:
    sub_ctx = (cls_10558e74 *)((int)ctx + 0x1c);
    cond_ok = check_byte_at_offset_five_1051ea50((int)sub_ctx);
    if (!cond_ok) {
      return 1;
    }
    byte_before = read_byte_at_offset_five_1051e924((int)sub_ctx);
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 5, sub_ctx);
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)sub_ctx);
    if (byte_4c == '\0') {
      byte_4c = read_byte_at_offset_five_1051e924((int)sub_ctx);
      if (byte_before == byte_4c) {
        return 1;
      }
      goto dispatch_and_init;
    }
    break;
  case 3:
    sub_ctx = (cls_10558e74 *)((int)ctx + 0x1c);
    cond_ok = check_byte_increment_1051ea5e((int)sub_ctx);
    if (!cond_ok) {
      return 1;
    }
    byte_before = read_byte_at_offset_five_1051e924((int)sub_ctx);
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 6, sub_ctx);
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)sub_ctx);
    if (byte_4c == '\0') {
      byte_4c = read_byte_at_offset_five_1051e924((int)sub_ctx);
      if (byte_before == byte_4c) {
        return 1;
      }
      goto dispatch_and_init;
    }
    break;
  case 4:
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 7, (cls_10558e74 *)((int)ctx + 0x1c));
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)ctx + 0x1c);
    goto check_byte_4c;
  case 5:
    alloc_result = allocate_and_init_buffer_1036bd76(ctx, 8, (cls_10558e74 *)((int)ctx + 0x1c));
    if (alloc_result != 1) {
      return 0;
    }
    byte_4c = read_byte_at_offset_0x4c_1051ec22((int)ctx + 0x1c);
    check_byte_4c:
    if (byte_4c == '\0') {
      return 1;
    }
    break;
  default:
    return 1;
  }
  seq_result = process_exposure_sequence(ctx);
  return seq_result;

dispatch_and_init:
  byte_after = read_byte_at_offset_five_1051e924((int)ctx + 0x1c);
  set_index_and_dispatch_event((cls_10558e74 *)((int)ctx + 0x6c), (uint)byte_after);
  init_struct_and_set_offset_field(ctx);
  return 1;
}
