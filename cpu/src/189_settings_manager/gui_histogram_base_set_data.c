/* @k10d gui_histogram_base_set_data @ 0x1048d246
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 189_settings_manager (address-natural: after copy_struct_with_two_subobjects_1048d17c 0x1048d17c)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void gui_histogram_base_set_data(int param_1,uint32_t param_2,uint16_t param_3)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  *(uint16_t *)(param_1 + 0x2c) = param_3;
  return;
}
