/* @k10d screen_mgr_render @ 0x1046b82a
 * name: earlier (carried from an earlier Ghidra session, not re-verified)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Reads latest companion status blocks, computes segment diff/blink masks,
 *   and stores the updated key/status record under lock.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_render(int raw_self)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  int idx;
  int item_idx;
  int item_idx_2e;
  int item_idx_2f;
  byte gpio_mask;
  byte resolved_mask;
  byte item_32_mask;
  uint8_t seg_code;
  int *loc_ptr;
  int *frame_slot;
  /* stock frame offsets 0x74..0x8: preserved exact layout (frame_struct.py) */
  struct {
    uint32_t auStack_74[1];
    uint8_t pad_0_[80];
    uint8_t abStack_20[9];
    uint8_t abStack_17[9];
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte auStack_a[2];
  } frame_;

  frame_slot = (int *)frame_.auStack_74;

  /* Shift previous -> shadow for sub_bc (9B), sub_dc (23B), sub_114 (69B), then fetch fresh blocks */
  for (idx = 8; idx >= 0; idx--) {
    self->sub_bc[0x14 + idx] = self->sub_bc[0x04 + idx];
  }
  copy_nine_bytes_to_buffer((int)(uintptr_t)self->cpucom_ctx, (int *)self->sub_bc);

  for (idx = 0x16; idx >= 0; idx--) {
    self->sub_dc[0x20 + idx] = self->sub_dc[0x04 + idx];
  }
  copy_status_block_bytes((int)(uintptr_t)self->cpucom_ctx, (char *)self->sub_dc);

  for (idx = 0x44; idx >= 0; idx--) {
    self->sub_114[0x50 + idx] = self->sub_114[0x04 + idx];
  }
  copy_0x45_byte_block((int)(uintptr_t)self->cpucom_ctx, (char *)self->sub_114);

  /* Extract 9-byte current & previous status bitmaps */
  screen_subobj_read_block(self->sub_bc, frame_.abStack_20);
  screen_subobj_read_block(self->sub_bc + 0x10, frame_.abStack_17);

  for (idx = 0; idx < 9; idx++) {
    if ((idx == iRam105a69b4) || (idx == iRam105a69bc) ||
        (idx == iRam105a68a4) || (idx == iRam105a68ac)) {
      self->seg_prev[idx] = frame_.abStack_20[idx];
      self->seg_cur[idx] = 0;
      self->seg_blink_a[idx] = 0;
      self->seg_blink_b[idx] = frame_.abStack_20[idx] ^ frame_.abStack_17[idx];
    }
    else {
      self->seg_prev[idx] = frame_.abStack_20[idx];
      self->seg_cur[idx] = (uint8_t)((frame_.abStack_20[idx] ^ 0xff) & frame_.abStack_17[idx]);
      self->seg_blink_a[idx] = (uint8_t)((frame_.abStack_17[idx] ^ 0xff) & frame_.abStack_20[idx]);
      self->seg_blink_b[idx] = frame_.abStack_20[idx] ^ frame_.abStack_17[idx];
    }
  }

  resolved_mask = resolve_status_segment_mask(raw_self, self->seg_prev[iRam105a6934]);
  loc_ptr = (int *)status_item_location(0x2b);
  item_idx = *loc_ptr;
  if (gpio_input_item_2b(raw_self) == 0) {
    gpio_mask = 0xff;
  }
  else {
    gpio_mask = (byte)(*(byte *)(status_item_location(0x2b) + 4) ^ 0xff);
  }
  if (gpio_input_item_2c(raw_self) != 0) {
    gpio_mask = (byte)((*(byte *)(status_item_location(0x2c) + 4) ^ 0xff) & gpio_mask);
  }
  if (gpio_input_item_2d(raw_self) != 0) {
    gpio_mask = (byte)((*(byte *)(status_item_location(0x2d) + 4) ^ 0xff) & gpio_mask);
  }

  self->seg_cur[item_idx] = (uint8_t)((gpio_mask ^ 0xff) & self->seg_prev[item_idx]);
  self->seg_blink_a[item_idx] = (uint8_t)((self->seg_prev[item_idx] ^ 0xff) & gpio_mask);
  self->seg_blink_b[item_idx] = self->seg_prev[item_idx] ^ gpio_mask;
  self->seg_prev[item_idx] = gpio_mask;

  loc_ptr = (int *)status_item_location(0x2e);
  item_idx_2e = *loc_ptr;
  loc_ptr = (int *)status_item_location(0x2f);
  item_idx_2f = *loc_ptr;
  if (self->seg_prev[item_idx_2e] == resolved_mask) {
    self->seg_blink_b[item_idx_2e] = 0;
    self->seg_blink_b[item_idx_2f] = 0;
  }
  else {
    self->seg_blink_b[item_idx_2e] = uRam105a6938;
    self->seg_blink_b[item_idx_2f] = 0xff;
  }

  self->seg_prev[item_idx_2e] = resolved_mask;
  self->seg_cur[item_idx_2e] = 0;
  self->seg_blink_a[item_idx_2e] = 0;
  seg_code = map_segment_index_to_code(raw_self, resolved_mask);
  self->seg_prev[item_idx_2f] = seg_code;
  self->seg_cur[item_idx_2f] = 0;
  self->seg_blink_a[item_idx_2f] = 0;

  frame_.bStack_e = screen_subobj_read_byte(self->sub_dc, 0);
  frame_.bStack_c = screen_subobj_read_byte(self->sub_114, 1);
  frame_.auStack_a[0] = screen_subobj_read_byte(self->sub_114, 5);
  frame_.bStack_d = screen_subobj_read_byte(self->sub_dc + 0x1c, 0);
  frame_.bStack_b = screen_subobj_read_byte(self->sub_114 + 0x4c, 1);
  frame_.auStack_a[1] = screen_subobj_read_byte(self->sub_114 + 0x4c, 5);

  loc_ptr = (int *)status_item_location(0x30);
  item_idx = *loc_ptr;
  self->seg_prev[item_idx] = frame_.bStack_e;
  self->seg_cur[item_idx] = 0;
  self->seg_blink_a[item_idx] = 0;
  self->seg_blink_b[item_idx] = frame_.bStack_e ^ frame_.bStack_d;

  loc_ptr = (int *)status_item_location(0x31);
  item_idx = *loc_ptr;
  self->seg_prev[item_idx] = frame_.bStack_c;
  self->seg_cur[item_idx] = 0;
  self->seg_blink_a[item_idx] = 0;
  self->seg_blink_b[item_idx] = frame_.bStack_c ^ frame_.bStack_b;

  loc_ptr = (int *)status_item_location(0x32);
  item_idx = *loc_ptr;
  item_32_mask = *(byte *)(status_item_location(0x32) + 4);
  self->seg_prev[item_idx] = frame_.auStack_a[0];
  self->seg_cur[item_idx] = (uint8_t)((frame_.auStack_a[0] ^ item_32_mask) & frame_.auStack_a[1]);
  self->seg_blink_a[item_idx] = (uint8_t)((item_32_mask ^ frame_.auStack_a[1]) & frame_.auStack_a[0]);
  self->seg_blink_b[item_idx] = frame_.auStack_a[0] ^ frame_.auStack_a[1];

  if (self->active_flag != 0) {
    for (idx = 0; idx < 15; idx++) {
      self->seg_cur[idx] = 0;
      self->seg_blink_a[idx] = 0;
      self->seg_blink_b[idx] = 0;
    }
    self->active_flag = 0;
  }

  *frame_slot = (int)(uintptr_t)self->seg_blink_b;
  screen_mgr_store_key_record_locked(raw_self,
                                     (uint32_t)(uintptr_t)self->seg_prev,
                                     (uint32_t)(uintptr_t)self->seg_cur,
                                     (uint32_t)(uintptr_t)self->seg_blink_a,
                                     (uint32_t)*frame_slot);
}
