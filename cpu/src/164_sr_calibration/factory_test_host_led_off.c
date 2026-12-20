/* @k10d factory_test_host_led_off @ 0x10471338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 164_sr_calibration (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void factory_test_host_led_off(int param_1,uint16_t param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x60) + 4);
  (((vtbl_entry*)(iVar1))[7].fn)(*(int *)(param_1 + 0x60) + (int)((vtbl_entry*)(iVar1))[7].adj,param_2);
  return;
}
