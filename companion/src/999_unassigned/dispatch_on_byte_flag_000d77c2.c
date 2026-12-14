/* @k10d dispatch_on_byte_flag_000d77c2 @ 0x000d77c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Branches on the value of DAT_0003c3f8 (0, 1, or 2) to perform distinct state updates
 *   and call helper functions.
 * summary:
 *   The function reads the byte at DAT_0003c3f8 and executes one of three code paths. If
 *   the value is 0, it calls clear_bit_in_dat_0003c00b, modifies several global flags
 *   (clearing/setting bits in DAT_0003c00c, DAT_0000000b, DAT_00000424, DAT_00000404,
 *   DAT_00000004), and calls write_masked_field_and_call_two_routines and
 *   check_flag_and_call_helper_000e7944. If the value is 1, it calls FUN_000ed8b8. If the
 *   value is 2, it sets bit 6 of DAT_0003c00c and calls
 *   write_masked_field_and_call_two_routines. The specific roles of the globals and callees
 *   are not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_on_byte_flag_000d77c2(void)

{
  byte bVar1;
  
  if (IO8(0x3c3f8) == '\0') {
    clear_bit_in_dat_0003c00b();
    IO8(0x3c00c) = IO8(0x3c00c) & 0xbf;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfd;
    bVar1 = IO8(0xb);
    IO8(0xb) = bVar1 & 0xfe;
    IO16(0x13e) = 0;
    bVar1 = IO8(0x424);
    IO8(0x424) = bVar1 & 0xf7;
    bVar1 = IO8(0x404);
    IO8(0x404) = bVar1 | 8;
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0xf7;
    check_flag_and_call_helper_000e7944();
  }
  else if (IO8(0x3c3f8) == '\x01') {
    FUN_000ed8b8();
  }
  else if (IO8(0x3c3f8) == '\x02') {
    IO8(0x3c00c) = IO8(0x3c00c) | 0x40;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
  }
  return;
}
