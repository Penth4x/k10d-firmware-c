/* @k10d FUN_1040b2de @ 0x1040b2de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 093_settings_event_handler (address-natural: after set_field_and_register_menu_items_1040b27c 0x1040b27c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1040b2de(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 100;
  return 100;
}
