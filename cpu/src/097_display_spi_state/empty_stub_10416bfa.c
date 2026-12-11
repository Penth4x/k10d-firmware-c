/* @k10d empty_stub_10416bfa @ 0x10416bfa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_and_call_helper_10416bd2 0x10416bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_10416bfa(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
