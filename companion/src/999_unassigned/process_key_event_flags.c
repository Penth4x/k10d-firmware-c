/* @k10d process_key_event_flags @ 0x000c6a10
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates key state and mode flags to update event status bits and trigger a handler.
 * summary:
 *   The function reads a status byte (DAT_0003c4d2) and clears bit 0 if specific mode
 *   conditions are met. It then branches on a mode identifier (DAT_0003c440) and other
 *   flags to set various status bits (e.g., 0x40 in DAT_0003c410) and call
 *   check_and_set_flag_bit2_000e3bd0. The logic appears to manage state transitions for
 *   input events or mode changes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void process_key_event_flags(void)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  
  bVar1 = IO8(0x3c4d2) & 0xfd;
  if (((IO8(0x3c000) & 2) == 0) || ((IO8(0x3c410) & 4) == 0)) {
    bVar2 = IO8(0x3c4d2) & 1;
    IO8(0x3c4d2) = bVar1;
    if ((bVar2 == 0) && (IO8(0x3c4d2) = bVar1 | 1, (IO8(0x3c036) & 0x80) != 0)) {
      if ((IO8(0x3c035) & 0x10) == 0) {
        if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) != 6)) && (IO8(0x3c440) != 7)) {
          bVar3 = false;
          if ((IO8(0x3c440) == 3) && ((IO8(0x3c3c0) == '\x03' || (IO8(0x3c3c0) == '\x04')))) {
            bVar3 = true;
          }
          if (!bVar3) {
            bVar3 = false;
            if ((IO8(0x3c440) == 2) && ((IO8(0x3c3bf) == '\x04' || (IO8(0x3c3bf) == '\x03')))) {
              bVar3 = true;
            }
            if (((!bVar3) && (IO8(0x3c440) != 8)) && (IO8(0x3c440) != 0x11)) {
              IO8(0x3c410) = IO8(0x3c410) | 0x40;
              IO8(0x3c486) = 0xff;
              IO8(0x3c485) = IO8(0x3c3ad);
              IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
              IO8(0x3c4a6) = 0;
            }
          }
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 4)) || (IO8(0x3c440) == 5)) {
        IO8(0x3c4d2) = bVar1 | 3;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          check_and_set_flag_bit2_000e3bd0();
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 0)) &&
              ((IO8(0x3c3bd) != '\0' && (IO8(0x3c3bd) != '\x04')))) {
        IO8(0x3c4d2) = bVar1 | 3;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          check_and_set_flag_bit2_000e3bd0();
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 6)) &&
              ((IO8(0x3c3be) == '\x01' || (IO8(0x3c3be) == '\x02')))) {
        IO8(0x3c4d2) = bVar1 | 3;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          check_and_set_flag_bit2_000e3bd0();
        }
      }
      else if (((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 8)) {
        if ((((IO8(0x3c4de) & 1) == 0) && (IO8(0x3c4d2) = bVar1 | 0x11, (IO8(0x3f326) & 2) != 0)) &&
           ((IO8(0x3c023) & 1) == 0)) {
          check_and_set_flag_bit2_000e3bd0();
        }
      }
      else if (IO8(0x3c440) == 0x11) {
        if (((IO8(0x3c4de) & 1) == 0) && ((IO8(0x3c4df) & 8) == 0)) {
          if (((IO8(0x3c1eb) & 0x20) == 0) || ((IO8(0x3c038) & 2) != 0)) {
            if ((((IO8(0x3c038) & 2) != 0) && (IO8(0x3c4d2) = bVar1 | 9, (IO8(0x3f326) & 2) != 0))
               && ((IO8(0x3c023) & 1) == 0)) {
              check_and_set_flag_bit2_000e3bd0();
            }
          }
          else {
            IO8(0x3c4d2) = bVar1 | 9;
            if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
              check_and_set_flag_bit2_000e3bd0();
            }
          }
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 7)) && ((IO8(0x3c000) & 0x80) != 0)
              ) {
        IO8(0x3c4d2) = bVar1 | 0x11;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          check_and_set_flag_bit2_000e3bd0();
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 3)) && ((IO8(0x3c000) & 0x80) != 0)
              ) {
        if ((IO8(0x3c3c0) == '\x03') || (IO8(0x3c3c0) == '\x04')) {
          IO8(0x3c410) = IO8(0x3c410) | 0x40;
          IO8(0x3c486) = 0xff;
          IO8(0x3c485) = IO8(0x3c3ad);
          IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
          IO8(0x3c4a6) = 0;
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 2)) && ((IO8(0x3c000) & 0x80) != 0)
              ) {
        if ((IO8(0x3c3bf) == '\x03') || (IO8(0x3c3bf) == '\x04')) {
          IO8(0x3c410) = IO8(0x3c410) | 0x40;
          IO8(0x3c486) = 0xff;
          IO8(0x3c485) = IO8(0x3c3ad);
          IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
          IO8(0x3c4a6) = 0;
        }
      }
      else if ((((((IO8(0x3c393) & 0x10) == 0) && (8 < IO8(0x3c440))) && (IO8(0x3c440) < 0x11)) &&
               ((IO8(0x3c000) & 0x80) != 0)) &&
              ((IO8(0x3c3bf) == '\x03' || (IO8(0x3c3bf) == '\x04')))) {
        IO8(0x3c410) = IO8(0x3c410) | 0x40;
        IO8(0x3c486) = 0xff;
        IO8(0x3c485) = IO8(0x3c3ad);
        IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
        IO8(0x3c4a6) = 0;
      }
    }
  }
  else {
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xfc;
  }
  return;
}
