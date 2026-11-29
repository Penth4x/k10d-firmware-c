/* @k10d initialize_task_control_block @ 0x1000f994
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_task_control_block(short slot_index, uint16_t *req, uint32_t priority)
{
  int tcb_offset;

  tcb_offset = slot_index * 0x44;
  *(uint16_t *)(tcb_offset + 0x6a001be8) = 0xffff;
  *(uint16_t *)(tcb_offset + 0x6a001bea) = 0xffff;
  *(uint16_t *)(tcb_offset + 0x6a001bf0) = 0xffff;
  *(uint32_t *)(tcb_offset + 0x6a001bf4) = *(uint32_t *)(req + 4);
  *(uint16_t *)(tcb_offset + 0x6a001c1a) = *req;
  if (*(int *)(req + 10) == 0) {
    *(ushort *)(tcb_offset + 0x6a001c1a) |= 0x8000;
  }
  *(uint32_t *)(tcb_offset + 0x6a001bf8) = priority;
  *(uint32_t *)(tcb_offset + 0x6a001bfc) = *(uint32_t *)(req + 8);
  *(uint16_t *)(tcb_offset + 0x6a001c02) = req[6];
  *(uint32_t *)(&DAT_6a001c28 + tcb_offset) = *(uint32_t *)(req + 2);
  *(uint16_t *)(tcb_offset + 0x6a001c14) = 0;
  kernel_stub_noop();
  return;
}
