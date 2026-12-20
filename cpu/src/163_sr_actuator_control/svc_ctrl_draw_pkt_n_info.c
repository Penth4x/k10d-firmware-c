/* @k10d svc_ctrl_draw_pkt_n_info @ 0x10470b86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 163_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Constructs a small packet from two values extracted via helper calls and sends it
 *   through a dispatch routine.
 * summary:
 *   The function allocates a temporary object (cpucom_pkt_n_new), initializes it with a
 *   value from param_1+0x30, and extracts two primary values (pvVar1, pvVar2) using
 *   cpucom_pkt_n_get_byte0 and cpucom_pkt_n_get_byte1. Depending on
 *   param_2, it either uses a default constant or extracts two additional values (uVar3,
 *   uVar4) to form a 4-byte payload. It then calls format_string_to_buffer_10545140 to
 *   process this data into a buffer, sets two 16-bit fields in the buffer to 7 and 0xff,
 *   and finally calls svc_ctrl_draw_text_line to transmit the constructed packet. The temporary
 *   object is deleted at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_pkt_n.h"
#include "cpucom_status_channel.h"

void svc_ctrl_draw_pkt_n_info(int param_1,int param_2)

{
  void *pvVar1;
  void *pvVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  char *pcVar5;
  uint32_t *puVar6;
  uint8_t local_88 [8];
  uint8_t auStack_64 [80];
  cls_105a6f84 cStack_14;
  
  puVar6 = (uint32_t *)local_88;
  cpucom_pkt_n_new((CpucomPktN *)(uintptr_t)(&cStack_14));
  cpucom_status_get_pkt_n((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x30)),&cStack_14);
  if (param_2 == 0) {
    pvVar1 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar2 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pcVar5 = &DAT_105a974c/*ROM*/;
  }
  else {
    pvVar1 = (void *)cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    pvVar2 = (void *)cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar3 = cpucom_pkt_n_get_byte2((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    uVar4 = cpucom_pkt_n_get_byte3((CpucomPktN *)(uintptr_t)((int *)&cStack_14));
    *puVar6 = uVar3;
    puVar6[1] = uVar4;
    pcVar5 = &DAT_105a9730/*ROM*/;
  }
  format_string_to_buffer_10545140(auStack_64,pcVar5,pvVar1,pvVar2);
  *(uint16_t *)((int)puVar6 + 2) = 7;
  *(uint16_t *)((int)puVar6 + 6) = 0xff;
  svc_ctrl_draw_text_line(param_1,5,5,auStack_64,*(uint16_t *)((int)puVar6 + 2),
                 *(uint16_t *)((int)puVar6 + 6));
  cpucom_pkt_n_delete((CpucomPktN *)(uintptr_t)(&cStack_14), 2);
  return;
}
