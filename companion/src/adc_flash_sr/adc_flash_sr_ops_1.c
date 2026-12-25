/* adc_flash_sr_ops_1.c - Companion ADC/Flash/SR Part 1 (0xd80a0..0xd9ac0)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d configure_seven_control_registers @ 0x000d80a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bit fields in a series of control registers and calls associated handler
 *   functions for each.
 * summary:
 *   The function modifies bits in DAT_00000004 and DAT_0000000b, then iterates through
 *   seven distinct configurations. For each, it sets a unique 2-bit value in DAT_00000004,
 *   copies data from DAT_00000082/88 to a corresponding location in the 0x3c640-0x3c65e
 *   range, and calls a specific handler function (e.g.,
 *   wait_and_set_status_flags_000d82ce). It also calls busy_wait_on_mode_flag with
 *   arguments 0x75 and 0x46, and waits for bit 3 of DAT_00000004 to clear.
 * @end */
void __attribute__((noinline, noipa)) afs_configure_seven_control_registers(void)

{
  byte bVar1;
  
  BITS8(0xb).b0 = 1;
  BITS8(0xb).b1 = 0;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x30;
  afs_initialize_three_byte_state();
  BITS8(0x13e).b7 = 1;
  BITS8(0x13e).b6 = 1;
  BITS8(0x6).b6 = 1;
  cc_busy_wait_on_mode_flag(0x75);
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  afs_wait_and_toggle_status_flags();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x10;
  IO16(0x3c64c) = IO16(0x82);
  IO16(0x3c64e) = IO16(0x88);
  afs_wait_and_set_status_flags_1();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x3c644) = IO16(0x82);
  IO16(0x3c646) = IO16(0x88);
  afs_wait_and_set_status_flags();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x20;
  IO16(0x3c640) = IO16(0x82);
  IO16(0x3c642) = IO16(0x88);
  afs_wait_and_set_status_flags_2();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x60;
  IO16(0x3c648) = IO16(0x82);
  IO16(0x3c64a) = IO16(0x88);
  afs_wait_and_set_status_flags_5();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x40;
  IO16(0x3c658) = IO16(0x82);
  IO16(0x3c65a) = IO16(0x88);
  afs_wait_and_set_status_flags_3();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x50;
  IO16(0x3c650) = IO16(0x82);
  IO16(0x3c652) = IO16(0x88);
  afs_wait_and_set_status_flags_4();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x70;
  IO16(0x3c654) = IO16(0x82);
  IO16(0x3c656) = IO16(0x88);
  IO16(0x13a) = 0x10;
  IO16(0x13c) = 6;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x70;
  cc_busy_wait_on_mode_flag(0x46);
  afs_wait_and_configure_io_pair();
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f | 0x30;
  IO16(0x3c65c) = IO16(0x82);
  IO16(0x3c65e) = IO16(0x88);
  BITS8(0xb).b0 = 0;
  bVar1 = IO8(0xb);
  IO8(0xb) = bVar1 & 0xfd;
  return;
}


/* @k10d initialize_three_byte_state @ 0x000d81f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets three adjacent global variables to fixed constants 0, 0x1e, and 0x11.
 * summary:
 *   The function writes the value 0 to DAT_0000013e, 0x1e to DAT_0000013a, and 0x11 to
 *   DAT_0000013c. It has no callees and performs no other operations. The specific roles of
 *   these globals are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_initialize_three_byte_state(void)

{
  IO16(0x13e) = 0x8800;
  IO16(0x13a) = 0x1e;
  IO16(0x13c) = 0x11;
  return;
}


/* @k10d wait_and_set_status_flags_000d826e @ 0x000d826e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function waits for bit 3 of DAT_00000004 to be clear, then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related bytes, sets bit 1 in the two status bytes, and then
 *   waits for bit 6 to be set in both status bytes before finally waiting for bit 3 of
 *   DAT_00000004 to be set again. The specific hardware or subsystem involved is not
 *   identifiable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_set_status_flags_000d82ce @ 0x000d82ce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function first waits for bit 3 of DAT_00000004 to be clear. It then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related status bytes (DAT_00000078, DAT_00000084), sets
 *   others to 0x23, and sets bit 1 in the two status bytes. Finally, it waits for bit 6 to
 *   be set in both status bytes and for bit 3 of DAT_00000004 to be set again.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags_1(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_set_status_flags_000d832e @ 0x000d832e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function waits for bit 3 of DAT_00000004 to be clear, then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears related control bytes, sets bit 1 in the two status bytes, and
 *   then waits for bit 6 to be set in both status bytes before finally waiting for bit 3 of
 *   DAT_00000004 to be set again.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags_2(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_toggle_status_flags @ 0x000d838e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets/clears several byte flags while
 *   waiting for specific bits to change.
 * summary:
 *   The function first spins until bit 3 of DAT_00000004 is clear. It then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes (DAT_00000079 and
 *   DAT_00000085), clears DAT_00000078 and DAT_00000084, sets DAT_0000007a and DAT_00000086
 *   to 0x23, and sets bit 1 in both DAT_00000079 and DAT_00000085. It then waits for bit 6
 *   to be set in both saved bytes, and finally waits for bit 3 of DAT_00000004 to be set
 *   again. The role of the DAT globals and the callee is unknown.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_toggle_status_flags(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_set_status_flags_000d83ee @ 0x000d83ee
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function first waits for bit 3 of DAT_00000004 to be clear. It then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related bytes (0x78, 0x84), sets others to 0x23 (0x7a, 0x86),
 *   and sets bit 1 in the two status bytes. Finally, it waits for bit 6 to be set in both
 *   status bytes and for bit 3 of DAT_00000004 to be set again.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags_3(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_set_status_flags_000d844e @ 0x000d844e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function first waits for bit 3 of DAT_00000004 to be clear. It then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related status bytes (DAT_00000078, DAT_00000084), sets
 *   others to 0x23, and sets bit 1 in the two status bytes. Finally, it waits for bit 6 to
 *   be set in both status bytes and for bit 3 of DAT_00000004 to be set again.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags_4(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d wait_and_set_status_flags_000d84ae @ 0x000d84ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status bit, calls an unknown function, and sets specific bits in two status
 *   bytes.
 * summary:
 *   The function first waits for bit 3 of DAT_00000004 to be clear. It then calls
 *   busy_wait_on_mode_flag with argument 0xe. It reads two bytes from DAT_00000079 and
 *   DAT_00000085, clears some related bytes (DAT_00000078, DAT_00000084), sets others to
 *   0x23, and sets bit 1 in the two status bytes. Finally, it waits for bit 6 to be set in
 *   both status bytes and for bit 3 of DAT_00000004 to be set again.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_set_status_flags_5(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  cc_busy_wait_on_mode_flag(0xe);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d FUN_000d850e @ 0x000d850e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_wait_and_configure_io_pair(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x4);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  BITS8(0x13e).b7 = 0;
  cc_busy_wait_on_mode_flag(4);
  IO16(0x78) = 0x3000;
  IO16(0x7a) = 0x8223;
  IO16(0x84) = 0;
  IO16(0x86) = 0x8223;
  bVar1 = IO8(0x79);
  IO8(0x79) = bVar1 | 2;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  bVar1 = IO8(0x79);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x79);
  }
  bVar1 = IO8(0x85);
  while ((bVar1 & 0x40) == 0) {
    bVar1 = IO8(0x85);
  }
  bVar1 = IO8(0x4);
  while ((bVar1 & 8) != 0) {
    bVar1 = IO8(0x4);
  }
  return;
}


/* @k10d load_and_copy_16_word_table @ 0x000d857c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Loads 8 entries from a table into a 16-word buffer at 0x3c5e0, then copies them to
 *   0x3c500.
 * summary:
 *   Iterates 8 times, reading a byte from DAT_000fbf60 and a nibble from DAT_000fbf68. It
 *   waits on bits in DAT_00000079 and _DAT_00000082, updates _DAT_00000004, and writes two
 *   shorts to 0x3c5e0 using the table byte as an index. It calls cc_busy_wait_on_mode_flag(10)
 *   each iteration. Finally, it copies the 16 words from 0x3c5e0 to 0x3c500.
 * @end */
void __attribute__((noinline, noipa)) afs_load_and_copy_16_word_table(void)

{
  byte bVar1;
  undefined2 uVar2;
  uint uVar3;
  
  uVar3 = 0;
  do {
    IO16(0x78) = 0x3000;
    IO16(0x7a) = 0xd88c;
    BITS8(0x79).b1 = 1;
    IO16(0x84) = 0;
    IO16(0x86) = 0xd88c;
    BITS8(0x85).b1 = 1;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x85);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x85);
    }
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f | (&DAT_000fbf68)[uVar3] << 4;
    bVar1 = (&DAT_000fbf60)[uVar3];
    uVar2 = IO16(0x82);
    *(undefined2 *)((uint)bVar1 * 4 + 0x3c5e0) = uVar2;
    uVar2 = IO16(0x88);
    *(undefined2 *)(((uint)bVar1 * 2 + 1) * 2 + 0x3c5e0) = uVar2;
    cc_busy_wait_on_mode_flag(10);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 8);
  uVar3 = 0;
  do {
    *(undefined2 *)(uVar3 * 2 + 0x3c500) = *(undefined2 *)(uVar3 * 2 + 0x3c5e0);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  return;
}


/* @k10d clear_byte_array_if_flag_unset @ 0x000d8628
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Zeroes a 16-byte region and 12 adjacent bytes in memory when bit 4 of a global flag is
 *   clear.
 * summary:
 *   Checks bit 4 (0x10) of DAT_0003f324. If the bit is not set, it performs a loop that
 *   writes zero to 16 bytes at offsets 0x3c6c0-0x3c6cf (relative to base 0), followed by
 *   zeroing 12 specific bytes at offsets 0x3c6e0-0x3c6f7. The function has no callees and
 *   only performs memory writes to these specific locations. The role of the data at these
 *   addresses is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_byte_array_if_flag_unset(void)

{
  int iVar1;
  int iVar2;
  
  if ((BITS8(0x3f324).b4 == 0)) {
    iVar1 = 0;
    iVar2 = 4;
    do {
      *(undefined1 *)(iVar1 + 0x3c6c0) = 0;
      *(undefined1 *)(iVar1 + 0x3c6d0) = 0;
      *(undefined1 *)(iVar1 + 0x3c6c1) = 0;
      *(undefined1 *)(iVar1 + 0x3c6d1) = 0;
      *(undefined1 *)(iVar1 + 0x3c6c2) = 0;
      *(undefined1 *)(iVar1 + 0x3c6d2) = 0;
      *(undefined1 *)(iVar1 + 0x3c6c3) = 0;
      *(undefined1 *)(iVar1 + 0x3c6d3) = 0;
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + -1;
    } while (0 < iVar2);
    IO8(0x3c6f7) = 0;
    IO8(0x3c6e2) = 0;
    IO8(0x3c6e3) = 0;
    IO8(0x3c6f4) = 0;
    IO8(0x3c6ea) = 0;
    IO8(0x3c6eb) = 0;
    IO8(0x3c6e8) = 0;
    IO8(0x3c6e9) = 0;
    IO8(0x3c6e0) = 0;
    IO8(0x3c6e1) = 0;
    IO8(0x3c6ec) = 0;
    IO8(0x3c6ed) = 0;
  }
  return;
}


/* @k10d compute_16_sample_histograms @ 0x000d86ec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes 16 histogram bins from two input buffers and stores results in fixed memory
 *   locations.
 * summary:
 *   Iterates 16 times to calculate a sum of 8 masked 10-bit ae_values from param_1 and
 *   param_2, storing the results at 0x3c600 and 0x3c620. It then processes 8 blocks of data
 *   using ae_quantize_four_sample_deltas, averages adjacent bytes, and calls
 *   return_r7_passthrough to generate 16 bytes stored at 0x3c660. If param_3 is 1, it
 *   repeats the second phase for param_2, storing results at 0x3c680.
 * @end */
void __attribute__((noinline, noipa)) afs_compute_16_sample_histograms(int param_1,int param_2,short param_3)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  byte local_buf[8][16];
  undefined1 auStack_6c [16];
  undefined1 local_5c [16];
  undefined1 local_4c [16];
  undefined1 local_3c [16];
  undefined1 local_2c [16];
  
  iVar3 = 0;
  do {
    iVar1 = iVar3 * 2;
    *(short *)(iVar1 + 0x3c600) =
         (short)((*(ushort *)(param_1 + iVar1 + 0x20) & 0x3ff) +
                 (*(ushort *)(iVar1 + param_1) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0x40) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0x60) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0x80) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0xa0) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0xc0) & 0x3ff) +
                 (*(ushort *)(param_1 + iVar1 + 0xe0) & 0x3ff) >> 3);
    *(short *)(iVar1 + 0x3c620) =
         (short)((*(ushort *)(param_2 + iVar1 + 0x20) & 0x3ff) +
                 (*(ushort *)(iVar1 + param_2) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0x40) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0x60) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0x80) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0xa0) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0xc0) & 0x3ff) +
                 (*(ushort *)(param_2 + iVar1 + 0xe0) & 0x3ff) >> 3);
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  iVar3 = 0;
  do {
    ae_quantize_four_sample_deltas((int)(param_1 + iVar3 * 0x20),(int)(local_buf[iVar3]),(int)(auStack_6c));
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 8);
  iVar3 = 0;
  do {
    local_5c[iVar3] = (signed char)((int)((uint)local_buf[0][iVar3] + (uint)local_buf[1][iVar3]) >> 1);
    local_4c[iVar3] = (signed char)((int)((uint)local_buf[2][iVar3] + (uint)local_buf[3][iVar3]) >> 1);
    local_3c[iVar3] = (signed char)((int)((uint)local_buf[4][iVar3] + (uint)local_buf[5][iVar3]) >> 1);
    local_2c[iVar3] = (signed char)((int)((uint)local_buf[6][iVar3] + (uint)local_buf[7][iVar3]) >> 1);
    uVar2 = afs_return_r7_passthrough(local_5c[iVar3],local_4c[iVar3],local_3c[iVar3],local_2c[iVar3]);
    *(undefined1 *)(iVar3 + 0x3c660) = uVar2;
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  ae_transform_four_byte_blocks(0x3c660,0x3c6a0);
  if (param_3 == 1) {
    iVar3 = 0;
    do {
      ae_quantize_four_sample_deltas((int)(param_2 + iVar3 * 0x20),(int)(local_buf[iVar3]),(int)(auStack_6c));
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 8);
    iVar3 = 0;
    do {
      local_5c[iVar3] = (signed char)((int)((uint)local_buf[0][iVar3] + (uint)local_buf[1][iVar3]) >> 1);
      local_4c[iVar3] = (signed char)((int)((uint)local_buf[2][iVar3] + (uint)local_buf[3][iVar3]) >> 1);
      local_3c[iVar3] = (signed char)((int)((uint)local_buf[4][iVar3] + (uint)local_buf[5][iVar3]) >> 1);
      local_2c[iVar3] = (signed char)((int)((uint)local_buf[6][iVar3] + (uint)local_buf[7][iVar3]) >> 1);
      uVar2 = afs_return_r7_passthrough(local_5c[iVar3],local_4c[iVar3],local_3c[iVar3],local_2c[iVar3]);
      *(undefined1 *)(iVar3 + 0x3c680) = uVar2;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 0x10);
    ae_transform_four_byte_blocks(0x3c680,0x3c6b0);
  }
  return;
}


/* @k10d return_r7_passthrough @ 0x000d8a32
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the value currently in register r7 unchanged.
 * summary:
 *   The function body consists solely of returning in_r7, which Ghidra models as the
 *   incoming r7 register value. No memory accesses, no callees, and no side effects are
 *   visible. It is a trivial pass-through of r7, likely a stub or a tail-call artifact.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_return_r7_passthrough(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)

{
  return param_x3;   /* FR30 r7 = 4th argument */
}


/* @k10d compute_clamped_offset_value_000d8a3a @ 0x000d8a3a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a clamped signed offset from global state and helper calls, storing the result
 *   in a global byte.
 * summary:
 *   The function reads multiple global state variables and calls helpers
 *   clamp_value_to_range_000d9ac0, compute_signed_half_sum, abs_value_via_helper,
 *   float32_subtract, and count_leading_zeros to derive intermediate ae_values. It applies
 *   conditional adjustments based on flags in DAT_0003c127, DAT_0003c493, and DAT_0003c589,
 *   then clamps the final result between -0x60 and 0x31. The result is stored in
 *   DAT_0003c6ec (or DAT_0003c6ed if param_1 is 2) and returned.
 * @end */
int __attribute__((noinline, noipa)) afs_compute_clamped_offset_value(short param_1)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar5;
  short sVar6;
  int iVar3;
  undefined4 uVar4;
  short sVar7;
  ushort uVar8;
  short sVar9;
  int iVar10;
  signed char cVar11;
  ushort uStack_1e;
  
  sVar5 = afs_compute_timing_parameters((int)param_1);
  cVar11 = IO8(0x3c6ea);
  bVar1 = IO8(0x3c6e6);
  if (param_1 == 2) {
    cVar11 = IO8(0x3c6eb);
    bVar1 = IO8(0x3c6e7);
  }
  uStack_1e = (ushort)bVar1;
  iVar10 = (int)cVar11;
  if (IO8(0x3c564) < 0x81) {
    uVar8 = 0x7c;
  }
  else {
    uVar8 = (ushort)IO8(0x3c564);
  }
  afs_compute_offset_from_state_flags((int)param_1);
  if (((BITS8(0x3c127).b2 == 0)) || ((BITS8(0x3c129).b0 == 0))) {
    sVar9 = (uVar8 + IO8(0x3c565)) - (ushort)IO8(0x3c6f2);
  }
  else {
    sVar9 = (uVar8 + (IO8(0x3c576) - 0x4e)) - (ushort)IO8(0x3c6f2);
  }
  if (IO8(0x3c493) == '\x15') {
    sVar7 = 0xac;
    sVar6 = afs_clamp_value_to_range(IO8(0x3f32a) & 0x7f,0,0x10);
    if ((BITS8(0x3f32a).b7 != 0)) {
      sVar6 = -sVar6;
    }
    sVar6 = sVar9 + 6 + sVar6;
  }
  else {
    sVar7 = 0xa4;
    sVar6 = afs_clamp_value_to_range(IO8(0x3f32b) & 0x7f,0,0x10);
    if ((BITS8(0x3f32b).b7 != 0)) {
      sVar6 = -sVar6;
    }
    sVar6 = sVar9 + 2 + sVar6;
  }
  sVar9 = afs_clamp_value_to_range((int)(short)(0x10 - (ushort)IO8(0x3c6f5)),0,0x20);
  iVar3 = afs_clamp_value_to_range((int)(short)((0x30 - ((((ushort)IO8(0x3c564) + (ushort)IO8(0x3c565)) -
                                             (ushort)IO8(0x3c568)) - (ushort)IO8(0x3c6f5))) - sVar9)
                       ,0x10,0x30);
  uVar4 = afs_compute_signed_half_sum(8,iVar3);
  if (0 < iVar10) {
    uVar4 = afs_compute_signed_half_sum(0x10,iVar10 * (short)uVar4);
    iVar10 = (int)(short)uVar4;
  }
  iVar3 = (int)(short)((((ushort)IO8(0x3c564) + (ushort)IO8(0x3c565)) - (ushort)IO8(0x3c568)) -
                      (ushort)IO8(0x3c6f5));
  if (IO8(0x3c6f5) < 0x79) {
    uVar4 = afs_compute_signed_half_sum(4,iVar3);
    sVar9 = (short)uVar4;
  }
  else {
    uVar4 = afs_compute_signed_half_sum(4,iVar3 + -8);
    sVar9 = (short)uVar4;
  }
  sVar9 = afs_clamp_value_to_range((int)sVar9,0xfffffffc,0);
  if (sVar5 == 0x10) {
    if ((BITS8(0x3c589).b7 == 0)) {
      sVar7 = sVar7 + -0x20;
    }
    else {
      uVar4 = ae_update_mode_indexed_state();
      sVar7 = sVar7 - (short)uVar4;
    }
  }
  else {
    sVar7 = afs_clamp_value_to_range(iVar10,0xfffffff2,0xc);
    sVar7 = sVar7 + uStack_1e;
  }
  uVar4 = abs_value_via_helper(-(((uint)IO8(0x3c6fc) -
                         ((((uint)IO8(0x3c6f8) + (uint)IO8(0x3c6f9)) - (uint)IO8(0x3c6fa)) -
                         (uint)IO8(0x3c6fb))) + 8));
  uVar4 = float32_subtract(uVar4,0x3f000000);
  iVar10 = count_leading_zeros(uVar4);
  if (iVar10 < -6) {
    iVar10 = -6;
  }
  else if (0 < iVar10) {
    iVar10 = 0;
  }
  iVar10 = (int)(short)((sVar6 - sVar7) + sVar9 + (short)iVar10);
  if (0x30 < iVar10) {
    iVar10 = 0x31;
  }
  if (iVar10 < -0x60) {
    iVar10 = -0x60;
  }
  uVar2 = (signed char)iVar10;
  if (param_1 == 2) {
    uVar2 = IO8(0x3c6ec);
    IO8(0x3c6ed) = (signed char)iVar10;
  }
  IO8(0x3c6ec) = uVar2;
  return iVar10;
}


/* @k10d compute_timing_parameters @ 0x000d8cea
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Calculates timing parameters from 16 bytes of input data and helper function results.
 * summary:
 *   The function reads 16 bytes from memory offsets 0x3c6c0 or 0x3c6d0 based on param_1. It
 *   processes these bytes along with ae_values from helper functions (compute_16_byte_deltas,
 *   count_valid_entries_in_array, etc.) using arithmetic operations (division,
 *   multiplication, clamping) to derive several short ae_values. These ae_values are passed to
 *   store_four_bytes_to_dat_block, and the function returns the result of
 *   compute_16_byte_deltas.
 * @end */
ushort __attribute__((noinline, noipa)) afs_compute_timing_parameters(short param_1)

{
  bool bVar1;
  ushort *puVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  ushort uVar8;
  int iVar6;
  short sVar9;
  short sVar10;
  uint32_t uVar7;
  short sVar11;
  uint8_t uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  uint *puVar16;
  /* stock frame offsets 0x6c..0x1c: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_6c[7];
    uint8_t uStack_65;
    uint8_t pad_0_[32];
    volatile uint8_t* puStack_44;
    ushort* puStack_40;
    short sStack_3c;
    ushort uStack_3a;
    ushort uStack_38;
    ushort uStack_36;
    ushort uStack_34;
    ushort uStack_32;
    ushort uStack_30;
    short sStack_2e;
    short sStack_2c;
    short sStack_2a;
    short sStack_28;
    short sStack_26;
    short sStack_24;
    short sStack_22;
    short sStack_20;
    short sStack_1e;
  } frame_;
  ushort local_64 [16];
  puVar16 = (uint *)(void *)frame_.auStack_6c;
  frame_.sStack_2a = 0;
  frame_.uStack_34 = 0;
  iVar3 = 0x20;
  do {
    iVar15 = iVar3 + -1;
    bVar1 = 0 < iVar3;
    *(uint8_t *)((int)local_64 + iVar3 + -1) = *(uint8_t *)((int)&DAT_000fc04e + iVar3 + 1);
    iVar3 = iVar15;
  } while (bVar1 && iVar15 != 0);
  frame_.sStack_3c = 0;
  bVar1 = false;
  frame_.puStack_44 = (volatile void *)&DAT_0003c520;
  ae_quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
  ae_transform_four_byte_blocks((int)frame_.puStack_44,0x3c550);
  ae_compute_buffer_status_value();
  frame_.sStack_26 = _DAT_0003c562 - (ushort)DAT_0003c568;
  frame_.uStack_38 = afs_compute_16_byte_deltas((int)param_1);
  iVar3 = 0;
  do {
    if (param_1 == 2) {
      local_64[iVar3] = (ushort)*(byte *)(iVar3 + 0x3c6d0);
      if ((iVar3 == 0xe) && (local_64[0xe] != 0xff)) {
        frame_.sStack_3c = 1;
      }
      if ((iVar3 == 0xf) && (local_64[0xf] != 0xff)) {
        bVar1 = true;
      }
    }
    else {
      local_64[iVar3] = (ushort)*(byte *)(iVar3 + 0x3c6c0);
      if ((iVar3 == 0xe) && (local_64[0xe] != 0xff)) {
        frame_.sStack_3c = 1;
      }
      if ((iVar3 == 0xf) && (local_64[0xf] != 0xff)) {
        bVar1 = true;
      }
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  afs_update_status_flags_and_value();
  frame_.puStack_40 = local_64;
  uVar4 = afs_count_valid_entries_in_array((int)frame_.puStack_40,0,0);
  uVar5 = afs_find_max_active_bit_value((int)param_1,uVar4);
  frame_.uStack_30 = afs_select_top_three_values(uVar5,(int)frame_.puStack_40,uVar4);
  iVar3 = afs_find_max_active_bit_value((int)param_1,uVar4);
  frame_.uStack_32 = afs_find_min_valid_byte((int)param_1);
  frame_.uStack_3a = (ushort)uVar4;
  sVar11 = (short)iVar3;
  if (iVar3 == 0) {
    iVar15 = 0;
  }
  else {
    iVar15 = afs_select_top_three_values(iVar3,(int)frame_.puStack_40,uVar4 & 0xffff);
    puVar2 = frame_.puStack_40;
    frame_.uStack_30 = (ushort)iVar15;
    if (((iVar15 == 0xff) || (frame_.uStack_30 < 0x11)) || (iVar3 < 0x89)) {
      uVar8 = 0x1a;
    }
    else {
      uVar8 = frame_.uStack_30 + 10;
      if (0x28 < uVar8) {
        uVar8 = 0x28;
      }
    }
    *puVar16 = (uint)frame_.uStack_3a;
    puVar16[1] = 0;
    frame_.uStack_34 = afs_accumulate_range_masked_values(sVar11,(int)puVar2,uVar8,0,(ushort)*puVar16,
                             *(short *)((int)puVar16 + 6));
    puVar2 = frame_.puStack_40;
    if (frame_.uStack_38 != 0) {
      *puVar16 = (uint)frame_.uStack_3a;
      puVar16[1] = 1;
      uVar8 = afs_accumulate_range_masked_values(sVar11,(int)puVar2,uVar8,0,(ushort)*puVar16,*(short *)((int)puVar16 + 6))
      ;
      if (uVar8 < frame_.uStack_34) {
        frame_.uStack_34 = uVar8;
      }
    }
    iVar15 = (int)(short)(sVar11 - frame_.uStack_34);
  }
  frame_.uStack_36 = afs_compute_weighted_average(frame_.uStack_34,(int)frame_.puStack_40,frame_.uStack_3a,0);
  iVar6 = afs_compute_weighted_average(frame_.uStack_34,(int)frame_.puStack_40,frame_.uStack_3a,1);
  iVar14 = iVar15;
  if (((frame_.uStack_36 != 0) && (iVar6 != 0)) &&
     (iVar6 = (int)(short)((uint)frame_.uStack_36 - iVar6 >> 1), iVar15 < iVar6)) {
    iVar14 = iVar6;
  }
  if (0x70 < frame_.sStack_26) {
    iVar15 = iVar14;
  }
  if (DAT_0003c6f3 < 0xe) {
    if ((frame_.sStack_3c == 1) && ((int)(uint)_DAT_0003c6e4 >> 0xe != 1)) {
      if ((bVar1) && ((int)(uint)_DAT_0003c6e4 >> 0xf != 1)) {
        uVar4 = ((uint)local_64[0xe] + (uint)local_64[0xf]) / 2;
        bVar1 = false;
      }
      else {
        uVar4 = (uint)local_64[0xe];
        bVar1 = false;
      }
    }
    else if ((bVar1) && ((int)(uint)_DAT_0003c6e4 >> 0xf != 1)) {
      uVar4 = (uint)local_64[0xf];
      bVar1 = false;
    }
    else {
      bVar1 = true;
      uVar4 = 0xff;
    }
    if ((uVar4 == 0xff) || (bVar1)) {
      iVar6 = 6;
    }
    else {
      iVar6 = (int)(short)((sVar11 + -0xc) - (short)uVar4);
    }
    sVar9 = afs_clamp_value_to_range(iVar6,0xfffffffa,6);
    frame_.sStack_20 = (sVar11 - frame_.uStack_32) + -0x18;
    if ((frame_.sStack_20 < 0) || ((frame_.uStack_30 != 0xff && (0x18 < frame_.uStack_30)))) {
      frame_.sStack_20 = 0;
    }
    frame_.sStack_22 = 0x7c - frame_.uStack_32;
    frame_.sStack_22 = afs_clamp_value_to_range((int)frame_.sStack_22,0,0x18);
    frame_.sStack_24 = frame_.sStack_26 + -0x6c;
    if (frame_.sStack_24 < 0) {
      frame_.sStack_24 = 0;
    }
    uVar5 = afs_compute_signed_half_sum(2,(uint)frame_.uStack_38 * 0x18);
    frame_.sStack_1e = frame_.sStack_24 + frame_.sStack_20 + sVar9 + frame_.sStack_22 + (short)uVar5;
    if (frame_.uStack_30 == 0xff) {
      iVar6 = 0;
    }
    else {
      iVar6 = (int)(short)frame_.uStack_30;
    }
    iVar13 = (int)(short)((short)iVar6 + -6);
    if (iVar13 < 0x13) {
      iVar13 = afs_clamp_value_to_range(iVar13,0xfffffffa,6);
      frame_.sStack_2c = frame_.sStack_1e + (short)iVar13;
    }
    else {
      iVar13 = (int)(short)((short)(0x18 - iVar6) * 2);
      uVar5 = afs_compute_signed_half_sum(2,0x18 - iVar6);
      uVar5 = afs_compute_signed_half_sum(2,(int)(short)uVar5 + (int)frame_.sStack_1e);
      frame_.sStack_2c = (short)uVar5;
      if ((short)uVar5 < 0) {
        frame_.sStack_2c = 0;
      }
    }
    uVar5 = afs_compute_signed_half_sum(3,(frame_.sStack_1e + iVar13) * 2);
    frame_.sStack_2e = (short)uVar5;
    frame_.sStack_2e = afs_clamp_value_to_range((int)(short)uVar5,0xfffffff8,8);
  }
  else {
    frame_.sStack_2c = 0xc;
    frame_.sStack_2e = 8;
  }
  if ((0x78 < frame_.sStack_26) && (iVar15 < 7)) {
    iVar15 = (int)(short)((short)iVar15 + 2);
  }
  if (frame_.uStack_34 < 0x90) {
    if (0xc < iVar15) {
      iVar15 = 0xc;
    }
  }
  else if (0xe < iVar15) {
    iVar15 = 0xe;
  }
  if (iVar3 != 0) {
    sVar9 = (short)iVar15;
    if ((DAT_0003c6f7 & 1) == 0) {
      frame_.sStack_28 = ((DAT_0003c6f4 + 8) - sVar11) * 0xc;
      uVar5 = afs_compute_signed_half_sum(0x10,(int)frame_.sStack_28);
      frame_.sStack_28 = (short)uVar5;
      frame_.sStack_28 = afs_clamp_value_to_range((int)(short)uVar5,0xfffffff8,8);
      uVar5 = afs_compute_signed_half_sum(2,frame_.sStack_26 + -0x6c);
      sVar10 = (short)uVar5;
      if ((short)uVar5 < 0) {
        sVar10 = 0;
      }
      frame_.sStack_2a = DAT_0003c6f4 - frame_.uStack_34;
      uVar5 = afs_compute_signed_half_sum(2,(int)frame_.sStack_2a);
      frame_.sStack_2a = (short)uVar5 + sVar10;
      if (frame_.sStack_28 < 0) {
        if ((DAT_0003c6f4 < frame_.uStack_32) && (frame_.uStack_38 == 0)) {
          uVar5 = afs_compute_signed_half_sum(2,(int)-sVar9);
          iVar15 = (int)(short)uVar5;
        }
        else if ((DAT_0003c6f4 < frame_.uStack_34) && (frame_.uStack_38 == 0)) {
          uVar5 = afs_compute_signed_half_sum(8,(int)(short)((frame_.sStack_28 + 4) * sVar9));
          iVar15 = (int)(short)uVar5;
        }
        else if ((frame_.uStack_30 == 0xff) || (frame_.uStack_30 < 0x11)) {
          uVar5 = afs_compute_signed_half_sum(8,(int)(short)((frame_.sStack_28 + 8) * sVar9));
          iVar15 = (int)(short)uVar5;
          if (frame_.sStack_2a < 0) {
            frame_.sStack_2a = 0;
          }
        }
        else {
          uVar5 = afs_compute_signed_half_sum(0x10,(int)(short)(frame_.sStack_28 * sVar9));
          iVar15 = (int)(short)uVar5;
          uVar5 = afs_compute_signed_half_sum(4,(int)frame_.sStack_2a);
          frame_.sStack_2a = (short)uVar5;
        }
        if ((0x70 < frame_.sStack_26) && (iVar15 < 0)) {
          uVar5 = afs_compute_signed_half_sum(4,(int)(short)(0x90 - frame_.sStack_26));
          sVar9 = afs_clamp_value_to_range((int)(short)uVar5,4,8);
          uVar5 = afs_compute_signed_half_sum(8,(int)(short)((short)iVar15 * sVar9));
          iVar15 = (int)(short)uVar5;
        }
      }
      else if (frame_.sStack_2e < 0) {
        iVar15 = afs_clamp_and_compute_half_sum(iVar3,iVar15,(int)frame_.sStack_2e);
        frame_.sStack_2a = frame_.sStack_2c + 4;
      }
    }
    else {
      frame_.sStack_2a = frame_.sStack_2c;
      if (frame_.sStack_2e < 0) {
        iVar15 = afs_clamp_and_compute_half_sum(iVar3,iVar15,(int)frame_.sStack_2e);
      }
      else if (((frame_.uStack_30 == 0xff) || (frame_.uStack_30 < 0xd)) || (frame_.uStack_32 < 0x69)) {
        uVar5 = afs_compute_signed_half_sum(8,(int)(short)(sVar9 * frame_.sStack_2e));
        iVar15 = (int)(short)uVar5;
      }
      else {
        uVar5 = afs_compute_signed_half_sum(3,(int)(short)(0x18 - frame_.uStack_30));
        sVar10 = afs_clamp_value_to_range((int)(short)uVar5,0,4);
        uVar5 = afs_compute_signed_half_sum(0x40,(int)(short)(frame_.sStack_2e * sVar9 * sVar10));
        iVar15 = (int)(short)uVar5;
      }
    }
  }
  iVar6 = afs_clamp_value_to_range((int)frame_.sStack_2a,0xfffffff8,8);
  uVar5 = afs_compute_signed_half_sum(8,(int)(short)((short)iVar14 * (short)iVar6));
  iVar14 = (int)(short)uVar5;
  if (iVar6 < 0) {
    uVar7 = afs_compute_signed_half_sum(4,(int)(short)(0x94 - sVar11));
    sVar11 = afs_clamp_value_to_range((int)(short)uVar7,0,8);
    uVar5 = afs_compute_signed_half_sum(8,(int)(short)((short)uVar5 * (8 - sVar11)));
    iVar14 = (int)(short)uVar5;
  }
  else if (frame_.sStack_26 < 0x78) {
    sVar11 = afs_clamp_value_to_range((int)(short)(0x80 - sVar11),0,0x10);
    uVar5 = afs_compute_signed_half_sum(0x10,(int)(short)(sVar11 << 3));
    iVar6 = (int)(short)(0xe - (short)uVar5);
    if (iVar6 < iVar14) {
      iVar14 = iVar6;
    }
  }
  uVar12 = afs_clamp_value_to_range(iVar14,0xfffffff8,0xe);
  uVar8 = frame_.uStack_34;
  *puVar16 = (int)param_1;
  afs_store_four_bytes_to_dat_block((signed char)iVar3,(signed char)uVar8,uVar12,(signed char)iVar15,(short)*puVar16);
  return frame_.uStack_38;
}


/* @k10d FUN_000d93d8 @ 0x000d93d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline, noipa)) afs_clamp_and_compute_half_sum(short param_1,short param_2,short param_3)

{
  undefined4 uVar1;
  short sVar2;
  
  uVar1 = afs_compute_signed_half_sum(2,(int)(short)(0xa0 - param_1));
  sVar2 = afs_clamp_value_to_range((int)(short)uVar1,0xfffffff8,0);
  uVar1 = afs_compute_signed_half_sum(0x10,(int)(short)((param_3 + 8 + sVar2) * param_2));
  return (int)(short)uVar1;
}


/* @k10d compute_16_byte_deltas @ 0x000d9420
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Iterates over 16 entries, computes a signed difference between two scaled ae_values, and
 *   stores a result byte per entry.
 * summary:
 *   The function loops 16 times (iVar6 < 0x10). For each iteration, it reads a byte from
 *   one of two arrays (selected by param_1 == 2), calls clamp_value_to_range_000d9ac0 with
 *   constants 0x10 and 0xd0, and ae_scale_table_value_by_shift to get a value. It compares this against a
 *   similar value derived from a third array (offset 0x3c550). If the second value is
 *   smaller, it either increments a counter (if a global difference is small and the delta
 *   is < 2) or calls ae_compute_bit_index_and_offset to compute a scaled difference. The
 *   result byte is stored in an output array (offset 0x3c6c0 or 0x3c6d0). The function
 *   returns the count of entries where the condition failed or the small-delta case
 *   occurred.
 * @end */
int __attribute__((noinline, noipa)) afs_compute_16_byte_deltas(short param_1)

{
  undefined1 uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  signed char cVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  
  iVar8 = 0;
  sVar2 = IO16(0x3c562) - (ushort)IO8(0x3c568);
  iVar6 = 0;
  do {
    if (param_1 == 2) {
      uVar1 = *(undefined1 *)(iVar6 + 0x3c6b0);
    }
    else {
      uVar1 = *(undefined1 *)(iVar6 + 0x3c6a0);
    }
    uVar3 = afs_clamp_value_to_range(uVar1,0x10,0xd0);
    uVar7 = (uVar3 & 0xffff) - 0x10 & 0xffff;
    uVar3 = ae_scale_table_value_by_shift(uVar7);
    uVar4 = afs_clamp_value_to_range(*(undefined1 *)(iVar6 + 0x3c550),0x10,0xd0);
    uVar9 = (uVar4 & 0xffff) - 0x10 & 0xffff;
    uVar4 = ae_scale_table_value_by_shift(uVar9);
    if (uVar4 < uVar3) {
      if ((sVar2 < 0x68) && (uVar7 - uVar9 < 2)) {
        cVar5 = -1;
        iVar8 = (int)(short)((short)iVar8 + 1);
      }
      else {
        cVar5 = ae_compute_bit_index_and_offset((uVar3 - uVar4) * 8);
        cVar5 = cVar5 + '\x10';
      }
    }
    else {
      cVar5 = -1;
      iVar8 = (int)(short)((short)iVar8 + 1);
    }
    if (param_1 == 2) {
      *(signed char *)(iVar6 + 0x3c6d0) = cVar5;
    }
    else {
      *(signed char *)(iVar6 + 0x3c6c0) = cVar5;
    }
    iVar6 = (int)(short)((short)iVar6 + 1);
  } while (iVar6 < 0x10);
  return iVar8;
}


/* @k10d update_status_flags_and_value @ 0x000d94f4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates status flags and computes a derived value based on a reading from
 *   ae_update_mode_indexed_state.
 * summary:
 *   The function clears DAT_0003c6f4 and sets bit 7 of DAT_0003c589 based on bit 3 of
 *   DAT_0003c127. It calls ae_update_mode_indexed_state to obtain a value and checks if it is
 *   within the range 0-0x2f. If the value is out of range or specific status bits in
 *   DAT_0003c4de, DAT_0003c192, or DAT_0003ce06 are set, it sets bit 0 of DAT_0003c6f7.
 *   Otherwise, it clears bit 0 of DAT_0003c6f7 and calculates a remaining value by
 *   subtracting the reading from 0xac or 0xa4 (depending on DAT_0003c493), clamping the
 *   result to non-negative and storing it in DAT_0003c6f4.
 * @end */
void __attribute__((noinline, noipa)) afs_update_status_flags_and_value(void)

{
  undefined4 uVar1;
  short sVar2;
  short extraout_r4;
  
  IO8(0x3c6f4) = 0;
  if ((BITS8(0x3c127).b3 == 0)) {
    BITS8(0x3c589).b7 = 0;
  }
  else {
    BITS8(0x3c589).b7 = 1;
  }
  uVar1 = ae_update_mode_indexed_state();
  extraout_r4 = (short)uVar1;
  if (((((IO8(0x3c589) & 0x80) == 0) || (extraout_r4 < 0)) || (0x2f < extraout_r4)) ||
     ((((IO8(0x3c4de) & 8) != 0 || ((IO8(0x3c4de) & 0x10) != 0)) ||
      (((BITS8(0x3c192).b5 != 0) || ((BITS8(0x3ce06).b5 == 0))))))) {
    IO8(0x3c6f7) = IO8(0x3c6f7) | 1;
  }
  else {
    IO8(0x3c6f7) = IO8(0x3c6f7) & 0xfe;
    if (IO8(0x3c493) == '\x15') {
      sVar2 = 0xac - extraout_r4;
    }
    else {
      sVar2 = 0xa4 - extraout_r4;
    }
    if (sVar2 < 0) {
      sVar2 = 0;
    }
    IO8(0x3c6f4) = (undefined1)sVar2;
  }
  return;
}


/* @k10d accumulate_range_masked_values @ 0x000d957e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Iterates 16 slots, sums ae_values within a range, and builds a bitmask of processed slots.
 * summary:
 *   Loops 16 times, checking bits in param_5. For each active bit, it reads a short from
 *   param_2. If the value is 0xff and param_6 is 1, it writes param_1-0xc to that slot. It
 *   sums ae_values that fall within the range [param_1-param_3, param_1+param_4] and counts
 *   them. It sets bits in _DAT_0003c6e4 for processed slots and increments DAT_0003c6f3 for
 *   non-0xff ae_values outside the range. Finally, it calls divide_two_integers with the sum
 *   and count, and if param_6 is 0, calls compute_signed_half_sum with accumulated byte
 *   sums.
 * @end */
uint16_t
__attribute__((noinline, noipa)) afs_accumulate_range_masked_values(short param_1,int param_2,short param_3,short param_4,ushort param_5,short param_6)

{
  uint uVar1;
  undefined2 uVar3;
  undefined4 uVar2;
  int iVar4;
  short sVar5;
  short sVar6;
  int unaff_r10;
  uint unaff_r11;
  
  if (param_6 == 0) {
    unaff_r11 = 0;
    unaff_r10 = 0;
    IO8(0x3c6f5) = 0;
  }
  IO8(0x3c6f3) = '\0';
  sVar6 = 0;
  IO16(0x3c6e4) = param_5;
  sVar5 = 0;
  uVar1 = 0;
  do {
    if (((int)(uint)param_5 >> (uVar1 & 0x1f) & 1U) != 1) {
      iVar4 = uVar1 * 2;
      if ((*(short *)(iVar4 + param_2) == 0xff) &&
         (IO16(0x3c6e4) = (ushort)(1 << ((byte)uVar1 & 0xf)) | IO16(0x3c6e4), param_6 == 1)) {
        *(short *)(iVar4 + param_2) = param_1 + -0xc;
      }
      if (((short)(param_1 - param_3) < *(short *)(iVar4 + param_2)) &&
         (*(short *)(iVar4 + param_2) <= (short)(param_1 + param_4))) {
        sVar6 = sVar6 + *(short *)(iVar4 + param_2);
        sVar5 = sVar5 + 1;
        if (param_6 == 0) {
          unaff_r10 = unaff_r10 + (uint)*(byte *)(uVar1 + 0x3c550);
          unaff_r11 = (uint)(short)((short)unaff_r11 + 1);
        }
      }
      else {
        IO16(0x3c6e4) = (ushort)(1 << ((byte)uVar1 & 0xf)) | IO16(0x3c6e4);
        if (*(short *)(iVar4 + param_2) != 0xff) {
          IO8(0x3c6f3) = IO8(0x3c6f3) + '\x01';
        }
      }
    }
    uVar1 = (uint)(short)((short)uVar1 + 1);
  } while ((int)uVar1 < 0x10);
  uVar3 = divide_two_integers(sVar6,sVar5);
  if (param_6 == 0) {
    uVar2 = afs_compute_signed_half_sum(unaff_r11,unaff_r10);
    IO8(0x3c6f5) = (undefined1)uVar2;
  }
  return uVar3;
}


/* @k10d select_top_three_values @ 0x000d9696
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Filters and sorts an array of 16 unsigned short ae_values, returning the sum of the top
 *   three.
 * summary:
 *   The function initializes two local arrays from static data, then processes 16 ae_values
 *   from param_2. It zeroes out ae_values that are 0xff, set in the param_3 bitmask, or exceed
 *   param_1 - 0x38. If fewer than 13 ae_values are zeroed, it extracts the three largest
 *   remaining ae_values and passes their sum to divide_two_integers. If 13 or more ae_values are
 *   zeroed, it returns 0xff.
 * @end */
uint16_t __attribute__((noinline, noipa)) afs_select_top_three_values(int param_1,int param_2,int param_3)

{
  bool bVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  ushort local_4c [15];
  ushort local_2c [14];
  
  iVar3 = 0x20;
  do {
    iVar7 = iVar3 + -1;
    bVar1 = 0 < iVar3;
    *(undefined1 *)((int)local_4c + iVar3 + -1) = ((undefined1 *)0xfc06f)[iVar3];
    iVar3 = iVar7;
  } while (bVar1 && iVar7 != 0);
  iVar3 = 0x1c;
  do {
    iVar7 = iVar3 + -1;
    bVar1 = 0 < iVar3;
    *(undefined1 *)((int)local_2c + iVar3 + -1) = ((undefined1 *)0xfc08f)[iVar3];
    iVar3 = iVar7;
  } while (bVar1 && iVar7 != 0);
  sVar6 = 0;
  iVar3 = 0;
  do {
    if (*(short *)(iVar3 * 2 + param_2) == 0xff) {
      local_4c[iVar3] = 0;
      sVar6 = sVar6 + 1;
    }
    else {
      local_4c[iVar3] = *(ushort *)(iVar3 * 2 + param_2);
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  uVar4 = 0;
  do {
    if ((param_3 >> (uVar4 & 0x1f) & 1U) == 1) {
      local_4c[uVar4] = 0;
      sVar6 = sVar6 + 1;
    }
    uVar4 = (uint)(short)((short)uVar4 + 1);
  } while ((int)uVar4 < 0x10);
  iVar3 = 0;
  do {
    if ((local_4c[iVar3] != 0) && ((uint)local_4c[iVar3] < param_1 - 0x38U)) {
      local_4c[iVar3] = 0;
      sVar6 = sVar6 + 1;
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  if (sVar6 < 0xd) {
    iVar3 = 0;
    do {
      local_2c[iVar3] = local_4c[0];
      iVar7 = 0;
      iVar5 = 1;
      do {
        if (local_2c[iVar3] < local_4c[iVar5]) {
          local_2c[iVar3] = local_4c[iVar5];
          iVar7 = iVar5;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < 0x10);
      local_4c[iVar7] = 0;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 0xe);
    uVar4 = 0;
    iVar3 = 0;
    do {
      uVar4 = uVar4 + (param_1 - (uint)local_2c[iVar3 + 1] & 0xffff) & 0xffff;
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < 3);
    uVar2 = divide_two_integers(uVar4,3);
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}


/* @k10d compute_weighted_average_000d9810 @ 0x000d9810
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates the average of 16 selected 16-bit ae_values based on a bitmask and a threshold
 *   comparison.
 * summary:
 *   The function initializes a 16-bit mask from a global constant and combines it with bits
 *   from param_3. It iterates through 16 16-bit ae_values pointed to by param_2, summing those
 *   that are not 0xff and satisfy a threshold condition (<= or < param_1) controlled by
 *   param_4. If any ae_values are selected, it calls divide_two_integers to compute the
 *   average (likely sum/count) and returns the result.
 * @end */
short __attribute__((noinline, noipa)) afs_compute_weighted_average(int param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  ushort local_34 [16];
  
  iVar4 = 0x20;
  do {
    iVar6 = iVar4 + -1;
    bVar1 = 0 < iVar4;
    *(undefined1 *)((int)local_34 + iVar4 + -1) = ((undefined1 *)0xfc0ab)[iVar4];
    iVar4 = iVar6;
  } while (bVar1 && iVar6 != 0);
  uVar3 = 0;
  do {
    local_34[uVar3] = (ushort)(param_3 >> (uVar3 & 0x1f)) & 1;
    uVar3 = (uint)(short)((short)uVar3 + 1);
  } while ((int)uVar3 < 0x10);
  sVar2 = 0;
  sVar5 = 0;
  if (param_4 == 0) {
    iVar4 = 0;
    do {
      iVar6 = iVar4 * 2;
      if (((local_34[iVar4] != 1) && (*(short *)(iVar6 + param_2) != 0xff)) &&
         (param_1 <= (int)(uint)*(ushort *)(iVar6 + param_2))) {
        sVar2 = sVar2 + *(short *)(iVar6 + param_2);
        sVar5 = sVar5 + 1;
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 0x10);
  }
  else {
    iVar4 = 0;
    do {
      iVar6 = iVar4 * 2;
      if (((local_34[iVar4] != 1) && (*(short *)(iVar6 + param_2) != 0xff)) &&
         ((int)(uint)*(ushort *)(iVar6 + param_2) < param_1)) {
        sVar2 = sVar2 + *(short *)(iVar6 + param_2);
        sVar5 = sVar5 + 1;
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < 0x10);
  }
  if (sVar5 != 0) {
    sVar2 = divide_two_integers(sVar2,sVar5);
  }
  return sVar2;
}


/* @k10d count_valid_entries_in_array @ 0x000d98ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Iterates over a 16-element short array, counting entries within a range and setting a
 *   bitmask for out-of-range ae_values.
 * summary:
 *   The function checks a global flag (DAT_0003c6f7) and, if clear, processes 16 short
 *   ae_values from param_1. It counts how many ae_values fall between (DAT_0003c6f4 - 0x30) and
 *   param_2 (adjusted by param_3). Values outside this range set bits in the return value.
 *   If fewer than 3 ae_values are valid, it sets the global flag and returns 0. No callees are
 *   invoked.
 * @end */
uint __attribute__((noinline, noipa)) afs_count_valid_entries_in_array(int param_1,short param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  
  uVar1 = 0;
  if ((BITS8(0x3c6f7).b0 == 0)) {
    if (param_3 == 1) {
      param_2 = (ushort)IO8(0x3c6f4) + param_2;
    }
    else {
      param_2 = IO8(0x3c6f4) + 0x18;
    }
    sVar4 = 0;
    iVar2 = 0;
    do {
      iVar3 = iVar2 * 2;
      if (*(short *)(iVar3 + param_1) != 0xff) {
        if (((short)(IO8(0x3c6f4) - 0x30) < *(short *)(iVar3 + param_1)) &&
           (*(short *)(iVar3 + param_1) <= param_2)) {
          sVar4 = sVar4 + 1;
        }
        else {
          uVar1 = uVar1 | 1 << ((byte)iVar2 & 0xf) & 0xffffU;
        }
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 0x10);
    if (sVar4 < 3) {
      BITS8(0x3c6f7).b0 = 1;
      uVar1 = 0;
    }
  }
  return uVar1;
}


/* @k10d find_max_active_bit_value @ 0x000d9976
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Scans 16 bits of param_2 against two 16-byte lookup tables and returns the highest
 *   table value where the bit is clear.
 * summary:
 *   The function copies two 32-byte constant blocks from DAT_000fc0cb and DAT_000fc0eb into
 *   local buffers. It then iterates over 16 bit positions, selecting a byte from either
 *   0x3c6d0 or 0x3c6c0 based on param_1, and checking if the corresponding bit in param_2
 *   is 0. It tracks the maximum value found among these clear-bit positions and stores the
 *   index of that maximum in DAT_0003c6f6. The function returns the maximum value found, or
 *   0 if no valid bits were found.
 * @end */
ushort __attribute__((noinline, noipa)) afs_find_max_active_bit_value(int param_1,int param_2)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  ushort local_44 [15];
  ushort local_24 [16];
  
  iVar6 = 0x20;
  do {
    iVar5 = iVar6 + -1;
    bVar2 = 0 < iVar6;
    *(undefined1 *)((int)local_44 + iVar6 + -1) = ((undefined1 *)0xfc0cb)[iVar6];
    iVar6 = iVar5;
  } while (bVar2 && iVar5 != 0);
  iVar6 = 0x20;
  do {
    iVar5 = iVar6 + -1;
    bVar2 = 0 < iVar6;
    *(undefined1 *)((int)local_24 + iVar6 + -1) = ((undefined1 *)0xfc0eb)[iVar6];
    iVar6 = iVar5;
  } while (bVar2 && iVar5 != 0);
  uVar3 = 0;
  do {
    if (param_1 == 2) {
      local_24[uVar3] = (ushort)*(byte *)(uVar3 + 0x3c6d0);
    }
    else {
      local_24[uVar3] = (ushort)*(byte *)(uVar3 + 0x3c6c0);
    }
    local_44[uVar3] = (ushort)(param_2 >> (uVar3 & 0x1f)) & 1;
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  uVar4 = 0;
  if ((local_44[0] == 0) && (local_24[0] != 0xff)) {
    uVar4 = local_24[0];
  }
  uVar3 = 1;
  do {
    if (((local_44[uVar3] == 0) && (uVar1 = local_24[uVar3], uVar1 != 0xff)) && (uVar4 < uVar1)) {
      IO8(0x3c6f6) = (undefined1)uVar3;
      uVar4 = uVar1;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  return uVar4;
}


/* @k10d find_min_valid_byte @ 0x000d9a42
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies 16 bytes from a fixed table into a local buffer and returns the minimum value
 *   among entries 1-15 that are less than entry 0 and not 0xff.
 * summary:
 *   The function first initializes a 16-byte local buffer from DAT_000fc10b. It then
 *   overwrites the buffer with 16 bytes from either 0x3c6c0 or 0x3c6d0 depending on whether
 *   param_1 is 2. Finally, it scans indices 1 through 15 to find the smallest value that is
 *   not 0xff and is less than the value at index 0, updating index 0 with this minimum and
 *   returning it. No callees are invoked.
 * @end */
ushort __attribute__((noinline, noipa)) afs_find_min_valid_byte(int param_1)

{
  ushort uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  ushort local_24 [16];
  
  iVar3 = 0x20;
  do {
    iVar4 = iVar3 + -1;
    bVar2 = 0 < iVar3;
    *(undefined1 *)((int)local_24 + iVar3 + -1) = ((undefined1 *)0xfc10b)[iVar3];
    iVar3 = iVar4;
  } while (bVar2 && iVar4 != 0);
  iVar3 = 0;
  do {
    if (param_1 == 2) {
      local_24[iVar3] = (ushort)*(byte *)(iVar3 + 0x3c6d0);
    }
    else {
      local_24[iVar3] = (ushort)*(byte *)(iVar3 + 0x3c6c0);
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  iVar3 = 1;
  do {
    uVar1 = local_24[iVar3];
    if ((uVar1 != 0xff) && (uVar1 < local_24[0])) {
      local_24[0] = uVar1;
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x10);
  return local_24[0];
}


/* @k10d clamp_value_to_range_000d9ac0 @ 0x000d9ac0
 * name: model (proposed by the local model from the decompile, confidence 0.99)
 * purpose:
 *   Clamps param_1 to the inclusive range [param_2, param_3] and returns the result.
 * summary:
 *   The function first raises param_1 to param_2 if it is below the lower bound, then
 *   lowers it to param_3 if it exceeds the upper bound. It returns the clamped value in r4.
 *   No callees or side effects are present.
 * @end */
int __attribute__((noinline, noipa)) afs_clamp_value_to_range(int param_1,int param_2,int param_3)

{
  if (param_1 < param_2) {
    param_1 = param_2;
  }
  if (param_3 < param_1) {
    param_1 = param_3;
  }
  return param_1;
}

