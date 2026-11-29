/* @k10d compare_two_int_pairs @ 0x1045c41a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t compare_two_int_pairs(int *first_pair, int *second_pair)
{
  if (*first_pair != *second_pair)
    return 0;
  if (first_pair[1] != second_pair[1])
    return 0;
  return 1;
}
