/* @k10d camera_settings_store_get_file_num @ 0x10484d60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t camera_settings_store_get_file_num(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = read_offset_0x18_field(param_1 + 0x14);
  return uVar1;
}
