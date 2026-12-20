/* @k10d usb_host_channel_is_locked @ 0x10482d5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after usb_host_channel_write 0x10482d06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t usb_host_channel_is_locked(int param_1)

{
  return *(uint8_t *)(param_1 + 0x28);
}
