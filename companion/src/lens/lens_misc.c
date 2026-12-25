/* lens_misc.c - Consolidated from 8 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000e0010..0x000e160e. Factual/hardware-grounded names only.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S5c2. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d update_status_flags_000e0010 @ 0x000e0010
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates several global flag bytes based on bit tests of other globals and returns a
 *   boolean status.
 * summary:
 *   The function clears bit 3 of DAT_0003c023 and then branches on bits of DAT_0003c127,
 *   DAT_0003c126, and DAT_0003c143. It modifies DAT_00000403 and DAT_00000503, calls
 *   call_d5678_with_0x14 and lens_clear_set_flag_403_b4, and conditionally sets bit 5
 *   of DAT_0003c023 while returning 1. The specific roles of the DAT globals are unknown.
 * @end */
uint32_t __attribute__((noinline, noipa)) lens_update_status_flags(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  BITS8(0x3c023).b5 = 0;
  if ((BITS8(0x3c127).b7 == 0)) {
    if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
      BITS8(0x403).b4 = 0;
      BITS8(0x403).b7 = 0;
      BITS8(0x503).b4 = 1;
      BITS8(0x503).b7 = 1;
      cc_call_d5678_with_0x14();
      bVar1 = IO8(0x3);
      if ((-((int)((uint)bVar1 << 0x1b) >> 0x1f) != -((int)((uint)IO8(0x3c129) << 0x1e) >> 0x1f)) ||
          (bVar1 = IO8(0x3), (int)(bVar1 >> 7) != -((int)((uint)IO8(0x3c129) << 0x1d) >> 0x1f)))
      {
        BITS8(0x3c023).b5 = 1;
        uVar2 = 1;
      }
      lens_clear_set_flag_403_b4();
    }
    else {
      BITS8(0x403).b4 = 0;
      BITS8(0x403).b7 = 0;
      BITS8(0x503).b4 = 1;
      BITS8(0x503).b7 = 1;
      cc_call_d5678_with_0x14();
      bVar1 = IO8(0x3);
      if (((bVar1 & 0x10) == 0) ||
          (bVar1 = IO8(0x3), (int)(bVar1 >> 7) != -((int)((uint)IO8(0x3c129) << 0x1d) >> 0x1f)))
      {
        BITS8(0x3c023).b5 = 1;
        uVar2 = 1;
      }
      bVar1 = IO8(0x3);
      IO8(0x3) = bVar1 & 0x7f;
      bVar1 = IO8(0x403);
      IO8(0x403) = bVar1 | 0x80;
      bVar1 = IO8(0x503);
      IO8(0x503) = bVar1 & 0x7f;
    }
  }
  else {
    bVar1 = IO8(0x3);
    if (((bVar1 & 0x10) == 0) || (bVar1 = IO8(0x3), (bVar1 & 0x80) == 0)) {
      BITS8(0x3c023).b5 = 1;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d wait_and_write_byte_000e0fec @ 0x000e0fec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Waits for a status bit to clear, writes a byte to a data register, then waits for
 *   another status bit to clear.
 * summary:
 *   The function first sets DAT_0003c215 to the value of DAT_00000061. It then polls
 *   DAT_00000060 until bit 3 (0x8) is clear. Next, it writes param_1 to DAT_00000061 and
 *   polls DAT_00000060 until bit 4 (0x10) is clear. Finally, it returns param_1. The
 *   pattern suggests a simple register write with busy-wait synchronization, but the
 *   specific hardware or protocol is not identifiable from the pseudocode alone.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_wait_and_write_byte(uint8_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = param_1;
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  uVar2 = IO8(0x61);
  return uVar2;
}

/* @k10d wait_for_flag_and_store_byte @ 0x000e1014
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Spins on two status flags in DAT_00000060/DAT_00000057, sets DAT_0003c122 to 3 on
 *   timeout, and stores param_1 into DAT_00000061.
 * summary:
 *   The function first copies DAT_00000061 to DAT_0003c215, then busy-waits until bit 3 of
 *   DAT_00000060 is set or bit 2 of DAT_00000057 is set. If the second condition triggers
 *   first, it sets DAT_0003c122 to 3. It then stores param_1 into DAT_00000061 and performs
 *   a second busy-wait on bit 4 of DAT_00000060 or bit 2 of DAT_00000057, again setting
 *   DAT_0003c122 to 3 on the latter condition. Finally, it returns param_1. The specific
 *   hardware or protocol context of these flags is not determinable from the pseudocode
 *   alone.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_wait_for_flag_and_store_byte(uint8_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = 3;
      break;
    }
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = param_1;
  bVar1 = IO8(0x60);
  do {
    if ((bVar1 & 0x10) != 0) {
LAB_000e1054:
      uVar2 = IO8(0x61);
      return uVar2;
    }
    bVar1 = IO8(0x57);
    if ((bVar1 & 4) != 0) {
      IO8(0x3c122) = 3;
      goto LAB_000e1054;
    }
    bVar1 = IO8(0x60);
  } while( true );
}

/* @k10d check_flag_and_dispatch @ 0x000e1418
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Tests bit 5 of a global flag and conditionally calls two helper functions before
 *   returning another global value.
 * summary:
 *   The function checks if bit 5 (0x20) is set in DAT_0003c127. If set, it calls
 *   lens_read_bytes_if_enabled with arguments 0x33, a pointer to DAT_0003c100, and 0x10,
 *   followed by a call to lens_set_flag_byte_eq_8. It always returns the value stored in
 *   DAT_0003c122. The specific roles of the callees and the data globals are not
 *   determinable from the provided context.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_check_flag_and_dispatch(void)

{
  if ((BITS8(0x3c127).b5 != 0)) {
    lens_read_bytes_if_enabled(0x33,(volatile void *)&DAT_0003c100,0x10);
    lens_set_flag_byte_eq_8();
  }
  return IO8(0x3c122);
}

/* @k10d dispatch_event_if_enabled_000e1470 @ 0x000e1470
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a global flag and event ID, then conditionally calls three handler functions.
 * summary:
 *   The function tests bit 5 of DAT_0003c127. If set, it evaluates param_1 against specific
 *   ranges (0xc0, 0xc5-0xce) to determine a boolean condition, potentially checking bit 7
 *   of DAT_0003c128. If the condition is true, it calls
 *   lens_clear_status_reset_counters, lens_retry_two_times_status (with the
 *   lower byte of param_1), and lens_set_503_b4. It returns the value of DAT_0003c122.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_dispatch_status_no_extra(uint param_1)

{
  bool bVar1;
  
  bVar1 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 == 0xc0) || ((0xc4 < param_1 && (param_1 < 0xcf)))) {
      bVar1 = (BITS8(0x3c128).b7 != 0);
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    lens_clear_status_reset_counters();
    lens_retry_two_times_status(param_1 & 0xff);
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d dispatch_event_if_enabled_000e155a @ 0x000e155a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a global enable flag and parameter range, then calls a sequence of handlers if
 *   the condition is met.
 * summary:
 *   The function first checks if bit 5 of DAT_0003c127 is set. If so, it validates param_1
 *   against a range (0x90-0x9b) or checks bit 7 of DAT_0003c128. If the condition is true,
 *   it calls lens_clear_status_reset_counters, then lens_retry_two_times_status
 *   with the lower byte of param_1. If lens_retry_two_times_status returns 0, it
 *   calls iterate_byte_array_with_callback with param_2 and param_3. Finally, it calls
 *   lens_set_503_b4 and returns the value of DAT_0003c122. The specific roles of the callees
 *   and globals are unknown.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_dispatch_status_iterate_array(uint param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 < 0x90) || (0x9b < param_1)) {
      bVar2 = true;
    }
    else {
      bVar2 = (BITS8(0x3c128).b7 != 0);
    }
  }
  if (bVar2) {
    lens_clear_status_reset_counters();
    iVar1 = lens_retry_two_times_status(param_1 & 0xff);
    if (iVar1 == 0) {
      iterate_byte_array_with_callback((uint8_t *)(param_2),(short)(param_3));
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d dispatch_event_if_enabled_000e15b0 @ 0x000e15b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a global enable flag and event ID, then calls a sequence of handlers if the
 *   event is accepted.
 * summary:
 *   The function first checks bit 5 of DAT_0003c127. If set, it allows the event unless
 *   param_1 is 0x6e or 0xfc, in which case it checks bit 7 of DAT_0003c128. If the event is
 *   accepted, it calls lens_clear_status_reset_counters, then
 *   lens_retry_two_times_status with the low byte of param_1. If that returns 0, it
 *   calls iterate_byte_sequence with param_2; if that also returns 0, it calls
 *   read_bytes_until_flag with param_3 and 1. Finally, it calls lens_set_503_b4 and returns
 *   DAT_0003c122.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_dispatch_status_read_until_flag(uint param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 == 0x6e) || (param_1 == 0xfc)) {
      bVar2 = (BITS8(0x3c128).b7 != 0);
    }
    else {
      bVar2 = true;
    }
  }
  if (bVar2) {
    lens_clear_status_reset_counters();
    iVar1 = lens_retry_two_times_status(param_1 & 0xff);
    if ((iVar1 == 0) && (iVar1 = iterate_byte_sequence(param_2), iVar1 == 0)) {
      read_bytes_until_flag((uint8_t *)(param_3),(short)(1));
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}

/* @k10d dispatch_event_if_enabled_000e160e @ 0x000e160e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a global flag and parameter range, then calls a sequence of handlers if the
 *   condition is met.
 * summary:
 *   The function first tests bit 5 of DAT_0003c127. If set, it validates param_1 against a
 *   range (0xf4-0xf6) or checks bit 7 of DAT_0003c128. If the condition passes, it calls
 *   lens_clear_status_reset_counters, then lens_retry_two_times_status with the
 *   lower byte of param_1. If that returns 0, it calls iterate_byte_sequence with param_2;
 *   if that also returns 0, it calls iterate_byte_array_with_callback with param_3 and 1.
 *   Finally, it calls lens_set_503_b4 and returns DAT_0003c122. The specific roles of the
 *   callees and globals are unknown.
 * @end */
uint8_t __attribute__((noinline, noipa)) lens_dispatch_status_iterate_and_array(uint param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = false;
  if ((BITS8(0x3c127).b5 != 0)) {
    if ((param_1 < 0xf4) || (0xf6 < param_1)) {
      bVar2 = true;
    }
    else {
      bVar2 = (BITS8(0x3c128).b7 != 0);
    }
  }
  if (bVar2) {
    lens_clear_status_reset_counters();
    iVar1 = lens_retry_two_times_status(param_1 & 0xff);
    if ((iVar1 == 0) && (iVar1 = iterate_byte_sequence(param_2), iVar1 == 0)) {
      iterate_byte_array_with_callback((uint8_t *)(param_3),(short)(1));
    }
    lens_set_503_b4();
  }
  return IO8(0x3c122);
}
