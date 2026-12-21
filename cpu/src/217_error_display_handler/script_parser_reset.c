/* @k10d FUN_104b5942 @ 0x104b5942
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 217_error_display_handler (address-natural: after get_or_init_ram_buffer_104b590a 0x104b590a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void script_parser_reset(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  *(uint8_t *)(param_1 + 0x214) = 0;
  *(uint8_t *)(param_1 + 0x215) = 0;
  *(uint8_t *)(param_1 + 0x18) = 0;
  *(uint8_t *)(param_1 + 0x1e4) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x1e0) = 0;
  *(uint32_t *)(param_1 + 0x1e8) = 0;
  *(uint32_t *)(param_1 + 0x1ec) = 0;
  *(uint32_t *)(param_1 + 0x1f0) = 0;
  *(uint16_t *)(param_1 + 0x24) = 7;
  *(uint16_t *)(param_1 + 0x22) = 0xff;
  *(uint8_t *)(param_1 + 0x20) = 0;
  *(uint32_t *)(param_1 + 0x2c) = 0x32;
  *(uint32_t *)(param_1 + 0x30) = 0x32;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    iVar3 = param_1 + 0xa0;
    *(uint32_t *)(iVar1 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 4 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 8 + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar1 + 0xc + iVar3) = 0xffffffff;
    *(uint32_t *)(iVar3 + iVar1 + 0x10) = 0xffffffff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x14;
  } while (-1 < iVar2);
  return;
}
