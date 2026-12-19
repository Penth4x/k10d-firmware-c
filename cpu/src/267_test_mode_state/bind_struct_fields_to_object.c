/* @k10d bind_struct_fields_to_object @ 0x105068ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 267_test_mode_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel_mgr.h"

void bind_struct_fields_to_object(int param_1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 0x1c);
  cpucom_status_get_pkt_d(iVar1,(char *)(param_1 + 0xec));
  cpucom_status_get_pkt_gi(iVar1,(char *)(param_1 + 0x7c));
  cpucom_status_get_pkt_k(iVar1,(char *)(param_1 + 0xc4));
  cpucom_status_get_pkt_l(iVar1,(char *)(param_1 + 0xd8));
  cpucom_status_get_pkt_r(iVar1,(char *)(param_1 + 0x10c));
  cpucom_status_get_pkt_q(iVar1,(char *)(param_1 + 0x140));
  cpucom_status_get_pkt_y(iVar1,param_1 + 0x4bc);
  cpucom_status_get_pkt_fh(iVar1,(char *)(param_1 + 0x30));
  cpucom_status_get_pkt_s(iVar1,(char *)(param_1 + 0x9c));
  cpucom_status_get_pkt_o(iVar1,(char *)(param_1 + 0x11c));
  return;
}
