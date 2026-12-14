/* @k10d update_pair_with_mode_offsets @ 0x000c6190
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates two byte values in DAT_0003c496/0003c497 based on mode flags and offset
 *   calculations.
 * summary:
 *   The function reads state flags from DAT_0003c4d0, DAT_0003c4d2, and DAT_0003c4d3 to
 *   determine how to process input parameters. It calculates differences between
 *   DAT_0003c47d/0003c480 and the stored values, then applies these offsets to update
 *   DAT_0003c496 and DAT_0003c497. It calls dispatch_mode_change_event with values from
 *   DAT_0003c47d/0003c480 or param_1, and store_and_dispatch_event in one branch, and
 *   clears bit 4 of DAT_0003c4d2 upon completion.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_pair_with_mode_offsets(uint32_t param_1,byte param_2)

{
  undefined2 uVar1;
  signed char cVar2;
  signed char cVar3;
  
  uVar1 = IO16(0x3c562);
  cVar3 = '\0';
  cVar2 = '\0';
  if ((IO8(0x3c4d2) & 0x10) == 0) {
    if ((IO8(0x3c4d3) & 4) == 0) {
      IO8(0x3c564) = (byte)param_1;
      IO16(0x3c562) = uVar1;
      IO8(0x3c565) = param_2;
    }
    else {
      if ((IO8(0x3c4d0) & 0x20) != 0) {
        if ((IO8(0x3c3ba) == '\x02') || ((IO8(0x3c4df) & 8) != 0)) {
          cVar3 = '\0';
          cVar2 = IO8(0x3c480) - IO8(0x3c497);
        }
        else if (IO8(0x3c3ba) == '\x01') {
          cVar3 = IO8(0x3c47d) - IO8(0x3c496);
          cVar2 = '\0';
        }
        else {
          cVar3 = IO8(0x3c47d) - IO8(0x3c496);
          cVar2 = IO8(0x3c480) - IO8(0x3c497);
        }
      }
      IO16(0x3c562) = IO16(0x3c58e);
      store_and_dispatch_event(__frv_reg_unset(4), __frv_reg_unset(5));
      IO16(0x3c562) = uVar1;
      if ((IO8(0x3c4d0) & 0x20) != 0) {
        if ((IO8(0x3c3ba) == '\x02') || ((IO8(0x3c4df) & 8) != 0)) {
          IO8(0x3c496) = IO8(0x3c564);
          IO8(0x3c497) = IO8(0x3c565) - cVar2;
          IO8(0x3c565) = IO8(0x3c497);
        }
        else if (IO8(0x3c3ba) == '\x01') {
          IO8(0x3c496) = IO8(0x3c564) - cVar3;
          IO8(0x3c497) = IO8(0x3c565);
          IO8(0x3c564) = IO8(0x3c496);
        }
        else {
          IO8(0x3c496) = IO8(0x3c564) - cVar3;
          IO8(0x3c497) = IO8(0x3c565) - cVar2;
          IO8(0x3c564) = IO8(0x3c496);
          IO8(0x3c565) = IO8(0x3c497);
        }
      }
    }
  }
  else {
    if ((IO8(0x3c4d0) & 0x20) != 0) {
      if ((IO8(0x3c3ba) == '\x02') || ((IO8(0x3c4df) & 8) != 0)) {
        cVar3 = '\0';
        cVar2 = IO8(0x3c480) - IO8(0x3c497);
      }
      else if (IO8(0x3c3ba) == '\x01') {
        cVar3 = IO8(0x3c47d) - IO8(0x3c496);
        cVar2 = '\0';
      }
      else {
        cVar3 = IO8(0x3c47d) - IO8(0x3c496);
        cVar2 = IO8(0x3c480) - IO8(0x3c497);
      }
    }
    if ((IO8(0x3c4df) & 8) == 0) {
      dispatch_mode_change_event(IO8(0x3c47d),IO8(0x3c480));
    }
    else {
      dispatch_mode_change_event(param_1,IO8(0x3c480));
    }
    if ((IO8(0x3c4d3) & 4) != 0) {
      IO16(0x3c58e) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
    }
    if ((IO8(0x3c4d0) & 0x20) != 0) {
      if ((IO8(0x3c3ba) == '\x02') || ((IO8(0x3c4df) & 8) != 0)) {
        IO8(0x3c496) = IO8(0x3c564);
        IO8(0x3c497) = IO8(0x3c565) - cVar2;
        IO8(0x3c565) = IO8(0x3c497);
      }
      else if (IO8(0x3c3ba) == '\x01') {
        IO8(0x3c496) = IO8(0x3c564) - cVar3;
        IO8(0x3c497) = IO8(0x3c565);
        IO8(0x3c564) = IO8(0x3c496);
      }
      else {
        IO8(0x3c496) = IO8(0x3c564) - cVar3;
        IO8(0x3c497) = IO8(0x3c565) - cVar2;
        IO8(0x3c564) = IO8(0x3c496);
        IO8(0x3c565) = IO8(0x3c497);
      }
    }
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xef;
  }
  return;
}
