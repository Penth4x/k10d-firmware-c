/* @k10d compare_first_integers @ 0x1045bc6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t compare_first_integers(int *left, int *right)

{
  uint32_t result;

  if ((*left != *right) || (result = 1, *left != *right)) {
    result = 0;
  }
  return result;
}
