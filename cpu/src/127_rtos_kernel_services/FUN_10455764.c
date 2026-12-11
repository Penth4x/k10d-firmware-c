/* @k10d FUN_10455764 @ 0x10455764
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10455764(int *param_1)

{
  return *(uint32_t *)(*param_1 + 0x301c);
}
