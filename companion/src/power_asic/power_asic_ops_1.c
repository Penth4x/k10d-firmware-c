/* power_asic_ops_1.c - Companion Power/ASIC Operations Part 1 (0xe304e..0xe37a8)
 * Consolidated from 20 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d write_nibble_to_ram_region @ 0x000e304e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes a 4-bit value to a byte in RAM at 0x3c000, masking existing bits based on the
 *   input index.
 * summary:
 *   The function takes an index (param_1) and a 4-bit value (derived from the low nibble of
 *   a global at 0x00000000). It calculates a byte offset (param_1 & 0xf) into the 0x3c000
 *   region. It reads the existing byte, masks out the relevant nibble (high or low
 *   depending on if param_1 >= 0x10), and writes the new value. It calls two unknown
 *   functions (toggle_ram_flag_bit5, empty_stub_000e33c4) which likely handle
 *   synchronization or hardware updates, and manipulates a global flag at DAT_00000400.
 * @end */
uint write_nibble_to_ram_region(uint param_1)
{
  unsigned char saved;
  unsigned char keep;
  unsigned char v;
  uint32_t ps;

  ps = companion_read_ps();
  __DI();
  saved = IO8(0x420);
  IO8(0x420) = 0;
  keep = ((int)param_1 < 0x10) ? 0xf0 : 0x0f;
  IO8(0x0) = (unsigned char)((IO8(0x0) & 0xe0) | (param_1 & 0x1f));
  toggle_ram_flag_bit5();
  IO8(0x400) = (unsigned char)(IO8(0x400) & 0xf0);
  BITS8(0x0).b6 = 0;
  pa_delay_32_nops();
  v = (unsigned char)(IO8(0x0) & 0xf);
  BITS8(0x0).b6 = 1;
  IO8(0x400) = (unsigned char)(IO8(0x400) | 0xf);
  if ((int)param_1 >= 0x10) {
    v = (unsigned char)(v << 4);
  }
  param_1 = (unsigned short)(param_1 & 0xf);
  IO8(0x3c000 + param_1) = (unsigned char)((IO8(0x3c000 + param_1) & keep) | v);
  IO8(0x420) = saved;
  companion_write_ps(ps);
  return v;
}

/* @k10d write_byte_to_ram_and_call_two_routines @ 0x000e30ec
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Stores param_2 into a RAM location selected by param_1, then invokes two helper
 *   routines with modified low bits of a RAM byte.
 * summary:
 *   The function saves and clears DAT_00000420, writes param_2 into either a byte array at
 *   0x3c001, a short array at 0x3bff4, or a specific word at 0x3c012 depending on param_1.
 *   It then modifies the low 5 bits of bRam00000000 and calls toggle_ram_flag_bit5 and
 *   FUN_000e33b0, with additional calls for certain param_1 ae_values. The original value of
 *   DAT_00000420 is restored before returning.
 * @end */
void write_byte_to_ram_and_call_two_routines(int param_1,uint param_2)

{
  byte bVar1;
  uint unaff_r11 = 0;
  undefined4 uStack_20;
  byte bStack_1c;
  undefined1 uStack_1b;
  byte bStack_1a;
  byte bStack_19 = 0;
  uStack_20 = companion_read_ps();
  __DI();
  uStack_1b = IO8(0x420);
  IO8(0x420) = 0;
  if (param_1 < 0xd) {
    if (param_1 != 5) {
      (&DAT_0003c001)[param_1] = (signed char)param_2;
      unaff_r11 = param_2 & 0xf;
      bStack_19 = (byte)((int)(param_2 & 0xf0) >> 4);
    }
  }
  else if (param_1 == 0xf) {
    unaff_r11 = param_2 & 0x1f;
    IO16(0x3c012) = IO16(0x3c012) & 0x3e0 | (ushort)unaff_r11;
  }
  else {
    *(short *)(param_1 * 2 + 0x3bff4) = (short)param_2;
    unaff_r11 = param_2 & 0x1f;
    bStack_19 = (byte)((int)(param_2 & 0x3e0) >> 5);
  }
  bVar1 = IO8(0x0);
  bStack_1c = (byte)param_1;
  IO8(0x0) = bVar1 & 0xe0 | bStack_1c;
  toggle_ram_flag_bit5();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | (byte)unaff_r11;
  bStack_1a = 0x10;
  pa_set_0_b6();
  if (param_1 != 0xf) {
    if (0xc < param_1) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xe0 | 0x10 | bStack_1c;
      toggle_ram_flag_bit5();
      bStack_1a = 0;
    }
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xe0 | bStack_1a | bStack_19;
    pa_set_0_b6();
  }
  IO8(0x420) = uStack_1b;
  companion_write_ps(uStack_20);
  return;
}

/* @k10d write_masked_field_and_call_two_routines @ 0x000e31d6
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * purpose:
 *   Writes a masked field to memory based on param_1 and calls two output routines with
 *   derived ae_values.
 * summary:
 *   The function saves and clears a flag at DAT_00000420. It calculates a byte offset based
 *   on param_1 and writes a masked portion of param_2 into memory at 0x3c001 or 0x3bff4. It
 *   then constructs a value in uRam00000000 and calls toggle_ram_flag_bit5 and
 *   FUN_000e33b0. Finally, it restores the original flag value.
 * @end */
void write_masked_field_and_call_two_routines(uint param_1,uint param_2)
{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  uint32_t ps;
  
  ps = companion_read_ps();   /* stock: ST PS,@-R15; ANDCCR #0xEF */
  __DI();
  uVar2 = IO8(0x420);
  IO8(0x420) = 0;
  if ((int)param_1 < 0x10) {
    if ((int)param_1 < 0xd) {
      param_2 = param_2 & 0xf;
      (&DAT_0003c001)[param_1] = (&DAT_0003c001)[param_1] & 0xf0 | (byte)param_2;
      bVar3 = 0;
    }
    else {
      param_2 = param_2 & 0x1f;
      *(ushort *)(param_1 * 2 + 0x3bff4) =
           *(ushort *)(param_1 * 2 + 0x3bff4) & 0x3e0 | (ushort)param_2;
      bVar3 = 0;
    }
  }
  else {
    param_1 = param_1 & 0xf;
    if (param_1 < 0xd) {
      (&DAT_0003c001)[param_1] = (&DAT_0003c001)[param_1] & 0xf | (byte)(param_2 & 0xf0);
      param_2 = (int)(param_2 & 0xf0) >> 4 | 0x10;
      bVar3 = 0x10;
    }
    else {
      *(ushort *)(param_1 * 2 + 0x3bff4) =
           *(ushort *)(param_1 * 2 + 0x3bff4) & 0x1f | (ushort)(param_2 & 0x3e0);
      param_2 = (int)(param_2 & 0x3e0) >> 5;
      bVar3 = 0x10;
    }
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar3 | bVar1 & 0xe0 | (byte)param_1;
  toggle_ram_flag_bit5();
  bVar3 = IO8(0x0);
  IO8(0x0) = bVar3 & 0xe0 | (byte)param_2;
  pa_set_0_b6();
  IO8(0x420) = uVar2;
  companion_write_ps(ps);     /* stock: LD @R15+,PS */
  return;
}

/* @k10d write_two_bit_field_to_dat_0003c008 @ 0x000e32d0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Masks the low two bits of DAT_0003c008 and ORs in param_1 before passing to
 *   write_masked_field_and_call_two_routines with a constant 7.
 * summary:
 *   The function takes a ushort, combines it with the lower two bits of the global
 *   DAT_0003c008 (via `& 0xc | param_1`), and calls
 *   write_masked_field_and_call_two_routines with the first argument fixed at 7. The role
 *   of DAT_0003c008 and write_masked_field_and_call_two_routines is not established from
 *   the given information, so the operation is described mechanically.
 * @end */
void __attribute__((noipa)) pa_read_3c008(ushort param_1)

{
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) & 0xc | param_1);
  return;
}

/* @k10d FUN_000e32ec @ 0x000e32ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_read_3c012(ushort param_1)

{
  write_masked_field_and_call_two_routines(0xf,IO16(0x3c012) & 7 | param_1);
  return;
}

/* @k10d update_ram_byte_bits @ 0x000e3350
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Merges a 4-bit value into the low nibble of a RAM byte while preserving bits 5-7, then
 *   calls a helper.
 * summary:
 *   The function saves the state of DAT_00000420, clears it, and then modifies the byte at
 *   bRam00000000. It extracts the lower 4 bits of param_1 and ORs them into the byte after
 *   masking out the lower 5 bits (preserving bits 5-7). If param_1 is 0x10 or greater, it
 *   sets bit 4 (0x10) in the result. Finally, it calls toggle_ram_flag_bit5 and restores
 *   DAT_00000420.
 * @end */
void update_ram_byte_bits(uint param_1)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 uStack_1c;
  uStack_1c = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  IO8(0x420) = 0;
  if ((int)param_1 < 0x10) {
    bVar3 = 0;
  }
  else {
    param_1 = param_1 & 0xf;
    bVar3 = 0x10;
  }
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar3 | bVar1 & 0xe0 | (byte)param_1;
  toggle_ram_flag_bit5();
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_1c);
  return;
}

/* @k10d toggle_ram_flag_bit5 @ 0x000e339c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears bit 5 of bRam00000000, calls empty_stub_000e33c4, then sets bit 5 again.
 * summary:
 *   The function masks out bit 5 (0x20) of the global bRam00000000, invokes the single
 *   callee empty_stub_000e33c4, and then restores bit 5 by OR-ing 0x20 back in. No other
 *   memory locations or registers are modified. The role of bRam00000000 and
 *   empty_stub_000e33c4 is not established from the given data.
 * @end */
void toggle_ram_flag_bit5(void)
{
  BITS8(0x0).b5 = 0;
  pa_delay_32_nops();
  BITS8(0x0).b5 = 1;
}

/* @k10d FUN_000e33b0 @ 0x000e33b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_0_b6(void)
{
  BITS8(0x0).b6 = 0;
  pa_delay_32_nops();
  BITS8(0x0).b6 = 1;
}

/* @k10d empty_stub_000e33c4 @ 0x000e33c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body contains only a return statement. It performs no memory accesses,
 *   calls, or register manipulations. It is likely a placeholder or a no-op hook.
 * @end */
void pa_delay_32_nops(void)

{
  /* stock: 32 NOPs -- a fixed delay (callers bit-bang port 0 between strobes) */
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  return;
}

/* @k10d initialize_subsystem_once @ 0x000e3406
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Performs a one-time initialization sequence guarded by a bit in DAT_0003c021.
 * summary:
 *   Checks bit 6 of DAT_0003c021; if clear, sets bits 4-5 of DAT_00000006, calls
 *   write_byte_to_ram_and_call_two_routines twice with parameters (9,0) and (8,0xff), calls
 *   call_subroutine_with_100, sets bit 3 of DAT_0000000f, writes 2 to DAT_0000042d, copies
 *   DAT_0003c054 to DAT_00000096, sets DAT_00000092 to 1, calls
 *   write_byte_to_ram_and_call_two_routines(9,0x70), and finally sets bit 6 of DAT_0003c021
 *   to mark initialization complete. The callees write_byte_to_ram_and_call_two_routines
 *   and call_subroutine_with_100 have unknown roles.
 * @end */
void initialize_subsystem_once(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c021).b6 == 0)) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x30;
    write_byte_to_ram_and_call_two_routines(9,0);
    write_byte_to_ram_and_call_two_routines(8,0xff);
    cc_call_subroutine_with_100();
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 | 8;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 & 0xef;
    IO8(0x42d) = 2;
    IO8(0x96) = IO8(0x3c054);
    IO8(0x92) = 1;
    write_byte_to_ram_and_call_two_routines(9,0x70);
    IO8(0x3c021) = IO8(0x3c021) | 0x40;
  }
  return;
}

/* @k10d handle_flag_0x40_event @ 0x000e3464
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a state change when bit 6 of DAT_0003c021 is set, updating several control
 *   flags and calling helper functions.
 * summary:
 *   The function checks if bit 6 (0x40) of DAT_0003c021 is set. If so, it modifies
 *   DAT_00000006, DAT_0000000d, and DAT_0000000f, clears DAT_00000092 and DAT_0000042d, and
 *   calls write_byte_to_ram_and_call_two_routines, call_subroutine_with_mode_delay, and
 *   FUN_000d5642 with specific arguments. Finally, it clears bit 6 of DAT_0003c021. The
 *   specific roles of the DAT globals and callees are not provided, so the exact subsystem
 *   is unknown.
 * @end */
void handle_flag_0x40_event(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c021).b6 != 0)) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x30;
    write_byte_to_ram_and_call_two_routines(9,0);
    write_byte_to_ram_and_call_two_routines(8,0xff);
    IO8(0x92) = 0;
    IO8(0x42d) = 0;
    BITS8(0xd).b1 = 0;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 | 0x10;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 | 8;
    cc_call_subroutine_with_mode_delay();
    write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) | 0xd);
    write_byte_to_ram_and_call_two_routines(8,0xff);
    cc_wait_for_mode_flag_and_toggle(0x32);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x30;
    write_byte_to_ram_and_call_two_routines(9,0x7d);
    IO8(0x3c021) = IO8(0x3c021) & 0xbf;
  }
  return;
}

/* @k10d update_value_if_flags_set @ 0x000e34e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies the return value of ae_compute_clamped_byte_value into two globals when two
 *   specific flag bits are set.
 * summary:
 *   Checks bit 3 of DAT_0003f504 and bit 6 of DAT_0003c021. If both are set, it calls
 *   ae_compute_clamped_byte_value and stores the result in DAT_00000096 and DAT_0003c054. The
 *   function has no other side effects and returns void.
 * @end */
void update_value_if_flags_set(void)

{
  if (((BITS8(0x3f504).b3 != 0)) && ((BITS8(0x3c021).b6 != 0))) {
    IO8(0x3c054) = ae_compute_clamped_byte_value();
    IO8(0x96) = IO8(0x3c054);
  }
  return;
}

/* @k10d process_pending_state_flags @ 0x000e3512
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks and clears bits in DAT_0003c333 and DAT_0003c41d to trigger corresponding
 *   handler functions.
 * summary:
 *   The function acts as a dispatcher for state changes, testing specific bits in
 *   DAT_0003c333 (bits 3, 4, 5) and DAT_0003c41d (bits 0, 5). When a bit is set, it clears
 *   the bit and calls a specific handler (e.g., FUN_000d6144,
 *   write_two_bit_field_to_dat_0003c008). It also updates status flags in DAT_0003c038 and
 *   DAT_0003c086 based on the value of DAT_0003c3ee and calls several other functions
 *   (branch_on_state_byte, update_value_if_flags_set, update_bit1_of_0x3c00a)
 *   unconditionally at the end.
 * @end */
void process_pending_state_flags(void)

{
  byte bVar1;
  
  if ((IO8(0x3c333) & 8) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xf7;
    cc_toggle_bit_and_dispatch_m();
    if (IO8(0x3c3ed) == '\x01') {
      IO8(0x3c3ed) = '\0';
      if ((BITS8(0x3c023).b0 == 0)) {
        pa_set_3c021_b2_2();
        IO8(0x3c041) = 0;
      }
      IO8(0x3c41d) = IO8(0x3c41d) & 0xdf;
    }
  }
  if ((IO8(0x3c333) & 0x10) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xef;
    cc_toggle_bit_and_dispatch_n();
  }
  if ((IO8(0x3c333) & 0x20) != 0) {
    IO8(0x3c333) = IO8(0x3c333) & 0xdf;
    cc_toggle_bit_and_dispatch_o();
  }
  if ((IO8(0x3c41d) & 1) == 0) {
    IO8(0x3c038) = IO8(0x3c038) & 0xe7;
    BITS8(0x3c086).b0 = 0;
  }
  else {
    if (IO8(0x3c3ee) == 3) {
      IO8(0x3c038) = IO8(0x3c038) | 8;
      pa_write_6_2();
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 & 0xbf;
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) & 0xf7;
      pa_write_6_3();
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 | 0x40;
    }
    if ((IO8(0x3c3ee) < 10) || (0x15 < IO8(0x3c3ee))) {
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) | 0x10;
    }
    if (IO8(0x3c3ee) == 2) {
      BITS8(0x3c086).b0 = 1;
      BITS8(0x3c00a).b1 = 1;
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
    }
    else {
      BITS8(0x3c086).b0 = 0;
      BITS8(0x3c00a).b1 = 0;
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
    }
  }
  if ((IO8(0x3c41d) & 0x20) != 0) {
    if (IO8(0x3c3ed) == '\x02') {
      pa_read_3c008(2);
    }
    else {
      IO8(0x3c41d) = IO8(0x3c41d) & 0xdf;
      pa_read_3c008(0);
    }
  }
  branch_on_state_byte();
  update_value_if_flags_set();
  if ((IO8(0x3c038) & 0x10) == 0) {
    if ((BITS8(0x3c023).b0 == 0)) {
      handle_15bit_event_code(*(const ushort *)(0xfc5e0 + (uint)IO8(0x3c467) * 2));
    }
  }
  else {
    process_flag_0x10_event();
  }
  update_bit1_of_0x3c00a();
  return;
}

/* @k10d clear_three_status_bits @ 0x000e3650
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in three global state variables and conditionally calls a helper.
 * summary:
 *   The function calls set_bits_4_and_5_of_global_000e36dc, then clears bit 2 of
 *   DAT_0003c038, bit 0 of DAT_0003c086, and bit 1 of DAT_0003c41d. It then calls
 *   clear_state_flags_and_notify and, if bit 5 of DAT_0003c1eb is clear, calls
 *   update_flag_and_notify. The specific roles of the DAT globals and callees are unknown.
 * @end */
void clear_three_status_bits(void)

{
  pa_write_6_1();
  IO8(0x3c038) = IO8(0x3c038) & 0xe7;
  BITS8(0x3c086).b0 = 0;
  IO8(0x3c41d) = IO8(0x3c41d) & 0xde;
  clear_state_flags_and_notify();
  if ((BITS8(0x3c1eb).b5 == 0)) {
    update_flag_and_notify();
  }
  return;
}

/* @k10d branch_on_state_byte @ 0x000e367e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects between two callees based on the value of DAT_0003c390 and bits of
 *   DAT_0003c394.
 * summary:
 *   Reads the byte at DAT_0003c390 and, if it is 0x03, 0x05, or 0x04 with bits 3:2 not
 *   equal to 2, calls set_bits_4_and_5_of_global_000e36dc; otherwise calls
 *   update_nibble_via_callback. No other side effects are visible in the pseudocode. The
 *   meaning of the state byte and the two branches is not determinable from the given code.
 * @end */
void branch_on_state_byte(void)

{
  if ((IO8(0x3c390) == '\x03') ||
     (((IO8(0x3c390) == '\x04' && ((IO8(0x3c394) & 0xf) >> 2 != 2)) || (IO8(0x3c390) == '\x05')))) {
    pa_write_6_1();
  }
  else {
    update_nibble_via_callback();
  }
  return;
}

/* @k10d update_nibble_via_callback @ 0x000e36ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Replaces bits 4-5 of DAT_00000006 with the low two bits of a value returned by
 *   ae_classify_value_by_thresholds.
 * summary:
 *   Extracts bits 4-5 of the global DAT_00000006 and passes them as an argument to
 *   ae_classify_value_by_thresholds. The low two bits of the return value are then written
 *   back into bits 4-5 of DAT_00000006, leaving other bits unchanged. The role of
 *   DAT_00000006 and ae_classify_value_by_thresholds is not determinable from the provided
 *   context.
 * @end */
void update_nibble_via_callback(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x6);
  bVar2 = ae_classify_value_by_thresholds((bVar1 & 0x3f) >> 4);
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0xcf | (bVar2 & 3) << 4;
  return;
}

/* @k10d set_bits_4_and_5_of_global_000e36dc @ 0x000e36dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bits 4 and 5 of the global variable at DAT_00000006.
 * summary:
 *   The function performs a bitwise OR operation on the global variable DAT_00000006 with
 *   the constant 0x30. This operation sets bit 4 and bit 5 of the variable while leaving
 *   other bits unchanged. No other side effects or callees are present.
 * @end */
void pa_write_6_1(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x30;
  return;
}

/* @k10d update_bit1_of_0x3c00a @ 0x000e36e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets or clears bit 1 of DAT_0003c00a based on a call to
 *   ae_check_two_flag_bits and bit 6 of DAT_0003c4d3.
 * summary:
 *   Gated by bit 0 of DAT_0003c086, the function calls ae_check_two_flag_bits with a
 *   value derived from bit 1 of DAT_0003c00a. It then sets or clears bit 1 of DAT_0003c00a
 *   based on the return value and bit 6 of DAT_0003c4d3. Finally, it calls
 *   write_byte_to_ram_and_call_two_routines with arguments 9 and the updated value of
 *   DAT_0003c00a.
 * @end */
void update_bit1_of_0x3c00a(void)

{
  uint uVar1;
  
  if ((BITS8(0x3c086).b0 == 0)) {
    uVar1 = ae_check_two_flag_bits((IO8(0x3c00a) & 3) >> 1 ^ 0xffffffff);
    if ((uVar1 & 1) == 0) {
      BITS8(0x3c00a).b1 = 0;
    }
    else {
      BITS8(0x3c00a).b1 = 1;
    }
    if (((uVar1 & 1 ^ 0xffffffff) & 1) == 0) {
      BITS8(0x3c00a).b1 = 0;
    }
    else {
      BITS8(0x3c00a).b1 = 1;
    }
    if ((BITS8(0x3c4d3).b6 != 0)) {
      BITS8(0x3c00a).b1 = 0;
    }
    write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  }
  return;
}

/* @k10d update_flag_and_notify @ 0x000e3756
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets or clears bit 1 of DAT_0003c00a based on bit 6 of DAT_0003c021, then calls
 *   write_byte_to_ram_and_call_two_routines with the updated value.
 * summary:
 *   The function checks bit 6 (0x40) of the global DAT_0003c021. If the bit is clear, it
 *   sets bit 1 (value 2) in DAT_0003c00a; otherwise, it clears bit 1. It then invokes
 *   write_byte_to_ram_and_call_two_routines with the constant 9 and the modified
 *   DAT_0003c00a value. The specific roles of the globals and the callee are not
 *   determinable from the provided context.
 * @end */
void update_flag_and_notify(void)

{
  if ((BITS8(0x3c021).b6 == 0)) {
    IO8(0x3c00a) = IO8(0x3c00a) & 0xfd | 2;
  }
  else {
    BITS8(0x3c00a).b1 = 0;
  }
  write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a));
  return;
}

/* @k10d process_flag_0x10_event @ 0x000e37a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Handles a state transition triggered by bit 4 of DAT_0003c038, updating related status
 *   flags and calling helper routines.
 * summary:
 *   The function checks if bit 4 (0x10) of DAT_0003c038 is set. If so, it modifies
 *   DAT_00000501 and DAT_00000401, calls write_masked_field_and_call_two_routines and
 *   call_d5678_with_0x14, and potentially enters a loop that calls forward_byte_with_flag
 *   with ae_values from a table at 0xfc5e0. It updates bits in DAT_0003c030 and DAT_0003c038
 *   based on the state of _DAT_00000001 and other flags. Finally, it restores the original
 *   ae_values of DAT_00000501 and DAT_00000401 and calls
 *   write_masked_field_and_call_two_routines again.
 * @end */
void process_flag_0x10_event(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  iVar5 = 1;
  uVar6 = 0;
  if ((BITS8(0x3c038).b4 != 0)) {
    uVar2 = IO8(0x401);
    uVar3 = IO8(0x501);
    bVar1 = IO8(0x501);
    IO8(0x501) = bVar1 | 4;
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 & 0xfb;
    bVar1 = IO8(0x501);
    IO8(0x501) = bVar1 | 2;
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 & 0xfd;
    write_masked_field_and_call_two_routines(6,0xf);
    cc_call_d5678_with_0x14();
    cc_call_d5678_with_0x14();
    lens_set_0_b6(0);
    if (IO8(0x3c3ee) == '\n') {
      iVar4 = afs_set_flag_and_call_helper();
      if (iVar4 != 0) {
        cc_call_d5642_with_100();
      }
      if (((BITS8(0x3c038).b4 != 0)) && (bVar1 = IO8(0x1), (bVar1 & 4) == 0)) {
        bVar1 = IO8(0x1);
        while ((bVar1 & 2) != 0) {
          forward_byte_with_flag(*(const ushort *)(0xfc5e0 + iVar5 * 2) & 0x7fff);
          iVar5 = iVar5 + 1;
          if (iVar5 == 0xc) {
            iVar5 = 1;
          }
          cc_wait_for_mode_flag_and_toggle(1);
          uVar7 = uVar6 + 1;
          uVar6 = uVar7 & 0xffff;
          if ((uVar7 & 0x7f) == 0x7f) {
            lens_set_0_b6(0);
            if (((BITS8(0x3c000).b7 != 0)) || (bVar1 = IO8(0x1), (bVar1 & 2) == 0)) {
              bVar1 = IO8(0x1);
              if ((bVar1 & 3) >> 1 == 0) {
                BITS8(0x3c030).b1 = 0;
              }
              else {
                BITS8(0x3c030).b1 = 1;
              }
              cc_toggle_bit_and_dispatch_a();
            }
            bVar1 = IO8(0x1);
            if ((bVar1 & 4) != 0) {
              IO8(0x3c41d) = IO8(0x3c41d) & 0xfe;
              IO8(0x3c038) = IO8(0x3c038) & 0xef;
            }
            if ((IO8(0x3c41d) & 1) == 0) {
              IO8(0x3c038) = IO8(0x3c038) & 0xef;
            }
          }
          if (((BITS8(0x3c038).b4 == 0)) || (bVar1 = IO8(0x1), (bVar1 & 4) != 0)) break;
          bVar1 = IO8(0x1);
        }
      }
      IO8(0x3c41d) = IO8(0x3c41d) & 0xfe;
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
      clear_state_flags_and_notify();
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) & 2);
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) & 0xef;
      clear_state_flags_and_notify();
      write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) & 2);
    }
    IO8(0x501) = uVar3;
    IO8(0x401) = uVar2;
    bVar1 = IO8(0x1);
    if ((bVar1 & 7) >> 2 == 0) {
      BITS8(0x3c030).b2 = 0;
    }
    else {
      BITS8(0x3c030).b2 = 1;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 3) >> 1 == 0) {
      BITS8(0x3c030).b1 = 0;
    }
    else {
      BITS8(0x3c030).b1 = 1;
    }
    write_masked_field_and_call_two_routines(6,0);
  }
  return;
}
