/* @k10d empty_stub_10493dc0 @ 0x10493dc0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after write_field_at_offset_four_10493da0 0x10493da0)
 * purpose:
 *   Reached from the candidate only through 16 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_10493dc0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
