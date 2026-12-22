#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"

/* @k10d extract_bitfield_with_offset @ 0x104ac8ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a bitfield from param_1 using a shift amount from a helper and adds a carry
 *   flag.
 * summary:
 *   The function calls find_index_in_table with param_2 to obtain a shift amount, masks it
 *   to 5 bits, and right-shifts param_1 by that amount. It also computes a carry-like flag
 *   (iVar2) based on whether (param_2 - 1) & param_1 is non-zero and param_3 is non-zero,
 *   adding this to the shifted result. The role of the specific bitfield or subsystem is
 *   not determinable from the pseudocode alone.
 * @end */
int usb_buf_div_pow2(uint packed_value, int field_id, int include_carry)

{
  int carry_bit;
  int shift_bits;

  carry_bit = 0;
  if (((field_id - 1U) & packed_value) != 0 && include_carry != 0) {
    carry_bit = 1;
  }
  shift_bits = usb_buf_log2_pow2(field_id);
  return (packed_value >> (shift_bits & 0x1f)) + carry_bit;
}

/* @k10d find_index_in_table @ 0x104ac8d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
byte usb_buf_log2_pow2(int search_value)

{
  byte index;
  int *table_ptr;

  table_ptr = (int *)&DAT_105b7324/*ROM*/;
  index = 0;
  do {
    if (search_value == *table_ptr) {
      return index;
    }
    index = index + 1;
    table_ptr = table_ptr + 1;
  } while (index < 0x20);
  return 0;
}

/* @k10d copy_bytes_with_alignment @ 0x104ac8f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from param_2 to param_1, using a word-aligned bulk loop plus a
 *   tail handler.
 * summary:
 *   Clamps the copy length to param_4 if param_4 is non-zero and smaller. Calls
 *   extract_bitfield_with_offset with the length, 4, and 0 to obtain an aligned count, then
 *   copies in 3-word chunks followed by a byte-wise tail. If the original length is not a
 *   multiple of 4, calls copy_bytes_aligned to handle the remaining bytes. Returns the
 *   effective length.
 * @end */
uint usb_buf_copy_words32(void *param_1_p,void *param_2_p,uint param_3,uint param_4)

{
  uint32_t *param_1 = param_1_p;
  uint32_t *param_2 = param_2_p;
  int iVar1;
  uint32_t uVar2;
  
  if ((param_4 != 0) && (param_4 < param_3)) {
    param_3 = param_4;
  }
  iVar1 = usb_buf_div_pow2(param_3,4,0);
  if (iVar1 != 0) {
    iVar1 = iVar1 + -3;
    if (2 < iVar1) {
      do {
        *param_1 = *param_2;
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1 = param_1 + 3;
        iVar1 = iVar1 + -3;
        param_2 = param_2 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      uVar2 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar2;
      param_1 = param_1 + 1;
    }
  }
  if ((param_3 & 3) != 0) {
    usb_buf_copy_bytes(param_1,param_2,param_3 & 3,0);
  }
  return param_3;
}

/* @k10d copy_words_with_tail @ 0x104ac966
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 words from param_2 to param_1, clamped by param_4, using a word loop
 *   plus a tail handler.
 * summary:
 *   Clamps the copy length to param_4 when param_4 is non-zero and smaller. Calls
 *   extract_bitfield_with_offset with the length, 2, and 0; if the result is non-zero,
 *   decrements by 3 and copies in 3-word chunks while at least 3 remain, then copies the
 *   remaining words one at a time. If the original length is odd, calls copy_bytes_aligned
 *   with the destination, source, 1, and 0. Returns the (possibly clamped) length.
 * @end */
uint usb_buf_copy_words16(uint16_t *param_1,uint16_t *param_2,uint param_3,uint param_4)

{
  uint16_t uVar1;
  int iVar2;
  
  if ((param_4 != 0) && (param_4 < param_3)) {
    param_3 = param_4;
  }
  iVar2 = usb_buf_div_pow2(param_3,2,0);
  if (iVar2 != 0) {
    iVar2 = iVar2 + -3;
    if (2 < iVar2) {
      do {
        *param_1 = *param_2;
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1 = param_1 + 3;
        iVar2 = iVar2 + -3;
        param_2 = param_2 + 3;
      } while (-1 < iVar2);
    }
    for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  if ((param_3 & 1) != 0) {
    usb_buf_copy_bytes(param_1,param_2,param_3 & 1,0);
  }
  return param_3;
}

/* @k10d copy_bytes_aligned @ 0x104ac9d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint usb_buf_copy_bytes(void *param_1_p,void *param_2_p,uint param_3,uint param_4)

{
  uint8_t *param_1 = param_1_p;
  uint8_t *param_2 = param_2_p;
  uint8_t uVar1;
  int iVar2;
  
  if ((param_4 != 0) && (param_4 < param_3)) {
    param_3 = param_4;
  }
  if (param_3 != 0) {
    iVar2 = param_3 - 3;
    if (2 < iVar2) {
      do {
        *param_1 = *param_2;
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1 = param_1 + 3;
        iVar2 = iVar2 + -3;
        param_2 = param_2 + 3;
      } while (-1 < iVar2);
    }
    for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  return param_3;
}

/* @k10d FUN_104aca1e @ 0x104aca1e
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint usb_buf_copy_bytes_raw(uint8_t *param_1,uint8_t *param_2,uint param_3,uint param_4)

{
  uint8_t uVar1;
  int iVar2;
  
  if ((param_4 != 0) && (param_4 < param_3)) {
    param_3 = param_4;
  }
  if (param_3 != 0) {
    iVar2 = param_3 - 3;
    if (2 < iVar2) {
      do {
        *param_1 = *param_2;
        param_1[1] = param_2[1];
        param_1[2] = param_2[2];
        param_1 = param_1 + 3;
        iVar2 = iVar2 + -3;
        param_2 = param_2 + 3;
      } while (-1 < iVar2);
    }
    for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
      uVar1 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  return param_3;
}

/* @k10d zero_memory_region @ 0x104aca68
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes a memory region of param_2 bytes starting at param_1, using a 3-byte word loop
 *   for the bulk and a byte loop for the remainder.
 * summary:
 *   Calls extract_bitfield_with_offset(param_2,4,0) to obtain a count (likely a word count
 *   or aligned size). If the count is positive, it clears the region in 3-byte chunks
 *   (writing three zero bytes at a time) and then clears any remaining bytes one at a time.
 *   A second, redundant pass over the same region is performed when param_2 is not a
 *   multiple of 4, suggesting a defensive or alignment-related double-clear. No camera-
 *   specific MMIO or subsystem behavior is evident from the code alone.
 * @end */
void usb_buf_zero(uint32_t *param_1, uint param_2, uint32_t param_x2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = usb_buf_div_pow2(param_2,4,0);
  if (iVar2 != 0) {
    iVar1 = iVar2 + -3;
    if (2 < iVar1) {
      do {
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        iVar1 = iVar1 + -3;
        param_1 = param_1 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *param_1 = 0;
      param_1 = param_1 + 1;
    }
  }
  if (((param_2 & 3) != 0) && (iVar2 != 0)) {
    iVar2 = iVar2 + -3;
    if (2 < iVar2) {
      do {
        *(uint8_t *)param_1 = 0;
        *(uint8_t *)((int)param_1 + 1) = 0;
        *(uint8_t *)((int)param_1 + 2) = 0;
        iVar2 = iVar2 + -3;
        param_1 = (uint32_t *)((int)param_1 + 3);
      } while (-1 < iVar2);
    }
    for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
      *(uint8_t *)param_1 = 0;
      param_1 = (uint32_t *)((int)param_1 + 1);
    }
  }
  return;
}

/* @k10d FUN_104acae4 @ 0x104acae4
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint usb_buf_to_bcd8(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((int)param_1 < 100) {
    if (9 < (int)param_1) {
      do {
        param_1 = param_1 - 10 & 0xff;
        uVar1 = uVar1 + 0x10 & 0xff;
      } while (9 < param_1);
    }
    uVar1 = uVar1 + param_1 & 0xff;
  }
  return uVar1;
}

/* @k10d read_big_endian_bytes @ 0x104acb30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads up to 4 bytes from a memory address and packs them into a big-endian integer.
 * summary:
 *   The function takes a pointer (param_1) and a length (param_2, clamped to 4). It
 *   iterates through the bytes, shifting the accumulator left by 8 bits for each byte and
 *   OR-ing in the current byte. This constructs a big-endian integer from the memory
 *   contents. No callees are used.
 * @end */
uint usb_buf_read_be(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (4 < param_2) {
    param_2 = 4;
  }
  uVar2 = 0;
  if (0 < (int)param_2) {
    do {
      uVar1 = (uint)*(byte *)(param_1 + uVar2) <<
              ((((char)param_2 + -1) - (char)uVar2) * '\b' & 0x1fU) | uVar1;
      uVar2 = uVar2 + 1 & 0xff;
    } while ((int)uVar2 < (int)param_2);
  }
  return uVar1;
}

/* @k10d read_little_endian_word_104acb5e @ 0x104acb5e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads up to 4 bytes from a buffer and assembles them into a little-endian integer.
 * summary:
 *   The function takes a pointer and a length (clamped to 4). It iterates through the
 *   bytes, shifting the accumulator left by 8 bits for each subsequent byte and ORing in
 *   the current byte. This constructs a little-endian value from the input buffer. No
 *   callees are used.
 * @end */
uint usb_buf_read_le(void *param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (4 < param_2) {
    param_2 = 4;
  }
  uVar2 = 0;
  if (0 < (int)param_2) {
    do {
      uVar1 = (uint)*(byte *)((int)param_1 + uVar2) << ((byte)(uVar2 << 3) & 0x1f) | uVar1;
      uVar2 = uVar2 + 1 & 0xff;
    } while ((int)uVar2 < (int)param_2);
  }
  return uVar1;
}

/* @k10d FUN_104acb86 @ 0x104acb86
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t usb_buf_write_be(int param_1,uint param_2,uint param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_3 < 4) {
    if (0 < (int)param_3) {
      do {
        *(char *)(param_1 + param_3 + -1) = (char)param_2;
        param_3 = param_3 - 1 & 0xff;
        param_2 = param_2 >> 8;
      } while (param_3 != 0);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d write_little_endian_bytes @ 0x104acbaa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_buf_write_le(int param_1,uint param_2,uint param_3)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (param_3 < 5) {
    uVar2 = 0;
    if (0 < (int)param_3) {
      do {
        *(char *)(param_1 + uVar2) = (char)param_2;
        uVar2 = uVar2 + 1 & 0xff;
        param_2 = param_2 >> 8;
      } while ((int)uVar2 < (int)param_3);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d copy_aligned_word_block @ 0x104acbca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a block of 32-bit words from param_2 to param_1 using a fast aligned loop plus a
 *   tail handler.
 * summary:
 *   Calls extract_bitfield_with_offset(param_3,4,0) to obtain an aligned word count, then
 *   copies that many words in chunks of three with a remainder loop. If param_3 has a non-
 *   zero low two bits, it copies the remaining bytes via copy_bytes_aligned. The caller is
 *   a virtual method slot, but the callee roles are unknown, so the specific subsystem is
 *   not determinable.
 * @end */
void usb_buf_read_fifo32(uint32_t *param_1,uint32_t *param_2,uint param_3)

{
  int iVar1;
  uint32_t uStack_c;
  
  iVar1 = usb_buf_div_pow2(param_3,4,0);
  if (iVar1 != 0) {
    iVar1 = iVar1 + -3;
    if (2 < iVar1) {
      do {
        *param_1 = *param_2;
        param_1[1] = *param_2;
        param_1[2] = *param_2;
        iVar1 = iVar1 + -3;
        param_1 = param_1 + 3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *param_1 = *param_2;
      param_1 = param_1 + 1;
    }
  }
  if ((param_3 & 3) != 0) {
    uStack_c = *param_2;
    usb_buf_copy_bytes(param_1,&uStack_c,param_3 & 3,0);
  }
  return;
}

/* @k10d copy_bytes_aligned_tail @ 0x104acc2e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies param_3 bytes from param_2 to param_1 using a word-aligned loop plus a tail
 *   handler.
 * summary:
 *   Calls extract_bitfield_with_offset(param_3,4,0) to obtain a count, then copies that
 *   many 4-byte words from param_2 into param_1 in a do-while loop. A second loop copies
 *   the remaining bytes one at a time. If param_3 is not a multiple of 4, it calls
 *   copy_bytes_aligned(param_1,param_2,param_3 & 3,0) to handle the unaligned tail. The
 *   callees are unnamed, so the exact subsystem is not determinable from this code alone.
 * @end */
void usb_buf_write_fifo32(uint32_t *param_1,uint32_t *param_2,uint param_3)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  
  iVar1 = usb_buf_div_pow2(param_3,4,0);
  if (iVar1 != 0) {
    iVar1 = iVar1 + -3;
    if (2 < iVar1) {
      do {
        *param_1 = *param_2;
        puVar2 = param_2 + 2;
        *param_1 = param_2[1];
        param_2 = param_2 + 3;
        *param_1 = *puVar2;
        iVar1 = iVar1 + -3;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      uVar3 = *param_2;
      param_2 = param_2 + 1;
      *param_1 = uVar3;
    }
  }
  if ((param_3 & 3) != 0) {
    usb_buf_copy_bytes(param_1,param_2,param_3 & 3,0);
  }
  return;
}
