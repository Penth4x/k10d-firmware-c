/* @k10d lens_rom_editor_get_instance @ 0x1051f6ba
 * Get or create singleton LENS ROM READ/WRITE Hex Editor instance (cls_105d6fa0).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t lens_rom_editor_get_instance(void)

{
  if (iRam8005a2b8 == 0) {
    iRam8005a2b8 = 1;
     lens_rom_editor_new((cls_105d6fa0 *)0x8005a230/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800133e4/*SDRAM*/);
  }
  return 0x8005a230/*SDRAM*/;
}
