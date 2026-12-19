/* @k10d copy_four_byte_blocks_reversed @ 0x1046b72e
 * Copies four 15-byte segment state blocks from key_record (+0x04/+0x13/+0x22/+0x31)
 * under the ScreenManager semaphore lock.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void copy_four_byte_blocks_reversed(int raw_self, void *dst_buf)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  uint8_t *dst = (uint8_t *)dst_buf;
  int i;

  call_kernel_with_short_id((uint32_t *)self->lock_sem);
  for (i = 0; i < 15; i++) {
    dst[i + 0x04] = self->key_record[i + 0x04];
    dst[i + 0x13] = self->key_record[i + 0x13];
    dst[i + 0x22] = self->key_record[i + 0x22];
    dst[i + 0x31] = self->key_record[i + 0x31];
  }
  check_kernel_call_success_10459d88((uint32_t *)self->lock_sem);
}
