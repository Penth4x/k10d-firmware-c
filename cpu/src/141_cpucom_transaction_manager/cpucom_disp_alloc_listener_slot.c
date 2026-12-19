/* @k10d cpucom_disp_alloc_listener_slot @ 0x10464850
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, param_2 < 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Allocates a listener slot in the 4-slot array at offset +0x48 of cls_105a7a9c.
 *   param_2 must be < 1 (single channel). Returns 1 on success, 0 if no free slot.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_disp_alloc_listener_slot(void *param_1,int param_2,uint32_t param_3)

{
  int slot;
  
  if (param_2 < 1) {
    /* Find first free listener slot */
    for (slot = 0; slot < 4; slot++) {
      if (cpucom_disp_get_listener((int)param_1, slot) == (int *)0x0) {
        cpucom_disp_set_listener((int)param_1, slot, (int *)param_3);
        return 1;
      }
    }
  }
  return 0;
}

