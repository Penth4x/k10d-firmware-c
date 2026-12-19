/* @k10d svc_set_cancel_flag @ 0x1046fd04
 * name: verified (ROM-verified: sets cancel/abort flag *(uint8_t*)(self+0x10) = 1)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Sets the cancel/abort flag on the ServiceCtrl object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_set_cancel_flag(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  self->cancel_flag = 1;
}
