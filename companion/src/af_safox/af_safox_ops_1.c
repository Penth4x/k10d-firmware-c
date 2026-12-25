/* af_safox_ops_1.c - Companion SAFOX VIII AF Operations Part 1 (0xd003a..0xd0cd0)
 * Consolidated from 27 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d poll_flag_and_return_bits @ 0x000d003a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Waits for a bit in DAT_0000004f while DAT_00000005 bit 7 is set, then returns bits 2-3
 *   of DAT_0000004f.
 * summary:
 *   Calls two unknown functions (clear_bit3_and_halt with a modified constant,
 *   dispatch_param_to_callees with 0) and initializes two globals. It then polls
 *   DAT_0000004f bit 26 until it is set, provided DAT_00000005 bit 7 remains set. Finally,
 *   it extracts and returns bits 2 and 3 from DAT_0000004f. The specific hardware or
 *   protocol context is not determinable from the provided pseudocode and unknown callees.
 * @end */
uint __attribute__((noipa)) poll_flag_and_return_bits(void)

{
  byte bVar1;
  
  clear_bit3_and_halt(IO16(0x3cf0a) | 8);
  dispatch_param_to_callees(0);
  IO16(0x48) = 0x200;
  IO16(0x4e) = 0x803;
  bVar1 = IO8(0x5);
  while (((bVar1 & 0x80) != 0 && (bVar1 = IO8(0x4f), (bVar1 & 4) == 0))) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x4f);
  return (bVar1 & 7) >> 2;
}

/* @k10d poll_status_and_set_flags @ 0x000d008c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status byte for a bit-6 condition and updates a local flag byte based on
 *   several checks.
 * summary:
 *   The function calls FUN_000d5642 and clear_bit3_and_halt, then waits in a loop until bit
 *   6 of DAT_00000079 is set. It clears bit 0 of DAT_0003cf03, sets DAT_0000007a to 0x23,
 *   and re-enables a bit in DAT_00000079. It then sets bit 0 of DAT_0003cf03 if
 *   DAT_00000005 lacks bit 7 or if poll_flag_and_return_bits returns non-zero. Finally, it
 *   calls clear_bit_and_dispatch_state and returns 0xe if bit 0 of DAT_0003cf03 is set and
 *   DAT_0000007e is greater than 0xf0.
 * @end */
int poll_status_and_set_flags(void)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  
  cc_wait_for_mode_flag_and_toggle(IO8(0x3f496));
  clear_bit3_and_halt(0xfff8);
  if (((IO8(0x3f284) & 1) != 0) && ((IO8(0x3f284) & 2) == 0)) {
    IO8(0xac) = 10;
    write_masked_field_and_call_two_routines(0xd,IO16(0x3c00e) | 0x10);
  }
  cc_wait_for_mode_flag_and_toggle(IO8(0x3f497));
  BITS8(0x3cf03).b0 = 0;
  IO16(0x7a) = 0x8223;
  IO16(0x78) = 0x1004;
  BITS8(0x79).b7 = 0;
  BITS8(0x79).b1 = 1;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  IO16(0x3cf0a) = IO16(0x3f2ae);
  clear_bit3_and_halt(IO16(0x3f2ae));
  bVar1 = IO8(0x5);
  if ((bVar1 & 0x80) == 0) {
    IO8(0x3cf03) = IO8(0x3cf03) | 1;
  }
  iVar3 = poll_flag_and_return_bits();
  if (iVar3 != 0) {
    IO8(0x3cf03) = IO8(0x3cf03) | 1;
  }
  clear_bit_and_dispatch_state();
  if (((IO8(0x3cf03) & 1) != 0) && (uVar2 = IO16(0x7e), 0xf0 < uVar2)) {
    iVar3 = 0xe;
  }
  return iVar3;
}

/* @k10d set_flag_and_call_helper_000d014c @ 0x000d014c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 3 of a global flag word and then calls an adjacent helper function.
 * summary:
 *   The function ORs the value 8 into the global DAT_0003cf09, modifying bit 3 of that
 *   word. It then unconditionally calls clear_bit_and_dispatch_state. The role of
 *   DAT_0003cf09 and the behavior of clear_bit_and_dispatch_state are not determinable from
 *   the provided information.
 * @end */
uint32_t af_safox_set_3cf09_b3(void)

{
  undefined4 uVar1;
  
  BITS8(0x3cf09).b3 = 1;
  uVar1 = clear_bit_and_dispatch_state();
  return uVar1;
}

/* @k10d clear_bit_and_dispatch_state @ 0x000d015a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 1 of a state word and conditionally invokes a series of state transition
 *   handlers.
 * summary:
 *   The function first calls pa_fn_0e7944 and clears bit 1 of
 *   DAT_0003ce06. It then checks bit 3 of DAT_0003cf0a; if clear, it performs further
 *   checks on DAT_0003cf09 and calls call_subroutine_with_arg_two and potentially
 *   call_subroutine_with_arg_4. It subsequently calls clear_bit3_and_halt with a modified
 *   value of DAT_0003cf0a, resets DAT_00000078, and calls call_d05b8_with_fffb. Finally, it
 *   may call wait_for_status_bits_and_copy based on bits in DAT_0003f284 and DAT_0003cf03,
 *   sets bit 3 of DAT_0003cf0a, and returns 6 or 0.
 * @end */
uint32_t __attribute__((noipa)) clear_bit_and_dispatch_state(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  pa_check_bit6_and_call_helper();
  BITS8(0x3ce06).b0 = 0;
  if ((IO16(0x3cf0a) & 8) == 0) {
    if (((IO8(0x3cf09) & 8) == 0) && (cc_call_subroutine_with_arg_two(), (IO8(0x3cf09) & 0x30) == 0)) {
      cc_call_subroutine_with_arg_4();
    }
    clear_bit3_and_halt(IO16(0x3cf0a) | 0xf88);
    IO16(0x78) = 0x1000;
    call_d05b8_with_fffb();
    if (((BITS8(0x3f284).b7 == 0)) && ((BITS8(0x3cf03).b0 == 0))) {
      wait_for_status_bits_and_copy();
    }
    IO16(0x3cf0a) = IO16(0x3cf0a) | 8;
    uVar1 = 6;
  }
  return uVar1;
}

/* @k10d compute_indexed_status_word @ 0x000d01d8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a 16-bit word from an index and table lookups, storing it in a per-index
 *   array.
 * summary:
 *   The function takes an index (param_1) and determines a base value and a count based on
 *   whether the index is less than 4, less than 7, or greater. It iterates through a table
 *   of bytes, comparing them against a target value stored in DAT_0003cf0c/d. It tracks the
 *   minimum value found in a secondary table and updates a global state array. Finally, it
 *   combines the base value with a bit derived from a global counter and the minimum value
 *   to form a 16-bit word, which is stored at 0x3cfb0 + index*2.
 * @end */
void compute_indexed_status_word(int param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined2 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  ushort uStack_1a;
  uint uStack_18;
  uint uStack_14;
  int iStack_10;
  
  if (param_1 < 4) {
    uStack_1a = (ushort)((param_1 + 1U & 3) << 4) | 0xf843;
    iStack_10 = 3;
    bVar2 = IO8(0x3cf0c);
  }
  else {
    uStack_1a = 0xf84b;
    bVar2 = IO8(0x3cf0d);
    if (param_1 < 7) {
      iStack_10 = 2;
    }
    else {
      iStack_10 = 1;
    }
  }
  uStack_14 = (uint)bVar2;
  uVar3 = 0xffff;
  uStack_18 = 0;
  if ((param_1 != 3) && (param_1 != 7)) {
    IO8(0x3cfc4) = *(undefined1 *)(param_1 + 0x3f288);
    iVar8 = 0;
    IO8(0x3cfc5) = IO8(0x3cfc4);
    IO8(0x3cfc6) = IO8(0x3cfc4);
    if (iStack_10 != 0) {
      iVar9 = 0;
      iVar6 = -1;
      do {
        iVar4 = iVar8 + param_1 * 3;
        uVar7 = (uint)(byte)((uint8_t *)&DAT_000fb048)[iVar4];
        bVar2 = (&DAT_0003cf10)[uVar7];
        uVar5 = IO16(0x3f218);
        if ((bVar2 & 0x3f) == 0) {
          uVar5 = *(undefined2 *)(uVar7 * 2 + 0x3f210);
        }
        if (uVar7 == uStack_14) {
          uStack_18 = bVar2 & 0xf;
          IO16(0x3cfaa) = uVar5;
          break;
        }
        if ((((bVar2 & 0x80) != 0) && (uVar1 = *(ushort *)(uVar7 * 2 + 0x3cf30), uVar1 < uVar3)) &&
           (uStack_18 = bVar2 & 0xf, uVar3 = uVar1, (IO16(0x3cf0a) & 0x70) != 0x70)) {
          IO16(0x3cfaa) = uVar5;
        }
        if (((IO16(0x3cf0a) & 0x70) == 0x70) &&
            (IO16(0x3cfaa + iVar9) = uVar5, iVar8 != 0)) {
          ((volatile uint32_t *)0x3cfc4)[iVar8] =
               ((volatile uint32_t *)0x3cfc4)[iVar6] -
               IO8(0x3f274 + (byte)((uint8_t *)0xfb348)[(byte)((uint8_t *)0xfb047)[iVar4]]);
        }
        iVar8 = iVar8 + 1;
        iVar6 = iVar6 + 1;
        iVar9 = iVar9 + 2;
      } while (iVar8 < iStack_10);
    }
  }
  if ((IO8(0x3f285) & 0xf) <= uStack_18) {
    uStack_18 = (IO8(0x3f285) & 0xf) - 1;
  }
  *(ushort *)(param_1 * 2 + 0x3cfb0) =
       uStack_1a | (ushort)(((*(byte *)(param_1 + 0x3f2b0) & 0xf) >> (uStack_18 & 0xf)) << 7);
  return;
}

/* @k10d scan_key_matrix_for_active_key @ 0x000d0358
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Scans a 20-entry key matrix table and returns a code for the first active key found.
 * summary:
 *   The function iterates through 20 entries (0x14) in a table at 0x3cf10, checking bit 7
 *   of each entry. For active entries, it reads a byte from 0x3cb81 and calls
 *   check_mode_transition_allowed with the low bit of that byte and the index. It compares
 *   the result against a threshold from a table at 0x3cf30. If a valid key is found, it
 *   updates DAT_0003cbd2, sets bit 6 in DAT_0003ce01, clears bit 0 in DAT_0003cb80, and
 *   returns either 1 or 11 based on bit 1 of DAT_0003ce06. The initial guard checks
 *   specific bits in DAT_0003ce00 and DAT_0003ce01 to ensure the scan is enabled and not
 *   already in progress.
 * @end */
signed char scan_key_matrix_for_active_key(void)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  signed char cVar4;
  int iVar5;
  int iVar6;
  signed char cVar7;
  bool bVar8;
  
  cVar4 = '\0';
  if ((((BITS8(0x3ce00).b5 == 0)) && ((BITS8(0x3ce01).b7 != 0))) && ((BITS8(0x3ce01).b6 == 0))
     ) {
    cVar7 = '\x03';
    iVar5 = 0;
    iVar6 = 0;
    do {
      bVar2 = IO8(0x3f2dc);
      if (((&DAT_0003cf10)[iVar5] & 0x80) != 0) {
        bVar1 = *(byte *)(iVar5 + 0x3cb81);
        uVar3 = bVar1 & 1;
        if (((BITS8(0x3f286).b7 == 0)) || ((BITS8(0x3c588).b3 == 0))) {
          cVar7 = '\x01';
          if ((bVar1 & 1) == 0) {
            bVar8 = false;
            if ((iVar5 != 0x10) && (iVar5 != 9)) {
              bVar8 = true;
            }
            if (!bVar8) {
              uVar3 = 0xffffffff;
            }
          }
        }
        bVar1 = IO8(0x3f48c);
        if ((BITS8(0x3ce09).b0 == 0)) {
          cVar7 = -0x10;
          uVar3 = check_mode_transition_allowed(*(byte *)(iVar5 + 0x3cb81) & 1,iVar5);
          bVar1 = bVar2;
        }
        if (0 < (int)uVar3) {
          cVar4 = '\0';
          break;
        }
        if ((uVar3 == 0) && ((uint)bVar1 <= (uint)((int)(uint)*(ushort *)(iVar6 + 0x3cf30) >> 7))) {
          cVar4 = cVar7;
        }
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + 2;
    } while (iVar5 < 0x14);
    IO8(0x3cbd2) = cVar4 << 4 | IO8(0x3cbd2) & 0xf;
    bVar8 = cVar4 != '\0';
    cVar4 = '\0';
    if (bVar8) {
      BITS8(0x3ce01).b6 = 1;
      BITS8(0x3cb80).b0 = 0;
      if ((BITS8(0x3ce06).b1 == 0)) {
        cVar4 = '\x01';
      }
      else {
        cVar4 = '\v';
      }
    }
  }
  return cVar4;
}

/* @k10d FUN_000d0458 @ 0x000d0458
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t af_safox_set_3ce08_b1(void)

{
  int iVar1;
  
  iVar1 = sm_poll_event_and_dispatch(0x11,1);
  while( true ) {
    if (iVar1 != 0) {
      return 0;
    }
    if (IO8(0x3ce17) == '\0') break;
    iVar1 = sm_poll_event_and_dispatch(0x11,1);
  }
  BITS8(0x3ce08).b1 = 0;
  af_safox_set_3c180_b3(1);
  if ((BITS8(0x3c18d).b6 == 0)) {
    BITS8(0x3c180).b3 = 0;
    IO8(0x3ce01) = IO8(0x3ce01) & 0x7f;
    IO8(0x3ce10) = 1;
    return 0;
  }
  IO8(0x3ce01) = IO8(0x3ce01) | 0x20;
  return 0x10;
}

/* @k10d FUN_000d04ba @ 0x000d04ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_set_3c180_b3(int param_1)

{
  byte bVar1;
  
  BITS8(0x3c180).b3 = 0;
  IO8(0x3c186) = IO8(0x3c186) & 0x3f;
  if (param_1 != 0) {
    BITS8(0x3c180).b3 = 1;
    if ((BITS8(0x3cbd2).b4 != 0)) {
      BITS8(0x3c186).b6 = 1;
    }
    if ((BITS8(0x3cbd2).b5 != 0)) {
      BITS8(0x3c186).b7 = 1;
    }
  }
  cc_call_subroutine_with_arg_5();
  __set_il(0x14);
  BITS8(0xd1).b0 = 0;
  BITS8(0xf6).b7 = 0;
  afs_dispatch_status_and_write_nibbles();
  afs_clear_state_flags_and_dispatch();
  __set_il(0x15);
  BITS8(0xd1).b0 = 1;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 | 0x80;
  return;
}

/* @k10d toggle_bit2_of_dat_ce09 @ 0x000d051e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Toggles bit 2 of DAT_0003ce09 based on the state of bit 0 of DAT_0003c036, calling
 *   af_safox_set_3cf09_b3(0) on change.
 * summary:
 *   Checks bit 0 of DAT_0003c036. If clear, sets bit 2 of DAT_0003ce09 if not already set
 *   and calls af_safox_set_3cf09_b3(0). If bit 0 is set, clears bit 2 of
 *   DAT_0003ce09 if set and calls af_safox_set_3cf09_b3(0), returning true.
 *   Returns false if no state change occurred. The role of DAT_0003c036 and DAT_0003ce09 is
 *   not determinable from the pseudocode alone.
 * @end */
bool toggle_bit2_of_dat_ce09(void)

{
  bool bVar1;
  
  bVar1 = false;
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = (BITS8(0x3ce09).b2 == 0);
    if (bVar1) {
      BITS8(0x3ce09).b2 = 1;
      af_safox_set_3cf09_b3();
    }
  }
  else if ((BITS8(0x3ce09).b2 != 0)) {
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfb;
    af_safox_set_3cf09_b3();
    bVar1 = true;
  }
  return bVar1;
}

/* @k10d clear_high_bits_in_buffer @ 0x000d0548
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears the most significant bit of a sequence of bytes in a memory buffer based on a
 *   state flag.
 * summary:
 *   The function checks a flag in DAT_0003c4dd and a counter in DAT_0003c3ff. If conditions
 *   are met, it iterates through a buffer starting at 0x0003cf10, clearing the high bit
 *   (masking with 0x7f) of each byte. The loop length is determined by the value of
 *   DAT_0003c3ff, which selects between two different ranges of bytes to process.
 * @end */
void clear_high_bits_in_buffer(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  if ((BITS8(0x3c391).b1 == 0)) {
    BITS8(0x3c4dd).b0 = 0;
  }
  if (((BITS8(0x3c4dd).b0 != 0)) && (1 < IO8(0x3c3ff))) {
    if (IO8(0x3c3ff) == 3) {
      uVar3 = 9;
      uVar1 = 0x13;
    }
    else {
      uVar3 = 0;
      uVar1 = 8;
    }
    iVar2 = (uVar1 - uVar3) + 1;
    if (uVar3 <= uVar1) {
      if (5 < iVar2) {
        do {
          (&DAT_0003cf10)[uVar3] = (&DAT_0003cf10)[uVar3] & 0x7f;
          *(byte *)(uVar3 + 0x3cf11) = *(byte *)(uVar3 + 0x3cf11) & 0x7f;
          *(byte *)(uVar3 + 0x3cf12) = *(byte *)(uVar3 + 0x3cf12) & 0x7f;
          uVar3 = uVar3 + 3;
          iVar2 = iVar2 + -3;
        } while (2 < iVar2);
      }
      if (iVar2 != 0) {
        do {
          (&DAT_0003cf10)[uVar3] = (&DAT_0003cf10)[uVar3] & 0x7f;
          uVar3 = uVar3 + 1;
          iVar2 = iVar2 + -1;
        } while (0 < iVar2);
      }
    }
  }
  return;
}

/* @k10d clear_bit3_and_halt @ 0x000d05b8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of a global flag and calls a helper with 2 or 8 before entering an
 *   infinite loop.
 * summary:
 *   The function unconditionally clears bit 3 (mask 0xf7) of DAT_00000002. It then branches
 *   on the low 3 bits of param_1: if the value is 5, 6, or 7 (i.e., (param_1 ^ 0xffffffff)
 *   & 7 < 5), it calls cc_busy_wait_on_mode_flag(2); otherwise it calls
 *   cc_busy_wait_on_mode_flag(8). Finally, it enters an infinite do-while loop, effectively
 *   halting execution. The role of DAT_00000002 and busy_wait_on_mode_flag is not
 *   determinable from the provided context.
 * @end */
void __attribute__((noipa)) clear_bit3_and_halt(uint param_1)
{
  uint sel = ~param_1 & 7;
  uint t;
  uint32_t ps;
  volatile uint8_t rx;   /* fcc drops a discarded volatile read; reading SIDR clears RDRF */

  ps = companion_read_ps();
  __DI();
  BITS8(0x2).b3 = 0;
  if ((int)sel <= 4) {
    cc_busy_wait_on_mode_flag(2);
    t = IO8(0x3f492);
  }
  else {
    cc_busy_wait_on_mode_flag(8);
    t = IO8(0x3f493);
  }
  IO8(0x77) = 0;
  IO16(0x74) = (unsigned short)t;
  IO8(0x73) = 0xb2;
  IO8(0x72) = 0x13;
  IO8(0x70) = 0;
  IO8(0x77) = 2;
  IO8(0x71) = (unsigned char)param_1;
  while (!BITS8(0x70).b3) {
  }
  IO8(0x71) = (unsigned char)((int)param_1 >> 8);
  while (!BITS8(0x70).b4) {
  }
  rx = IO8(0x71);
  (void)rx;
  while (!BITS8(0x70).b4) {
  }
  rx = IO8(0x71);
  (void)rx;
  if (sel == 4) {
    IO16(0x3cf08) = (unsigned short)param_1;
    t = IO8(0x3f494);
  }
  else if ((int)sel >= 5) {
    t = IO8(0x3f495);
  }
  else {
    t = 8;
  }
  if (BITS8(0x3f284).b1) {
    t = t << 1;
  }
  cc_busy_wait_on_mode_flag((unsigned short)t);
  BITS8(0x2).b3 = 1;
  companion_write_ps(ps);
}

/* @k10d wait_for_status_bits_and_copy @ 0x000d0690
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 1 of DAT_00000002, waits for bits 3 and 4 of DAT_00000070, copies 4 bytes
 *   from DAT_00000071 to DAT_0003cf00, and sets bit 3 of DAT_00000002.
 * summary:
 *   The function manipulates the global DAT_00000002 (clears bit 1, sets bit 3) and
 *   DAT_00000070 (checks bits 3 and 4 in a loop). It calls busy_wait_on_mode_flag with
 *   arguments 2 and 8, likely to trigger or wait for hardware events. It copies 4 bytes
 *   from the DAT_00000071 region into the DAT_0003cf00 buffer and returns a pointer to that
 *   buffer. The role of DAT_00000002 and DAT_00000070 is not determinable from the
 *   pseudocode alone.
 * @end */
uint32_t wait_for_status_bits_and_copy(void)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  BITS8(0x2).b3 = 0;
  cc_busy_wait_on_mode_flag(2);
  IO8(0x77) = 0;
  IO16(0x74) = (ushort)IO8(0x3f490);
  IO8(0x73) = 0xb2;
  IO8(0x72) = 0x13;
  IO8(0x70) = 4;
  IO8(0x77) = 2;
  IO8(0x71) = 0xff;
  iVar3 = 0;
  do {
    if (iVar3 < 3) {
      bVar1 = IO8(0x70);
      while ((bVar1 & 8) == 0) {
        bVar1 = IO8(0x70);
      }
      IO8(0x71) = 0xff;
    }
    bVar1 = IO8(0x70);
    while ((bVar1 & 0x10) == 0) {
      bVar1 = IO8(0x70);
    }
    iVar4 = iVar3 + 1;
    uVar2 = IO8(0x71);
    ((volatile uint8_t *)&DAT_0003cf00)[iVar3] = uVar2;
    iVar3 = iVar4;
  } while (iVar4 < 4);
  cc_busy_wait_on_mode_flag(8);
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 8;
  companion_write_ps(uStack_18);
  return IO32(0x3cf00);
}

/* @k10d FUN_000d0720 @ 0x000d0720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_read_3cf04(void)

{
  sm_compute_state_word_and_lookup_values();
  clear_bit3_and_halt(IO16(0x3cf04));
  clear_bit3_and_halt(IO16(0x3cf06));
  return;
}

/* @k10d dispatch_param_to_callees @ 0x000d073e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Conditionally resolves param_1 via compute_adjusted_value_000d0770, then forwards the
 *   low 16 bits to write_byte_to_ram_and_call_two_routines and calls
 *   busy_wait_on_mode_flag.
 * summary:
 *   If param_1 equals the global DAT_0003f250, it is replaced by the return value of
 *   af_safox_read_3f250(0). The lower 16 bits of param_1 are passed to
 *   write_byte_to_ram_and_call_two_routines along with the constant 0xe. Finally
 *   busy_wait_on_mode_flag is called with DAT_0003f48f. No return value is produced.
 * @end */
void dispatch_param_to_callees(uint param_1)

{
  if (param_1 == IO16(0x3f250)) {
    param_1 = af_safox_read_3f250(0);
  }
  write_byte_to_ram_and_call_two_routines(0xe,param_1 & 0xffff);
  cc_busy_wait_on_mode_flag(IO8(0x3f48f));
  return;
}

/* @k10d compute_adjusted_value_000d0770 @ 0x000d0770
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calculates a value by adding a scaled offset to a base, with the offset derived from a
 *   loop count and global variables.
 * summary:
 *   The function reads a base value from _DAT_0003f250 and adds a masked value from
 *   DAT_0003cfc7. If specific conditions on DAT_0003f255 and DAT_0003cf0e are met, it
 *   calculates a shift amount based on param_1, computes an offset using DAT_0003f254 and
 *   DAT_0003f255, and adds this to the base. If the result differs from _DAT_0003c010 and
 *   param_1 is non-zero, it calls write_byte_to_ram_and_call_two_routines with the lower 16
 *   bits of the result. The final computed value is returned.
 * @end */
uint af_safox_read_3f250(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)IO16(0x3f250) + (IO8(0x3cfc7) & 0x7f);
  if ((IO8(0x3f255) != 0) && ((BITS8(0x3cf0e).b4 == 0))) {
    iVar1 = 4;
    if (param_1 < 0x10) {
      param_1 = 0;
    }
    for (; 0x1f < param_1; param_1 = param_1 >> 1) {
      iVar1 = iVar1 + -1;
    }
    uVar2 = uVar2 + ((int)(((iVar1 * 8 - (param_1 >> 1 & 7)) + (uint)IO8(0x3f254)) *
                          (uint)IO8(0x3f255)) >> 3);
    if ((uVar2 != IO16(0x3c010)) && (param_1 != 0)) {
      write_byte_to_ram_and_call_two_routines(0xe,uVar2 & 0xffff);
    }
  }
  return uVar2;
}

/* @k10d set_flags_and_call_helpers @ 0x000d07f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bits in two global variables and calls three helper functions with specific
 *   arguments.
 * summary:
 *   The function ORs 8 into DAT_00000002 and 0x60 into DAT_00000422. It then calls
 *   write_masked_field_and_call_two_routines with 0x1c and a modified DAT_0003c00d,
 *   followed by dispatch_param_to_callees with 0. If bit 0 of DAT_0003f284 is clear, it
 *   sets DAT_000000ac to 10 and calls write_masked_field_and_call_two_routines again with
 *   0xd and a modified DAT_0003c00e. Finally, it calls clear_bit3_and_halt with 0xffb8.
 * @end */
void set_flags_and_call_helpers(void)

{
  byte bVar1;
  
  BITS8(0x2).b3 = 1;
  bVar1 = IO8(0x422);
  IO8(0x422) = bVar1 | 0x60;
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) | 0x40);
  dispatch_param_to_callees(0);
  if ((BITS8(0x3f284).b0 == 0)) {
    IO8(0xac) = 10;
    write_masked_field_and_call_two_routines(0xd,IO16(0x3c00e) | 0x10);
  }
  clear_bit3_and_halt(0xffb8);
  return;
}

/* @k10d FUN_000d084e @ 0x000d084e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_write_3cf0a(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = IO16(0x3f2aa);
  if ((((BITS8(0x3ce00).b7 != 0)) && ((BITS8(0x3f55e).b4 != 0))) &&
     (IO16(0x3ce18) < (ushort)((ushort)IO8(0x3f49d) + (ushort)IO8(0x3f49c)))) {
    cc_wait_for_mode_flag_and_toggle((ushort)IO8(0x3f49d) - (IO16(0x3ce18) - IO8(0x3f49c)));
  }
  if ((uVar2 != 0) &&
     ((((IO8(0x3ce00) & 0x40) != 0 && (IO8(0x3cfc7) < '\x01')) || ((IO8(0x3ce09) & 0xc0) != 0)))) {
    if ((IO8(0x3ce01) & 1) != 0) {
      uVar2 = uVar2 >> 3;
    }
    clear_bit3_and_halt(IO16(0x3f2ae));
    do {
      cc_busy_wait_on_mode_flag(100);
      bVar1 = IO8(0x2);
      if ((bVar1 & 0x10) == 0) break;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
    clear_bit3_and_halt(IO16(0x3cf0a) | 8);
    if (((IO8(0x3ce01) & 1) == 0) && (uVar2 == 0)) {
      poll_status_and_set_flags();
    }
  }
  step_pointer_by_flagged_interval(0);
  call_d05b8_with_fffb();
  IO16(0x3cf0a) = IO16(0x3f2ae);
  if ((IO8(0x3cf0e) & 0xf) != 0) {
    IO16(0x3cf0a) = IO16(0x3f2ae) & 0xffef;
  }
  clear_bit3_and_halt(IO16(0x3cf0a));
  return;
}

/* @k10d compute_offset_from_flag @ 0x000d0924
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects a 16-bit offset based on a flag bit and stores the sum with a base value into a
 *   global.
 * summary:
 *   Reads a flag bit (bit 3) from DAT_0003c023 to choose between two adjacent 16-bit ae_values
 *   at 0x0003f498 and 0x0003f49a. Adds the selected value to the 16-bit content of
 *   DAT_000000d8 and stores the result in DAT_0003ce70. Sets DAT_0003ce72 to zero. No
 *   callees are invoked.
 * @end */
void compute_offset_from_flag(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = IO16(0x3f498);
  if ((BITS8(0x3c023).b3 != 0)) {
    sVar1 = IO16(0x3f49a);
  }
  sVar2 = IO16(0xd8);
  IO16(0x3ce70) = sVar2 + sVar1;
  IO16(0x3ce72) = 0;
  return;
}

/* @k10d step_pointer_by_flagged_interval @ 0x000d0950
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a global pointer by a flag-dependent step size, looping until a calculated
 *   limit is reached.
 * summary:
 *   The function selects a step size (0x9c4 or 0x823) and an offset (500 or 0x535) based on
 *   bits in DAT_0003f285 and DAT_0003c023. It iterates, adjusting the global pointer
 *   _DAT_0003ce70 and calling unsigned_divide or compute_modulo_1 depending on the
 *   sign of the input parameter and the calculated difference between _DAT_000000d8 and
 *   _DAT_0003ce70. The loop terminates when the difference exceeds the parameter or a
 *   specific value (0x7ef4) is returned.
 * @end */
void step_pointer_by_flagged_interval(uint param_1)

{
  ushort uVar1;
  short sVar2;
  short sVar4;
  int iVar3;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  if ((BITS8(0x3f285).b4 != 0)) {
    if ((BITS8(0x3c023).b3 == 0)) {
      iVar7 = 0x9c4;
      sVar2 = 500;
    }
    else {
      iVar7 = 0x823;
      sVar2 = 0x535;
    }
    do {
      uVar1 = IO16(0xd8);
      uVar5 = ((uint)uVar1 - (uint)IO16(0x3ce70)) + iVar6;
      if ((int)param_1 < 0) {
        sVar4 = compute_modulo_1(IO16(0x3ce70),iVar7);
        IO16(0x3ce70) = sVar4 + sVar2;
        IO16(0x3ce72) = sVar2;
        return;
      }
      if ((int)uVar5 < 0) {
        iVar6 = IO16(0x3ce72) + 32000;
        uVar5 = uVar5 + iVar6;
        IO16(0x3ce72) = 0;
        param_1 = 0;
      }
      if (param_1 == 0) {
        iVar3 = unsigned_divide(uVar5,iVar7);
        param_1 = (iVar3 + 1) * iVar7;
        if (param_1 == 0x7ef4) {
          return;
        }
      }
    } while (uVar5 < param_1);
  }
  return;
}

/* @k10d call_d05b8_with_fffb @ 0x000d09f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls clear_bit3_and_halt with the constant argument 0xfffb.
 * summary:
 *   This function is a thin wrapper that invokes clear_bit3_and_halt with the immediate
 *   value 0xfffb and returns. No other operations, memory accesses, or state changes are
 *   visible in the pseudocode. The role of clear_bit3_and_halt is unknown, so the specific
 *   effect of this call cannot be determined.
 * @end */
void call_d05b8_with_fffb(void)

{
  clear_bit3_and_halt(0xfffb);
  return;
}

/* @k10d build_structured_message_buffer @ 0x000d0a08
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Constructs a multi-part data buffer by allocating segments and filling them with ae_values
 *   from a source.
 * summary:
 *   The function selects a base size and offset based on param_1, then allocates memory
 *   segments using read_fifo_count_and_fill_buffer. It populates the buffer with ae_values
 *   retrieved from wait_flag_and_return_masked_value and data from param_3, while
 *   manipulating flags in DAT_00000079 and DAT_00000002. It concludes by calling
 *   accumulate_four_sample_values on the buffer segments and returning the final allocated
 *   pointer.
 * @end */
uint32_t build_structured_message_buffer(int param_1,uint param_2,uint16_t *param_3)

{
  byte bVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iStack_1c;
  
  if (param_1 < 3) {
    iStack_1c = 0x1b4;
    iVar6 = 0;
  }
  else if (param_1 == 9) {
    iStack_1c = 0x10a;
    iVar6 = 0x82;
  }
  else {
    iStack_1c = 0x101;
    iVar6 = 0x79;
  }
  IO16(0x3cfa8) = 0;
  if (param_1 < 4) {
    uVar3 = param_2;
    if (param_1 == 3) {
      uVar3 = 0x792;
    }
    sm_compute_status_word_and_halt_on_bit3(param_1,uVar3 & 0xffff);
    puVar2 = (undefined2 *)read_fifo_count_and_fill_buffer(param_2 - iStack_1c,param_3);
  }
  else {
    if ((BITS8(0x3f284).b1 == 0)) {
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 & 0xbf;
      *param_3 = param_3[-1];
    }
    else {
      uVar3 = wait_flag_and_return_masked_value();
      *param_3 = (short)uVar3;
    }
    uVar3 = wait_flag_and_return_masked_value();
    param_3[1] = (short)uVar3;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xf7;
    IO16(0x3cf08) = *(undefined2 *)(param_1 * 2 + 0x3cfb0);
    uVar3 = wait_flag_and_return_masked_value();
    param_3[2] = (short)uVar3;
    puVar2 = (undefined2 *)read_five_words_with_status_waits(param_3 + 3);
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 8;
    uVar3 = wait_flag_and_return_masked_value();
    *puVar2 = (short)uVar3;
    uVar3 = wait_flag_and_return_masked_value();
    puVar2[1] = (short)uVar3;
    uVar3 = wait_flag_and_return_masked_value();
    puVar2[2] = (short)uVar3;
    puVar2 = puVar2 + 3;
  }
  accumulate_four_sample_values(puVar2);
  puVar2 = puVar2 + 4;
  iStack_1c = iStack_1c + -4;
  if (2 < param_1) {
    iVar4 = (int)((int)read_fifo_count_and_fill_buffer(iStack_1c - iVar6,puVar2));
    accumulate_four_sample_values((ushort *)(iVar4));
    puVar2 = (undefined2 *)(iVar4 + 8);
    iStack_1c = iVar6 + -4;
  }
  uVar5 = (undefined4)((undefined4)read_fifo_count_and_fill_buffer(iStack_1c,puVar2));
  return uVar5;
}

/* @k10d read_five_words_with_status_waits @ 0x000d0afa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Reads five 16-bit ae_values into param_1, waiting on DAT_00000070 status bits between
 *   reads.
 * summary:
 *   The function stores the low byte of DAT_0003cf08 into DAT_00000071, then calls
 *   wait_flag_and_return_masked_value to fill param_1[0]. It busy-waits until bit 3 of
 *   DAT_00000070 is set, updates DAT_00000071 with the high byte of DAT_0003cf08, and reads
 *   param_1[1] and param_1[2]. It waits for bit 4 of DAT_00000070, reads param_1[3]
 *   (passing DAT_00000071 as an argument to wait_flag_and_return_masked_value) and
 *   param_1[4], waits for bit 4 again, and finally calls read_fifo_count_and_fill_buffer(4,
 *   param_1+5). The role of DAT_00000070, DAT_00000071, and DAT_0003cf08 is not
 *   determinable from the pseudocode alone.
 * @end */
uint32_t read_five_words_with_status_waits(uint16_t *param_1)

{
  byte bVar1;
  undefined2 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar3 = IO16(0x3cf08);
  IO8(0x71) = (signed char)IO16(0x3cf08);
  uVar4 = wait_flag_and_return_masked_value();
  *param_1 = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x70);
  }
  IO8(0x71) = (signed char)((ushort)uVar3 >> 8);
  uVar4 = wait_flag_and_return_masked_value();
  param_1[1] = (short)uVar4;
  uVar4 = wait_flag_and_return_masked_value();
  param_1[2] = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x70);
  }
  (void)IO8(0x71);
  uVar4 = wait_flag_and_return_masked_value();
  param_1[3] = (short)uVar4;
  uVar4 = wait_flag_and_return_masked_value();
  param_1[4] = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x70);
  }
  (void)IO8(0x71);
  uVar5 = (undefined4)((undefined4)read_fifo_count_and_fill_buffer(4,param_1 + 5));
  return uVar5;
}

/* @k10d wait_flag_and_return_masked_value @ 0x000d0ba4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Spins until bit 6 of DAT_00000079 is set, clears it, and returns the lower 10 bits of
 *   the inverted DAT_0000007e.
 * summary:
 *   The function busy-waits on a global flag (DAT_00000079) until bit 6 (0x40) is set. It
 *   then clears that bit and returns ((_DAT_0000007e ^ 0xffffffff) & 0x3ff), which is the
 *   10-bit two's complement of the value at DAT_0000007e. No callees are invoked.
 * @end */
uint wait_flag_and_return_masked_value(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 & 0xbf;
  uVar2 = IO16(0x7e);
  return (uint)((uVar2 ^ 0xffff) & 0x3ff);
}

/* @k10d generate_tone_ramp_values @ 0x000d0bc6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Fills an array with a linearly interpolated ramp of 16-bit ae_values based on a global
 *   counter and slope parameters.
 * summary:
 *   The function iterates param_1 times, waiting for bit 6 of DAT_00000079 to be set before
 *   clearing it and computing a value. It calculates a slope-adjusted increment using a
 *   counter difference (DAT_0000007e) and a multiplier (DAT_0003cfaa), clamps the result to
 *   a maximum (DAT_0003f252), and writes it to the output array. The multiplier changes at
 *   specific indices defined by DAT_0003cfc5 and DAT_0003cfc6, creating a piecewise linear
 *   ramp.
 * @end */
void generate_tone_ramp_values(uint param_1,ushort *param_2)

{
  uint uVar1;
  byte bVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  ushort uVar11;
  byte *pbVar12;
  byte *pbVar13;
  uint uVar14;
  
  uVar3 = IO16(0x3f252);
  uVar9 = (uint)IO16(0x3f252);
  uVar8 = (uint)IO16(0x3cfaa);
  uVar14 = (uint)IO16(0x3cfa8);
  BITS8(0x79).b7 = 0;
  BITS8(0x79).b6 = 0;
  uVar4 = (uint)IO8(0x3cfc5);
  uVar5 = (uint)IO8(0x3cfc6);
  uVar6 = (uint)IO16(0x3cfac);
  uVar7 = (uint)IO16(0x3cfae);
  pbVar13 = (byte *)(IO32(0x3cfcc));
  do {
    do {
      bVar2 = IO8(0x79);
    } while ((bVar2 & 0x40) == 0);
    bVar2 = IO8(0x79);
    IO8(0x79) = bVar2 & 0xbf;
    uVar11 = IO16(0x7e);
    iVar10 = ((uVar11 ^ 0xffffffff) & 0x3ff) - uVar14;
    if (iVar10 < 1) {
      uVar11 = 0;
    }
    else {
      pbVar12 = pbVar13 + 1;
      uVar1 = (uint)*pbVar13 * iVar10 * uVar8;
      pbVar13 = pbVar12;
      uVar11 = (ushort)(uVar1 >> 0x10);
      if (uVar9 < uVar1 >> 0x10) {
        uVar11 = uVar3;
      }
    }
    *param_2 = uVar11;
    param_2 = param_2 + 1;
    param_1 = param_1 - 1;
    if (param_1 == uVar4) {
      uVar8 = uVar6;
    }
    if (param_1 == uVar5) {
      uVar8 = uVar7;
    }
  } while (param_1 != 0);
  return;
}

/* @k10d accumulate_four_sample_values @ 0x000d0c5c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads four 10-bit ae_values from a buffer, sums them, and stores the average into a global
 *   variable.
 * summary:
 *   The function waits for a flag bit (0x40) in DAT_00000079 to be set before reading each
 *   of four consecutive ushort ae_values from param_1. Each value is masked to 10 bits (0x3ff)
 *   and inverted (XOR 0xffff) before being added to a running sum. After the loop, if bit 6
 *   of DAT_0003f285 is set, the sum is right-shifted by 2 (divided by 4) and stored in
 *   _DAT_0003cfa8; otherwise, _DAT_0003cfa8 is cleared to 0.
 * @end */
void accumulate_four_sample_values(ushort *param_1)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  uint uVar4;
  
  sVar3 = 4;
  uVar4 = 0;
  if ((BITS8(0x3ce09).b7 == 0)) {
    BITS8(0x79).b7 = 0;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
  }
  do {
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
    uVar2 = IO16(0x7e);
    *param_1 = (uVar2 ^ 0xffff) & 0x3ff;
    uVar4 = uVar4 + *param_1 & 0xffff;
    sVar3 = sVar3 + -1;
    param_1 = param_1 + 1;
  } while (sVar3 != 0);
  if ((BITS8(0x3f285).b6 == 0)) {
    IO16(0x3cfa8) = 0;
  }
  else {
    IO16(0x3cfa8) = (undefined2)((int)uVar4 >> 2);
  }
  return;
}

/* @k10d FUN_000d0cb6 @ 0x000d0cb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void af_safox_write_3ce62(void)

{
  sm_zero_fill_two_byte_array(0x48,(volatile void *)&DAT_0003cf10);
  IO8(0x3ce62) = 0;
  return;
}

/* @k10d check_four_flag_conditions @ 0x000d0cd0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns 1 if four specific bit conditions on global flags are met, else 0.
 * summary:
 *   Reads four global variables (DAT_0003f2da, DAT_0003c036, DAT_0003ce01, DAT_0003ce04)
 *   and tests specific bits. It also clears bit 0 of DAT_0003ce09 as a side effect. Returns
 *   1 only if DAT_0003f2da is non-zero, bit 0 of DAT_0003c036 is clear, bit 0 of
 *   DAT_0003ce01 is clear, and bit 3 of DAT_0003ce04 is clear. No callees are invoked.
 * @end */
uint32_t check_four_flag_conditions(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  BITS8(0x3ce09).b0 = 0;
  if ((((IO8(0x3f2da) != '\0') && ((BITS8(0x3c036).b0 == 0))) && ((BITS8(0x3ce01).b0 == 0))) &&
     ((BITS8(0x3ce04).b3 == 0))) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d read_fifo_count_and_fill_buffer @ 0x000d0b6a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Waits for a FIFO-ready flag, clears it, computes a 10-bit count, and writes that count
 *   into successive buffer elements.
 * summary:
 *   The function loops param_1 times. Each iteration spins until bit 6 of DAT_00000079 is
 *   set, then clears that bit. It reads a 10-bit value from DAT_0000007e (inverted and
 *   masked), subtracts the value at DAT_00003cfa8, clamps the result to zero, and stores it
 *   as a short into the buffer pointed to by param_2. It returns the updated buffer
 *   pointer. No callees are invoked.
 * @end */

uint16_t * read_fifo_count_and_fill_buffer(int param_1,uint16_t *param_2)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  
  do {
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
    uVar2 = IO16(0x7e);
    iVar3 = ((uVar2 ^ 0xffffffff) & 0x3ff) - (uint)IO16(0x3cfa8);
    if (iVar3 < 0) {
      iVar3 = 0;
    }
    *param_2 = (short)iVar3;
    param_2 = param_2 + 1;
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return param_2;
}
