/* @k10d empty_stub_104d8b20 @ 0x104d8b20
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 246_debug_menu_settings (address-natural: after forward_param_to_helper_104d8b04 0x104d8b04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_104d8b20(uint32_t param_1)

{
  /* a bare ret: r4 comes back unchanged, and stock callers read it */
  return param_1;
}
