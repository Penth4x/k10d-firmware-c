/* @k10d read_field_at_offset_8_1045c1b4 @ 0x1045c1b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

uint32_t read_field_at_offset_8_1045c1b4(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)(param_1 + 8));
  return uVar1;
}
