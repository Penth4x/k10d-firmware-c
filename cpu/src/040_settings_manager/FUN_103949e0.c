/* @k10d FUN_103949e0 @ 0x103949e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 040_settings_manager (address-natural: after dispatch_state_transition_10394958 0x10394958)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103949e0(uint32_t param_1,uint8_t param_2)

{
  (*(volatile uint32_t *)0x800045b5) = param_2;
  return;
}
