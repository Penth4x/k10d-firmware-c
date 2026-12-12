/* @k10d FUN_1052e8bc @ 0x1052e8bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 289_test_mode_ui (address-natural: after copy_16_words_from_rom_to_sram_1052e8a4 0x1052e8a4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1052e8bc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x40;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(&DAT_8005a8f0/*SDRAM*/ + iVar2) = *(uint32_t *)(iVar2 + 0x1000653c/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
