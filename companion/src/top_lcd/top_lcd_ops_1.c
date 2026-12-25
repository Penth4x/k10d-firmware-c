/* top_lcd_ops_1.c - Companion Top_Lcd Operations Part 1 (0xe2a42..0xe2fc2)
 * Consolidated from 8 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d sample_eight_channel_min_max_000e2a42 @ 0x000e2a42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads 8 channels repeatedly to compute min/max ae_values and stores them in a 0x3c700
 *   array.
 * summary:
 *   The function initializes a 0x3c700 array with 0x3ff/0 ae_values, then loops 0x30 times
 *   reading 8 channels via wait_for_bit6_and_return_word. It tracks the minimum and maximum
 *   value for each of the 8 channels in the 0x3c700 array. Finally, it calculates averages
 *   of the min/max pairs and stores them at 0x3c500. It also performs a preliminary check
 *   on channel 0 (bit 0 of DAT_0003c5a3) before the main sampling loop.
 * @end */
void __attribute__((noipa)) lens_set_6_b6_2(short param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined2 uStack_1e;
  
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  IO8(0x79) = 0;
  IO8(0x78) = 0x30;
  IO8(0x85) = 0;
  IO8(0x84) = 0;
  if (param_1 == 0) {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
    uStack_1e = 0x14;
    do {
      uStack_1e = uStack_1e + -1;
      uVar4 = 8;
      do {
        uVar4 = uVar4 - 1 & 0xffff;
        cc_wait_if_flag_is_two();
        cc_wait_if_flag_is_two();
        uVar3 = wait_for_bit6_and_return_word();
        bVar1 = IO8(0x4);
        IO8(0x4) = bVar1 & 0x8f | (*(byte *)(uVar4 + 0xfc5d0) & 7) << 4;
        if ((uint)IO8(0x3f500) < (uVar3 & 0xffff) >> 2) {
          IO8(0x3c5a3) = (byte)(1 << (*(byte *)(uVar4 + 0xfc5d8) & 0xf)) | IO8(0x3c5a3);
        }
        if (IO8(0x3c5a3) == 0xff) {
          uStack_1e = 0;
          break;
        }
      } while (uVar4 != 0);
      sm_adjust_and_call_subroutine_wrapper();
    } while (uStack_1e != 0);
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f;
    IO8(0x3c5a3) = IO8(0x3c5a3) ^ 0xff;
    IO8(0x3c5a4) = IO8(0x3c5a4) ^ 0xff;
    sm_adjust_and_call_subroutine_wrapper();
    if ((BITS8(0x3c5a3).b0 == 0)) {
      cc_busy_wait_on_mode_flag(0x19);
    }
    else if (IO8(0x3f501) != '\0') {
      BITS8(0x6).b6 = 0;
      cc_wait_for_mode_flag_and_toggle(1);
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 | 0x40;
      uVar5 = 0;
      do {
        sm_adjust_and_call_subroutine_wrapper();
        cc_wait_for_mode_flag_and_toggle(1);
        uVar5 = uVar5 + 1;
      } while (uVar5 < 0x5d);
      sm_adjust_and_call_subroutine_wrapper();
    }
  }
  else {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
  }
  if (param_1 == 0) {
    sm_adjust_and_call_subroutine_wrapper();
  }
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    iVar2 = uVar4 * 2;
    *(undefined2 *)(iVar2 + 0x3c700) = 0x3ff;
    *(undefined2 *)(iVar2 + 0x3c720) = 0;
    *(undefined2 *)(iVar2 + 0x3c710) = 0x3ff;
    *(undefined2 *)(iVar2 + 0x3c730) = 0;
  } while (uVar4 != 0);
  uStack_1e = 0x30;
  do {
    uVar4 = 8;
    do {
      uVar4 = uVar4 - 1 & 0xffff;
      cc_wait_if_flag_is_two();
      cc_wait_if_flag_is_two();
      uVar3 = wait_for_bit6_and_return_word();
      bVar1 = IO8(0x4);
      IO8(0x4) = bVar1 & 0x8f | (*(byte *)(uVar4 + 0xfc5d0) & 7) << 4;
      iVar2 = uVar4 * 2;
      if (((uVar3 & 0xffff) < (uint)*(ushort *)(iVar2 + 0x3c700)) &&
         (*(short *)(iVar2 + 0x3c700) = (short)uVar3, uVar4 == 7)) {
        compute_offset_from_flag();
      }
      if ((uint)*(ushort *)(iVar2 + 0x3c720) < (uVar3 & 0xffff)) {
        *(short *)(iVar2 + 0x3c720) = (short)uVar3;
      }
      uVar6 = (undefined2)(uVar3 >> 0x10);
      if (uVar3 >> 0x10 < (uint)*(ushort *)(iVar2 + 0x3c710)) {
        *(undefined2 *)(iVar2 + 0x3c710) = uVar6;
      }
      if ((uint)*(ushort *)(iVar2 + 0x3c730) < uVar3 >> 0x10) {
        *(undefined2 *)(iVar2 + 0x3c730) = uVar6;
      }
    } while (uVar4 != 0);
    if ((uStack_1e & 3) == 0) {
      if (param_1 == 1) {
        IO8(0xdb) = 0x13;
        uVar5 = IO16(0xd8);
        IO32(0x3c264) = (uint)uVar5 << 2;
        me_write_db();
        afs_initialize_state_block(IO32(0x3c264));
      }
      else {
        sm_adjust_and_call_subroutine_wrapper();
      }
    }
    uStack_1e = uStack_1e - 1;
  } while (uStack_1e != 0);
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    bVar1 = *(byte *)(uVar4 + 0xfc5d8);
    iVar2 = uVar4 * 2;
    *(short *)((uint)bVar1 * 4 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar2 + 0x3c700) + (uint)*(ushort *)(iVar2 + 0x3c720) >> 1);
    *(short *)(((uint)bVar1 * 2 + 1) * 2 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar2 + 0x3c730) + (uint)*(ushort *)(iVar2 + 0x3c710) >> 1);
  } while (uVar4 != 0);
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x78) = 0;
  IO16(0x84) = 0;
  BITS8(0x3c02b).b3 = 0;
  if (IO8(0x3f501) != '\0') {
    BITS8(0x6).b6 = 0;
    cc_wait_for_mode_flag_and_toggle(1);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x40;
  }
  return;
}

/* @k10d set_two_byte_nibble_fields @ 0x000e2d28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes a 4-bit value derived from param_1 into one of two byte pairs and clears the
 *   high byte.
 * summary:
 *   If param_1 is less than 4, it stores (param_1 & 3) << 4 into DAT_00000078 and zeros
 *   DAT_00000079. Otherwise it stores (param_1 - 4 & 3) << 4 into DAT_00000084 and zeros
 *   DAT_00000085. It then calls sum_eight_values_shift_right. The role of the DAT globals
 *   and the callee is unknown.
 * @end */
uint __attribute__((noipa)) set_two_byte_nibble_fields(uint param_1)
{
  if ((int)param_1 < 4) {
    IO8(0x79) = 0;
    IO8(0x78) = (unsigned char)((param_1 & 3) << 4);
  }
  else {
    IO8(0x85) = 0;
    IO8(0x84) = (unsigned char)((param_1 - 4 & 3) << 4);
  }
  return sum_eight_values_shift_right(param_1);
}

/* @k10d sum_eight_values_shift_right @ 0x000e2d9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls read_shifted_nibble_from_ram eight times with the same argument, sums the low 16
 *   bits of each result, and returns the sum shifted right by 3.
 * summary:
 *   The function initializes a 16-bit accumulator and a loop counter to 8. In each
 *   iteration it calls read_shifted_nibble_from_ram(param_1), adds the result to the
 *   accumulator (masked to 16 bits), and decrements the counter. After the loop, it returns
 *   the accumulator shifted right by 3 bits. The callee read_shifted_nibble_from_ram is not
 *   named, so the specific data being summed is unknown.
 * @end */
uint __attribute__((noipa)) sum_eight_values_shift_right(uint32_t param_1)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  
  uVar3 = 0;
  sVar2 = 8;
  do {
    iVar1 = read_shifted_nibble_from_ram(param_1, __frv_reg_unset(5));
    uVar3 = uVar3 + iVar1 & 0xffff;
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  return uVar3 >> 3;
}

/* @k10d write_two_byte_command_pair @ 0x000e2e26
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Writes a two-byte command pair to DAT_00000078/79 or DAT_00000084/85 based on param_1
 *   range, then calls read_byte_from_fifo.
 * summary:
 *   If param_1 < 4, sets DAT_00000079 to 0 and DAT_00000078 to ((param_1 & 3) << 4) | 2.
 *   Otherwise sets DAT_00000085 to 0 and DAT_00000084 to ((param_1 - 4 & 3) << 4) | 2.
 *   Calls read_byte_from_fifo unconditionally. The DAT globals are not identified as
 *   specific registers in the brief.
 * @end */
uint32_t __attribute__((noipa)) write_two_byte_command_pair(uint param_1)

{
  undefined4 uVar1;
  
  if ((int)param_1 < 4) {
    IO8(0x79) = 0;
    IO8(0x78) = (byte)((param_1 & 3) << 4) | 2;
  }
  else {
    IO8(0x85) = 0;
    IO8(0x84) = (byte)((param_1 - 4 & 3) << 4) | 2;
  }
  uVar1 = read_byte_from_fifo(__frv_reg_unset(4), __frv_reg_unset(5));
  return uVar1;
}

/* @k10d wait_for_bit6_and_return_word @ 0x000e2e82
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets bit 1 and bit 7 in two globals, waits for bit 6 to be set in both, then returns a
 *   16-bit value from two globals.
 * summary:
 *   The function ORs 0x82 into DAT_00000079 and _DAT_00000082, then busy-waits until bit 6
 *   (0x40) is set in the previously saved copies of both globals. It finally returns
 *   (_DAT_00000088 << 0x10) | _DAT_00000082. No callees are present; the role of the DAT
 *   globals is not determinable from the code alone.
 * @end */
uint __attribute__((noipa)) wait_for_bit6_and_return_word(void)

{
  byte bVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  BITS8(0x85).b7 = 1;
  BITS8(0x85).b1 = 1;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  uVar3 = IO16(0x88);
  uVar2 = IO16(0x82);
  return CONCAT22(uVar3,uVar2);
}

/* @k10d read_shifted_nibble_from_ram @ 0x000e2eb0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Waits for a bit in a RAM flag, clears it, and returns a 10-bit value assembled from
 *   adjacent RAM bytes.
 * summary:
 *   The function branches on param_1 (0-7). For 0-3 it spins until bit 6 of DAT_00000079 is
 *   set, clears the flag, and builds a value from bytes at 0x7c-0x85. For 4-7 it spins on
 *   bit 6 of DAT_00000085, clears it, and builds a value from bytes at 0x88-0x90. The
 *   result is masked with 0x3ff. The RAM addresses are below 0x10000000, so these are
 *   likely on-chip RAM or a low-memory region, not the SDRAM or MMIO regions listed in the
 *   brief.
 * @end */
uint __attribute__((noipa)) read_shifted_nibble_from_ram(int param_1,uint param_2)

{
  byte bVar1;
  
  if (param_1 < 4) {
    BITS8(0x79).b7 = 1;
    BITS8(0x79).b1 = 1;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    IO8(0x79) = 0;
    if (param_1 == 0) {
      param_2 = IO16(0x7c);
    }
    else if (param_1 == 1) {
      param_2 = IO16(0x7e);
    }
    else if (param_1 == 2) {
      param_2 = IO16(0x80);
    }
    else if (param_1 == 3) {
      param_2 = IO16(0x82);
    }
  }
  else {
    BITS8(0x85).b7 = 1;
    BITS8(0x85).b1 = 1;
    bVar1 = IO8(0x85);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x85);
    }
    IO8(0x85) = 0;
    if (param_1 == 4) {
      param_2 = IO16(0x88);
    }
    else if (param_1 == 5) {
      param_2 = IO16(0x8a);
    }
    else if (param_1 == 6) {
      param_2 = IO16(0x8c);
    }
    else if (param_1 == 7) {
      param_2 = IO16(0x8e);
    }
  }
  return param_2 & 0x3ff;
}

/* @k10d read_byte_from_fifo @ 0x000e2f3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Waits for a FIFO status flag and returns the next byte from one of two 4-byte buffers.
 * summary:
 *   The function selects between two 4-byte buffers based on param_1 (0-3 for the first,
 *   4-7 for the second). It polls a status byte (DAT_00000079 or DAT_00000085) until bit 6
 *   is set, then clears the byte. It extracts the specific byte from the selected buffer
 *   and returns it masked to 8 bits. The behavior is consistent with reading from a
 *   hardware FIFO or serial buffer.
 * @end */
uint __attribute__((noipa)) read_byte_from_fifo(int param_1,uint param_2)

{
  byte bVar1;
  
  if (param_1 < 4) {
    BITS8(0x79).b7 = 1;
    BITS8(0x79).b1 = 1;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    IO8(0x79) = 0;
    if (param_1 == 0) {
      param_2 = IO8(0x7d);
    }
    else if (param_1 == 1) {
      param_2 = IO8(0x7f);
    }
    else if (param_1 == 2) {
      param_2 = IO8(0x81);
    }
    else if (param_1 == 3) {
      param_2 = IO8(0x83);
    }
  }
  else {
    BITS8(0x85).b7 = 1;
    BITS8(0x85).b1 = 1;
    bVar1 = IO8(0x85);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x85);
    }
    IO8(0x85) = 0;
    if (param_1 == 4) {
      param_2 = IO8(0x89);
    }
    else if (param_1 == 5) {
      param_2 = IO8(0x8b);
    }
    else if (param_1 == 6) {
      param_2 = IO8(0x8d);
    }
    else if (param_1 == 7) {
      param_2 = IO8(0x8f);
    }
  }
  return param_2;
}

/* @k10d FUN_000e2fc2 @ 0x000e2fc2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
signed char __attribute__((noipa)) lens_set_0_b6(int param_1)

{
  byte bVar1;
  byte bVar2;
  signed char cVar3;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined4 uStack_20;
    uint8_t pad_0_[3];
    undefined1 uStack_19;
  } frame_;
  cVar3 = '\0';
  frame_.uStack_20 = companion_read_ps();
  __DI();
  if (param_1 < 5) {
    frame_.uStack_19 = IO8(0x420);
    IO8(0x420) = 0;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xe0 | (byte)param_1;
    toggle_ram_flag_bit5();
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 & 0xf0;
    BITS8(0x0).b6 = 0;
    pa_delay_32_nops();
    bVar1 = IO8(0x0);
    bVar2 = IO8(0x0);
    IO8(0x0) = bVar2 | 0x10;
    pa_delay_32_nops();
    cVar3 = IO8(0x0);
    cVar3 = (bVar1 & 0xf) + cVar3 * '\x10';
    BITS8(0x0).b6 = 1;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 | 0xf;
    *(signed char *)(param_1 + 0x3c000) = cVar3;
    IO8(0x420) = frame_.uStack_19;
  }
  companion_write_ps(frame_.uStack_20);
  return cVar3;
}
