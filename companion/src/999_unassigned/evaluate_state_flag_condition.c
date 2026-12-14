/* @k10d evaluate_state_flag_condition @ 0x000cd602
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Computes a boolean status flag based on multiple DAT global state bits and one callee
 *   result.
 * summary:
 *   The function reads numerous DAT_0003xxxx globals and calls
 *   check_two_flag_conditions_000e6c7e to determine a return value of 0, 1, or -1. It sets
 *   bit 7 (0x80) of DAT_0003ce06 under specific conditions involving DAT_0003f283,
 *   DAT_0003c041, and DAT_0003c394. The logic combines bitwise tests on various state
 *   registers without any MMIO writes or complex data processing.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

int evaluate_state_flag_condition(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((IO8(0x3c021) & 2) == 0) && (((IO8(0x3c391) & 4) != 0 || ((IO8(0x3c000) & 8) != 0)))) &&
      (((iVar2 = check_two_flag_conditions_000e6c7e(), iVar2 == 0 &&
        ((((IO8(0x3c390) == '\x01' && (IO8(0x3c392) != '\x01')) && (IO8(0x3c392) != '\x04')) ||
         (IO8(0x3c390) == '\x02')))) ||
       (((IO8(0x3c390) == '\0' && (bVar1 = IO8(0x5), (bVar1 & 4) == 0)) ||
        ((IO8(0x3cbef) & 0x20) != 0)))))) || ((IO8(0x3c4dd) & 1) != 0)) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1;
  }
  if ((iVar2 == 1) && ((IO8(0x3ce06) & 0x40) != 0)) {
    iVar2 = 0;
  }
  if (((IO8(0x3f283) & 1) == 0) && (IO8(0x3c041) != '\0')) {
    IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
    iVar2 = -1;
  }
  if ((IO8(0x3c394) & 0xf) >> 2 == 2) {
    IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
  }
  if ((IO8(0x3f284) & 8) != 0) {
    iVar2 = 1;
  }
  if (((IO8(0x3c122) == '\b') || (IO8(0x3c122) == '\t')) ||
     (((IO8(0x3c143) & 0x40) != 0 &&
      ((bVar1 = IO8(0x8), (bVar1 & 2) != 0 && ((IO8(0x3c128) & 0x40) == 0)))))) {
    iVar2 = 1;
  }
  return iVar2;
}
