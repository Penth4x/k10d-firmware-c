/* @k10d configure_parameter_blocks @ 0x000cfb04
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets up a series of parameter blocks by calling helper functions with calculated
 *   offsets and constants.
 * summary:
 *   The function clears bits in DAT_000000d1 and DAT_000000f6, then branches based on the
 *   return value of poll_flag_and_return_bits and the 0x80 bit of DAT_0003ce09. It
 *   repeatedly calls dispatch_mode_transition_000cfe18 or build_structured_message_buffer
 *   with varying parameters to initialize structures, using values from globals like
 *   DAT_0003f274. Finally, it restores the cleared bits and returns a stack value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t configure_parameter_blocks(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined1 auStack_20[4];
    undefined4 uStack_1c;
  } frame_;
  piVar5 = (int *)frame_.auStack_20;
  frame_.uStack_1c = 0xe;
  check_two_flag_conditions_000cc6f0();
  if (IO16(0x3ce7c) != 0) {
    do {
    } while (IO16(0x3ce7c) < 0xb);
    if (0x27 < IO16(0x3ce7c)) {
      do {
        if (IO16(0x3ce7c) == 0) break;
      } while (IO16(0x3ce7c) < 0x65);
    }
  }
  __set_il(0x14);
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 & 0xfe;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 & 0x7f;
  iVar2 = poll_flag_and_return_bits();
  if (iVar2 == 0) {
    if ((IO8(0x3ce09) & 0x80) == 0) {
      IO32(0x3cfcc) = 0x3ec02;
      iVar2 = (0x26 - (uint)IO8(0x3f274)) * 2;
      *piVar5 = iVar2 + 0x3d0e8;
      dispatch_mode_transition_000cfe18(2,0x1c9,0,iVar2 + 0x3d000,*piVar5);
      IO32(0x3cfcc) = 0x3ecea;
      iVar2 = (0x26 - (uint)IO8(0x3f276)) * 2;
      *piVar5 = iVar2 + 0x3d2b8;
      dispatch_mode_transition_000cfe18(0,0x1d1,0,iVar2 + 0x3d1d0,*piVar5);
      IO32(0x3cfcc) = 0x3edd2;
      iVar2 = (0x26 - (uint)IO8(0x3f274)) * 2;
      *piVar5 = iVar2 + 0x3d488;
      dispatch_mode_transition_000cfe18(1,0x1d9,0,iVar2 + 0x3d3a0,*piVar5);
      *piVar5 = 0x3dbe0;
      dispatch_mode_transition_000cfe18(3,0x790,0x660,0x3db30,*piVar5);
      IO32(0x3cfcc) = 0x3eeba;
      iVar2 = (0x2c - (uint)IO8(0x3f279)) * 2;
      *piVar5 = iVar2 + 0x3d620;
      dispatch_mode_transition_000cfe18(4,0x660,0x550,iVar2 + 0x3d570,*piVar5);
      IO32(0x3cfcc) = 0x3ef6a;
      iVar2 = (0x2c - (uint)IO8(0x3f27b)) * 2;
      *piVar5 = iVar2 + 0x3d780;
      dispatch_mode_transition_000cfe18(5,0x550,0x440,iVar2 + 0x3d6d0,*piVar5);
      IO32(0x3cfcc) = 0x3f01a;
      iVar2 = (0x2c - (uint)IO8(0x3f279)) * 2;
      *piVar5 = iVar2 + 0x3d8e0;
      dispatch_mode_transition_000cfe18(6,0x440,0x330,iVar2 + 0x3d830,*piVar5);
      *piVar5 = 0x3dd40;
      dispatch_mode_transition_000cfe18(7,0x330,0x220,0x3dc90,*piVar5);
      IO32(0x3cfcc) = 0x3f0ca;
      *piVar5 = 0x3d9f8;
      dispatch_mode_transition_000cfe18(8,0x220,0x110,0x3d990,*piVar5);
      IO32(0x3cfcc) = 0x3f132;
      *piVar5 = 0x3dac8;
      dispatch_mode_transition_000cfe18(9,0x110,0,0x3da60,*piVar5);
    }
    else {
      iVar2 = 4;
      iVar4 = 2;
      do {
        compute_indexed_status_word(iVar2);
        compute_indexed_status_word(iVar2 + 1);
        compute_indexed_status_word(iVar2 + 2);
        iVar2 = iVar2 + 3;
        iVar4 = iVar4 + -1;
      } while (0 < iVar4);
      IO8(0x77) = 0;
      IO16(0x74) = (ushort)IO8(0x3f492);
      IO8(0x73) = 0xb2;
      IO8(0x72) = 0x13;
      IO8(0x70) = 0;
      IO8(0x77) = 2;
      uVar3 = build_structured_message_buffer(2,0x1cb,(uint16_t *)0x3d000);
      uVar3 = build_structured_message_buffer(0,0x1d3,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(1,0x1db,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(3,0x129,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(4,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(5,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(6,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(7,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(8,0x110,(uint16_t *)uVar3);
      build_structured_message_buffer(9,0x119,(uint16_t *)uVar3);
    }
    frame_.uStack_1c = 0xc;
  }
  __set_il(0x15);
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 | 1;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 | 0x80;
  return frame_.uStack_1c;
}
