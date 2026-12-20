/* @k10d tiff_ifd_tag_parser_is_sub_ifd_tag @ 0x10499674
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 203_event_dispatcher (address-natural: after tiff_ifd_tag_parser_on_tag 0x10499652)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool tiff_ifd_tag_parser_is_sub_ifd_tag(uint32_t param_1,int param_2)

{
  return param_2 == 0x8769;
}
