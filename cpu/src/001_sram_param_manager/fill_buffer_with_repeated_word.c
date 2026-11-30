/* @k10d fill_buffer_with_repeated_word @ 0x100f1aa6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void fill_buffer_with_repeated_word(uint dest_addr)

{
  uint32_t src_word;
  uint32_t *src_ptr;
  int word_loop_cnt;
  int word_offset;
  int hw_offset;
  int byte_offset;
  int byte_loop_cnt;
  int byte_group_off;

  if (DAT_800480cd/*SDRAM*/ == '\x01') {
    dispatch_aligned_or_copy(dest_addr);
  }
  else {
    src_ptr = (uint32_t *)(_DAT_800482d4/*SDRAM*/ + 0x20);
    if ((dest_addr & 3) == 0) {
      /* Word-aligned: copy 32 x 4 words (512 bytes) */
      word_loop_cnt = 0x1f;
      word_offset = 0;
      do {
        *(uint32_t *)(word_offset + dest_addr) = *src_ptr;
        *(uint32_t *)(word_offset + 4 + dest_addr) = *src_ptr;
        *(uint32_t *)(word_offset + 8 + dest_addr) = *src_ptr;
        *(uint32_t *)(word_offset + 0xc + dest_addr) = *src_ptr;
        word_loop_cnt = word_loop_cnt + -1;
        word_offset = word_offset + 0x10;
      } while (-1 < word_loop_cnt);
    }
    else if ((dest_addr & 1) == 0) {
      /* Halfword-aligned: copy 32 x 8 halfwords (512 bytes), big-endian split */
      word_offset = 0;
      word_loop_cnt = 0x1f;
      do {
        src_word = *src_ptr;
        *(short *)(word_offset * 4 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(word_offset * 4 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        hw_offset = (word_offset + 1) * 4;
        *(short *)(hw_offset + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(hw_offset + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        hw_offset = (word_offset + 2) * 4;
        *(short *)(hw_offset + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(hw_offset + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        hw_offset = (word_offset + 3) * 4;
        *(short *)(hw_offset + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(hw_offset + dest_addr + 2) = (short)src_word;
        word_loop_cnt = word_loop_cnt + -1;
        word_offset = word_offset + 4;
      } while (-1 < word_loop_cnt);
    }
    else {
      /* Byte-aligned: copy 32 x 4 bytes (512 bytes), big-endian byte order */
      byte_offset = 0;
      byte_loop_cnt = 0x1f;
      do {
        src_word = *src_ptr;
        byte_group_off = byte_offset * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + dest_addr + 1) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + dest_addr + 2) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + dest_addr + 3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 1) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + dest_addr + 1) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + dest_addr + 2) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + dest_addr + 3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 2) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + dest_addr + 1) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + dest_addr + 2) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + dest_addr + 3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 3) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + dest_addr + 1) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + dest_addr + 2) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + dest_addr + 3) = (char)src_word;
        byte_loop_cnt = byte_loop_cnt + -1;
        byte_offset = byte_offset + 4;
      } while (-1 < byte_loop_cnt);
    }
  }
  return;
}
