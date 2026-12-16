/* @k10d FUN_1043fdea @ 0x1043fdea
 * unit: 126_companion_spi_driver (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void FUN_1043fdea(int param_1)

{
  **(volatile byte **)(param_1 + 0x1c) = **(volatile byte **)(param_1 + 0x1c) & 0xf7;
  return;
}
