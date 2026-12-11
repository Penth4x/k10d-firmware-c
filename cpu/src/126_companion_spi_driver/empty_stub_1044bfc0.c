/* @k10d empty_stub_1044bfc0 @ 0x1044bfc0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after build_two_string_concat_buffer 0x1044bf30)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_1044bfc0(uint32_t param_1)

{
  /* a bare ret: r4 comes back unchanged, and stock callers read it */
  return param_1;
}
