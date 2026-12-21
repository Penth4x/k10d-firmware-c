/* @k10d empty_stub_104ae292 @ 0x104ae292
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 213_settings_manager (address-natural: after call_single_helper_and_return_zero_104ae288 0x104ae288)
 * purpose:
 *   Reached from the candidate only through 13 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t scsi_cmd_base_abort_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
