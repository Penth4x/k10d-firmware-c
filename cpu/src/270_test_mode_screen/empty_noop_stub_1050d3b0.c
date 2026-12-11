/* @k10d empty_noop_stub_1050d3b0 @ 0x1050d3b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_noop_stub_1050d3b0(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
