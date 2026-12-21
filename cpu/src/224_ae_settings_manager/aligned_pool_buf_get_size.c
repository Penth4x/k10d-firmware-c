/* @k10d aligned_pool_buf_get_size @ 0x104bcd52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after aligned_pool_buf_get_ptr 0x104bcd44)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int aligned_pool_buf_get_size(int *param_1)

{
  return *param_1 + -0xf;
}
