/* @k10d gui_numeric_label_set_color @ 0x1048f148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after gui_numeric_label_set_value 0x1048f138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void gui_numeric_label_set_color(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x28) = param_2;
  return;
}
