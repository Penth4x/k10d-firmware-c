/* @k10d cpucom_irq15_on_status_dirty_event @ 0x10467238
 * CpucomIrq15Task: on event 0x1090001 — set flag at +0x60 if param_3 non-zero.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_irq15_on_status_dirty_event(int param_1, int param_2, int param_3)

{
  if ((param_2 == 0x1090001) && (param_3 != 0)) {
    set_object_flag_at_offset_0x60((char *)cpucom_irq15_get_status_ctx(param_1), 1);
  }
  return 0;
}
