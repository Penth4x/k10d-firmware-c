/* cpucom_subcmd_misc.c - Consolidated from 19 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000c9000..0x000cafff. Factual/hardware-grounded names only.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S5c1. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d accumulate_status_flags @ 0x000c917e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bits 0-3 of DAT_0003c38c based on specific bit conditions in DAT_0003c198,
 *   DAT_0003c58b, and DAT_0003c036.
 * summary:
 *   The function checks four specific bit conditions across three global variables. If
 *   DAT_0003c198 bit 0 is set, it sets bit 0 of DAT_0003c38c. If DAT_0003c58b bit 1 is set,
 *   it sets bit 1 of DAT_0003c38c. If DAT_0003c58b bit 0 is set, it sets bit 2 of
 *   DAT_0003c38c. If DAT_0003c036 bit 0 is clear, it sets bit 3 of DAT_0003c38c. No other
 *   side effects are observed.
 * @end */
void __attribute__((noinline, noipa)) cc_accumulate_status_flags(void)

{
  if ((BITS8(0x3c198).b0 != 0)) {
    BITS8(0x3c38c).b0 = 1;
  }
  if ((BITS8(0x3c58b).b1 != 0)) {
    BITS8(0x3c38c).b1 = 1;
  }
  if ((BITS8(0x3c58b).b0 != 0)) {
    BITS8(0x3c38c).b2 = 1;
  }
  if ((BITS8(0x3c036).b0 == 0)) {
    BITS8(0x3c38c).b3 = 1;
  }
  return;
}

/* @k10d map_mode_index_to_flags @ 0x000c91a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps a mode index from DAT_0003c447 to a bitmask in DAT_0003c376 and ORs in two
 *   additional status bits.
 * summary:
 *   The function uses a switch statement on DAT_0003c447 to assign a specific bitmask value
 *   (0, 1, 4, 8, 0x20, or 0x10) to DAT_0003c376. It then checks bit 5 of DAT_0003c4d0 and
 *   bit 3 of DAT_0003c4d3, setting bits 6 and 7 of DAT_0003c376 respectively if those
 *   source bits are set. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) cc_map_mode_index_to_flags(void)

{
  switch(IO8(0x3c447)) {
  case 0:
    IO8(0x3c376) = 0;
    break;
  case 1:
    IO8(0x3c376) = 1;
    break;
  case 2:
    IO8(0x3c376) = 4;
    break;
  case 3:
    IO8(0x3c376) = 8;
    break;
  case 4:
    IO8(0x3c376) = 0x20;
    break;
  case 5:
    IO8(0x3c376) = 0x10;
    break;
  default:
    IO8(0x3c376) = 0;
  }
  if ((BITS8(0x3c4d0).b5 != 0)) {
    IO8(0x3c376) = IO8(0x3c376) | 0x40;
  }
  if ((BITS8(0x3c4d3).b3 != 0)) {
    IO8(0x3c376) = IO8(0x3c376) | 0x80;
  }
  return;
}

/* @k10d update_status_flags_000c9204 @ 0x000c9204
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets a status byte based on a mode selector and combines it with a shifted flag.
 * summary:
 *   Checks DAT_0003c44c for ae_values 1 or 2 to set DAT_0003c377 to 3 or 5 respectively,
 *   otherwise 0. Copies DAT_0003c569 to DAT_0003c380 in the first two cases. Finally ORs
 *   DAT_0003c377 with DAT_0003c041 shifted left by 4 bits. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_update_status_flags(void)

{
  if (IO8(0x3c44c) == '\x01') {
    IO8(0x3c377) = 3;
    IO8(0x3c380) = IO8(0x3c569);
  }
  else if (IO8(0x3c44c) == '\x02') {
    IO8(0x3c377) = 5;
    IO8(0x3c380) = IO8(0x3c569);
  }
  else {
    IO8(0x3c377) = 0;
  }
  IO8(0x3c377) = IO8(0x3c377) | IO8(0x3c041) << 4;
  return;
}

/* @k10d update_status_flag_bits_000c9268 @ 0x000c9268
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in a status byte based on conditions from multiple input flag bytes.
 * summary:
 *   The function reads several global flag bytes (DAT_0003c581, DAT_0003c580, etc.) and
 *   conditionally sets bits 0 through 7 in the global byte DAT_0003c383. It also performs a
 *   comparison between DAT_0003c575 and DAT_0003c576 to influence bit 7. Finally, it
 *   conditionally copies DAT_0003c48a to DAT_0003c37f if a specific bit in DAT_0003c4de is
 *   clear. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) cc_update_status_flag_bits(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c581).b1 != 0)) || ((BITS8(0x3c581).b0 != 0))) {
    BITS8(0x3c383).b0 = 1;
  }
  if ((BITS8(0x3c580).b3 != 0)) {
    BITS8(0x3c383).b1 = 1;
  }
  if ((BITS8(0x3c580).b2 != 0)) {
    BITS8(0x3c383).b2 = 1;
  }
  if ((((BITS8(0x3c022).b1 == 0)) && ((BITS8(0x3c4d1).b0 != 0))) && ((BITS8(0x3c4d1).b3 != 0))) {
    BITS8(0x3c383).b3 = 1;
  }
  if ((BITS8(0x3c4d0).b6 != 0)) {
    BITS8(0x3c383).b3 = 1;
  }
  if ((BITS8(0x3c58b).b0 != 0)) {
    BITS8(0x3c383).b4 = 1;
  }
  if ((BITS8(0x3c4db).b3 != 0)) {
    BITS8(0x3c383).b6 = 1;
  }
  bVar1 = IO8(0x3c575);
  if (IO8(0x3c575) < IO8(0x3c576)) {
    bVar1 = IO8(0x3c576);
  }
  if ((IO8(0x3c565) <= bVar1) &&
     ((((IO8(0x3c118) & 0x20) == 0x20 && (IO8(0x3c565) < 0x75)) ||
      (((BITS8(0x3c582).b0 != 0) || ((BITS8(0x3c582).b1 != 0))))))) {
    BITS8(0x3c383).b7 = 1;
  }
  if ((BITS8(0x3c4de).b5 == 0)) {
    IO8(0x3c37f) = IO8(0x3c48a);
  }
  return;
}

/* @k10d compute_shifted_value @ 0x000c931e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes a value by left-shifting DAT_0003c46b by 4 bits and conditionally ORing in the
 *   lower nibble of DAT_0003c45d.
 * summary:
 *   The function reads DAT_0003c46b, shifts it left by 4 bits, and stores the result in
 *   DAT_0003c378. If bit 3 of DAT_0003c4d3 is set, it ORs the lower 4 bits of DAT_0003c45d
 *   into the result. No MMIO operations or function calls are present.
 * @end */
void __attribute__((noinline, noipa)) cc_compute_shifted_value(void)

{
  IO8(0x3c378) = IO8(0x3c46b) << 4;
  if ((BITS8(0x3c4d3).b3 != 0)) {
    IO8(0x3c378) = IO8(0x3c378) | IO8(0x3c45d) & 0xf;
  }
  return;
}

/* @k10d compute_status_flag_bits @ 0x000c935e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a status word in DAT_0003c373 based on bit fields in DAT_0003c127 and
 *   DAT_0003c464.
 * summary:
 *   The function reads several byte-sized globals (DAT_0003c021, DAT_0003c126,
 *   DAT_0003c127, DAT_0003c461, DAT_0003c464) and uses their bit patterns to set
 *   DAT_0003c373 to 0, 1, or 2. It then conditionally ORs 0x10 or 0x20 into the result
 *   based on further checks of DAT_0003c127 and DAT_0003c464. No memory-mapped I/O or
 *   external calls are made.
 * @end */
void __attribute__((noinline, noipa)) cc_compute_status_flag_bits(void)

{
  if (((BITS8(0x3c021).b0 != 0)) && ((BITS8(0x3c127).b0 == 0))) {
    if (((BITS8(0x3c126).b1 == 0)) && (((BITS8(0x3c127).b1 != 0) || ((BITS8(0x3c127).b2 != 0))))) {
      IO8(0x3c373) = 0;
    }
    else if (IO8(0x3c461) == '\x02') {
      IO8(0x3c373) = 2;
    }
    else {
      IO8(0x3c373) = 1;
    }
  }
  else {
    IO8(0x3c373) = 0;
  }
  if (IO8(0x3c464) == '\0' || IO8(0x3c464) == '\x01') {
    if ((((BITS8(0x3c127).b2 != 0)) || ((BITS8(0x3c127).b1 != 0))) || ((BITS8(0x3c127).b0 != 0))) {
      IO8(0x3c373) = IO8(0x3c373) | 0x20;
    }
  }
  else if (((BITS8(0x3c127).b2 == 0)) && ((BITS8(0x3c127).b1 == 0))) {
    IO8(0x3c373) = IO8(0x3c373) | 0x10;
  }
  else {
    IO8(0x3c373) = IO8(0x3c373) | 0x20;
  }
  return;
}

/* @k10d build_status_byte_from_flags @ 0x000c9426
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a status byte in DAT_0003c388 by mapping bits from several flag words into
 *   specific bit positions.
 * summary:
 *   The function reads multiple flag bytes (DAT_0003c126, DAT_0003c127, DAT_0003c128,
 *   DAT_0003c101, DAT_0003c12d) and uses a nested if-else chain to set the lower 4 bits of
 *   DAT_0003c388 to ae_values 0-8. It also sets bits 4, 5, and 6 of DAT_0003c388 based on bits
 *   4, 6, and 7 of DAT_0003c128, and conditionally sets bit 7. Finally, it stores a 3-bit
 *   value derived from DAT_0003c126 into DAT_0003c389. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) cc_build_status_byte_from_flags(void)

{
  if ((BITS8(0x3c127).b0 == 0)) {
    if ((BITS8(0x3c127).b1 == 0)) {
      if ((BITS8(0x3c127).b2 == 0)) {
        if ((BITS8(0x3c126).b5 == 0)) {
          if (((BITS8(0x3c127).b6 == 0)) &&
             (((BITS8(0x3c127).b5 == 0) || (IO8(0x3c12a) == '\0')))) {
            if ((BITS8(0x3c127).b5 == 0)) {
              if ((BITS8(0x3c126).b4 == 0)) {
                if ((BITS8(0x3c127).b4 == 0)) {
                  if ((BITS8(0x3c127).b3 != 0)) {
                    IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 3;
                    IO8(0x3c38b) = IO8(0x3c12b);
                    IO8(0x3c38a) = 0;
                  }
                }
                else {
                  IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 4;
                  IO8(0x3c38b) = IO8(0x3c113);
                  IO8(0x3c38a) = 0;
                }
              }
              else {
                IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 7;
                IO8(0x3c38b) = IO8(0x3c142);
                IO8(0x3c38a) = IO8(0x3c143) & 3;
              }
            }
            else {
              IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 5;
              IO8(0x3c38b) = IO8(0x3c12b);
              IO8(0x3c38a) = 0;
            }
          }
          else {
            IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 6;
            IO8(0x3c38b) = IO8(0x3c12a);
            IO8(0x3c38a) = 0;
          }
        }
        else {
          IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 8;
          IO8(0x3c38b) = IO8(0x3c142);
          IO8(0x3c38a) = IO8(0x3c143) & 3;
        }
      }
      else {
        IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 2;
      }
    }
    else {
      IO8(0x3c388) = IO8(0x3c388) & 0xf0 | 1;
    }
  }
  else {
    IO8(0x3c388) = IO8(0x3c388) & 0xf0;
  }
  if ((BITS8(0x3c128).b4 != 0)) {
    BITS8(0x3c388).b6 = 1;
  }
  if ((BITS8(0x3c128).b6 != 0)) {
    BITS8(0x3c388).b5 = 1;
  }
  if ((BITS8(0x3c128).b7 != 0)) {
    BITS8(0x3c388).b4 = 1;
  }
  if ((((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) || ((BITS8(0x3c143).b5 == 0))
     ) {
    if ((BITS8(0x3c101).b7 != 0)) {
      BITS8(0x3c388).b7 = 1;
    }
  }
  else if ((BITS8(0x3c12d).b0 != 0)) {
    BITS8(0x3c388).b7 = 1;
  }
  IO8(0x3c389) = IO8(0x3c126) >> 1 & 7;
  return;
}

/* @k10d pack_two_byte_fields @ 0x000c9596
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Combines low nibble of one global with a shifted second global into a packed byte, and
 *   copies another global.
 * summary:
 *   Writes to DAT_0003c379 the bitwise OR of the low 4 bits of DAT_0003c474 and
 *   DAT_0003c47a shifted left by 5, packing two 5-bit fields into one byte. Also copies
 *   DAT_0003c477 into DAT_0003c37a. No callees; pure register/global manipulation with no
 *   MMIO or control flow.
 * @end */
void __attribute__((noinline, noipa)) cc_pack_two_byte_fields(void)

{
  IO8(0x3c379) = IO8(0x3c474) & 0xf | IO8(0x3c47a) << 5;
  IO8(0x3c37a) = IO8(0x3c477);
  return;
}

/* @k10d update_two_flag_bits @ 0x000c95c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets or clears bits 1 and 2 of DAT_0003c37d based on the state of DAT_0003c4db and
 *   DAT_0003c3c8.
 * summary:
 *   The function checks bit 4 of DAT_0003c4db to determine whether to set or clear bit 2 of
 *   DAT_0003c37d. It then checks if DAT_0003c3c8 is zero to determine whether to set or
 *   clear bit 1 of DAT_0003c37d. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) cc_update_two_flag_bits(void)

{
  if ((BITS8(0x3c4db).b4 == 0)) {
    BITS8(0x3c37d).b2 = 0;
  }
  else {
    BITS8(0x3c37d).b2 = 1;
  }
  if (IO8(0x3c3c8) == '\0') {
    BITS8(0x3c37d).b1 = 0;
  }
  else {
    BITS8(0x3c37d).b1 = 1;
  }
  return;
}

/* @k10d empty_stub_000c96d8 @ 0x000c96d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body contains only a return statement. It performs no memory accesses,
 *   calls no other functions, and modifies no registers or globals. It is a no-op
 *   placeholder.
 * @end */
void __attribute__((noinline, noipa)) cc_subcmd_empty_stub(void)

{
  return;
}

/* @k10d call_ea000_with_3fa_zero @ 0x000ca660
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes check_and_run_two_routines with arguments 0x3fa and 0.
 * summary:
 *   The function is a one-line wrapper that calls check_and_run_two_routines(0x3fa, 0) and
 *   returns. No other operations, memory accesses, or side effects are visible in the
 *   pseudocode. The role of check_and_run_two_routines is unknown, so the semantic meaning
 *   of the 0x3fa argument cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_ea000_with_3fa_zero(void)

{
  check_and_run_two_routines(0x3fa,0);
  return;
}

/* @k10d clear_state_block_and_set_defaults @ 0x000ca672
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeroes a 16-byte block of globals, sets three bytes to 4, clears a bit in another
 *   global, and sets three bytes to 0x40.
 * summary:
 *   The function performs a series of direct writes to global variables in the 0x0003c4xx
 *   range. It initializes most of the block to 0, sets DAT_0003c452, DAT_0003c453, and
 *   DAT_0003c454 to 4, and sets DAT_0003c48a, DAT_0003c48b, and DAT_0003c48c to 0x40. It
 *   also clears bit 3 of DAT_0003c4d0 and zeroes DAT_0003c041. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_state_block_and_set_defaults(void)

{
  IO8(0x3c44a) = 0;
  IO8(0x3c44b) = 0;
  IO8(0x3c44c) = 0;
  IO8(0x3c44d) = 0;
  IO8(0x3c44e) = 0;
  IO8(0x3c44f) = 0;
  IO8(0x3c450) = 0;
  IO8(0x3c451) = 0;
  IO8(0x3c452) = 4;
  IO8(0x3c453) = 4;
  IO8(0x3c454) = 4;
  IO8(0x3c455) = 0;
  IO8(0x3c456) = 0;
  IO8(0x3c457) = 0;
  IO8(0x3c458) = 0;
  BITS8(0x3c4d0).b5 = 0;
  IO8(0x3c041) = 0;
  IO8(0x3c48a) = 0x40;
  IO8(0x3c48b) = 0x40;
  IO8(0x3c48c) = 0x40;
  return;
}

/* @k10d copy_bytes_and_update_flag @ 0x000ca712
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies four bytes from DAT_0003c284 to DAT_0003c3e4 and sets bit 0 of DAT_0003c410
 *   based on bit 4 of DAT_0003c287.
 * summary:
 *   The function performs a 4-byte copy from the source location at 0x0003c284 to the
 *   destination at 0x0003c3e4. It then checks bit 4 (0x10) of the last copied byte
 *   (DAT_0003c287); if clear, it clears bit 0 of DAT_0003c410, otherwise it sets it.
 *   Finally, it copies two more bytes from 0x0003c28a to 0x0003c398 and clears bit 7 of
 *   DAT_0003c410. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_bytes_and_update_flag(void)

{
  IO8(0x3c3e4) = IO8(0x3c284);
  IO8(0x3c3e5) = IO8(0x3c285);
  IO8(0x3c3e6) = IO8(0x3c286);
  IO8(0x3c3e7) = IO8(0x3c287);
  if ((IO8(0x3c287) & 0x10) == 0) {
    BITS8(0x3c410).b0 = 0;
  }
  else {
    BITS8(0x3c410).b0 = 1;
  }
  IO8(0x3c398) = IO8(0x3c28a);
  IO8(0x3c399) = IO8(0x3c28b);
  BITS8(0x3c410).b7 = 0;
  return;
}

/* @k10d toggle_bit3_with_callback @ 0x000ca766
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of DAT_0003c410, calls cc_update_camera_state_flags, then sets bit 3 again.
 * summary:
 *   The function masks off bit 3 (value 8) of the global DAT_0003c410, invokes the single
 *   callee cc_update_camera_state_flags, and then restores bit 3. The role of DAT_0003c410 and
 *   cc_update_camera_state_flags is not determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit3_with_callback(void)

{
  BITS8(0x3c410).b3 = 0;
  cc_update_camera_state_flags();
  IO8(0x3c410) = IO8(0x3c410) | 8;
  return;
}

/* @k10d FUN_000ca77e @ 0x000ca77e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_update_state_flag_bit2(void)

{
  BITS8(0x3c410).b2 = 0;
  cc_update_camera_state_flags();
  if ((((BITS8(0x3c022).b0 == 0)) || (IO8(0x3c440) != '\x11')) || ((BITS8(0x3c4de).b0 != 0))) {
    IO8(0x3c410) = IO8(0x3c410) | 4;
  }
  return;
}

/* @k10d toggle_bit4_around_call @ 0x000ca7b4
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Sets bit 4 of DAT_0003c410, calls cc_update_camera_state_flags, then clears bit 4 of
 *   DAT_0003c410.
 * summary:
 *   The function ORs 0x10 into DAT_0003c410, invokes cc_update_camera_state_flags, then ANDs
 *   DAT_0003c410 with 0xef to clear bit 4. The role of DAT_0003c410 and
 *   cc_update_camera_state_flags is unknown from the given data, so the surrounding behavior
 *   is a bracketed bit-4 set/clear around a single call.
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit4_around_call(void)

{
  BITS8(0x3c410).b4 = 1;
  cc_update_camera_state_flags();
  IO8(0x3c410) = IO8(0x3c410) & 0xef;
  return;
}

/* @k10d toggle_bit5_of_dat_0003c410 @ 0x000ca7cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 5 of DAT_0003c410, calls cc_update_camera_state_flags, then sets bit 5 again.
 * summary:
 *   The function masks DAT_0003c410 with 0xdf to clear bit 5, invokes the unverified callee
 *   cc_update_camera_state_flags, and then ORs 0x20 to restore bit 5. No other side effects or
 *   register accesses are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit5_of_dat(void)

{
  BITS8(0x3c410).b5 = 0;
  cc_update_camera_state_flags();
  IO8(0x3c410) = IO8(0x3c410) | 0x20;
  return;
}

/* @k10d update_camera_state_flags @ 0x000cab36
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple state flag bytes based on current mode and status conditions.
 * summary:
 *   The function reads several global state variables (DAT_0003c030, DAT_0003c066,
 *   DAT_0003c392, etc.) and conditionally clears or sets specific bits in DAT_0003c410,
 *   DAT_0003c330, DAT_0003c4d6, and DAT_0003c4db. It branches on the value of DAT_0003c392
 *   (likely a mode indicator) to determine which flags to modify. It calls several helper
 *   functions (clear_flag_bits_if_condition_met_000cb528, cc_update_flag_bits_and_dispatch,
 *   reset_state_and_call_helpers, etc.) to perform side effects or further state updates
 *   depending on the flag states.
 * @end */
void __attribute__((noinline, noipa)) cc_update_camera_state_flags(void)

{
  sm_clear_flag_bits_if_condition_met();
  if (((BITS8(0x3c030).b2 == 0)) || ((BITS8(0x3c066).b0 != 0))) {
    if (((BITS8(0x3c066).b4 == 0)) || ((BITS8(0x3c066).b0 != 0))) {
      if (((IO8(0x3c4d6) & 2) == 0) && ((IO8(0x3c036) & 0x1f) >> 1 == 9)) {
        IO8(0x3c410) = IO8(0x3c410) & 0xfe;
      }
      if (((IO8(0x3c392) != '\x02') && (IO8(0x3c392) != '\x03')) || ((BITS8(0x3c000).b3 == 0))) {
        IO8(0x3c330) = IO8(0x3c330) & 0xcf;
      }
      if ((IO8(0x3c392) == '\x01') || (IO8(0x3c392) == '\x04')) {
        IO8(0x3c410) = IO8(0x3c410) & 0xfe;
      }
      else {
        if (IO8(0x3c392) == '\x02') {
          IO8(0x3c410) = IO8(0x3c410) & 0xfe;
        }
        IO8(0x3c4d6) = IO8(0x3c4d6) & 0xfe;
        if ((((IO8(0x3c41a) == '\0') && (IO8(0x3c41b) == '\0')) &&
            (((IO8(0x3c41c) & 3) == 0 &&
             ((((IO8(0x3c412) == '\0' && (IO8(0x3c413) == '\0')) && (IO8(0x3c414) == '\0')) &&
              ((IO8(0x3c415) == '\0' && (IO8(0x3c416) == '\0')))))))) &&
           ((IO8(0x3c417) == '\0' && ((IO8(0x3c418) == '\0' && ((IO8(0x3c419) & 3) == 0)))))) {
          cc_update_flag_bits_and_dispatch();
          process_pending_event_flags();
        }
        else {
          IO8(0x3c4d6) = IO8(0x3c4d6) | 1;
          sm_reset_state_and_call_helpers();
          process_pending_event_flags();
          update_state_variables_on_mode_change();
        }
        if ((((IO8(0x3c440) != IO8(0x3c441)) || (IO8(0x3c447) != IO8(0x3c448))) ||
            (IO8(0x3c472) != IO8(0x3c471))) ||
           ((IO16(0x3c49c) != IO16(0x3c126) || (IO8(0x3c390) == '\x04')))) {
          IO8(0x3c041) = 0;
        }
        if ((IO8(0x3c4d6) & 2) == 0) {
          ae_reset_status_flags();
        }
        else {
          ae_reset_status_flags_and_call_initializers();
        }
        ae_update_status_flag_bits_e();
        if ((((IO8(0x3c4db) & 0x40) != 0) && ((BITS8(0x3c394).b4 == 0))) &&
           (IO8(0x3c3cf) == '\x02')) {
          if ((IO8(0x3c46d) == '\x05') || (IO8(0x3c46d) == '\x06')) {
            IO8(0x3c4db) = IO8(0x3c4db) | 0x80;
          }
          else {
            IO8(0x3c4db) = IO8(0x3c4db) & 0x7f;
          }
        }
        ae_copy_and_update_flag_bytes();
      }
    }
    else {
      clear_and_mask_state_flags();
    }
  }
  else {
    reset_state_flags_and_call_initializers();
  }
  return;
}

/* @k10d update_flag_bits_and_dispatch @ 0x000cad34
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Clears specific bits in multiple flag bytes and conditionally calls a series of state
 *   handlers based on bit conditions.
 * summary:
 *   The function clears specific bits in several DAT globals if DAT_0003c022 is low. It
 *   then branches on DAT_0003c02f and DAT_0003c4d0 to execute different sequences of
 *   callees. It performs complex bit-manipulation on DAT_0003c4d4 and DAT_0003c4db, and
 *   conditionally calls ae_update_state_flags_a or ae_increment_counter_and_toggle_flags. The specific subsystem
 *   is not identifiable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_update_flag_bits_and_dispatch(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c022).b0 == 0)) {
    BITS8(0x3c58b).b0 = 0;
    BITS8(0x3c4d0).b7 = 0;
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0x6f;
    IO8(0x3c041) = 0;
    IO8(0x3c580) = IO8(0x3c580) & 0x3f;
    IO8(0x3c581) = IO8(0x3c581) & 0xf3;
    IO8(0x3c4a6) = 0;
    IO8(0x3c4db) = IO8(0x3c4db) & 0x7d;
  }
  ae_compute_flagged_offset_values();
  if ((BITS8(0x3c02f).b0 == 0)) {
    sm_update_status_flag_bits();
    if ((BITS8(0x3c4d0).b0 == 0)) {
      IO8(0x3c070) = IO8(0x3c043);
      IO8(0x3c071) = -IO8(0x3c044);
      if ((BITS8(0x3c393).b4 == 0)) {
        IO8(0x3c498) = IO8(0x3c043);
        IO8(0x3c499) = -IO8(0x3c044);
        if (((signed char)(signed char)IO8(0x3c043) < -32) || (' ' < IO8(0x3c043))) {
          IO8(0x3c498) = '\0';
        }
        if (((signed char)(signed char)IO8(0x3c499) < -32) || (' ' < IO8(0x3c499))) {
          IO8(0x3c499) = '\0';
        }
      }
      else {
        IO8(0x3c498) = '\0';
        IO8(0x3c499) = '\0';
      }
      clamp_two_byte_counters();
      if (((IO8(0x3c394) & 0xf) >> 2 == 1) || ((IO8(0x3c394) & 0xf) >> 2 == 2)) {
        update_status_flags_1();
        if ((BITS8(0x3c4d6).b3 == 0)) {
          if (((BITS8(0x3c393).b4 == 0)) && ((BITS8(0x3c391).b5 == 0))) {
            ae_update_state_flags_a();
          }
        }
        else {
          ae_increment_counter_and_toggle_flags();
        }
        IO8(0x3c4a4) = 1;
      }
      else {
        if ((BITS8(0x3c4d3).b3 == 0)) {
          IO8(0x3c4a4) = IO8(0x3c3bb);
        }
        ae_update_flag_based_on_state_b();
        ae_toggle_bit7_and_count();
        bVar1 = IO8(0x3c4d4) & 0x9f;
        IO8(0x3c4d4) = bVar1;
        if (((((BITS8(0x3c129).b0 != 0)) && ((BITS8(0x3c127).b0 == 0))) &&
            (IO8(0x3c4d4) = bVar1 | 0x20, IO8(0x3c3b5) == '\0')) && ((BITS8(0x3c4dd).b0 == 0))) {
          IO8(0x3c4d4) = bVar1 | 0x60;
        }
        if ((IO8(0x3c4d4) & 0x40) == 0) {
          ae_clear_and_set_flag_bits_by_mode();
          update_status_flags_1();
          if ((BITS8(0x3c393).b4 == 0)) {
            ae_dispatch_state_transition_c();
            ae_dispatch_state_transition_d();
            ae_update_status_flag_bits_d();
            ae_update_state_flags_b();
          }
        }
        else {
          update_status_flags_1();
          if ((BITS8(0x3c393).b4 == 0)) {
            ae_update_status_flag_bits_d();
          }
          IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
          BITS8(0x3c4d0).b3 = 0;
          BITS8(0x3c4d2).b4 = 0;
        }
        if ((BITS8(0x3c030).b0 != 0)) {
          BITS8(0x3c4d0).b7 = 0;
        }
        if (((BITS8(0x3c035).b4 != 0)) && ((IO8(0x3c4db) & 0x20) == 0)) {
          BITS8(0x3c4db).b1 = 0;
          IO8(0x3c4a6) = 0;
        }
        if ((((((((BITS8(0x3c030).b0 == 0)) || ((BITS8(0x3c030).b1 == 0))) ||
               (((BITS8(0x3c035).b4 == 0) ||
                ((((BITS8(0x3c036).b7 == 0) || ((BITS8(0x3c000).b7 == 0))) ||
                 ((BITS8(0x3c037).b0 == 0))))))) ||
              (((BITS8(0x3c030).b3 == 0) || ((BITS8(0x3c000).b2 == 0))))) ||
             (((BITS8(0x3c000).b4 == 0) ||
              ((((BITS8(0x3c035).b7 == 0) || ((BITS8(0x3c000).b5 == 0))) ||
               (((BITS8(0x3c000).b4 == 0) ||
                ((((BITS8(0x3c037).b6 == 0) || ((BITS8(0x3c038).b7 != 0))) ||
                 ((BITS8(0x3c4df).b1 != 0))))))))))) ||
            (((BITS8(0x3c4df).b2 != 0) || (bVar1 = IO8(0x3c4db), IO8(0x3c440) != IO8(0x3c441))))) &&
           (bVar1 = IO8(0x3c4db) & 0x7f, (IO8(0x3c4db) & 0x20) != 0)) {
          IO8(0x3c4a6) = 0;
          bVar1 = IO8(0x3c4db) & 0x7d;
        }
        IO8(0x3c4db) = bVar1;
        if ((BITS8(0x3c000).b1 == 0)) {
          BITS8(0x3c4db).b7 = 0;
        }
        if ((BITS8(0x3c4d6).b3 == 0)) {
          if (((BITS8(0x3c393).b4 == 0)) && ((BITS8(0x3c391).b5 == 0))) {
            ae_update_state_flags_a();
          }
        }
        else {
          ae_increment_counter_and_toggle_flags();
        }
        ae_update_flag_bit_from_state();
      }
    }
    else {
      update_status_flags_1();
    }
  }
  else {
    update_status_flags_1();
  }
  return;
}
