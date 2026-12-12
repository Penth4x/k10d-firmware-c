/* @k10d FUN_103b6408 @ 0x103b6408
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 051_console_uart_driver (address-natural: after initialize_ui_menu_item 0x103b6176)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_103b6408(int param_1)

{
  return *(char *)(param_1 + 0x57) == '\0';
}
