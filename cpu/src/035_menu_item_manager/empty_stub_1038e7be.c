/* @k10d empty_stub_1038e7be @ 0x1038e7be
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 035_menu_item_manager (address-natural: after invoke_virtual_if_flag_set_1038e782 0x1038e782)
 * purpose:
 *   Reached from the candidate only through 24 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_1038e7be(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
