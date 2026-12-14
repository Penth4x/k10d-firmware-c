/* @k10d update_two_axis_pid_loops @ 0x000dbca6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Executes a two-axis PID control step, updating integrator states and output limits
 *   based on error inputs.
 * summary:
 *   The function manages a state machine (DAT_0003c80a) that initializes or steps through a
 *   control sequence. It processes two independent axes (DAT_0003c810 and DAT_0003c812),
 *   calculating error terms relative to targets (DAT_0003f5d8/da). It applies gain scaling
 *   (DAT_0003c838) and updates integrator accumulators (DAT_0003c844/4c) with clamping to
 *   the range [-0x200, 0x1ff]. The caller FUN_000dbc14 likely invokes this periodically for
 *   stabilization or positioning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_two_axis_pid_loops(void)

{
  int iVar1;
  int iVar2;
  
  if (IO16(0x3c80a) < 2) {
    IO16(0x3c80a) = IO16(0x3c80a) + 1;
    IO8(0x3f594) = IO8(0x3f594) & 0xfc;
    IO16(0x3f554) = 0;
    IO16(0x3f556) = 0;
  }
  else {
    if (IO16(0x3c80a) <= IO16(0x3f394)) {
      if (IO16(0x3c80a) < IO16(0x3f390)) {
        IO32(0x3c838) = (int)IO16(0x3f396);
        IO32(0x3c83c) = (int)IO16(0x3f396);
      }
      if (IO16(0x3c80a) == IO16(0x3f390)) {
        IO32(0x3c838) = (int)IO16(0x3f398);
      }
      if (IO16(0x3c80a) == IO16(0x3f392)) {
        IO32(0x3c838) = (int)IO16(0x3f39a);
      }
      if (IO16(0x3c80a) == IO16(0x3f394)) {
        if (IO8(0x3c564) < 0x55) {
          IO32(0x3c838) = (int)IO16(0x3f39c) << 1;
        }
        else {
          IO32(0x3c838) = (int)IO16(0x3f39c);
        }
      }
      IO16(0x3c80a) = IO16(0x3c80a) + 1;
    }
    if ((((IO8(0x3f594) & 1) == 0) && (IO16(0x3c810) < 0x200)) && (-0x201 < IO16(0x3c810))) {
      IO8(0x3f594) = IO8(0x3f594) | 1;
    }
    if ((((IO8(0x3f594) & 2) == 0) && (IO16(0x3c812) < 0x200)) && (-0x201 < IO16(0x3c812))) {
      IO8(0x3f594) = IO8(0x3f594) | 2;
    }
    if ((IO8(0x3c80f) & 0x10) == 0) {
      if ((IO8(0x3c80f) & 0x20) == 0) {
        IO16(0x3f5d8) = IO16(0x3c810);
        IO16(0x3f5da) = IO16(0x3c812);
      }
      else {
        IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810) - (int)IO16(0x3f5d8),4);
        IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812) - (int)IO16(0x3f5da),4);
        IO16(0x3f560) = 1;
        if (IO8(0x3f562) < '\x01') {
          IO16(0x3f560) = 2;
        }
        IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810),IO16(0x3f560));
        IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812),(int)IO16(0x3f560));
        IO16(0x3c810) = IO16(0x3f5d8) + IO16(0x3c810);
        IO16(0x3c812) = IO16(0x3f5da) + IO16(0x3c812);
      }
    }
    else {
      iVar2 = (int)IO16(0x3c810);
      iVar1 = (int)IO16(0x3f5d8);
      IO16(0x3c810) = divide_two_integers(iVar2 - iVar1,4);
      IO16(0x3c810) = (short)((iVar2 - iVar1) / 2) + IO16(0x3c810);
      iVar2 = (int)IO16(0x3c812);
      iVar1 = (int)IO16(0x3f5da);
      IO16(0x3c812) = divide_two_integers(iVar2 - iVar1,4);
      IO16(0x3c812) = (short)((iVar2 - iVar1) / 2) + IO16(0x3c812);
      IO16(0x3f560) = 1;
      IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810),1);
      IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812),(int)IO16(0x3f560));
      IO16(0x3c810) = IO16(0x3f5d8) + IO16(0x3c810);
      IO16(0x3c812) = IO16(0x3f5da) + IO16(0x3c812);
    }
    if ((IO8(0x3f594) & 1) != 0) {
      if (0x1ff < IO16(0x3c810)) {
        IO16(0x3c810) = 0x1ff;
      }
      if ((signed char)(short)IO16(0x3c810) < -512) {
        IO16(0x3c810) = -0x200;
      }
      if (((IO8(0x3f362) & 0x20) == 0) || ((IO8(0x3c804) & 4) == 0)) {
        IO32(0x3c840) = divide_two_integers(IO32(0x3c844),IO32(0x3c838));
        IO32(0x3c820) = IO16(0x3c810) * 0x100 - IO32(0x3c840);
        IO32(0x3c844) = IO32(0x3c844) + IO32(0x3c820);
        IO16(0x3f554) = IO16(0x3c810);
      }
      else {
        IO16(0x3f554) = (short)(((int)IO16(0x3f554) + (int)IO16(0x3c810)) / 2);
        IO32(0x3c840) = divide_two_integers(IO32(0x3c844),IO32(0x3c838));
        IO32(0x3c820) = IO16(0x3f554) * 0x100 - IO32(0x3c840);
        IO32(0x3c844) = IO32(0x3c844) + IO32(0x3c820);
      }
    }
    if ((IO8(0x3f594) & 2) != 0) {
      if (0x1ff < IO16(0x3c812)) {
        IO16(0x3c812) = 0x1ff;
      }
      if ((short)(short)IO16(0x3c812) < -512) {
        IO16(0x3c812) = -0x200;
      }
      if (((IO8(0x3f362) & 0x20) == 0) || ((IO8(0x3c804) & 4) == 0)) {
        IO32(0x3c848) = divide_two_integers(IO32(0x3c84c),IO32(0x3c838));
        IO32(0x3c824) = IO16(0x3c812) * 0x100 - IO32(0x3c848);
        IO32(0x3c84c) = IO32(0x3c84c) + IO32(0x3c824);
        IO16(0x3f556) = IO16(0x3c812);
      }
      else {
        IO16(0x3f556) = (short)(((int)IO16(0x3f556) + (int)IO16(0x3c812)) / 2);
        IO32(0x3c848) = divide_two_integers(IO32(0x3c84c),IO32(0x3c838));
        IO32(0x3c824) = IO16(0x3f556) * 0x100 - IO32(0x3c848);
        IO32(0x3c84c) = IO32(0x3c84c) + IO32(0x3c824);
      }
    }
  }
  return;
}
