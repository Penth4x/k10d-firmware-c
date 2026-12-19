/* @k10d query_object_via_temp_buffer_104f2e7a @ 0x104f2e7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_pint_shift_pkt.h"
#include "cpucom_status_channel.h"

int query_object_via_temp_buffer_104f2e7a(int param_1)

{
  int iVar1;
  cls_105a6b4c cStack_10;
  
  cpucom_pint_shift_pkt_new((CpucomPintShiftPkt *)(&cStack_10));
  cpucom_status_get_pkt_w((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_pint_shift_pkt_get_field((CpucomPintShiftPkt *)(&cStack_10));
  cpucom_pint_shift_pkt_delete((CpucomPintShiftPkt *)(&cStack_10),2);
  return iVar1;
}
