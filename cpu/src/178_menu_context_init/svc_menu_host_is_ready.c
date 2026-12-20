/* @k10d svc_menu_host_is_ready @ 0x104860e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_stub_true_a 0x104860d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t svc_menu_host_is_ready(int param_1)

{
  return *(uint8_t *)(param_1 + 0x9c);
}
