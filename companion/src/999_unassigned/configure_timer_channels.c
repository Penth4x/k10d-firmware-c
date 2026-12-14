/* @k10d configure_timer_channels @ 0x000e59e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Configures multiple timer channels by writing control values and copying state
 *   registers.
 * summary:
 *   The function checks a flag in DAT_0003c395 and, if clear, calls
 *   write_masked_field_and_call_two_routines and write_byte_to_ram_and_call_two_routines
 *   with various parameters to configure timer-like hardware. It copies several
 *   DAT_0003c0xx values to other locations and calls FUN_000e2fc2 with indices 0, 1, and 2.
 *   The specific hardware subsystem is not identified in the brief, so the name reflects
 *   the mechanical pattern of configuring multiple channels.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void configure_timer_channels(void)

{
  if ((IO8(0x3c395) & 8) == 0) {
    write_masked_field_and_call_two_routines(6,0xf);
    write_byte_to_ram_and_call_two_routines(8,0xdf);
    write_masked_field_and_call_two_routines(0x16,0x50);
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xef | 0x60);
    call_d5678_with_0x14();
    IO8(0x3c03b) = IO8(0x3c000);
    IO8(0x3c03c) = IO8(0x3c001);
    IO8(0x3c03d) = IO8(0x3c003);
    IO8(0x3c039) = IO8(0x3c035);
    IO8(0x3c03a) = IO8(0x3c036);
    FUN_000e2fc2(0);
    FUN_000e2fc2(1);
    IO8(0x3c035) = IO8(0x3c001);
    write_nibble_to_ram_region(0x13);
    FUN_000e2fc2(2);
    if ((IO8(0x3c002) & 0x20) == 0) {
      IO8(0x3c129) = IO8(0x3c129) & 0xfe;
    }
    else {
      IO8(0x3c129) = IO8(0x3c129) | 1;
    }
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xdf | 0x50);
    call_d5678_with_0x14();
    FUN_000e2fc2(1);
    IO8(0x3c036) = IO8(0x3c001);
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0xbf | 0x30);
    call_d5678_with_0x14();
    FUN_000e2fc2(1);
    if ((((IO8(0x3c001) & 7) >> 2 ^ 0xffffffff) & 1) == 0) {
      IO8(0x3c037) = IO8(0x3c001) & 0xfb;
    }
    else {
      IO8(0x3c037) = IO8(0x3c001) | 4;
    }
    write_masked_field_and_call_two_routines(0x15,IO8(0x3c006) & 0x9f | 0x10);
    write_masked_field_and_call_two_routines(6,0);
    write_masked_field_and_call_two_routines(0x16,0x50);
    write_byte_to_ram_and_call_two_routines(8,0xff);
    if ((IO8(0x3c000) & 4) != 0) {
      IO8(0x3c05d) = IO8(0x3c05d) & 0xdf;
    }
  }
  return;
}
