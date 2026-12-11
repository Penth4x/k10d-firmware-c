/* @k10d empty_stub_104d6594 @ 0x104d6594
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 245_param_table_access (address-natural: after init_six_struct_members 0x104d6548)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_104d6594(uint32_t param_1)

{
  /* a bare ret: r4 comes back unchanged, and stock callers read it */
  return param_1;
}
