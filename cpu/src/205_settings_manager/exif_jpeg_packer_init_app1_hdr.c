/* @k10d exif_jpeg_packer_init_app1_hdr @ 0x1049f692
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_set_buffer 0x1049f660)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_jpeg_packer_init_app1_hdr(int param_1)

{
  int iVar1;
  int iVar2;
  
  *(uint8_t *)(param_1 + 0x58) = 0xff;
  *(uint8_t *)(param_1 + 0x59) = 0xd8;
  *(uint8_t *)(param_1 + 0x5a) = 0xff;
  *(uint8_t *)(param_1 + 0x5b) = 0xe1;
  *(uint8_t *)(param_1 + 0x5c) = 0;
  *(uint8_t *)(param_1 + 0x5d) = 0;
  iVar2 = 6;
  do {
    iVar1 = iVar2 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x5e) = *(uint8_t *)(iVar2 + 0x105b5abd/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return 1;
}
