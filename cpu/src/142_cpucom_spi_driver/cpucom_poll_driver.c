/* @k10d cpucom_poll_driver @ 0x1046650e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed complete_cpucom_spi_transaction)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a CPUCOM SPI transfer, handles errors, and dispatches the response to a
 *   virtual handler.
 * summary:
 *   Calls cpucom_spi_xfer using pointers stored in the transaction context (param_1). If
 *   the transfer fails (non-zero return), it invokes error handling routines
 *   (cpucom_msg_get_cmd, cpucom_msg_get_data_len,
 *   invoke_virtual_slot_3_on_member_10466604). On success or failure, it retrieves a
 *   handler object and calls a virtual method (slot 2) with the response data and status
 *   flag. Finally, it updates the context state and calls release_context_fields.
 * @end */
#include <stddef.h>
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_registry.h"
#include "cpucom_msg.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

struct cpucom_error_evt {
  uint32_t status;    /* +0x00 (r14-20): transfer error status (Code:%08x) */
  uint8_t in_cmd;     /* +0x04 (r14-16): incoming/request msg byte 0 (In Cmd:%02x, stb) */
  uint8_t _pad0[3];
  uint32_t in_size;   /* +0x08 (r14-12): incoming/request msg size/data (In Size:%d) */
  uint8_t out_cmd;    /* +0x0c (r14-8):  outgoing/param_2 msg byte 0 (Out Cmd:%02x, stb) */
  uint8_t _pad1[3];
  uint32_t out_size;  /* +0x10 (r14-4):  outgoing/param_2 msg size/data (Out Size:%d) */
};
_Static_assert(sizeof(struct cpucom_error_evt) == 20, "cpucom_error_evt size");
_Static_assert(offsetof(struct cpucom_error_evt, status) == 0x00, "status offset");
_Static_assert(offsetof(struct cpucom_error_evt, in_cmd) == 0x04, "in_cmd offset");
_Static_assert(offsetof(struct cpucom_error_evt, in_size) == 0x08, "in_size offset");
_Static_assert(offsetof(struct cpucom_error_evt, out_cmd) == 0x0c, "out_cmd offset");
_Static_assert(offsetof(struct cpucom_error_evt, out_size) == 0x10, "out_size offset");

void cpucom_poll_driver(void *param_1,uint8_t *param_2)

{
  short sVar1;
  int iVar2;
  int *piVar3;
  uint32_t uVar4;
  bool bVar5;
  struct cpucom_error_evt evt;
  
  iVar2 = cpucom_spi_xfer(*(void **)((int)param_1 + 0x24),param_2,
                          *(uint8_t **)((int)param_1 + 0x28));
  *(int *)((int)param_1 + 0x130) = iVar2;
  bVar5 = iVar2 != (int)_DAT_105a7ce8/*ROM*/;
  if (bVar5) {
    /* Stock 0x1046654a..0x1046658c: 20-byte event record at r14-20 with byte fields
     * stored via stb at +0x04 (r14-16) and +0x0c (r14-8) for mode_ctrl_on_event 0x10001. */
    evt.status = *(uint32_t *)((int)param_1 + 0x130);
    evt.out_cmd = cpucom_msg_get_cmd((CpucomMsg *)(uintptr_t)(param_2));
    evt.out_size = cpucom_msg_get_data_len((CpucomMsg *)(uintptr_t)(param_2));
    evt.in_cmd = cpucom_msg_get_cmd((CpucomMsg *)(uintptr_t)((uint8_t *)(*(uint32_t *)((int)param_1 + 0x28))));
    evt.in_size = cpucom_msg_get_data_len((CpucomMsg *)(uintptr_t)(*(void **)((int)param_1 + 0x28)));
    invoke_virtual_slot_3_on_member_10466604(param_1, 0x10001, (uint32_t)&evt);
  }
  piVar3 = (int *)cpucom_msg_get_reply_ctx((CpucomMsg *)(uintptr_t)(param_2));
  iVar2 = *piVar3;
  sVar1 = *(short *)(iVar2 + 0x10);
  uVar4 = cpucom_msg_get_event_id((CpucomMsg *)(uintptr_t)(param_2));
  (((vtbl_entry*)(iVar2))[2].fn)((int)piVar3 + (int)sVar1,uVar4,bVar5);
  cpucom_msg_delete((CpucomMsg *)(uintptr_t)(param_2), 3);
  if (!bVar5) {
    cpucom_registry_dispatch_rx((CpucomRegistry *)(uintptr_t)(*(void **)((int)param_1 + 0x13c)), (CpucomMsg *)(uintptr_t)(*(uint8_t **)((int)param_1 + 0x28)));
  }
  release_context_fields(*(void **)((int)param_1 + 0x24));
  return;
}
