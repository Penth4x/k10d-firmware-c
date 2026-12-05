/* @k10d compare_two_int_pairs @ 0x1045c41a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t compare_two_int_pairs(int *first_pair,int *param_2)

{
  uint32_t uVar1;
  
  if ((*first_pair != *param_2) || (uVar1 = 1, first_pair[1] != param_2[1])) {
    uVar1 = 0;
  }
  return uVar1;
}
