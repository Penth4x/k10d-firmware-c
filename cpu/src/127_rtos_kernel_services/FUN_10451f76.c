/* @k10d FUN_10451f76 @ 0x10451f76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_gpio_key_port_bit_10451f46 0x10451f46)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
ushort FUN_10451f76(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400600f6;
  return uVar1 & 1;
}
