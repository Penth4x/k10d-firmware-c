/* @k10d cpucom_irq15_on_status_dirty_event @ 0x10467238
 * CpucomIrq15Task: on event 0x1090001 — set flag at +0x60 if arg3 non-zero.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_irq15_on_status_dirty_event(int raw_self, int arg2, int arg3)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  if ((arg2 == 0x1090001) && (arg3 != 0)) {
    set_object_flag_at_offset_0x60((char *)self->status_ctx, 1);
  }
  return 0;
}
