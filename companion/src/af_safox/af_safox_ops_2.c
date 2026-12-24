/* af_safox_ops_2.c - Companion SAFOX VIII AF Operations Part 2 (0xd0cfe..0xd1c98)
 * Consolidated from 27 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d af_safox_set_3ce62_b0 @ 0x000d0cfe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates multiple global flag conditions and sets DAT_0003ce10 or modifies
 *   DAT_0003ce62-64 based on the result.
 * summary:
 *   Calls compute_clamped_offset_value_000cd256 and checks its return value against zero.
 *   If zero, it inspects bits in DAT_0003ce04, DAT_0003f2d9, DAT_0003c036, DAT_0003c198,
 *   and DAT_0003ce67. If all specific conditions are met, it calls
 *   af_safox_set_3ce62_b1(1) and sets DAT_0003ce10 to 1, returning 0. If conditions
 *   fail, it sets bit 0 of DAT_0003ce62 and clears DAT_0003ce63/64, returning 0x10. If the
 *   initial check fails, it clears DAT_0003ce10 and returns 0x12.
 * @end */
uint32_t af_safox_set_3ce62_b0(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0x10;
  iVar1 = sm_compute_clamped_offset_value();
  if ((iVar1 == 0) && (((IO8(0x3ce04) & 8) == 0 || ((IO8(0x3f2d9) & 0x20) == 0)))) {
    if ((((IO8(0x3ce04) & 8) == 0) || ((IO8(0x3f2d9) & 0x10) == 0)) && ((BITS8(0x3c036).b0 == 0))) {
      if (((BITS8(0x3c198).b1 == 0)) && (IO8(0x3ce67) == '\0')) {
        af_safox_set_3ce62_b1(1);
        IO8(0x3ce10) = 1;
        uVar2 = 0;
      }
      else {
        BITS8(0x3ce62).b0 = 1;
        IO8(0x3ce63) = 0;
        IO8(0x3ce64) = 0;
      }
    }
  }
  else {
    IO8(0x3ce10) = 0;
    uVar2 = 0x12;
  }
  return uVar2;
}

/* @k10d process_buffered_value_with_scaling @ 0x000d0d76
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Reads a value from a buffer, optionally scales it, and passes the result to an output
 *   function.
 * summary:
 *   The function checks several state flags (DAT_0003ce62, DAT_0003c036, DAT_0003ce08)
 *   before proceeding. It retrieves a value from DAT_0003f2db, potentially scales it using
 *   a factor from DAT_0003f4b1 and a value returned by unsigned_divide, and then calls
 *   FUN_000d0fa6 with the result. It increments an index (DAT_0003ce63) and sets a flag
 *   (bit 5 of DAT_0003cf0e) if the index reaches a limit. If the processed value is zero,
 *   it clears a flag and calls configure_timer_channels.
 * @end */
void process_buffered_value_with_scaling(void)

{
  int iVar1;
  uint uVar2;
  
  if ((BITS8(0x3ce62).b0 != 0)) {
    if ((BITS8(0x3c036).b0 == 0)) {
      if ((BITS8(0x3ce08).b1 == 0)) {
        IO8(0x3ce17) = IO8(0x3f2db);
        uVar2 = (uint)IO8(0x3f2da);
        if (IO8(0x3f4b5) >> 4 != 0) {
          iVar1 = unsigned_divide(IO8(0x3ce63), __frv_reg_unset(5));
          IO8(0x3ce17) = (IO8(0x3f4b1) & 0xf) * (signed char)iVar1 + IO8(0x3ce17);
          uVar2 = uVar2 + (IO8(0x3f4b5) & 0xf) * iVar1;
        }
        af_safox_set_400_b4(uVar2);
        IO8(0x3ce63) = IO8(0x3ce63) + 1;
        if ((uint)IO8(0x3ce63) == (IO8(0x3f2dd) + 8) - (uint)IO8(0x3ce67)) {
          BITS8(0x3cf0e).b5 = 1;
        }
        if ((BITS8(0x3ce62).b1 == 0)) {
          af_safox_set_3ce62_b1(1);
        }
        IO8(0x3ce08) = IO8(0x3ce08) | 2;
      }
      if (IO8(0x3ce17) == '\0') {
        IO8(0x3ce08) = IO8(0x3ce08) & 0xfd;
        configure_timer_channels();
      }
    }
    else {
      BITS8(0x3ce01).b7 = 0;
      BITS8(0x3ce62).b0 = 0;
      IO8(0x3ce08) = IO8(0x3ce08) & 0xfd;
    }
  }
  return;
}

/* @k10d clear_flag_and_set_state @ 0x000d0e40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 1 of a state word and sets bit 3 of a control word if a specific condition
 *   is met.
 * summary:
 *   The function checks if bit 0 of DAT_0003ce62 is set. If so, it clears bit 1 of
 *   DAT_0003ce08, zeroes DAT_0003ce17, and sets bit 3 of DAT_0003ce62 if bit 0 of
 *   DAT_0003c036 is clear. No external calls are made.
 * @end */
void clear_flag_and_set_state(void)

{
  if ((BITS8(0x3ce62).b0 != 0)) {
    BITS8(0x3ce08).b1 = 0;
    IO8(0x3ce17) = 0;
    if ((BITS8(0x3c036).b0 == 0)) {
      BITS8(0x3ce62).b3 = 1;
    }
  }
  return;
}

/* @k10d poll_status_and_clear_flags @ 0x000d0e62
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status function in a loop while specific global flags are set, clearing them
 *   upon a zero return.
 * summary:
 *   The function checks two global flags (DAT_0003ce06 and DAT_0003ce62) before entering a
 *   loop. It repeatedly calls poll_event_and_dispatch_000cbe84 and
 *   update_state_flag_and_dispatch_000db35a, manipulating bits in DAT_000000d1 and
 *   DAT_000000f6. If update_state_flag_and_dispatch_000db35a returns 0, it calls
 *   FUN_000d0eea and clears bit 1 of DAT_0003ce62. The loop exits if the initial flags
 *   change or if poll_event_and_dispatch_000cbe84 returns non-zero.
 * @end */
uint8_t poll_status_and_clear_flags(uint32_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  
  uVar2 = 0;
  if (((BITS8(0x3ce06).b0 == 0)) && ((IO8(0x3ce62) & 7) != 0)) {
    while (iVar3 = sm_poll_event_and_dispatch(param_1,1), uVar2 = IO8(0x3ce10), iVar3 == 0) {
      __set_il(0x14);
      BITS8(0xd1).b0 = 0;
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 & 0x7f;
      iVar3 = update_state_flag_and_dispatch_000db35a();
      if (iVar3 == 0) {
        af_safox_set_3ce62_b2();
        IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
        IO8(0x3ce10) = (undefined1)param_1;
      }
      __set_il(0x15);
      BITS8(0xd1).b0 = 1;
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 | 0x80;
      if (IO8(0x3ce64) == '\0') {
        IO8(0x3ce64) = IO8(0x3c19a);
      }
      if ((BITS8(0x3ce06).b0 != 0)) {
        return 0;
      }
      if ((IO8(0x3ce62) & 7) == 0) {
        return 0;
      }
    }
  }
  return uVar2;
}

/* @k10d af_safox_set_3ce62_b2 @ 0x000d0eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_set_3ce62_b2(void)

{
  int iVar1;
  uint uVar2;
  
  IO8(0x3ce67) = '\0';
  if ((BITS8(0x3ce62).b2 != 0)) {
    BITS8(0x3ce62).b2 = 0;
    if ((BITS8(0x3c198).b1 == 0)) {
      iVar1 = ((uint)IO8(0x3f50b) - (uint)IO8(0x3c19a)) + -1;
      if (iVar1 < 0) {
        iVar1 = 0;
      }
      uVar2 = unsigned_divide(iVar1,5);
      if (((IO8(0x3f4b2) & 0xf) != 0) && (uVar2 < IO8(0x3f4b2) >> 4)) {
        iVar1 = unsigned_divide(__frv_reg_unset(4), __frv_reg_unset(5));
        uVar2 = (iVar1 + 1) * (uint)IO8(0x3f4b3);
        if (uVar2 < (uint)(IO8(0x3f2dd) + 8)) {
          IO8(0x3ce67) = (signed char)uVar2;
        }
      }
      if (IO8(0x3ce67) == '\0') {
        BITS8(0x3ce01).b7 = 0;
      }
    }
    if (((BITS8(0x3c036).b0 == 0)) && ((IO8(0x3c198) & 1) == 0)) {
      af_safox_set_3ce62_b1(0);
    }
  }
  IO8(0x3ce62) = IO8(0x3ce62) & 0xfe;
  return;
}

/* @k10d af_safox_set_3ce62_b1 @ 0x000d0f84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets or clears bit 1 of DAT_0003ce62 based on param_1, then calls
 *   set_flag_and_call_helper_000db7a8.
 * summary:
 *   The function tests bit 0 of param_1. If clear, it clears bit 1 of the global
 *   DAT_0003ce62 (mask 0xfd); if set, it sets bit 1 (OR with 2). It then unconditionally
 *   calls set_flag_and_call_helper_000db7a8. The role of DAT_0003ce62 and
 *   set_flag_and_call_helper_000db7a8 is not determinable from the given information.
 * @end */
void __attribute__((noipa)) af_safox_set_3ce62_b1(uint param_1)

{
  if ((param_1 & 1) == 0) {
    BITS8(0x3ce62).b1 = 0;
  }
  else {
    BITS8(0x3ce62).b1 = 1;
  }
  set_flag_and_call_helper_000db7a8();
  return;
}

/* @k10d af_safox_set_400_b4 @ 0x000d0fa6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) af_safox_set_400_b4(uint16_t param_1)

{
  byte bVar1;
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0xf;
  BITS8(0x400).b4 = 1;
  IO8(0x62) = 0x10;
  update_ram_byte_bits(0xb);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x60;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | 0x10;
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 1;
  write_two_byte_status_pair(param_1);
  BITS8(0x0).b2 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  companion_write_ps(uStack_10);
  return;
}

/* @k10d check_mode_transition_allowed @ 0x000d100c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Validates a state transition by checking bit flags in global status registers and
 *   returning a boolean-like result.
 * summary:
 *   The function takes two parameters, likely representing a current state and a target
 *   state or index. It reads several global byte variables (DAT_0003f2d8, DAT_0003cf0e,
 *   etc.) to check specific bit conditions. If param_1 is 0, it performs a series of checks
 *   involving bit 7 and 6 of DAT_0003cf0e and compares a value derived from DAT_0003f2d8
 *   against an array element at DAT_0003cf10 + param_2. If param_1 is non-zero, it checks a
 *   complex combination of bits in DAT_0003f2d8, DAT_0003ce06, DAT_0003cb80, and
 *   DAT_0003c101, along with range checks on DAT_0003cc30 and DAT_0003cd57. It returns
 *   param_1 modified to 0 or -1 based on these conditions, suggesting a permission or
 *   validity check for a state change.
 * @end */
int check_mode_transition_allowed(int param_1,int param_2)

{
  byte bVar1;
  
  if (param_1 == 0) {
    bVar1 = IO8(0x3f2d8) & 0xf;
    if (((BITS8(0x3cf0e).b7 != 0)) && ((IO8(0x3f2d8) & 0xf) != 0)) {
      bVar1 = 0;
    }
    if (((BITS8(0x3cf0e).b6 != 0)) && (1 < bVar1)) {
      bVar1 = 1;
    }
    if (((&DAT_0003cf10)[param_2] & 0xf) < bVar1) {
      param_1 = -1;
    }
  }
  else if ((((((IO8(0x3f2d8) & 0x20) != 0) && ((BITS8(0x3ce06).b1 != 0))) &&
            ((BITS8(0x3cb80).b3 == 0))) &&
           ((IO16(0x3cc30) < 0x33 && ((IO8(0x3f285) & 0xf) <= (IO8(0x3cf0f) & 0xf))))) &&
          (((BITS8(0x3c101).b2 != 0) && ((-1 < IO8(0x3cd57) && (IO8(0x3cd57) < '\x14')))))) {
    param_1 = 0;
  }
  return param_1;
}

/* @k10d af_safox_set_3ce06_b1 @ 0x000d10a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_set_3ce06_b1(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  if (((BITS8(0x3ce62).b3 != 0)) && ((BITS8(0x3cb80).b0 == 0))) {
    iVar5 = (int)IO8(0x3cd58);
    uVar3 = iVar5 >> 2;
    if ((IO8(0x3c102) & 7) != 7) {
      uVar3 = (int)IO8(0x3cd57) >> 2;
    }
    if ((IO8(0x3c102) & 7) == 3) {
      uVar3 = 0xf;
    }
    uVar4 = (uint)(IO8(0x3f4b1) >> 4);
    if ((uVar4 != 0) && ((BITS8(0x3c101).b2 != 0))) {
      uVar1 = af_safox_read_3cd5a(uVar3,5);
      IO8(0x3ce65) = (byte)uVar1;
      uVar2 = af_safox_read_3cd5a(uVar3,iVar5 >> 2);
      IO8(0x3ce66) = (undefined1)uVar2;
      if ((((IO8(0x3ce65) < uVar4) && ((uVar2 & 0xff) < uVar4)) ||
          ((1 < (int)uVar3 && ((int)uVar3 < 4)))) &&
         (IO8(0x3ce01) = IO8(0x3ce01) & 0x7f, (BITS8(0x3f2d9).b3 != 0))) {
        BITS8(0x3ce06).b1 = 1;
      }
    }
  }
  return;
}

/* @k10d clamp_index_and_return_table_byte @ 0x000d1140
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps an input index to the range 0-15 and returns the byte at that offset in a
 *   16-byte table.
 * summary:
 *   The function adds 3 to the input parameter, clamps the result to the range [0, 15], and
 *   uses it as an index into the 16-byte table at DAT_000fb084. It returns the single byte
 *   at that position. No other side effects or callees are present.
 * @end */
uint8_t __attribute__((noipa)) clamp_index_and_return_table_byte(int param_1)

{
  param_1 = param_1 + 3;
  if (param_1 < 0) {
    param_1 = 0;
  }
  if (0xe < param_1) {
    param_1 = 0xf;
  }
  return (&DAT_000fb084)[param_1];
}

/* @k10d af_safox_read_3cd5a @ 0x000d1156
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noipa)) af_safox_read_3cd5a(uint32_t param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  if ((int)param_2 < 1) {
    param_2 = (uint)(100 < IO16(0x3cd5a));
  }
  iVar1 = clamp_index_and_return_table_byte(__frv_reg_unset(4));
  iVar2 = clamp_index_and_return_table_byte(param_2);
  iVar1 = iVar1 - iVar2;
  if (iVar1 < 0) {
    iVar1 = -iVar1;
  }
  uVar3 = clamp_shifted_value_to_16_bits(iVar1);
  uVar4 = clamp_product_to_16bit_000ce692(IO16(0x3cd5a),IO16(0x3cd5a));
  uVar4 = clamp_product_to_16bit_000ce692(uVar3,uVar4);
  return uVar4;
}

/* @k10d process_flag_gated_state_update @ 0x000d11b8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a high bit in a status word and updates adjacent state variables based on the
 *   return value of a helper function.
 * summary:
 *   The function tests bit 7 of DAT_0003ce02. If set, it copies DAT_0003ce36 to
 *   DAT_0003ce30 and adds DAT_0003ce38 to DAT_0003ce34. It then calls
 *   extract_and_pass_nibble; if the result is 0, it either calls tick_state_machine and
 *   clears bit 7 of DAT_0003ce02 (if bit 6 of DAT_0003f281 is clear) or sets bit 0 of
 *   DAT_0003ce05. If the result is non-zero, it calls
 *   clear_state_flags_and_call_initializers and sets bit 1 of DAT_0003ce06. The specific
 *   roles of the DAT globals and callees are unknown.
 * @end */
void process_flag_gated_state_update(void)

{
  int iVar1;
  
  if ((BITS8(0x3ce02).b7 != 0)) {
    IO16(0x3ce30) = IO16(0x3ce36);
    IO16(0x3ce34) = IO16(0x3ce34) + IO16(0x3ce38);
    iVar1 = extract_and_pass_nibble();
    if (iVar1 == 0) {
      if ((BITS8(0x3f281).b6 == 0)) {
        tick_state_machine();
        IO8(0x3ce02) = IO8(0x3ce02) & 0x7f;
      }
      else {
        BITS8(0x3ce05).b0 = 1;
      }
    }
    else {
      clear_state_flags_and_call_initializers();
      BITS8(0x3ce06).b1 = 1;
    }
  }
  return;
}

/* @k10d af_safox_set_3ce02_b7 @ 0x000d1212
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine based on flags in DAT_0003ce05 and DAT_0003ce01 to trigger
 *   specific subroutines.
 * summary:
 *   The function checks multiple bit flags in global variables to determine the current
 *   state. Depending on the flags, it calls various subroutines like
 *   update_state_flags_and_offset, FUN_000d184e, or FUN_000d19f0, and updates other global
 *   state variables. It returns a small integer (0, 1, 3, or 8) indicating the outcome or
 *   next state.
 * @end */
uint8_t af_safox_set_3ce02_b7(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  uVar2 = 8;
  IO16(0x3ce38) = 0;
  iVar6 = compute_state_index_value();
  if ((-1 < iVar6) && ((IO8(0x3ce05) & 0x40) == 0)) {
    IO16(0x3ce1a) = IO16(0x3ce1c);
    if ((IO8(0x3ce05) & 2) == 0) {
      sm_update_state_flags_and_offset(0xffff);
      af_safox_write_3ce22();
    }
    if ((IO8(0x3ce01) & 1) != 0) {
      while ((IO8(0x3ce05) & 0x10) != 0) {
        process_state_transition();
        if ((IO8(0x3ce01) & 1) == 0) {
          return 8;
        }
      }
      iVar6 = check_two_flag_bits_000ce7a6();
      if (((iVar6 != 0) || (bVar1 = IO8(0x5), (bVar1 & 4) != 0)) ||
         (((BITS8(0x3ce06).b5 == 0) &&
          ((((BITS8(0x3f282).b3 != 0) || ((BITS8(0x3ce08).b3 == 0))) || (IO8(0x3ce2f) != '\0')))))) {
        IO16(0x3ce24) = IO16(0x3ce30);
        clamp_products_and_send_command();
        BITS8(0x3ce02).b7 = 0;
        BITS8(0x3ce06).b1 = 1;
        iVar6 = sm_poll_event_and_dispatch(1,0);
        return iVar6 == 0;
      }
      sm_check_flags_and_dispatch();
      sm_write_hw_ports_and_update_flags();
      do {
      } while ((IO8(0x3ce01) & 4) != 0);
      sm_clear_bit1_of_dat_0003ce01();
      uVar3 = (uint)IO16(0x3ce18);
      do {
        uVar4 = (uint)IO16(0x3ce32);
        iVar6 = af_safox_write_3ce38(IO16(0x3ce30),-uVar3);
        uVar5 = (uint)IO16(0x3ce2c);
        iVar7 = af_safox_read_5a(IO16(0x3ce30));
        if (-1 < (int)(iVar7 + ((uVar4 + iVar6) - uVar5))) break;
      } while ((uint)IO16(0x3ce18) + -uVar3 < 0x33);
      BITS8(0x3ce06).b6 = 1;
      if ((IO8(0x3c447) == '\x01') && ((IO8(0x3ce05) & 0x20) != 0)) {
        BITS8(0x3ce02).b7 = 1;
        IO16(0x3ce1a) = IO16(0x3ce1a) + IO16(0x3ce2c);
      }
      af_safox_write_3ce05();
      uVar2 = 3;
    }
  }
  return uVar2;
}

/* @k10d compute_state_index_value @ 0x000d1384
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a 16-bit index value based on state flags and returns it or -1 if limits are
 *   exceeded.
 * summary:
 *   The function reads a state byte from DAT_0003ce05, clears bit 4, and calls
 *   compute_signed_offset_value_000d1668 to obtain an index. It branches on bits 0 and 1 of
 *   the state byte to calculate a value using callees like scale_value_by_mode_factor and
 *   compute_clamped_delta_value. The result is stored in DAT_0003ce30 and returned, or -1
 *   is returned if the computed value exceeds a limit derived from DAT_0003f4a8 and
 *   DAT_0003ce0e.
 * @end */
int compute_state_index_value(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  byte bVar6;
  int iStack_20;
  
  uVar1 = (uint)IO8(0x3ce05);
  BITS8(0x3ce05).b4 = 0;
  af_safox_write_3cc6a();
  iStack_20 = af_safox_set_3ce05_b3();
  if (-1 < iStack_20) {
    if (iStack_20 == 0) {
      uVar3 = (uint)IO16(0x3ce30);
    }
    else {
      uVar3 = clamp_shifted_value_to_16_bits((uint)IO16(0x3ce34));
    }
    uVar4 = (uint)(IO8(0x3f488) >> 1);
    if ((uint)(IO16(0x3cf2e) >> 8) <= (uint)(IO8(0x3f488) >> 1)) {
      uVar4 = (uint)(IO16(0x3cf2e) >> 8);
    }
    uVar2 = (uint)IO16(0x3ce18);
    bVar6 = IO8(0x3f4a8) >> 4;
    if ((IO8(0x3ce05) & 1) == 0) {
      if ((BITS8(0x3ce02).b7 == 0)) {
        bVar6 = IO8(0x3f4a8) & 0xf;
      }
      extract_shifted_field_if_flag_set(bVar6);
    }
    else if ((IO8(0x3ce05) & 2) == 0) {
      uVar3 = scale_value_by_mode_factor(uVar3,0);
      if ((BITS8(0x3ce02).b7 != 0)) {
        uVar3 = clamp_shifted_value_to_16_bits(uVar3);
      }
      IO16(0x3ce3a) = (undefined2)uVar3;
      IO16(0x3ce2c) = af_safox_write_3ce38(uVar3,uVar4 + uVar2);
      IO16(0x3ce1c) = IO16(0x3ce2c) ^ 0xffff;
      if ((BITS8(0x3c128).b6 != 0)) {
        IO16(0x3ce1c) = IO16(0x3ce1c) & 0x3fff;
      }
    }
    else {
      uVar5 = scale_value_by_mode_factor(uVar3,1);
      IO16(0x3cc6a) = af_safox_write_3ce3a(uVar5);
      uVar3 = compute_clamped_delta_value(uVar5,uVar4 + uVar2);
      prepare_and_send_3_byte_packet(uVar3);
      if (((uVar1 & 0x1f) >> 4 == 0) && (((IO8(0x3ce05) & 0x20) == 0 || (IO16(0x3cc6a) == 0)))) {
        IO16(0x3ce38) = 0;
      }
      else {
        IO16(0x3ce38) = -IO16(0x3ce18);
        IO16(0x3ce34) = IO16(0x3ce18);
        IO8(0x3ce05) = IO8(0x3ce05) | 0x10;
      }
      if (uVar3 == IO16(0x3ce30)) {
        uVar5 = uVar3;
      }
      IO16(0x3ce36) = (undefined2)uVar5;
      if ((((IO8(0x3ce05) & 8) == 0) && ((IO8(0x3ce05) & 4) == 0)) && ((BITS8(0x3ce02).b5 != 0)))
      {
        uVar3 = 0;
      }
    }
    IO16(0x3ce30) = (ushort)uVar3;
    IO16(0x3ce3c) = IO16(0x3cd52);
    if (((uVar3 == 0) || (uVar1 = clamp_shifted_value_to_16_bits(0x2000), uVar1 < uVar3)) ||
       (((BITS8(0x3c128).b6 == 0) &&
         (((BITS8(0x3ce02).b5 != 0) && ((uint)((IO8(0x3f4ad) & 0xf0) * 0x20) < uVar3)))))) {
      iStack_20 = -1;
    }
  }
  return iStack_20;
}

/* @k10d af_safox_write_3ce3a @ 0x000d1564
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calculates a clamped integer result by combining param_1 with several DAT globals and
 *   helper function outputs.
 * summary:
 *   The function performs a series of arithmetic operations using param_1 and multiple
 *   DAT_0003ceXX globals. It calls clamp_product_to_16bit_000ce692 and
 *   clamp_shifted_value_to_16_bits to derive intermediate values, then conditionally
 *   adjusts the result based on bit flags in DAT_0003ce02, DAT_0003ce05, and DAT_0003ce06.
 *   It also calls FUN_000d1c10 and FUN_000d1cb8 to add further offsets before clamping the
 *   final value to zero if it exceeds a threshold derived from DAT_0003ce12 and
 *   DAT_0003ce0e.
 * @end */
uint af_safox_write_3ce3a(uint param_1)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  int iStack_1c;
  
  iVar2 = clamp_product_to_16bit_000ce692(IO16(0x3ce36),param_1);
  uVar3 = clamp_shifted_value_to_16_bits(iVar2);
  IO16(0x3ce3a) = (short)uVar3;
  uVar3 = clamp_shifted_value_to_16_bits((uint)IO16(0x3cd52));
  uVar4 = clamp_product_to_16bit_000ce692(uVar3,uVar3);
  uVar3 = clamp_product_to_16bit_000ce692(uVar4,param_1);
  uVar1 = IO16(0x3ce32);
  if (((BITS8(0x3ce02).b4 != 0)) && ((uVar3 < IO16(0x3ce36) || ((BITS8(0x3c128).b6 != 0))))) {
    uVar3 = 0;
  }
  iStack_1c = 0;
  uVar6 = (uint)IO16(0x3ce32);
  if ((BITS8(0x3ce06).b5 != 0)) {
    iStack_1c = af_safox_write_3ce38(param_1,0);
    iStack_1c = iStack_1c - (uint)IO16(0x3ce2c);
    if (((IO8(0x3ce05) & 0x20) != 0) && ((IO8(0x3ce05) & 4) == 0)) {
      uVar6 = (uint)(uVar1 >> 1);
    }
  }
  iVar2 = af_safox_read_5a(param_1);
  uVar6 = uVar6 + iStack_1c + iVar2;
  uVar5 = clamp_product_to_16bit_000ce692(IO8(0x3ce12),IO16(0x3ce0e));
  if ((int)uVar6 < 0) {
    uVar6 = uVar6 - uVar5;
  }
  else if (((uVar5 < uVar6) && ((BITS8(0x3ce02).b5 == 0))) && ((IO8(0x3ce05) & 4) == 0)) {
    if ((((BITS8(0x3ce06).b5 != 0)) && (uVar3 == 0)) &&
       ((uVar6 = uVar6 - uVar5, (IO8(0x3ce05) & 0x20) != 0 &&
        ((uVar5 < uVar6 || (IO16(0x3ce36) < param_1)))))) {
      uVar6 = uVar6 - uVar5;
    }
  }
  else {
    uVar6 = 0;
  }
  return uVar6;
}

/* @k10d af_safox_set_3ce05_b3 @ 0x000d1668
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes and returns a signed offset value based on flag bits and a call to
 *   extract_and_pass_nibble.
 * summary:
 *   The function manipulates flag bits in DAT_0003ce05 (bits 3, 1, and 2) based on
 *   comparisons with DAT_0003ce12 and DAT_0003ce02. It calls process_status_and_poll_input and
 *   extract_and_pass_nibble, using the return value of the latter to determine the final
 *   returned value, which is derived from differences between DAT_0003ce1a, DAT_0003ce1c,
 *   and DAT_0003ce32. The function updates DAT_0003ce32 with the value of DAT_0003cc6a
 *   (negated if bit 2 of DAT_0003ce05 is set) before returning.
 * @end */
uint af_safox_set_3ce05_b3(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = 0;
  if ((ushort)((ushort)IO8(0x3ce12) << 1) < IO16(0x3cc30)) {
    BITS8(0x3ce05).b3 = 0;
  }
  else {
    BITS8(0x3ce05).b3 = 1;
  }
  uVar2 = (uint)IO16(0x3cc6a);
  if (((BITS8(0x3ce05).b1 != 0)) || ((BITS8(0x3ce02).b7 != 0))) {
    process_status_and_poll_input();
    iVar1 = (uint)IO16(0x3ce1a) - (uint)IO16(0x3ce1c);
    iVar3 = iVar1;
    if (-1 < iVar1) {
      iVar3 = iVar1 - (uint)IO16(0x3ce32);
      iVar1 = extract_and_pass_nibble();
    }
    if (iVar1 == 0) {
      IO8(0x3ce05) = IO8(0x3ce05) & 0xfb;
      uVar2 = uVar2 + iVar3;
    }
    else if ((iVar1 == 3) && (IO8(0x3ce05) = IO8(0x3ce05) | 4, (BITS8(0x3ce06).b5 != 0))) {
      uVar2 = iVar3 - uVar2;
    }
    else {
      iVar1 = -1;
      uVar2 = 0xffffffff;
    }
  }
  if (-1 < iVar1) {
    IO16(0x3ce32) = IO16(0x3cc6a);
    if ((IO8(0x3ce05) & 4) != 0) {
      IO16(0x3ce32) = -IO16(0x3cc6a);
    }
    if (((int)uVar2 < 1) && ((BITS8(0x3ce02).b4 != 0))) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d scale_value_by_mode_factor @ 0x000d1730
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Scales an input value by a factor (1-4) determined by state flags and returns the
 *   result.
 * summary:
 *   The function calculates a scaling factor (iVar2) between 1 and 4 based on several
 *   DAT_0003ce0x flag bits and comparisons with DAT_0003cc30 and DAT_0003ce36. It then
 *   applies this factor to param_1 using a weighted average formula if param_1 is less than
 *   0x3fff. Finally, it may adjust the result upward if specific conditions involving
 *   param_2 and DAT_0003ce36 are met. The callees clamp_shifted_value_to_16_bits and
 *   clamp_product_to_16bit_000ce692 are used to compute an intermediate value (uVar4) that
 *   influences the factor selection.
 * @end */
uint scale_value_by_mode_factor(uint param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  iVar2 = 1;
  uVar1 = (ushort)IO8(0x3ce12);
  if (-1 < param_2) {
    uVar3 = clamp_shifted_value_to_16_bits((uint)IO16(0x3cd52));
    uVar4 = clamp_product_to_16bit_000ce692(uVar3, __frv_reg_unset(5));
    uVar3 = clamp_product_to_16bit_000ce692(uVar4,param_1);
    if (((IO8(0x3ce02) & 0x10) != 0) && ((uVar3 < IO16(0x3ce36) || ((BITS8(0x3c128).b6 != 0))))) {
      uVar3 = 0;
    }
    if ((param_2 == 0) ||
       ((int)((uint)IO8(0x3ce05) << 0x1d ^ (uint)IO8(0x3ce02) << 0x1b | (uint)IO8(0x3ce05) << 0x1c)
        < 0)) {
      if (((IO8(0x3ce02) & 0x80) == 0) && (IO16(0x3cc30) <= (ushort)(uVar1 * 2 + 0x33))) {
        if ((IO8(0x3ce05) & 8) == 0) {
          if (uVar3 == 0) {
            iVar2 = 2;
          }
          else {
            iVar2 = 3;
          }
        }
        else if (((param_2 == 0) || ((IO8(0x3ce02) & 0x10) == 0)) ||
                (((IO8(0x3ce05) & 4) == 0 && (IO8(0x3ce12) < IO16(0x3cc30))))) {
          if (uVar3 == 0) {
            iVar2 = 1;
          }
          else {
            iVar2 = 2;
          }
        }
        else {
          iVar2 = 1;
        }
      }
      else {
        iVar2 = 4;
      }
    }
    else {
      iVar2 = 1;
    }
  }
  if (param_1 < 0x3fff) {
    param_1 = param_1 * iVar2 + (4 - iVar2) * (uint)IO16(0x3ce30) >> 2;
  }
  if (((0 < param_2) && ((IO8(0x3ce02) & 0x10) != 0)) &&
     ((param_1 >> 1) + param_1 < (uint)IO16(0x3ce36))) {
    param_1 = param_1 + IO16(0x3ce36) >> 1;
  }
  return param_1;
}

/* @k10d af_safox_write_3ce22 @ 0x000d184e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_write_3ce22(void)

{
  int iVar1;
  int iVar2;
  
  if ((BITS8(0x3ce05).b0 != 0)) {
    IO16(0x3ce22) = 0;
    if ((BITS8(0x3ce05).b1 == 0)) {
      sm_update_counter_and_flags();
      IO16(0x3ce5e) = IO16(0x3ce1c);
      IO8(0x3ce05) = IO8(0x3ce05) | 0x10;
    }
    else if ((BITS8(0x3c128).b6 == 0)) {
      iVar1 = af_safox_read_5a(IO16(0x3ce30));
      iVar2 = af_safox_write_3ce38(IO16(0x3ce30),IO8(0x3ce14));
      if (0 < (int)((iVar2 + iVar1) - (uint)IO16(0x3ce2c))) {
        IO8(0x3ce05) = IO8(0x3ce05) | 0x10;
      }
      sm_call_with_shifted_dat_bit();
    }
    sm_write_hw_ports_and_update_flags();
  }
  return;
}

/* @k10d adjust_value_with_threshold @ 0x000d18ba
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Adjusts a short value based on a computed offset and threshold comparisons, storing the
 *   result in a global.
 * summary:
 *   The function reads a flag byte and several global variables. It calls
 *   compute_clamped_delta_value to compute a base value and FUN_000d1cf8 to compute an
 *   offset. It then divides the base value by 1, 2, or 4 depending on how the offset
 *   compares to a threshold constant. The result is stored in a global short variable. If
 *   the result is zero or meets other conditions, it updates additional globals and calls
 *   two other functions.
 * @end */
void adjust_value_with_threshold(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  ushort uVar6;
  uint uVar7;
  
  uVar1 = IO16(0x3ce24);
  if (((BITS8(0x3ce05).b0 != 0)) && ((BITS8(0x3ce05).b4 != 0))) {
    uVar7 = (uint)IO16(0x3cc6a);
    uVar5 = (uint)IO16(0x3ce18);
    if ((BITS8(0x3ce05).b1 != 0)) {
      if (IO16(0x3ce38) < 0) {
        uVar5 = uVar5 + (int)IO16(0x3ce38);
        if ((int)uVar5 < 0) {
          uVar5 = 0;
        }
      }
      else {
        uVar7 = 0;
      }
    }
    uVar3 = compute_clamped_delta_value(IO16(0x3ce30),uVar5);
    uVar6 = (ushort)uVar3;
    uVar1 = uVar6;
    if ((BITS8(0x3c128).b6 == 0)) {
      uVar2 = (uint)IO16(0x3ce1c);
      iVar4 = af_safox_clamp_product_to_16bit(uVar5,(uint)IO16(0x3ce30),uVar3);
      uVar5 = (uVar2 - uVar7) - iVar4;
      uVar1 = IO16(0x5a);
      if (uVar2 - uVar7 < (uint)uVar1) {
        iVar4 = 3;
      }
      else {
        uVar1 = IO16(0x5a);
        if (uVar5 + 5 < (uint)uVar1) {
          iVar4 = 2;
        }
        else {
          iVar4 = 1;
        }
      }
      IO16(0x3ce24) = (ushort)(uVar3 >> iVar4);
      uVar1 = IO16(0x5a);
      if (((uVar1 <= uVar5) || (200 < IO16(0x3ce22))) || (uVar1 = IO16(0x3ce24), IO16(0x3ce24) == 0)
         ) {
        if ((BITS8(0x3ce05).b1 == 0)) {
          IO16(0x3ce36) = IO16(0x3ce30);
          IO16(0x3ce30) = uVar6;
        }
        else if (IO16(0x3ce38) < 0) {
          IO16(0x3ce38) = 0;
          IO16(0x3ce30) = uVar6;
        }
        IO8(0x3ce05) = IO8(0x3ce05) & 0xef;
        sm_check_flags_and_dispatch();
        sm_write_hw_ports_and_update_flags();
        IO8(0x3ce05) = IO8(0x3ce05) | 2;
        uVar1 = IO16(0x3ce24);
      }
    }
  }
  IO16(0x3ce24) = uVar1;
  return;
}

/* @k10d clear_state_flags_and_call_initializers @ 0x000d19b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in two global byte variables and zeroes four global words, then
 *   calls three unknown functions.
 * summary:
 *   The function masks DAT_0003ce04 with 0x7f (clearing bit 7) and DAT_0003ce01 with 0xef
 *   (clearing bit 3). It then calls FUN_000cd58c, FUN_000d19f0, and
 *   clear_flag_bit_and_counter. Finally, it sets four global variables (_DAT_0003ce38,
 *   _DAT_0003ce30, _DAT_0003ce36, _DAT_0003ce3a) to zero. The specific roles of the globals
 *   and callees are not determinable from the provided context.
 * @end */
void clear_state_flags_and_call_initializers(void)

{
  BITS8(0x3ce04).b7 = 0;
  BITS8(0x3ce01).b4 = 0;
  sm_process_transition_flags();
  af_safox_write_3ce05();
  clear_flag_bit_and_counter();
  IO16(0x3ce38) = 0;
  IO16(0x3ce30) = 0;
  IO16(0x3ce36) = 0;
  IO16(0x3ce3a) = 0;
  return;
}

/* @k10d af_safox_write_3ce05 @ 0x000d19f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_write_3ce05(void)

{
  sm_clear_status_flag_bits();
  IO8(0x3ce05) = 0;
  update_nibble_and_flag_state();
  return;
}

/* @k10d update_nibble_and_flag_state @ 0x000d1a06
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a 4-bit value from DAT_0003f4a9 based on bit 5 of DAT_0003c101 and bits 0-2 of
 *   DAT_0003c102, storing it in DAT_0003ce2e, and clears bit 7 of DAT_0003ce05 or sets
 *   DAT_0003ce36 to 0 based on bit 2 of DAT_0003ce06.
 * summary:
 *   The function performs two independent state updates. First, it checks if bit 5 of
 *   DAT_0003c101 is clear and bits 0-2 of DAT_0003c102 are not all set; if so, it stores
 *   the lower nibble of DAT_0003f4a9 into DAT_0003ce2e, otherwise it stores the upper
 *   nibble. Second, it checks bit 2 of DAT_0003ce06; if clear, it clears bit 7 of
 *   DAT_0003ce05, otherwise it sets DAT_0003ce36 to 0. No callees are invoked.
 * @end */
void update_nibble_and_flag_state(void)

{
  if (((BITS8(0x3c101).b5 == 0)) && ((IO8(0x3c102) & 7) != 7)) {
    IO8(0x3ce2e) = IO8(0x3f4a9) & 0xf;
  }
  else {
    IO8(0x3ce2e) = IO8(0x3f4a9) >> 4;
  }
  if ((BITS8(0x3ce06).b2 == 0)) {
    BITS8(0x3ce05).b7 = 0;
  }
  else {
    IO16(0x3ce36) = 0;
  }
  return;
}

/* @k10d clear_flag_bit_and_counter @ 0x000d1a4c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 7 of DAT_0003ce02 and zeroes DAT_0003ce2f.
 * summary:
 *   The function performs two simple memory writes: it masks DAT_0003ce02 with 0x7f to
 *   clear its most significant bit, and sets DAT_0003ce2f to 0. No other operations or
 *   callees are present. The specific roles of these two globals are not determinable from
 *   the pseudocode alone.
 * @end */
void clear_flag_bit_and_counter(void)

{
  BITS8(0x3ce02).b7 = 0;
  IO8(0x3ce2f) = 0;
  return;
}

/* @k10d tick_state_machine @ 0x000d1a5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Advances a countdown timer and updates a status flag byte based on a polled condition.
 * summary:
 *   The function decrements a counter at DAT_0003ce2e and calls compute_state_index_value
 *   to check a condition. Depending on the counter value and the result of
 *   compute_state_index_value, it sets or clears bit 0 and bit 7 of the status byte at
 *   DAT_0003ce05. It returns the value of bit 0 of DAT_0003ce05.
 * @end */
byte tick_state_machine(void)

{
  short sVar1;
  int iVar2;
  
  sVar1 = IO16(0x3ce36);
  IO16(0x3ce36) = IO16(0x3ce30);
  iVar2 = compute_state_index_value();
  if (((((sVar1 == 0) || (IO16(0x3cc6a) < (ushort)((IO8(0x3c107) & 0xf) << 2))) ||
       ((short)IO16(0x3ce36) < 1)) ||
      (((BITS8(0x3ce02).b4 != 0) && (IO16(0x3ce36) < IO16(0x3ce30))))) ||
     (((BITS8(0x3ce02).b5 != 0) && (IO16(0x3ce30) < IO16(0x3ce36))))) {
    IO16(0x3ce36) = IO16(0x3ce30);
    IO8(0x3ce05) = IO8(0x3ce05) & 0x7f;
  }
  IO8(0x3ce2e) = IO8(0x3ce2e) + -1;
  if ((IO8(0x3ce2e) == '\0') || ((IO8(0x3ce2f) != '\0' && ((IO8(0x3ce05) & 0x80) != 0)))) {
    if ((iVar2 < 0) && (((BITS8(0x3c128).b6 != 0) || ((IO8(0x3ce05) & 8) != 0)))) {
      IO8(0x3ce2e) = '\x01';
    }
    else {
      iVar2 = 0;
    }
    if (-1 < iVar2) {
      IO8(0x3ce05) = IO8(0x3ce05) | 1;
      IO16(0x3ce30) = IO16(0x3ce36);
      extract_nibble_from_byte();
    }
  }
  else {
    IO8(0x3ce05) = IO8(0x3ce05) & 0x7f;
    if (-1 < iVar2) {
      IO8(0x3ce05) = IO8(0x3ce05) | 0x80;
      BITS8(0x3ce08).b4 = 1;
    }
  }
  return IO8(0x3ce05) & 1;
}

/* @k10d compute_clamped_delta_value @ 0x000d1b26
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a signed delta from two calls to unsigned_divide, applies conditional
 *   adjustments, and returns a clamped result.
 * summary:
 *   The function calls unsigned_divide twice to obtain a difference, then applies
 *   conditional logic based on flags in DAT_0003ce02 and DAT_0003ce05. It invokes
 *   clamp_product_to_16bit_000ce660, clamp_product_to_16bit_000ce692, and
 *   clamp_shifted_value_to_16_bits to process the value, applying sign inversions and
 *   offsets. The result is clamped to a minimum value derived from DAT_0003f4ad before
 *   being returned.
 * @end */
uint compute_clamped_delta_value(uint param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  
  iVar6 = 0;
  iVar1 = unsigned_divide(0xffff,param_1);
  iVar2 = unsigned_divide(0xffff,IO16(0x3ce36));
  iVar1 = iVar1 - iVar2;
  if ((IO8(0x3ce02) & 0x10) == 0) {
    if (((IO8(0x3ce05) & 4) == 0) || (iVar1 < 1)) {
      iVar1 = -iVar1;
    }
    else {
      param_1 = (uint)IO16(0x3ce30);
    }
    if (((IO8(0x3ce05) & 2) == 0) || ((IO8(0x3ce05) & 4) != 0)) {
      iVar6 = (IO8(0x3f4ab) & 0xf0) << 1;
    }
  }
  else if ((IO8(0x3ce05) & 4) == 0) {
    iVar6 = (IO8(0x3f4ab) & 0xf) << 5;
  }
  if (((IO8(0x3ce05) & 2) != 0) && (iVar6 != 0)) {
    iVar6 = 0x80;
  }
  if (iVar1 < 0) {
    uVar3 = scale_value_by_mode_factor(param_1, __frv_reg_unset(5));
  }
  else {
    uVar4 = clamp_product_to_16bit_000ce660(iVar1,param_2);
    iVar1 = clamp_product_to_16bit_000ce692(uVar4,iVar6);
    if ((IO8(0x3ce02) & 0x20) != 0) {
      iVar1 = -iVar1;
    }
    if (iVar1 + 0x100 < 1) {
      uVar3 = 0xffff;
    }
    else {
      uVar3 = clamp_shifted_value_to_16_bits(param_1);
    }
  }
  uVar5 = (IO8(0x3f4ad) & 0xf) << 2;
  if (uVar3 < uVar5) {
    uVar3 = uVar5;
  }
  return uVar3;
}

/* @k10d af_safox_write_3ce38 @ 0x000d1c10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t af_safox_write_3ce38(uint32_t param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  IO16(0x3ce38) = 0;
  iVar1 = check_two_flag_bits_000ce7a6();
  if (iVar1 == 0) {
    iVar1 = compute_offset_with_flag();
    IO16(0x3ce38) = (undefined2)iVar1;
    if (param_2 < 0) {
      param_2 = param_2 + (uint)IO16(0x3ce18) + iVar1;
    }
    else {
      param_2 = (param_2 + (uint)IO16(0x3ce18)) * 2 + iVar1;
    }
    if (((IO8(0x3ce05) & 2) == 0) &&
       (IO8(0x3ce05) = IO8(0x3ce05) | 0x20, (BITS8(0x3f281).b5 != 0))) {
      IO8(0x3ce13) = 0x33;
    }
    uVar2 = compute_clamped_delta_value(param_1,param_2);
    uVar2 = af_safox_clamp_product_to_16bit(iVar1,param_1,uVar2);
    if ((IO8(0x3c102) & 7) == 3) {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d compute_offset_with_flag @ 0x000d1c98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns the sum of two globals, conditionally adding a third based on bit 6 of a flag
 *   word.
 * summary:
 *   Adds DAT_0003f4ac and _DAT_0003c1f0. If bit 6 (0x40) of DAT_0003ce80 is clear, it also
 *   adds DAT_0003f4af. No callees are invoked and no memory is written, so this is a pure
 *   arithmetic helper. The roles of the three data globals are not revealed by this code
 *   alone.
 * @end */
int compute_offset_with_flag(void)

{
  int iVar1;
  
  iVar1 = (uint)IO8(0x3f4ac) + (uint)IO16(0x3c1f0);
  if ((BITS8(0x3ce80).b6 == 0)) {
    iVar1 = iVar1 + (uint)IO8(0x3f4af);
  }
  return iVar1;
}
