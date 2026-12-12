/* @k10d FUN_10438832 @ 0x10438832
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_512_bytes_from_rom 0x10438818)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10438832(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xc740;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ff0c7bc) = *(uint32_t *)(iVar2 + 0x107e3844);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
