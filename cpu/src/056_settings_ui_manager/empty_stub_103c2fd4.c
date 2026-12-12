/* @k10d empty_stub_103c2fd4 @ 0x103c2fd4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 056_settings_ui_manager (address-natural: after dispatch_mode_handler_103c2e14 0x103c2e14)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_103c2fd4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
