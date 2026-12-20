/* @k10d status_item_changed @ 0x1046b236
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool status_item_changed(cls_105a8a1c *param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)status_item_location(param_2);
  return (*(byte *)((int)&param_1[0xc].field_0x0 + *piVar1 + 1) & *(byte *)(piVar1 + 1)) != 0;
}
