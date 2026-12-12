/* @k10d FUN_1043d76c @ 0x1043d76c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after invert_byte_at_offset_0x127 0x1043d758)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1043d76c(int param_1)

{
  return (**(byte **)(param_1 + 0x118) & *(byte *)(param_1 + 0x127)) != 0;
}
