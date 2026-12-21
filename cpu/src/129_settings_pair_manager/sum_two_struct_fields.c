/* @k10d sum_two_struct_fields @ 0x1045c142
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

int sum_two_struct_fields(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = gui_point_get_x((const GuiPoint *)(const void *)param_1);
  iVar2 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(param_1 + 2));
  return iVar1 + iVar2;
}
