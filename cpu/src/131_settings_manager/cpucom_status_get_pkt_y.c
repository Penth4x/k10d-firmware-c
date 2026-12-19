/* @k10d cpucom_status_get_pkt_y @ 0x1045e76a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 131_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_status_get_pkt_y(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  call_kernel_with_short_id((uint32_t *)(param_1 + 0xa4));
  iVar1 = *(int *)(param_1 + 0x9c);
  cpucom_status_copy_hook_noop(param_2,iVar1);
  iVar2 = 4;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + param_2 + 4) = *(uint8_t *)(iVar2 + iVar1 + 4);
  } while (iVar2 != 0);
  check_kernel_call_success_10459d88((uint32_t *)(param_1 + 0xa4));
  return;
}
