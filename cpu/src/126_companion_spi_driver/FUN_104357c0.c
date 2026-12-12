/* @k10d FUN_104357c0 @ 0x104357c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after copy_16_words_from_rom_to_sram_104357a8 0x104357a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104357c0(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(&DAT_8001e29c/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000627c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
