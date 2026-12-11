/* @k10d empty_noop_stub_104e6164 @ 0x104e6164
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_noop_stub_104e6164(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
