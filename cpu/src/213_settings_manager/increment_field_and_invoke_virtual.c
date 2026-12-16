/* @k10d increment_field_and_invoke_virtual @ 0x104af072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t increment_field_and_invoke_virtual(int param_1,int param_2)

{
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + param_2;
  return (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[3].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[3].adj + param_1,param_2);
}
