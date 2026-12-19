/* @k10d extract_byte_from_virtual_query @ 0x104f32fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"

void extract_byte_from_virtual_query(int param_1,uint8_t *param_2)

{
  int iVar1;
  cls_105a6eac cStack_10;
  
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),&cStack_10);
  iVar1 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0x1b);
  *param_2 = (char)((uint)iVar1 >> 0x18);
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = (byte)iVar1 & 0xf;
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return;
}
