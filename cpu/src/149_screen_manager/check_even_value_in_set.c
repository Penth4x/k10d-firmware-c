/* @k10d check_even_value_in_set @ 0x1046bce6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 149_screen_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_even_value_in_set(uint32_t raw_self,uint32_t arg2)

{
  uint32_t uval1;
  
  uval1 = 0;
  switch(arg2) {
  case 2:
  case 6:
  case 8:
  case 10:
  case 0xc:
  case 0xe:
  case 0x12:
  case 0x16:
  case 0x18:
  case 0x1a:
  case 0x1c:
  case 0x1e:
    uval1 = 1;
  default:
    break;
  }
  return uval1;
}
