/* @k10d return_r4_passthrough_1053706c @ 0x1053706c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t return_r4_passthrough_1053706c(void)
{
  // No-op trampoline: the body never writes r4, so the caller's r4
  // passes through unchanged (original asm: st sr1 / enter / leave /
  // ld sr1 / ret -- no r4 store).
  uint32_t r4_value;
  return r4_value;
}
