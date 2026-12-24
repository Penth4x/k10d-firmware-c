/* @k10d initialize_camera_state @ 0x000e41d4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Resets multiple global state variables and configures hardware registers to prepare the
 *   camera for operation.
 * summary:
 *   The function performs a comprehensive initialization sequence by clearing various
 *   status flags in global memory (e.g., DAT_0003c081, DAT_00000126) and manipulating
 *   bitfields in control registers (e.g., DAT_00000408, _DAT_00000008). It calls helper
 *   functions like write_byte_to_ram_and_call_two_routines and
 *   write_masked_field_and_call_two_routines to configure specific hardware channels or
 *   modes, and includes a conditional loop that adjusts state based on flags in
 *   DAT_0003c066 and DAT_0003c030. The function concludes by setting final state values in
 *   DAT_00000401 and DAT_00000501.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_camera_state(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  
  clear_status_bits_and_dispatch();
  IO8(0x3c081) = 0;
  dispatch_on_flag_bits_000e7846();
  IO16(0x126) = 0;
  IO16(0x12e) = 0;
  IO16(0x136) = 0;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 199;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 0x38;
  BITS8(0x9).b0 = 0;
  BITS8(0xa).b4 = 0;
  BITS8(0x8).b0 = 1;
  write_byte_to_ram_and_call_two_routines(6,0x40);
  write_byte_to_ram_and_call_two_routines(8,0xff);
  write_byte_to_ram_and_call_two_routines(9,0x7f);
  BITS8(0x3c006).b7 = 0;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  FUN_000d5642(5);
  BITS8(0xa).b3 = 0;
  IO8(0x3c00b) = IO8(0x3c00b) & 0xf1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  FUN_000d5642(5);
  IO8(0x0) = 0x60;
  IO8(0x400) = 0xff;
  IO8(0x420) = 0;
  IO8(0x3c02f) = 0;
  IO8(0x3c060) = 1;
  IO8(0x3c067) = IO8(0x3c067) & 0xfe;
  if ((BITS8(0x3c021).b7 != 0)) {
    bVar1 = IO8(0xd);
    IO8(0xd) = bVar1 & 0xfe;
  }
  BITS8(0x9).b6 = 0;
  BITS8(0x9).b5 = 0;
  BITS8(0x9).b7 = 0;
  BITS8(0x0).b0 = 0;
  BITS8(0x501).b2 = 1;
  BITS8(0x401).b2 = 0;
  BITS8(0x501).b5 = 1;
  BITS8(0x401).b5 = 0;
  call_d5678_with_0x14();
  bVar1 = IO8(0x1);
  if ((bVar1 & 4) != 0) {
    clear_status_flag_bits_000e63c2();
    IO8(0x3c067) = IO8(0x3c067) & 0xef;
  }
  if ((BITS8(0x3c030).b5 == 0)) {
    BITS8(0x3c032).b5 = 0;
  }
  else {
    BITS8(0x3c032).b5 = 1;
  }
  bVar1 = IO8(0x1);
  if ((bVar1 & 0x3f) >> 5 == 0) {
    BITS8(0x3c030).b5 = 0;
  }
  else {
    BITS8(0x3c030).b5 = 1;
  }
  bVar1 = IO8(0x1);
  if (((bVar1 & 4) == 0) && ((IO8(0x3c066) & 0x10) != 0)) {
    while( true ) {
      BITS8(0x48c).b6 = 1;
      BITS8(0x3c05d).b3 = 1;
      dispatch_on_flag_bits_000e7846();
      IO8(0x481) = 0x91;
      standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
      (void)standby_rd;
      standby_rd = IO8(0x481);
      (void)standby_rd;
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      BITS8(0x48c).b6 = 0;
      bVar1 = IO8(0x401);
      IO8(0x401) = bVar1 & 0xda;
      bVar1 = IO8(0x501);
      IO8(0x501) = bVar1 | 0x25;
      write_masked_field_and_call_two_routines(6,1);
      call_d5678_with_0x14();
      if ((BITS8(0x3c030).b2 == 0)) {
        BITS8(0x3c032).b2 = 0;
      }
      else {
        BITS8(0x3c032).b2 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        BITS8(0x3c030).b2 = 0;
      }
      else {
        BITS8(0x3c030).b2 = 1;
      }
      if ((BITS8(0x3c030).b0 == 0)) {
        BITS8(0x3c032).b0 = 0;
      }
      else {
        BITS8(0x3c032).b0 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 1) == 0) {
        BITS8(0x3c030).b0 = 0;
      }
      else {
        BITS8(0x3c030).b0 = 1;
      }
      if ((BITS8(0x3c030).b5 == 0)) {
        BITS8(0x3c032).b5 = 0;
      }
      else {
        BITS8(0x3c032).b5 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x3f) >> 5 == 0) {
        BITS8(0x3c030).b5 = 0;
      }
      else {
        BITS8(0x3c030).b5 = 1;
      }
      IO8(0x3c03b) = IO8(0x3c000);
      lens_set_0_b6(0);
      IO8(0x0) = 0x60;
      IO8(0x400) = 0xff;
      IO8(0x420) = 0;
      bVar1 = IO8(0x1);
      IO8(0x1) = bVar1 & 0xda;
      bVar1 = IO8(0x401);
      IO8(0x401) = bVar1 | 0x25;
      bVar1 = IO8(0x501);
      IO8(0x501) = bVar1 & 0xda;
      write_masked_field_and_call_two_routines(6,0);
      if (((BITS8(0x3c030).b2 != 0)) || ((BITS8(0x3c030).b0 == 0))) {
        if ((BITS8(0x3c030).b2 != 0)) {
          BITS8(0x3c07f).b1 = 0;
        }
        goto LAB_000e45b4;
      }
      if ((BITS8(0x3c000).b4 == 0)) {
        IO8(0x3c081) = 5;
        goto LAB_000e45b4;
      }
      if ((BITS8(0x3c000).b5 == 0)) {
        IO8(0x3c081) = 3;
        goto LAB_000e45b4;
      }
      if ((IO8(0x3c066) & 0x20) != 0) break;
      if (((BITS8(0x3c032).b5 == 0)) || ((BITS8(0x3c030).b5 != 0))) {
        if (((BITS8(0x3c032).b5 == 0)) && ((BITS8(0x3c030).b5 != 0))) {
          IO8(0x3c075) = IO8(0x3c075) & 0xcf;
        }
      }
      else {
        IO8(0x3c075) = IO8(0x3c075) & 0xcf;
      }
      bVar1 = IO8(0x48c);
      IO8(0x48c) = bVar1 & 0x7f;
    }
    IO8(0x3c081) = 2;
  }
  else {
    BITS8(0x9).b4 = 0;
    bVar1 = IO8(0x1);
    if ((bVar1 & 0x20) == 0) {
      IO16(0x42) = 0x400;
      IO8(0x401) = 0x8b;
      IO8(0x501) = 0x24;
      call_d5678_with_0x14();
      IO8(0x40) = 0;
      IO8(0x41) = 0x24;
    }
    else {
      IO16(0x42) = 0;
      IO8(0x401) = 0x8b;
      IO8(0x501) = 0x24;
      call_d5678_with_0x14();
      IO8(0x40) = 0;
      IO8(0x41) = 0x24;
    }
    IO8(0x481) = 0x91;
    standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
    (void)standby_rd;
    standby_rd = IO8(0x481);
    (void)standby_rd;
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) {
      FUN_000d5642(5);
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x20) == 0) {
        IO8(0x3c081) = 1;
      }
      IO8(0x3c075) = IO8(0x3c075) & 0xcf;
    }
  }
LAB_000e45b4:
  IO8(0x41) = 0;
  IO8(0x1) = 0;
  IO8(0x501) = 0;
  IO8(0x401) = 0xaf;
  BITS8(0x9).b4 = 1;
  BITS8(0x9).b7 = 1;
  BITS8(0x9).b5 = 1;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x40;
  BITS8(0x3c05d).b1 = 1;
  return;
}
