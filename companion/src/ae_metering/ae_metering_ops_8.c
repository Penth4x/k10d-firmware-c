/* ae_metering_ops_8.c - Consolidated from 29 single-function .c files.
 * VA range: 0x000c7000..0x000c7fff. Arithmetic/flag/state-machine names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6c. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_state_flag_from_bits @ 0x000c704e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a value into DAT_0003c467 based on bit tests of several DAT globals and sets a
 *   high bit in DAT_0003c4de.
 * summary:
 *   The function performs a series of bitwise checks on DAT_0003c4dd, DAT_0003c464,
 *   DAT_0003c127, DAT_0003c114, DAT_0003c393, DAT_0003c3b8, and DAT_0003ce00. Depending on
 *   the results, it assigns either DAT_0003c468, 0, or 6 to DAT_0003c467. It then copies
 *   this value to DAT_0003c46a. Finally, if specific conditions are met (bit 4 of
 *   DAT_0003c393 clear, DAT_0003c3b8 zero, DAT_0003c464 != DAT_0003c465, and bits 5-7 of
 *   DAT_0003ce00 clear), it sets bit 7 of DAT_0003c4de. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_state_flag_from_bits(void)

{
  if (((BITS8(0x3c4dd).b0 == 0)) || (IO8(0x3c464) != '\x02')) {
    if ((((BITS8(0x3c127).b1 == 0)) && ((BITS8(0x3c127).b2 == 0))) &&
       ((((((BITS8(0x3c127).b4 == 0) && ((BITS8(0x3c127).b6 == 0))) &&
          ((BITS8(0x3c127).b7 == 0))) || ((BITS8(0x3c114).b0 != 0))) && (IO8(0x3c464) != '\x01'))))
    {
      if (IO8(0x3c464) == '\x02') {
        IO8(0x3c467) = IO8(0x3c468);
      }
      else {
        IO8(0x3c467) = 0;
      }
    }
    else {
      IO8(0x3c467) = 6;
    }
  }
  else {
    IO8(0x3c467) = IO8(0x3c468);
  }
  IO8(0x3c46a) = IO8(0x3c467);
  if ((((BITS8(0x3c393).b4 == 0)) && (IO8(0x3c3b8) == '\0')) &&
     ((IO8(0x3c464) != IO8(0x3c465) && ((IO8(0x3ce00) & 0xe0) == 0)))) {
    BITS8(0x3c4de).b7 = 1;
  }
  return;
}

/* @k10d update_state_flags_000c70da @ 0x000c70da
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies a state byte at 0x0003c4d1 based on other flag bytes and calls helper
 *   functions.
 * summary:
 *   The function reads and writes to DAT_0003c4d1, toggling bits 3 and 6 based on its
 *   current value. It checks several other global flags (DAT_0003c030, DAT_0003c066,
 *   DAT_0003c000, DAT_0003c410, DAT_0003c440) to decide whether to call
 *   ae_update_two_flag_bytes or clear bit 3. It unconditionally calls
 *   ae_clear_flag_if_conditions_met. If bit 5 of DAT_0003c4d1 is set, it may call pa_set_3c021_b2_1
 *   and clears bit 5. Finally, it normalizes the lower bits of DAT_0003c4d1.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_b(void)

{
  byte bVar1;
  byte bVar2;
  
  if ((BITS8(0x3c4d1).b3 == 0)) {
    BITS8(0x3c4d1).b6 = 0;
  }
  else {
    BITS8(0x3c4d1).b6 = 1;
  }
  if (((BITS8(0x3c030).b2 == 0)) && ((BITS8(0x3c066).b4 == 0))) {
    if ((((BITS8(0x3c000).b0 == 0)) || ((BITS8(0x3c410).b3 == 0))) ||
       (((BITS8(0x3c410).b5 == 0) && (IO8(0x3c440) == '\x01')))) {
      ae_update_two_flag_bytes();
    }
    else {
      IO8(0x3c4d1) = IO8(0x3c4d1) & 0xef;
    }
  }
  else {
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0xef;
  }
  ae_clear_flag_if_conditions_met();
  if ((IO8(0x3c4d1) & 0x20) != 0) {
    if ((BITS8(0x3c023).b0 == 0)) {
      pa_set_3c021_b2_1();
    }
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0xdf;
  }
  bVar1 = IO8(0x3c4d1) & 0xfe;
  bVar2 = IO8(0x3c4d1) & 4;
  IO8(0x3c4d1) = bVar1;
  if (bVar2 != 0) {
    IO8(0x3c4d1) = bVar1 | 1;
  }
  return;
}

/* @k10d update_two_flag_bytes @ 0x000c7148
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets and clears specific bits in two adjacent global flag bytes.
 * summary:
 *   The function reads two global bytes at 0x0003c4d0 and 0x0003c4d1 and performs a series
 *   of bitwise operations based on the current state of bits 4, 6, and 2. It sets bits 2,
 *   4, and 5 of the second byte in most branches, and sets bit 7 of the first byte in one
 *   branch. No memory-mapped I/O or known subsystem functions are called.
 * @end */
void __attribute__((noinline, noipa)) ae_update_two_flag_bytes(void)

{
  if ((BITS8(0x3c4d1).b4 == 0)) {
    if ((BITS8(0x3c4d0).b6 == 0)) {
      if ((BITS8(0x3c4d1).b2 == 0)) {
        IO8(0x3c4d1) = IO8(0x3c4d1) | 0x34;
      }
      else {
        IO8(0x3c4d1) = IO8(0x3c4d1) & 0xfb | 0x30;
      }
    }
    else {
      BITS8(0x3c4d0).b7 = 1;
      IO8(0x3c4d1) = IO8(0x3c4d1) | 0x30;
    }
  }
  return;
}

/* @k10d clear_flag_if_conditions_met @ 0x000c716c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears specific bits in DAT_0003c4d1 based on a complex set of conditions involving
 *   multiple DAT globals.
 * summary:
 *   The function evaluates a large boolean expression involving several DAT_0003cxxx
 *   globals. If the condition is true, it clears bits 0, 1, and 7 of DAT_0003c4d1 by ANDing
 *   with 0x83. It also clears these bits if bit 0 of DAT_0003c022 is not set. No callees
 *   are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_flag_if_conditions_met(void)

{
  if ((((((IO8(0x3c440) != '\x04') && (IO8(0x3c440) != '\x05')) || (IO8(0x3c441) != '\0')) &&
       ((IO8(0x3c440) != '\x04' || (IO8(0x3c441) != '\x05')))) &&
      ((IO8(0x3c440) != '\x05' || (IO8(0x3c441) != '\x04')))) &&
     ((((IO8(0x3c441) != IO8(0x3c440) ||
        ((((IO8(0x3c440) == '\0' && (IO8(0x3c445) != IO8(0x3c444))) ||
          ((IO8(0x3c440) == '\x11' ||
           (((IO8(0x3c440) == '\x01' && ((BITS8(0x3c410).b5 != 0))) ||
            (IO8(0x3c472) != IO8(0x3c471))))))) ||
         ((IO16(0x3c49c) != IO16(0x3c126) || ((BITS8(0x3c4df).b3 != 0))))))) ||
       ((BITS8(0x3c4de).b0 != 0))) ||
      ((((BITS8(0x3c000).b4 == 0) || ((BITS8(0x3c035).b7 == 0))) ||
       (((BITS8(0x3c000).b5 == 0) || ((BITS8(0x3c410).b4 != 0))))))))) {
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
  }
  if ((BITS8(0x3c022).b0 == 0)) {
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
  }
  return;
}

/* @k10d update_status_flag_bits_000c7240 @ 0x000c7240
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets or clears specific bits in two status byte variables based on other
 *   flag states.
 * summary:
 *   The function checks a combination of flags in DAT_0003c410, DAT_0003c3c3, DAT_0003c589,
 *   and DAT_0003c190. If these conditions are met, it manipulates bits in DAT_0003c4d2 and
 *   DAT_0003c4d7 based on the state of DAT_0003c022, DAT_0003c000, and DAT_0003c03b. No
 *   external calls are made, and the function only performs bitwise operations on these
 *   global variables.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits_d(void)

{
  if (((BITS8(0x3c410).b1 != 0)) && (IO8(0x3c3c3) == '\0')) {
    if (((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c190).b5 != 0))) {
      BITS8(0x3c4d2).b7 = 1;
    }
    if ((BITS8(0x3c022).b0 == 0)) {
      if ((BITS8(0x3c000).b7 == 0)) {
        BITS8(0x3c4d7).b1 = 1;
      }
      else {
        BITS8(0x3c4d7).b1 = 0;
      }
    }
    else {
      if (((BITS8(0x3c000).b7 == 0)) ||
         (((BITS8(0x3c03b).b7 == 0) && ((BITS8(0x3c4d7).b1 != 0))))) {
        if ((BITS8(0x3c4d2).b5 == 0)) {
          IO8(0x3c4d2) = IO8(0x3c4d2) | 0xa0;
        }
      }
      else {
        BITS8(0x3c4d2).b5 = 0;
      }
      BITS8(0x3c4d7).b1 = 0;
    }
  }
  return;
}

/* @k10d update_flag_based_on_state_000c72ac @ 0x000c72ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally clears or sets bit 3 of DAT_0003c4d4 based on bit 5 of DAT_0003c1eb.
 * summary:
 *   Checks bit 5 of DAT_0003c1eb. If clear, clears bit 3 of DAT_0003c4d4. If set and bit 3
 *   of DAT_0003c4d4 is clear, sets bit 3 of DAT_0003c4d4 and copies DAT_0003c440 to
 *   DAT_0003c443 and DAT_0003c565 to DAT_0003c494. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_update_flag_based_on_state_b(void)

{
  if ((BITS8(0x3c1eb).b5 == 0)) {
    BITS8(0x3c4d4).b3 = 0;
  }
  else if ((BITS8(0x3c4d4).b3 == 0)) {
    BITS8(0x3c4d4).b3 = 1;
    IO8(0x3c443) = IO8(0x3c440);
    IO8(0x3c494) = IO8(0x3c565);
  }
  return;
}

/* @k10d copy_and_update_flag_bytes @ 0x000c72dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies several byte ae_values between adjacent DAT globals and conditionally sets or
 *   clears specific bits in two flag bytes.
 * summary:
 *   The function performs a series of byte-wise assignments from one DAT address to another
 *   (e.g., DAT_0003c440 to DAT_0003c441). It then updates bits 2 and 3 of DAT_0003c4d7
 *   based on bits 0 and 3 of DAT_0003c4de and DAT_0003c4df, respectively. Finally, it sets
 *   or clears bit 6 of DAT_0003c4db based on bit 4 of DAT_0003c394. No MMIO or external
 *   device interactions are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_copy_and_update_flag_bytes(void)

{
  IO8(0x3c441) = IO8(0x3c440);
  IO8(0x3c445) = IO8(0x3c444);
  IO8(0x3c472) = IO8(0x3c471);
  IO8(0x3c448) = IO8(0x3c447);
  IO8(0x3c44b) = IO8(0x3c44a);
  IO8(0x3c462) = IO8(0x3c461);
  IO8(0x3c465) = IO8(0x3c464);
  IO16(0x3c49c) = IO16(0x3c126);
  IO8(0x3c3cf) = IO8(0x3c390);
  if ((BITS8(0x3c4de).b0 == 0)) {
    BITS8(0x3c4d7).b2 = 0;
  }
  else {
    BITS8(0x3c4d7).b2 = 1;
  }
  if ((BITS8(0x3c4df).b3 == 0)) {
    BITS8(0x3c4d7).b3 = 0;
  }
  else {
    BITS8(0x3c4d7).b3 = 1;
  }
  if ((BITS8(0x3c394).b4 == 0)) {
    BITS8(0x3c4db).b6 = 0;
  }
  else {
    BITS8(0x3c4db).b6 = 1;
  }
  return;
}

/* @k10d update_status_flag_bits_000c737c @ 0x000c737c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates bits 1 and 2 of a status byte based on multiple input flag conditions.
 * summary:
 *   The function modifies the byte at DAT_0003c07e by setting or clearing bits 1 (value 2)
 *   and 2 (value 4) based on the state of several other global variables (DAT_0003c037,
 *   DAT_0003c4de, DAT_0003c396, DAT_0003c804, etc.). It also clears bit 3 (value 8) under
 *   specific conditions involving DAT_0003c447, DAT_0003c589, and DAT_0003c492. No external
 *   functions are called.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits_e(void)

{
  if ((BITS8(0x3c037).b2 == 0)) {
    if (((BITS8(0x3c4de).b0 != 0)) && ((BITS8(0x3c396).b7 == 0))) {
      BITS8(0x3c07e).b2 = 0;
    }
    else {
      BITS8(0x3c07e).b2 = 1;
    }
    if ((BITS8(0x3c804).b7 == 0)) {
      if (((BITS8(0x3c4de).b0 == 0)) || ((BITS8(0x3c396).b7 == 0))) {
        BITS8(0x3c07e).b1 = 0;
      }
      else {
        BITS8(0x3c07e).b1 = 1;
      }
    }
    else if (((BITS8(0x3c4de).b0 != 0)) && ((BITS8(0x3c396).b7 == 0))) {
      BITS8(0x3c07e).b1 = 0;
    }
    else {
      BITS8(0x3c07e).b1 = 1;
    }
    if ((((IO8(0x3c447) == '\x02') ||
         (((IO8(0x3c447) == '\x03' && ((BITS8(0x3f362).b7 == 0))) || (IO8(0x3c447) == '\x04'))))
        || (IO8(0x3c447) == '\x05')) ||
       (((BITS8(0x3f362).b6 != 0) && ((BITS8(0x3c805).b6 != 0))))) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if (((BITS8(0x3c589).b0 != 0)) &&
       (((IO8(0x3c492) == '\v' || (IO8(0x3c492) == '\f')) ||
        ((IO8(0x3c492) == '\r' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))))) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if (((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) || (IO8(0x3c493) == '\n')) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
    if ((((BITS8(0x3c396).b7 == 0)) && ((BITS8(0x3c127).b0 != 0))) && (IO8(0x3c3b5) == '\0')) {
      IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
    }
  }
  else {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  return;
}

/* @k10d decrement_byte_counter @ 0x000c7470
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Decments the byte at DAT_0003c45d by one if it is non-zero, otherwise leaves it zero.
 * summary:
 *   The function reads the global byte DAT_0003c45d. If the value is zero, it writes zero
 *   back (a no-op). If the value is non-zero, it decrements it by one and stores the
 *   result. There are no callees and no other side effects. The role of DAT_0003c45d is
 *   unknown from this code alone.
 * @end */
int __attribute__((noinline, noipa)) ae_decrement_byte_counter(void)

{
  int iVar1;
  
  if (IO8(0x3c45d) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = IO8(0x3c45d) - 1;
  }
  IO8(0x3c45d) = (signed char)iVar1;
  return iVar1;
}

/* @k10d empty_stub_function @ 0x000c7486
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function contains only a return statement and performs no operations. It has no
 *   callees and is called by update_status_flags_from_dat. No state changes or memory
 *   accesses are observed.
 * @end */
void __attribute__((noinline, noipa)) ae_empty_stub_function(void)

{
  return;
}

/* @k10d update_flag_bit_from_state_000c7488 @ 0x000c7488
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 6 of DAT_0003c4d3 and conditionally sets it based on ae_values in DAT_0003c390,
 *   DAT_0003c393, DAT_0003c394, DAT_0003c396, DAT_0003c3c3, and DAT_0003c410.
 * summary:
 *   The function first clears bit 6 (0x40) of the global variable DAT_0003c4d3. It then
 *   evaluates a series of conditional branches involving several other global variables
 *   (DAT_0003c390, DAT_0003c393, DAT_0003c394, DAT_0003c396, DAT_0003c3c3, DAT_0003c410).
 *   If any of the specific conditions are met, bit 6 of DAT_0003c4d3 is set again. No
 *   memory-mapped I/O operations or function calls are present in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_update_flag_bit_from_state(void)

{
  BITS8(0x3c4d3).b6 = 0;
  if (IO8(0x3c390) == '\x03' ||
      ((IO8(0x3c390) == '\x04') && ((BITS8(0x3c393).b4 != 0))) ||
      ((IO8(0x3c390) == '\x02') && (((BITS8(0x3c393).b4 != 0) && ((BITS8(0x3c394).b4 != 0)))))) {
    BITS8(0x3c4d3).b6 = 1;
  }
  else {
    if ((BITS8(0x3c396).b3 != 0) || IO8(0x3c3c3) == '\x01' || (BITS8(0x3c410).b1 == 0)) {
      BITS8(0x3c4d3).b6 = 1;
    }
  }
  return;
}

/* @k10d set_nibble_in_word @ 0x000c74ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a 4-bit value into a specific nibble of a 16-bit global word.
 * summary:
 *   The function reads a 16-bit value from DAT_0003c4a0 and a nibble index from
 *   DAT_0003c4a2. It clamps the input parameter to the range 0-15, then uses bitwise
 *   operations to replace the selected nibble in the global word with the new value. No
 *   other side effects or memory accesses are observed.
 * @end */
void __attribute__((noinline, noipa)) ae_set_nibble_in_word(short param_1)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = (int)(short)(((ushort)((int)(uint)IO16(0x3c4a0) >> ((uint)IO8(0x3c4a2) << 2 & 0x1f)) & 0xf
                       ) + param_1);
  if (iVar2 < 0) {
    iVar2 = 0xf;
  }
  if (0xf < iVar2) {
    iVar2 = 0;
  }
  bVar1 = (byte)((uint)IO8(0x3c4a2) << 2);
  IO16(0x3c4a0) =
       ((ushort)(0xf << (bVar1 & 0xf)) ^ 0xffff) & IO16(0x3c4a0) | (ushort)(iVar2 << (bVar1 & 0xf));
  return;
}

/* @k10d FUN_000c7526 @ 0x000c7526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_increment_counter_and_toggle_flags(void)

{
  ae_increment_cyclic_counter_on_flag();
  ae_toggle_bit1_flag_pair();
  ae_toggle_flag_bit2_via_callback();
  ae_toggle_flag_via_callback();
  return;
}

/* @k10d increment_cyclic_counter_on_flag @ 0x000c7534
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments a 3-state counter in DAT_0003c49b when DAT_0003c035 bit 3 is clear and
 *   DAT_0003c4d5 bit 0 is set, otherwise clears that bit.
 * summary:
 *   The function reads DAT_0003c49b as a counter. If bit 3 of DAT_0003c035 is clear, it
 *   checks bit 0 of DAT_0003c4d5; if clear, it sets bit 0 and increments the counter,
 *   wrapping to 0 if it exceeds 2. If bit 3 of DAT_0003c035 is set, it clears bit 0 of
 *   DAT_0003c4d5. The updated counter is stored back to DAT_0003c49b. No callees are
 *   invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_increment_cyclic_counter_on_flag(void)

{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c49b);
  if ((BITS8(0x3c035).b3 == 0)) {
    if ((BITS8(0x3c4d5).b0 == 0)) {
      BITS8(0x3c4d5).b0 = 1;
      uVar1 = uVar1 + 1;
      if (2 < uVar1) {
        uVar1 = 0;
      }
    }
  }
  else {
    BITS8(0x3c4d5).b0 = 0;
  }
  IO8(0x3c49b) = (signed char)uVar1;
  return;
}

/* @k10d toggle_bit1_flag_pair @ 0x000c755c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Toggles bit 1 of DAT_0003c4d5 and adjusts DAT_0003c49b based on bit 2 of DAT_0003c035.
 * summary:
 *   Checks bit 2 of DAT_0003c035. If clear, sets bit 1 of DAT_0003c4d5 and decrements
 *   DAT_0003c49b (or sets it to 2 if zero). If set, clears bit 1 of DAT_0003c4d5. No MMIO
 *   or external calls are made.
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_bit1_flag_pair(void)

{
  if ((BITS8(0x3c035).b2 == 0)) {
    if ((BITS8(0x3c4d5).b1 == 0)) {
      BITS8(0x3c4d5).b1 = 1;
      if (IO8(0x3c49b) == '\0') {
        IO8(0x3c49b) = '\x02';
      }
      else {
        IO8(0x3c49b) = IO8(0x3c49b) + -1;
      }
    }
  }
  else {
    BITS8(0x3c4d5).b1 = 0;
  }
  return;
}

/* @k10d toggle_flag_bit2_via_callback @ 0x000c7586
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Toggles bit 2 of DAT_0003c4d5 based on bit 0 of DAT_0003c035, invoking a callback if
 *   setting the bit.
 * summary:
 *   Checks bit 0 of DAT_0003c035. If clear, it sets bit 2 of DAT_0003c4d5 if not already
 *   set, and calls a function pointer from a table at PTR_LAB_000fa130 indexed by
 *   DAT_0003c49b with argument 1. If bit 0 of DAT_0003c035 is set, it clears bit 2 of
 *   DAT_0003c4d5. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_flag_bit2_via_callback(void)

{
  if ((BITS8(0x3c035).b0 == 0)) {
    if ((BITS8(0x3c4d5).b2 == 0)) {
      BITS8(0x3c4d5).b2 = 1;
      (*(code *)TBL_000fa130[IO8(0x3c49b)])(1);
    }
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xfb;
  }
  return;
}

/* @k10d toggle_flag_via_callback @ 0x000c75b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Toggles bit 3 of DAT_0003c4d5 and invokes a function pointer from a table when the
 *   condition is met.
 * summary:
 *   The function checks bit 1 of DAT_0003c035. If clear, it checks bit 3 of DAT_0003c4d5;
 *   if that is also clear, it sets bit 3 and calls a function pointer indexed by
 *   DAT_0003c49b from the table at PTR_LAB_000fa130 with argument 0. If bit 1 of
 *   DAT_0003c035 is set, it clears bit 3 of DAT_0003c4d5. No other side effects are
 *   visible.
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_flag_via_callback(void)

{
  if ((BITS8(0x3c035).b1 == 0)) {
    if ((BITS8(0x3c4d5).b3 == 0)) {
      BITS8(0x3c4d5).b3 = 1;
      (*(code *)TBL_000fa130[IO8(0x3c49b)])(0);
    }
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xf7;
  }
  return;
}

/* @k10d FUN_000c75e2 @ 0x000c75e2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_bit0_of_0x3c4dd(int param_1)

{
  if ((param_1 == 0) || (param_1 == 1)) {
    if ((BITS8(0x3c4dd).b0 == 0)) {
      BITS8(0x3c4dd).b0 = 1;
    }
    else {
      BITS8(0x3c4dd).b0 = 0;
    }
  }
  return;
}

/* @k10d FUN_000c75fa @ 0x000c75fa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_bit1_of_0x3c4dd(int param_1)

{
  if ((param_1 == 0) || (param_1 == 1)) {
    if ((BITS8(0x3c4dd).b1 == 0)) {
      BITS8(0x3c4dd).b1 = 1;
    }
    else {
      BITS8(0x3c4dd).b1 = 0;
    }
  }
  return;
}

/* @k10d dispatch_state_transition_000c762a @ 0x000c762a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects and calls a specific handler function based on a complex set of state flags and
 *   mode ae_values.
 * summary:
 *   The function checks a pointer at DAT_0003c498 and, if valid, calls
 *   ae_call_d9ac0_with_fixed_args. It then evaluates a large decision tree using several byte-
 *   sized state variables (DAT_0003c440, DAT_0003c000, DAT_0003c4de, etc.) to determine
 *   which of several handler functions (ae_dispatch_on_flag_zero_a,
 *   ae_clear_flags_and_dispatch, ae_dispatch_state_update, etc.) to invoke. The logic appears to
 *   manage transitions between different operational modes or states, with specific sub-
 *   states determined by ae_values in DAT_0003c3bd, DAT_0003c3bf, and others.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_transition_c(void)

{
  if (IO8(0x3c498) != '\0') {
    ae_call_d9ac0_with_fixed_args((int)IO8(0x3c498));
    if ((BITS8(0x3c491).b0 == 0)) {
      if ((BITS8(0x3c035).b4 == 0)) {
        if (((IO8(0x3c440) != 6) && (IO8(0x3c440) != 7)) && ((BITS8(0x3c4db).b5 == 0))) {
          ae_clear_flags_and_dispatch();
        }
      }
      else if ((BITS8(0x3c4df).b5 == 0)) {
        if (IO8(0x3c440) == 0) {
          if ((((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) || (IO8(0x3c3bd) == '\x01')) {
            ae_dispatch_on_flag_zero_a();
          }
          else if (IO8(0x3c3bd) == '\x02') {
            ae_adjust_clamped_counter(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 5) {
          if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
            ae_dispatch_on_flag_zero_a();
          }
          else if (IO8(0x3c3bd) == '\0') {
            ae_dispatch_state_update(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 4) {
          if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
            ae_dispatch_on_flag_zero_a();
          }
          else if (IO8(0x3c3bd) == '\x04') {
            ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 3) {
          if ((((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) || (IO8(0x3c3c0) == '\x02')) {
            ae_dispatch_on_flag_zero_a();
          }
          else if (IO8(0x3c3c0) == '\x04') {
            ae_clear_flags_and_dispatch();
          }
          else {
            ae_dispatch_state_update(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 2) {
          if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
            ae_dispatch_on_flag_zero_a();
          }
          else if (IO8(0x3c3bf) != '\0') {
            if (IO8(0x3c3bf) == '\x01') {
              ae_dispatch_on_flag_zero_a();
            }
            else if (IO8(0x3c3bf) == '\x03') {
              ae_clear_flags_and_dispatch();
            }
            else {
              ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
            }
          }
        }
        else if (IO8(0x3c440) == 8) {
          if ((BITS8(0x3c000).b7 == 0)) {
            if ((IO8(0x3c4de) & 0x20) == 0) {
              ae_dispatch_on_flag_zero_a();
            }
          }
          else if (((IO8(0x3c4de) & 1) == 0) && ((BITS8(0x3c4df).b3 == 0))) {
            ae_dispatch_state_update(__frv_reg_unset(4));
          }
        }
        else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
          if (IO8(0x3c440) == 0x11) {
            if ((((BITS8(0x3c000).b7 != 0)) && ((IO8(0x3c4de) & 1) == 0)) &&
               ((BITS8(0x3c4df).b3 == 0))) {
              ae_dispatch_state_update(__frv_reg_unset(4));
            }
          }
          else if (IO8(0x3c440) == 7) {
            if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
              ae_dispatch_on_flag_zero_a();
            }
            else {
              ae_dispatch_state_update(__frv_reg_unset(4));
            }
          }
          else if (IO8(0x3c440) == 6) {
            if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
              ae_dispatch_on_flag_zero_a();
            }
            else if (IO8(0x3c3be) != '\0') {
              if (IO8(0x3c3be) == '\x01') {
                ae_adjust_clamped_counter(__frv_reg_unset(4));
              }
              else {
                ae_dispatch_on_flag_zero_b();
              }
            }
          }
        }
        else if (((BITS8(0x3c000).b7 == 0)) && ((IO8(0x3c4de) & 0x20) == 0)) {
          ae_dispatch_on_flag_zero_a();
        }
        else if (IO8(0x3c3bf) == '\x03') {
          ae_clear_flags_and_dispatch();
        }
      }
      else {
        ae_clamp_and_store_counter(__frv_reg_unset(4));
      }
    }
    else {
      ae_set_nibble_in_word(__frv_reg_unset(4));
    }
  }
  return;
}

/* @k10d dispatch_state_transition_000c78d2 @ 0x000c78d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to one of several handler functions based on a complex hierarchy of
 *   state flags and counters.
 * summary:
 *   The function reads a primary state value from DAT_0003c499 and a secondary counter from
 *   DAT_0003c440. It uses a nested decision tree involving multiple flag bytes
 *   (DAT_0003c000, DAT_0003c035, DAT_0003c4df) to select one of eight callee functions. The
 *   specific handler chosen depends on the combination of the counter value and various
 *   sub-state indicators.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_transition_d(void)

{
  int iVar1;
  
  if (IO8(0x3c499) != '\0') {
    iVar1 = ae_call_d9ac0_with_fixed_args((int)IO8(0x3c499));
    if ((BITS8(0x3c4df).b5 == 0)) {
      if ((BITS8(0x3c000).b7 != 0)) {
        if (IO8(0x3c440) == 0) {
          if (IO8(0x3c3bd) == '\x01') {
            if ((BITS8(0x3c035).b4 != 0)) {
              ae_adjust_clamped_counter(-iVar1);
            }
          }
          else if ((IO8(0x3c3bd) == '\x02') && ((BITS8(0x3c035).b4 != 0))) {
            ae_dispatch_on_flag_zero_a();
          }
        }
        else if (IO8(0x3c440) == 5) {
          if (IO8(0x3c3bd) == '\x04') {
            ae_dispatch_state_update(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 4) {
          if (IO8(0x3c3bd) == '\0') {
            ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
          }
        }
        else if (IO8(0x3c440) == 3) {
          if (IO8(0x3c3c0) != '\0') {
            if (IO8(0x3c3c0) == '\x01') {
              if ((BITS8(0x3c035).b4 != 0)) {
                ae_dispatch_on_flag_zero_a();
              }
            }
            else if (IO8(0x3c3c0) == '\x02' || IO8(0x3c3c0) == '\x04') {
              if ((BITS8(0x3c035).b4 != 0)) {
                ae_dispatch_state_update(__frv_reg_unset(4));
              }
            }
            else if (IO8(0x3c3c0) == '\x03') {
              if ((BITS8(0x3c035).b4 != 0)) {
                ae_clear_flags_and_dispatch();
              }
            }
            else {
              ae_dispatch_state_update(__frv_reg_unset(4));
            }
          }
        }
        else if (IO8(0x3c440) == 2) {
          if (IO8(0x3c3bf) == '\0' || IO8(0x3c3bf) == '\x01' || IO8(0x3c3bf) == '\x03') {
            if ((BITS8(0x3c035).b4 != 0)) {
              ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
            }
          }
          else if (IO8(0x3c3bf) == '\x02') {
            if ((BITS8(0x3c035).b4 != 0)) {
              ae_dispatch_on_flag_zero_a();
            }
          }
          else if (IO8(0x3c3bf) == '\x04') {
            if ((BITS8(0x3c035).b4 != 0)) {
              ae_clear_flags_and_dispatch();
            }
          }
          else {
            ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
          }
        }
        else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
          if (IO8(0x3c440) == 8) {
            if (((BITS8(0x3c035).b4 != 0)) || ((BITS8(0x3c4db).b5 != 0))) {
              if ((BITS8(0x3c4de).b0 == 0) || (BITS8(0x3c036).b7 != 0)) {
                ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
              }
            }
          }
          else if (IO8(0x3c440) != 0x11) {
            if (IO8(0x3c440) == 7) {
              if (((BITS8(0x3c035).b4 != 0)) || ((BITS8(0x3c4db).b5 != 0))) {
                ae_compute_clamped_index_and_dispatch(__frv_reg_unset(4));
              }
            }
            else if (IO8(0x3c440) == 6) {
              if (IO8(0x3c3be) == '\x02') {
                if ((BITS8(0x3c035).b4 != 0)) {
                  ae_adjust_clamped_counter(-iVar1);
                }
              }
              else if ((BITS8(0x3c035).b4 != 0)) {
                ae_dispatch_on_flag_zero_b();
              }
            }
          }
        }
        else if ((IO8(0x3c3bf) == '\x04') && ((BITS8(0x3c035).b4 != 0))) {
          ae_clear_flags_and_dispatch();
        }
      }
    }
    else if (IO8(0x3c44a) != '\0') {
      ae_clamp_add_and_map_index(__frv_reg_unset(4));
    }
  }
  return;
}

/* @k10d call_d9ac0_with_fixed_args @ 0x000c7b72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls clamp_value_to_range_000d9ac0 with param_1, -4, and 4 as arguments.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   clamp_value_to_range_000d9ac0 along with the constants 0xfffffffc (-4) and 4. No other
 *   operations or side effects are visible in the pseudocode. The role of
 *   clamp_value_to_range_000d9ac0 is unknown, so the specific behavior of this wrapper
 *   cannot be determined.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_call_d9ac0_with_fixed_args(uint32_t param_1)

{
  undefined4 uVar1;
  
  uVar1 = afs_clamp_value_to_range(param_1,0xfffffffc,4);
  return uVar1;
}

/* @k10d dispatch_state_update @ 0x000c7b88
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally invokes state handlers and updates derived ae_values based on flag bits and
 *   a mode byte.
 * summary:
 *   The function checks flag bits in DAT_0003c58a and the input parameter to determine if
 *   processing should proceed. It calls either ae_adjust_scroll_offset or
 *   ae_adjust_clamped_offset_value_b depending on the state of DAT_0003c3ac. If
 *   DAT_0003c440 equals 5, it performs arithmetic on DAT_0003c564 and DAT_0003c565, calls
 *   ae_clamp_value_with_flags and ae_check_counter_delta_and_set_flag, and potentially updates several
 *   globals via ae_call_callee_with_fixed_args, dispatch_on_flag_zero_000f3f7a, and
 *   clamp_value_to_range_000d9ac0 if specific flag bits are set.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_update(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((((BITS8(0x3c58a).b5 == 0)) || (param_1 < 1)) &&
     (((BITS8(0x3c58a).b4 == 0) || (-1 < param_1)))) {
    if (IO8(0x3c3ac) == '\0') {
      ae_adjust_scroll_offset(__frv_reg_unset(4));
    }
    else {
      ae_adjust_clamped_offset_value_b(__frv_reg_unset(4));
    }
    if (IO8(0x3c440) == '\x05') {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c564) = IO8(0x3c47e);
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c47e));
      IO8(0x3c565) = (byte)uVar1;
      ae_check_counter_delta_and_set_flag(1);
      if (((IO8(0x3c58a) & 4) != 0) || ((IO8(0x3c58a) & 8) != 0)) {
        uVar2 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (signed char)uVar2;
        uVar2 = dispatch_on_flag_zero(uVar2 & 0xff);
        IO8(0x3c47e) = (signed char)uVar2;
        IO8(0x3c47d) = afs_clamp_value_to_range(uVar2 & 0xff,0x1c,0xa4);
        IO8(0x3c47e) = IO8(0x3c47d);
        IO8(0x3c564) = IO8(0x3c47d);
      }
    }
  }
  return;
}

/* @k10d adjust_scroll_offset @ 0x000c7c28
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Updates a scroll offset value based on a signed step parameter and current state flags.
 * summary:
 *   The function modifies the global variable DAT_0003c47e, which appears to hold a scroll
 *   or cursor position. It checks several state flags in DAT_0003c440, DAT_0003c58a, and
 *   DAT_0003c58b to determine if the adjustment is allowed. If allowed, it calculates a new
 *   offset by adding param_1 * 4 to a base value obtained from
 *   ae_clamp_value_by_flags_b (for negative steps) or the current value (for positive
 *   steps), clamping the result to a minimum of 0x1c or a maximum defined by DAT_0003c578.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_scroll_offset(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (uint)IO8(0x3c47e);
  if (param_1 < 0) {
    if (((((IO8(0x3c440) != '\x05') || ((IO8(0x3c58a) & 8) == 0)) || ((BITS8(0x3c58b).b0 != 0))) &&
        ((IO8(0x3c440) != '\b' || (((IO8(0x3c58a) & 8) == 0 && ((IO8(0x3c58a) & 0x10) == 0)))))) &&
       ((IO8(0x3c440) != '\a' || (((IO8(0x3c58a) & 8) == 0 && ((IO8(0x3c58a) & 0x10) == 0)))))) {
      uVar1 = ae_clamp_value_by_flags_b(__frv_reg_unset(4));
      uVar2 = uVar1 & 3;
      if (uVar2 == 1) {
        uVar1 = uVar1 - 1;
      }
      else if (uVar2 == 2) {
        uVar1 = uVar1 + 2;
      }
      else if (uVar2 == 3) {
        uVar1 = uVar1 + 1;
      }
      uVar1 = uVar1 + param_1 * 4;
      if (uVar1 < 0x1c) {
        uVar1 = 0x1c;
      }
    }
  }
  else if (((((IO8(0x3c440) != '\x05') || ((BITS8(0x3c58a).b2 == 0))) || ((BITS8(0x3c58b).b0 != 0)))
           && ((IO8(0x3c440) != '\b' || (((BITS8(0x3c58a).b2 == 0) && ((BITS8(0x3c58a).b5 == 0)))))
              )) && ((IO8(0x3c440) != '\a' ||
                     (((BITS8(0x3c58a).b2 == 0) && ((BITS8(0x3c58a).b5 == 0))))))) {
    uVar1 = uVar1 + param_1 * 4;
    if (IO8(0x3c578) <= uVar1) {
      uVar1 = (uint)IO8(0x3c578);
    }
    uVar1 = ae_clamp_value_by_flags_a(uVar1);
  }
  IO8(0x3c47e) = (signed char)uVar1;
  return;
}

/* @k10d adjust_clamped_offset_value_000c7cfa @ 0x000c7cfa
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates the global value at DAT_0003c47e by adding or subtracting a lookup-table entry
 *   based on param_1, with clamping.
 * summary:
 *   The function branches on the sign of param_1. For negative ae_values, it calls
 *   ae_clamp_value_by_flags_b, adjusts the result by 1-4 based on the lower 3 bits,
 *   subtracts a value from a lookup table (DAT_000fa1e8/000fa1f1/000fa1f7) indexed by the
 *   absolute value of param_1, and stores the result in DAT_0003c47e with a minimum clamp
 *   of 0x1c. For positive ae_values, it adds a similar offset to the current DAT_0003c47e,
 *   adds a lookup table value, clamps against DAT_0003c578, and passes the result to
 *   ae_clamp_value_by_flags_a. The logic manages a signed offset value with direction-
 *   dependent adjustments and bounds checking.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_offset_value_b(int param_1)

{
  byte bVar1;
  byte bVar2;
  signed char cVar3;
  
  if (param_1 < 1) {
    if ((((param_1 < 0) &&
         (((IO8(0x3c440) != '\x05' || ((IO8(0x3c58a) & 8) == 0)) || ((BITS8(0x3c58b).b0 != 0))))) &&
        ((IO8(0x3c440) != '\b' || (((IO8(0x3c58a) & 8) == 0 && ((IO8(0x3c58a) & 0x10) == 0)))))) &&
       ((IO8(0x3c440) != '\a' || (((IO8(0x3c58a) & 8) == 0 && ((IO8(0x3c58a) & 0x10) == 0)))))) {
      bVar2 = ae_clamp_value_by_flags_b(__frv_reg_unset(4));
      bVar1 = bVar2 & 7;
      if (bVar1 == 0) {
        bVar2 = bVar2 - 1;
      }
      else if (((bVar1 == 1) || (bVar1 == 3)) || (bVar1 == 6)) {
        bVar2 = bVar2 - 2;
      }
      else if (((bVar1 == 2) || (bVar1 == 4)) || (bVar1 == 7)) {
        bVar2 = bVar2 - 3;
      }
      else if (bVar1 == 5) {
        bVar2 = bVar2 - 4;
      }
      param_1 = -param_1;
      if ((bVar2 & 3) == 3) {
        cVar3 = *(signed char *)((int)&DAT_000fa1e8 + param_1 + 3);
      }
      else if ((bVar2 & 3) == 0) {
        cVar3 = ((uint8_t *)&DAT_000fa1f1)[param_1];
      }
      else {
        cVar3 = ((uint8_t *)&DAT_000fa1f7)[param_1];
      }
      IO8(0x3c47e) = bVar2 - cVar3;
      if (IO8(0x3c47e) < 0x1c) {
        IO8(0x3c47e) = 0x1c;
      }
    }
  }
  else if ((((IO8(0x3c440) != '\x05') || ((BITS8(0x3c58a).b2 == 0))) || ((BITS8(0x3c58b).b0 != 0))) &&
          (((IO8(0x3c440) != '\b' || (((BITS8(0x3c58a).b2 == 0) && ((IO8(0x3c58a) & 0x20) == 0)))) &&
           ((IO8(0x3c440) != '\a' || (((BITS8(0x3c58a).b2 == 0) && ((IO8(0x3c58a) & 0x20) == 0)))))))
          ) {
    bVar2 = IO8(0x3c47e) & 7;
    if (((IO8(0x3c47e) & 7) == 0) || (bVar2 == 3)) {
      bVar1 = IO8(0x3c47e) + 4;
    }
    else if (((bVar2 == 1) || (bVar2 == 4)) || (bVar2 == 6)) {
      bVar1 = IO8(0x3c47e) + 3;
    }
    else if (((bVar2 == 2) || (bVar2 == 5)) || (bVar1 = IO8(0x3c47e), bVar2 == 7)) {
      bVar1 = IO8(0x3c47e) + 2;
    }
    if ((bVar1 & 3) == 3) {
      cVar3 = ((uint8_t *)&DAT_000fa1f7)[param_1];
    }
    else if ((bVar1 & 3) == 0) {
      cVar3 = ((uint8_t *)&DAT_000fa1f1)[param_1];
    }
    else {
      cVar3 = *(signed char *)((int)&DAT_000fa1e8 + param_1 + 3);
    }
    bVar2 = bVar1 + cVar3;
    if (IO8(0x3c578) <= (byte)(bVar1 + cVar3)) {
      bVar2 = IO8(0x3c578);
    }
    IO8(0x3c47e) = ae_clamp_value_by_flags_a(bVar2);
  }
  return;
}

/* @k10d clamp_value_by_flags_000c7e7e @ 0x000c7e7e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns param_1 or a stored value from DAT_0003c571 based on three global flag/limit
 *   checks.
 * summary:
 *   The function checks three global variables: DAT_0003c58b bit 0, a combination of
 *   DAT_0003c589 bit 0 and DAT_0003c18f bit 3, and compares DAT_0003c571 against param_1.
 *   If all conditions are met, it substitutes DAT_0003c571 for param_1 before returning. No
 *   callees are invoked; the behavior is purely a conditional clamp or pass-through of the
 *   input value.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_value_by_flags_a(uint param_1)

{
  if (((BITS8(0x3c58b).b0 != 0)) &&
     ((((BITS8(0x3c589).b0 == 0) || ((BITS8(0x3c18f).b3 != 0))) && (IO8(0x3c571) < param_1)))) {
    param_1 = (uint)IO8(0x3c571);
  }
  return param_1;
}

/* @k10d clamp_value_by_flags_000c7ea4 @ 0x000c7ea4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns param_1 or a global limit value based on several flag and state byte
 *   conditions.
 * summary:
 *   The function checks a series of global bytes (DAT_0003c58b, DAT_0003c492, DAT_0003c493,
 *   DAT_0003c181). If specific flag bits are set and state bytes are not 0x06, 0x0d, or
 *   0x0a, it compares param_1 against DAT_0003c571. Depending on bits 0x40 and 0x80 of
 *   DAT_0003c181, it may return the minimum of param_1 and DAT_0003c571, or return param_1
 *   unchanged. No callees are invoked.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_value_by_flags_b(uint param_1)

{
  if (((((BITS8(0x3c58b).b0 != 0)) && (IO8(0x3c492) != '\x06')) && (IO8(0x3c492) != '\r')) &&
     (IO8(0x3c493) != '\n')) {
    if (((BITS8(0x3c181).b6 == 0)) && ((BITS8(0x3c181).b7 == 0))) {
      if (IO8(0x3c571) < param_1) {
        param_1 = (uint)IO8(0x3c571);
      }
    }
    else if (IO8(0x3c571) < param_1) {
      param_1 = (uint)IO8(0x3c571);
    }
  }
  return param_1;
}

/* @k10d FUN_000c7eea @ 0x000c7eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_index_and_dispatch(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((((BITS8(0x3c58a).b1 == 0)) || (param_1 < 1)) && (((BITS8(0x3c58a).b0 == 0) || (-1 < param_1))))
  {
    if (IO8(0x3c3ac) == '\0') {
      ae_compute_clamped_index_b(__frv_reg_unset(4));
    }
    else {
      ae_adjust_scroll_position(__frv_reg_unset(4));
    }
    if (IO8(0x3c440) == '\x04') {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c565) = IO8(0x3c481);
      uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c481));
      IO8(0x3c564) = (byte)uVar1;
      ae_update_status_flag_bits_c();
      ae_check_counter_delta_and_set_flag(2);
      if (((IO8(0x3c58a) & 0x40) != 0) || ((IO8(0x3c58a) & 0x80) != 0)) {
        uVar2 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
        IO8(0x3c565) = (signed char)uVar2;
        uVar2 = dispatch_based_on_flag(uVar2 & 0xff);
        IO8(0x3c481) = (signed char)uVar2;
        IO8(0x3c480) = afs_clamp_value_to_range(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
        IO8(0x3c481) = IO8(0x3c480);
        IO8(0x3c565) = IO8(0x3c480);
      }
    }
  }
  return;
}

/* @k10d compute_clamped_index_000c7f98 @ 0x000c7f98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a clamped index from param_1 and DAT_0003c480, storing the result in
 *   DAT_0003c481.
 * summary:
 *   The function branches on the sign of param_1 and several flag bits in DAT_0003c440,
 *   DAT_0003c58a, and DAT_0003c58b. It performs arithmetic on DAT_0003c480 and param_1,
 *   clamping the result against bounds in DAT_0003c575, DAT_0003c576, and DAT_0003c577. The
 *   final value is truncated to a byte and written to DAT_0003c481. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_index_b(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = (uint)IO8(0x3c480);
  if (param_1 < 0) {
    if (((((IO8(0x3c440) != '\x04') || ((IO8(0x3c58a) & 0x80) == 0)) || ((BITS8(0x3c58b).b0 != 0)))
        && ((IO8(0x3c440) != '\b' || ((IO8(0x3c58a) & 0x80) == 0)))) &&
       ((IO8(0x3c440) != '\a' || ((IO8(0x3c58a) & 0x80) == 0)))) {
      uVar3 = uVar1 & 3;
      if (uVar3 == 3) {
        iVar2 = uVar1 - 3;
      }
      else if (uVar3 == 2) {
        iVar2 = uVar1 - 2;
      }
      else if (uVar3 == 1) {
        iVar2 = uVar1 - 1;
      }
      else {
        iVar2 = uVar1 - 4;
      }
      uVar1 = (param_1 + 1) * 4 + iVar2;
      if (uVar1 <= IO8(0x3c575)) {
        uVar1 = (uint)IO8(0x3c576);
      }
    }
  }
  else if (((((IO8(0x3c440) != '\x04') || ((BITS8(0x3c58a).b6 == 0))) || ((BITS8(0x3c58b).b0 != 0))
            ) && ((IO8(0x3c440) != '\b' || ((BITS8(0x3c58a).b6 == 0))))) &&
          ((IO8(0x3c440) != '\a' || ((BITS8(0x3c58a).b6 == 0))))) {
    if (((((IO8(0x3c118) & 0x20) == 0x20) && (uVar1 <= IO8(0x3c576))) ||
        ((IO8(0x3c113) == '\x03' && (uVar1 <= IO8(0x3c576))))) ||
       ((IO8(0x3c113) == '\x18' && (uVar1 <= IO8(0x3c576))))) {
      uVar3 = uVar1 & 3;
      if (uVar3 == 3) {
        iVar2 = uVar1 + 1;
      }
      else if (uVar3 == 2) {
        iVar2 = uVar1 + 2;
      }
      else if (uVar3 == 1) {
        iVar2 = uVar1 + 3;
      }
      else {
        iVar2 = uVar1 + 4;
      }
      uVar1 = iVar2 + (param_1 + -1) * 4;
    }
    else {
      if (uVar1 <= IO8(0x3c575)) {
        uVar1 = (uint)IO8(0x3c575);
      }
      uVar1 = uVar1 + param_1 * 4;
    }
    if (IO8(0x3c577) <= uVar1) {
      uVar1 = (uint)IO8(0x3c577);
    }
  }
  IO8(0x3c481) = (signed char)uVar1;
  return;
}
