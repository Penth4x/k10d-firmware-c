/* @k10d dispatch_pending_event_flags_000d6e60 @ 0x000d6e60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks two 8-bit flag words and calls a handler for each set bit, clearing the bit
 *   before dispatch.
 * summary:
 *   The function iterates over bits 0-7 of DAT_0003c337 and bits 0-1 of DAT_0003c336. For
 *   each set bit, it clears the bit in the flag word and invokes a corresponding handler
 *   function (e.g., FUN_000d6266 for bit 0). The bit 1 handler in DAT_0003c336 includes
 *   additional logic involving verify_buffer_checksum and polling loops on DAT_00000001. No
 *   verified callee names are available to identify the specific subsystem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_pending_event_flags_000d6e60(void)

{
  byte bVar1;
  int iVar2;
  
  if ((IO8(0x3c337) & 1) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfe;
    FUN_000d6266();
  }
  if ((IO8(0x3c337) & 2) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfd;
    FUN_000d6270();
  }
  if ((IO8(0x3c337) & 4) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xfb;
    FUN_000d627a();
  }
  if ((IO8(0x3c337) & 8) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xf7;
    wait_for_status_bit_clear_000e94a2();
    FUN_000d6284();
  }
  if ((IO8(0x3c337) & 0x10) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xef;
    dispatch_event_by_code_000ede2c(IO8(0x3c340));
    call_d5afc_with_0xa4();
  }
  if ((IO8(0x3c337) & 0x20) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xdf;
    call_d5afc_with_0xa5();
  }
  if ((IO8(0x3c337) & 0x40) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0xbf;
    FUN_000d62a2();
  }
  if ((IO8(0x3c337) & 0x80) != 0) {
    IO8(0x3c337) = IO8(0x3c337) & 0x7f;
    IO8(0x3c13c) = IO8(0x3c083);
    FUN_000e03e8();
    FUN_000d62ac();
  }
  if ((IO8(0x3c336) & 1) != 0) {
    IO8(0x3c336) = IO8(0x3c336) & 0xfe;
    dispatch_mode_state_machine();
    if ((IO8(0x3c336) & 1) != 0) {
      IO8(0x3c336) = IO8(0x3c336) & 0xfe;
      FUN_000d62b6();
    }
  }
  if ((((IO8(0x3c336) & 2) != 0) && (IO8(0x3c336) = IO8(0x3c336) & 0xfd, (IO8(0x3c126) & 0x20) != 0)
      ) && ((IO8(0x3c143) & 0x40) != 0)) {
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    call_d5afc_with_0xa9();
    iVar2 = poll_and_store_byte_stream();
    if (iVar2 == 0) {
      iVar2 = verify_buffer_checksum(0x3d000);
      if (iVar2 == 1) {
        wait_and_copy_byte_to_dat(1);
      }
      else {
        wait_and_copy_byte_to_dat(0);
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x1);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x1);
          if ((bVar1 & 7) >> 2 == 0) {
            IO8(0x3c030) = IO8(0x3c030) & 0xfb;
          }
          else {
            IO8(0x3c030) = IO8(0x3c030) | 4;
          }
          FUN_000d5fbe();
          break;
        }
        bVar1 = IO8(0x5);
      }
      do {
        bVar1 = IO8(0x1);
      } while ((bVar1 & 4) == 0);
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        IO8(0x3c030) = IO8(0x3c030) & 0xfb;
      }
      else {
        IO8(0x3c030) = IO8(0x3c030) | 4;
      }
      FUN_000d5fbe();
      initialize_buffer_pair();
      IO8(0x3f3f2) = IO8(0x3f3f2) & 0xfd;
      copy_two_byte_value();
    }
  }
  return;
}
