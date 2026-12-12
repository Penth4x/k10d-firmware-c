/* @k10d FUN_100119d4 @ 0x100119d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 000_rtos_kernel (address-natural: after check_task_state_and_activate 0x1001194c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_100119d4(uint32_t param_1)

{
  uint32_t uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 4;
    break;
  case 3:
    uVar1 = 8;
    break;
  case 4:
    uVar1 = 0x10;
    break;
  case 5:
    uVar1 = 0x20;
    break;
  case 6:
    uVar1 = 0x40;
    break;
  case 7:
    uVar1 = 0x80;
    break;
  case 8:
    uVar1 = 0x100;
    break;
  case 9:
    uVar1 = 0x200;
    break;
  default:
    uVar1 = 0;
    break;
  case 0xd:
    uVar1 = 0x2000;
    break;
  case 0xe:
    uVar1 = 0x4000;
  }
  return uVar1;
}
