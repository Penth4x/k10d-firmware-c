/* @k10d empty_stub_10427c70 @ 0x10427c70
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 106_event_flag_sync (address-natural: after check_and_clear_event_flag 0x10427c14)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_10427c70(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
