/* @k10d FUN_104f2854 @ 0x104f2854
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 174 bytes)
 * unit: 256_debug_menu_settings (address-natural: after get_setting_99 0x104f2840)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104f2854(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 8;
    break;
  case 1:
    uVar1 = 10;
    break;
  case 2:
    uVar1 = 0xc;
    break;
  case 3:
    uVar1 = 0xf;
    break;
  case 4:
    uVar1 = 0x12;
    break;
  case 5:
    uVar1 = 0x14;
    break;
  case 6:
    uVar1 = 0x18;
    break;
  case 7:
    uVar1 = 0x1c;
    break;
  case 8:
    uVar1 = 0x1e;
    break;
  case 9:
    uVar1 = 0x23;
    break;
  case 10:
    uVar1 = 0x28;
    break;
  case 0xb:
    uVar1 = 0x2b;
    break;
  case 0xc:
    uVar1 = 0x32;
    break;
  case 0xd:
    uVar1 = 0x37;
    break;
  case 0xe:
    uVar1 = 0x41;
    break;
  case 0xf:
    uVar1 = 0x46;
    break;
  case 0x10:
    uVar1 = 0x4d;
    break;
  case 0x11:
    uVar1 = 0x55;
    break;
  case 0x12:
    uVar1 = 100;
    break;
  case 0x13:
    uVar1 = 0x78;
    break;
  case 0x14:
    uVar1 = 0x87;
    break;
  case 0x15:
    uVar1 = 0x96;
    break;
  case 0x16:
    uVar1 = 0xb4;
    break;
  case 0x17:
    uVar1 = 200;
    break;
  case 0x18:
    uVar1 = 0xfa;
    break;
  case 0x19:
    uVar1 = 300;
    break;
  case 0x1a:
    uVar1 = 0x15e;
    break;
  case 0x1b:
    uVar1 = 400;
    break;
  case 0x1c:
    uVar1 = 0x1c2;
    break;
  case 0x1d:
    uVar1 = 500;
    break;
  case 0x1e:
    uVar1 = 0x226;
    break;
  case 0x1f:
    uVar1 = 600;
    break;
  case 0x20:
    uVar1 = 700;
    break;
  case 0x21:
    uVar1 = 800;
  default:
    break;
  }
  return uVar1;
}
