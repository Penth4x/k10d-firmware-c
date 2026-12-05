/* @k10d invoke_virtual_slot_two_1047d840 @ 0x1047d840
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_two_1047d840(uint32_t param_1,int *param_2,uint32_t param_3)

{
  uintptr_t sp;
  uint32_t auStack_1c[2];
  
  alloc_and_zero_20_bytes(&auStack_1c[0]);
  auStack_1c[0] = 1;
  auStack_1c[1] = 0x14;
  (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,param_3,&auStack_1c[0])
  ;
  free_heap_if_flagged_10482f3c(&auStack_1c[0],2);
  return;
}
