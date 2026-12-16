/* @k10d initialize_mode_context_block @ 0x1036f200
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Populates a 16-byte field at offset 0xa4 of a context object based on a mode selector
 *   at offset 0xb0.
 * summary:
 *   The function branches on the value at param_1+0xb0. If it is 2, it calls 0x103891e4 to
 *   fill a stack buffer, copies it to param_1+0xa4, calls free_heap_if_flagged_1045c402,
 *   and sets param_1+0x2c to param_1+0x80. If it is 1 (and param_1+0xb4 is 1), it calls
 *   0x104089fe, copies the result to param_1+0xa4, calls free_heap_if_flagged_1045c402, and
 *   sets param_1+0x2c to param_1+0x58. Otherwise, it copies a constant 16-byte block from a
 *   fixed address to param_1+0xa4 and sets param_1+0x2c to param_1+0x30. The specific
 *   subsystem (e.g., exposure mode, AF mode) is not identifiable from the provided
 *   pseudocode and callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_mode_context_block(cls_10557f3c *ctx)

{
  uint32_t stk_frame[9];   /* frame slots Ghidra left untyped (stack0xffffffdc..) */
  int copy_offset;
  int next_offset;
  uint8_t mode2_result_buf[12];
  uint8_t mode1_result_buf[8];

  if (ctx->field_0xb0 == 2) {
    copy_two_word_block_via_helper((int)(mode2_result_buf), (uint32_t)((int)ctx + 0x80));
    copy_offset = 8;
    do {
      next_offset = copy_offset - 4;
      *(uint32_t *)((int)ctx + copy_offset + 0xa4) = *(uint32_t *)(mode2_result_buf + copy_offset - 4);   /* stock: ld @(r13,fp-0x18) after r13-=4 */
      copy_offset = next_offset;
    } while (next_offset != 0);
    free_heap_if_flagged_1045c402(mode2_result_buf, 2);
    ctx->field_0x2c = (int)ctx + 0x80;
  }
  else if ((ctx->field_0xb0 == 1) && (ctx->field_0xb4 == 1)) {
    copy_two_word_blocks_via_helper((int)(mode1_result_buf), (uint32_t)((int)ctx + 0x58));
    copy_offset = 8;
    do {
      next_offset = copy_offset - 4;
      *(uint32_t *)((int)ctx + copy_offset + 0xa4) = *(uint32_t *)(mode1_result_buf + copy_offset - 4);   /* stock: ld @(r13,fp-8) after r13-=4 */
      copy_offset = next_offset;
    } while (next_offset != 0);
    free_heap_if_flagged_1045c402(mode1_result_buf, 2);
    ctx->field_0x2c = (int)ctx + 0x58;
  }
  else {
    copy_offset = 8;
    do {
      next_offset = copy_offset - 4;
      *(uint32_t *)((int)ctx + copy_offset + 0xa4) = *(uint32_t *)(copy_offset + -0x7ffe7fac);
      copy_offset = next_offset;
    } while (next_offset != 0);
    ctx->field_0x2c = (int)ctx + 0x30;
  }
  return;
}
