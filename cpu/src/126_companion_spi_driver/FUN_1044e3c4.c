/* @k10d FUN_1044e3c4 @ 0x1044e3c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044e3c4(uint32_t param_1,ushort param_2,int param_3)

{
  bool bVar1;
  volatile ushort *puVar2;
  
  puVar2 = (volatile ushort *)0x0;
  if (param_3 == 0) {
    puVar2 = (volatile ushort *)&DAT_40100106;
    bVar1 = false;
  }
  else if (param_3 == 1) {
    puVar2 = (volatile ushort *)&DAT_4010010e;
    bVar1 = false;
  }
  else if (param_3 == 2) {
    puVar2 = (volatile ushort *)&DAT_40100116;
    bVar1 = false;
  }
  else if (param_3 == 3) {
    puVar2 = (volatile ushort *)&DAT_4010011e;
    bVar1 = false;
  }
  else if (param_3 == 4) {
    puVar2 = (volatile ushort *)&DAT_40100126;
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (!bVar1) {
    *puVar2 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  }
  return;
}
