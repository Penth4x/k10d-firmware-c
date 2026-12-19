/* @k10d svc_is_cfdoor_open_enabled @ 0x1046d73a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — reads SRAM +0x08 via debug_flag_reader_0x0c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint svc_is_cfdoor_open_enabled(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  return (uint)debug_flag_reader_0x0c(self->debug_flags);
}
