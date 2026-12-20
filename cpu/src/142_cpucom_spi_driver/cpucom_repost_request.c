/* @k10d cpucom_repost_request @ 0x104663ca
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clone_and_send_cpucom_msg)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Creates a copy of a CPUCOM message object and sends it to a mailbox.
 * summary:
 *   The function allocates a new message object using cpucom_msg_new, copies the
 *   command, size, and data payload from the source object (param_2) to the new object, and
 *   then sends the new object to the mailbox specified by param_1 via mbx_send_message. It
 *   acts as a clone-and-dispatch operation for CPUCOM transactions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_msg.h"

uint32_t cpucom_repost_request(void *param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  void *pvVar8;
  
  iVar3 = cpucom_msg_get_data_len((CpucomMsg *)(uintptr_t)(param_2));
  pvVar4 = (void *)cpucom_msg_new((CpucomMsg *)(uintptr_t)(0), iVar3);
  uVar5 = cpucom_msg_get_cmd((CpucomMsg *)(uintptr_t)(param_2));
  cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(pvVar4), uVar5);
  cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(pvVar4), iVar3);
  iVar6 = (uint32_t)(uintptr_t)cpucom_msg_get_data_ptr((CpucomMsg *)(uintptr_t)(pvVar4));
  iVar7 = (uint32_t)(uintptr_t)cpucom_msg_get_data_ptr((CpucomMsg *)(uintptr_t)(param_2));
  iVar1 = 0;
  if (iVar3 != 0) {
    iVar3 = iVar3 + -3;
    if (2 < iVar3) {
      do {
        *(uint8_t *)(iVar1 + iVar6) = *(uint8_t *)(iVar1 + iVar7);
        iVar2 = iVar1 + 2;
        *(uint8_t *)(iVar1 + 1 + iVar6) = *(uint8_t *)(iVar1 + 1 + iVar7);
        iVar1 = iVar1 + 3;
        iVar3 = iVar3 + -3;
        *(uint8_t *)(iVar2 + iVar6) = *(uint8_t *)(iVar2 + iVar7);
      } while (-1 < iVar3);
    }
    for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
      *(uint8_t *)(iVar1 + iVar6) = *(uint8_t *)(iVar1 + iVar7);
      iVar1 = iVar1 + 1;
    }
  }
  pvVar8 = (void *)cpucom_msg_get_reply_ctx((CpucomMsg *)(uintptr_t)(param_2));
  cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(pvVar4), (void *)(uintptr_t)(pvVar8));
  uVar5 = cpucom_msg_get_event_id((CpucomMsg *)(uintptr_t)(param_2));
  cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(pvVar4), uVar5);
  return (uint32_t)mbx_send_message((uint32_t *)((int)param_1 + 0x18),pvVar4,2);
}
