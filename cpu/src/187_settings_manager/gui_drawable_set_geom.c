/* @k10d gui_drawable_set_geom @ 0x1048cc66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 187_settings_manager (address-natural: after gui_drawable_set_pos 0x1048cc3e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void gui_drawable_set_geom(uint16_t *param_1,int param_2,uint16_t param_3,uint16_t param_4,
                 uint8_t param_5,uint8_t param_6)

{
  int iVar1;
  int iVar2;
  
  *param_1 = param_3;
  param_1[1] = param_4;
  iVar2 = 0x14;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)param_1 + iVar2) = *(uint32_t *)(iVar1 + param_2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  *(uint8_t *)(param_1 + 0xc) = param_5;
  *(uint8_t *)((int)param_1 + 0x19) = param_6;
  return;
}
