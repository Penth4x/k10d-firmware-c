/* @k10d map_segment_index_to_code @ 0x1046b7a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 149_screen_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t map_segment_index_to_code(uint32_t raw_self,uint32_t arg2)

{
  uint32_t uval1;
  
  switch(arg2) {
  case 2:
  case 10:
    uval1 = 3;
    break;
  default:
    uval1 = 2;
    break;
  case 6:
    uval1 = 5;
    break;
  case 0xc:
    uval1 = 0xf;
    break;
  case 0xe:
    uval1 = 4;
    break;
  case 0x12:
    uval1 = 0xff;
    break;
  case 0x16:
    uval1 = 0xd;
    break;
  case 0x18:
  case 0x1a:
    uval1 = 0x10;
    break;
  case 0x1c:
    uval1 = 9;
    break;
  case 0x1e:
    uval1 = 8;
  }
  return uval1;
}
