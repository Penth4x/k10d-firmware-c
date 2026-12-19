/* @k10d svc_is_script_en_mode_enabled @ 0x1046d7be
 * ServiceCtrl: MODSET[3] SCRIPT_EN_MODE — reads SRAM +0x10 via check_magic_at_offset_0x10.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint svc_is_script_en_mode_enabled(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  return (uint)check_magic_at_offset_0x10(self->debug_flags);
}
