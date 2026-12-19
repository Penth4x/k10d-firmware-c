/* @k10d cpucom_register_cmd_slot @ 0x104647d8
 * name: verified (ROM-verified: registers unsolicited cmd 0x07 from bRam105a7a44)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Registers the unsolicited CPUCOM Cmd 0x07 (from ROM 0x105a7a44) with the
 *   cls_105a7a9c Display/Control channel. Initializes the object buffer first.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_register_cmd_slot(void *raw_self)

{
  init_object_with_buffer(raw_self);
  cpucom_register_cmd(raw_self, (uint)bRam105a7a44);
}

