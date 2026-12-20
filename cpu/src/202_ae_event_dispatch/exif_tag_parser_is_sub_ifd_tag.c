/* @k10d exif_tag_parser_is_sub_ifd_tag @ 0x10498c66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 202_ae_event_dispatch (address-natural: after exif_tag_parser_on_tag 0x10498c3c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_tag_parser_is_sub_ifd_tag(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((param_2 == 0x8769) || (param_2 == 0xa005)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
