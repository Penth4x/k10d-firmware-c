/* @k10d FUN_104362ce @ 0x104362ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_160_words_to_dat_block 0x104362b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104362ce(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x280;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar2 + -0x7ffe1c24) = *(uint32_t *)(iVar2 + 0x100062bc/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
