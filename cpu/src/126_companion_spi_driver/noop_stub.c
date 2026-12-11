/* @k10d noop_stub @ 0x10439672
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed empty_noop_stub)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns immediately without performing any operations.
 * summary:
 *   The function contains only a return statement and no executable logic. It has no
 *   callees and no side effects. It is called from 0x10008098.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t noop_stub(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
