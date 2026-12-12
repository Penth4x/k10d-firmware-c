/* @k10d FUN_104377de @ 0x104377de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_sixteen_words_from_rom_104377c6 0x104377c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104377de(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe16e4) = *(uint32_t *)(iVar2 + 0x1000673c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
