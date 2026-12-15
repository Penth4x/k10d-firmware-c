/* @k10d map_key_state_to_flag @ 0x000f3a42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Translates a raw key input code into a normalized state value based on the current
 *   mode.
 * summary:
 *   The function reads a mode indicator from DAT_0003c440 and a raw input code from
 *   DAT_0003c46e. It applies a series of conditional branches to determine a normalized
 *   value, which is stored in DAT_0003c46d. Finally, it updates a flag byte at
 *   DAT_0003c4d6, setting bit 6 if the normalized value is 2 or 3, and clearing bit 6
 *   otherwise.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void map_key_state_to_flag(void)

{
  if (IO8(0x3c440) == 1) {
    if (((((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) ||
        ((IO8(0x3c46e) == '\n' || (IO8(0x3c46e) == '\x05')))) || (IO8(0x3c46e) == '\x06')) {
      IO8(0x3c46d) = '\x02';
    }
    else {
      IO8(0x3c46d) = '\x03';
    }
  }
  else if ((((IO8(0x3c440) == 0) || (IO8(0x3c440) == 4)) || (IO8(0x3c440) == 6)) ||
          (IO8(0x3c440) == 2)) {
    if ((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) {
      IO8(0x3c46d) = '\0';
    }
    else if ((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) {
      IO8(0x3c46d) = '\x01';
    }
    else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
      if (IO8(0x3c447) == '\x05') {
        IO8(0x3c46d) = '\0';
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else {
      IO8(0x3c46d) = IO8(0x3c46e);
    }
  }
  else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
    if (IO8(0x3c440) == 0x11) {
      if ((((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) ||
         (IO8(0x3c46e) == '\n')) {
        IO8(0x3c46d) = '\0';
      }
      else if (((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) || (IO8(0x3c46e) == '\t')) {
        IO8(0x3c46d) = '\x01';
      }
      else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
        if (IO8(0x3c447) == '\x05') {
          IO8(0x3c46d) = '\0';
        }
        else {
          IO8(0x3c46d) = IO8(0x3c46e);
        }
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else if ((BITS8(0x3c4df).b3 == 0)) {
      if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) {
        IO8(0x3c46d) = '\0';
      }
      else if (((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) || (IO8(0x3c46e) == '\t')) {
        IO8(0x3c46d) = '\x01';
      }
      else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
        if (IO8(0x3c447) == '\x05') {
          IO8(0x3c46d) = '\0';
        }
        else {
          IO8(0x3c46d) = IO8(0x3c46e);
        }
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) ||
            ((IO8(0x3c46e) == '\b' || (IO8(0x3c46e) == '\n')))) {
      IO8(0x3c46d) = '\0';
    }
    else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
      if (IO8(0x3c447) == '\x05') {
        IO8(0x3c46d) = '\0';
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else {
      IO8(0x3c46d) = '\x01';
    }
  }
  else if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\n')) {
    IO8(0x3c46d) = '\0';
  }
  else if ((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) {
    IO8(0x3c46d) = '\x01';
  }
  else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
    if (IO8(0x3c447) == '\x05') {
      IO8(0x3c46d) = '\0';
    }
    else {
      IO8(0x3c46d) = IO8(0x3c46e);
    }
  }
  else {
    IO8(0x3c46d) = IO8(0x3c46e);
  }
  IO8(0x3c4d6) = IO8(0x3c4d6) & 0xbf;
  if ((IO8(0x3c46d) == '\x02') || (IO8(0x3c46d) == '\x03')) {
    IO8(0x3c4d6) = IO8(0x3c4d6) | 0x40;
  }
  else if (((IO8(0x3c46d) == '\x05') || (IO8(0x3c46d) == '\x06')) && ((BITS8(0x3c129).b0 != 0))) {
    IO8(0x3c46d) = '\0';
  }
  return;
}
