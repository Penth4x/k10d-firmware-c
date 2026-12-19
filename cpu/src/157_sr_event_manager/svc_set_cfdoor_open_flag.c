/* @k10d svc_set_cfdoor_open_flag @ 0x1046d70a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — writes SRAM +0x08, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_set_cfdoor_open_flag(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  debug_flag_writer_0x08((int)(uintptr_t)self->debug_flags, arg2);
  svc_ctrl_notify_debug_changed(self, 1);
}
