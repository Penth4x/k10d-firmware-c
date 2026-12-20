/* @k10d jpeg_exif_reader_reset_state @ 0x10499016
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 203_event_dispatcher (address-natural: after jpeg_exif_reader_delete 0x10498fc2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t jpeg_exif_reader_reset_state(int param_1)

{
  *(uint32_t *)(param_1 + 0xc) = 0x100000;
  return 1;
}
