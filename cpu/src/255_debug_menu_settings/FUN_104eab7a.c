/* @k10d FUN_104eab7a @ 0x104eab7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 255_debug_menu_settings (address-natural: after init_camera_pipeline_objects 0x104ea82e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104eab7a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(*(int *)(param_1 + 0xc) + 0x1020) = param_2;
  return;
}
