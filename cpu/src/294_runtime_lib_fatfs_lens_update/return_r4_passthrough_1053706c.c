/* @k10d return_r4_passthrough_1053706c @ 0x1053706c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t return_r4_passthrough_1053706c(uint32_t r4_in)
{
  // No-op trampoline: the body never writes r4, so the caller's r4
  // passes through unchanged (original asm: st sr1 / enter / leave /
  // ld sr1 / ret -- no r4 store).
  return r4_in;   /* stock never writes r4: the kernel trap path gets its r4 back */
}
