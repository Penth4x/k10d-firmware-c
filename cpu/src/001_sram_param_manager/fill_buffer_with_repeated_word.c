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
  int iVar1;
  uint32_t src_word;
  int iVar3;
  int byte_offset;
  uint32_t *src_ptr;
  int iVar6;
  int iVar7;
  int byte_group_off;

  if (DAT_800480cd/*SDRAM*/ == '\x01') {
    dispatch_aligned_or_copy(dest_addr);
  }
  else {
    src_ptr = (uint32_t *)(_DAT_800482d4/*SDRAM*/ + 0x20);
    if ((dest_addr & 3) == 0) {
      iVar1 = 0x1f;
      iVar7 = 0;
      do {
        *(uint32_t *)(iVar7 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 4 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 8 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 0xc + dest_addr) = *src_ptr;
        iVar1 = iVar1 + -1;
        iVar7 = iVar7 + 0x10;
      } while (-1 < iVar1);
    }
    else if ((dest_addr & 1) == 0) {
      iVar1 = 0;
      iVar7 = 0x1f;
      do {
        src_word = *src_ptr;
        *(short *)(iVar1 * 4 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar1 * 4 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 1) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 2) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 3) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        iVar7 = iVar7 + -1;
        iVar1 = iVar1 + 4;
      } while (-1 < iVar7);
    }
    else {
      /* Byte-aligned: copy 32 x 4 bytes (512 bytes), big-endian byte order */
      byte_offset = 0;
      iVar6 = 0x1f;
      iVar7 = dest_addr + 1;
      iVar1 = dest_addr + 2;
      iVar3 = dest_addr + 3;
      do {
        src_word = *src_ptr;
        byte_group_off = byte_offset * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 1) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 2) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 3) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        iVar6 = iVar6 + -1;
        byte_offset = byte_offset + 4;
      } while (-1 < iVar6);
    }
  }
  return;
}
