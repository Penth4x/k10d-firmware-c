/* @k10d FUN_10438720 @ 0x10438720
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_0x3848_bytes_to_0x10000000 0x10438706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10438720(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x3848;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff10004) = *(uint32_t *)(iVar2 + 0x107dfffc);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
