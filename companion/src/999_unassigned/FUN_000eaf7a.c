/* @k10d FUN_000eaf7a @ 0x000eaf7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000eaf7a(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  uint uVar4;
  
  copy_global_and_call_helper();
  write_nibble_to_ram_region(0x13);
  if ((IO8(0x3c003) & 0x80) != 0) {
    IO8(0x3c1eb) = IO8(0x3c1eb) | 4;
    wait_for_status_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfb;
  }
  IO8(0x3c588) = IO8(0x3c588) & 0xfb | 2;
  IO8(0x3c1e7) = IO8(0x3c1e7) & 0xef;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 1;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 2;
  FUN_000ea136();
  /* stock: a 32-bit counter at 0x3f3ec (big-endian: high half 0x3f3ec, low half 0x3f3ee), incremented as a
     word; each half is then stored and passed on separately. Ghidra split the add into mismatched halves. */
  IO16(0x3c276) = IO16(0x3f3ec);
  IO32(0x3f3ec) = IO32(0x3f3ec) + 1;
  IO16(0x3c21a) = 0x3f6;
  IO16(0x3c21c) = IO16(0x3f3ec);
  compare_and_adjust_value_000ea04e(0x3f6,IO16(0x3f3ec));
  if (IO16(0x3f3ec) != IO16(0x3c276)) {
    FUN_000d5642(10);
  }
  IO16(0x3c21a) = 0x3f7;
  IO16(0x3c21c) = IO16(0x3f3ee);
  compare_and_adjust_value_000ea04e(0x3f7,IO16(0x3f3ee));
  if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    if ((((IO8(0x3c440) != '\b') && (IO8(0x3c440) != '\x11')) && ((IO8(0x3c4d1) & 8) == 0)) &&
       (((IO8(0x3c4d0) & 0x40) == 0 && ((IO8(0x3c1ec) & 1) == 0)))) {
      call_four_initialization_routines_000e25b8();
    }
    IO8(0xdb) = 0x13;
    uVar2 = IO16(0xd8);
    IO32(0x3c264) = (uint)uVar2 << 2;
    set_two_byte_state_pair_000ecd6c();
    set_three_byte_flags_000ecde4();
    initialize_state_block(IO32(0x3c264));
  }
  else {
    call_four_initialization_routines_000e25aa();
  }
  FUN_000ea14a();
  if (((IO8(0x3c036) & 1) == 0) && ((IO8(0x3c493) == '\t' || (IO8(0x3c493) == '\x15')))) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0xbf;
  }
  if ((IO8(0x3c066) & 0x40) == 0) {
    FUN_000d9e2c();
    if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
       (((IO8(0x3c193) & 1) != 0 || ((IO8(0x3c004) & 2) != 0)))) {
      IO8(0xd7) = 0x13;
      uVar2 = IO16(0xd4);
      IO32(0x3c268) = (uint)uVar2 << 2;
      set_two_byte_state_pair_000ecd6c();
      initialize_state_block(IO32(0x3c268));
    }
    IO8(0x3c1eb) = IO8(0x3c1eb) | 2;
    process_camera_state_flags_000c4a56();
    process_camera_state_flags_000da058();
  }
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 & 0xfe;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x40;
  if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    IO8(0x3c1ea) = IO8(0x3c1ea) | 8;
    IO8(0xd7) = 0x13;
    uVar2 = IO16(0xd4);
    IO32(0x3c268) = (uint)uVar2 << 2;
    initialize_state_block((int)IO32(0x3c268));   /* stock: ld @r8,r4 -- the value just stored at 0x3c268 */
    set_two_byte_state_pair_000ecd6c();
  }
  return;
}
