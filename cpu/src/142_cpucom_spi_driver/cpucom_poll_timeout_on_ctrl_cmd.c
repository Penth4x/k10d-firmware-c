/* @k10d cpucom_poll_timeout_on_ctrl_cmd @ 0x10466bd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_poll_timeout.h"

/* WARNING: Struct "cls_105a7df8": ignoring multiple overlapping fields */

uint32_t cpucom_poll_timeout_on_ctrl_cmd(cls_105a7df8 *param_1,int param_2)

{
  if (param_2 == 0xb0007) {
    /* B-3v: original loads r5=0x40003 (the forwarded event) before this call (asm 0x10466be6). */
    cpucom_timeout_notify_listener((CpucomPollTimeout *)(void *)param_1, 0x40003, 0);
  }
  return 1;
}
