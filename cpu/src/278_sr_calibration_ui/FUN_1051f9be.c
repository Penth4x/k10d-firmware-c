/* @k10d FUN_1051f9be @ 0x1051f9be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after advance_state_machine_counters 0x1051f6ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1051f9be(void)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)build_exposure_param_table((int *)__frv_reg_unset(4));
  return uVar1;
}
