/* @k10d svc_set_script_en_mode_flag @ 0x1046d78e
 * ServiceCtrl: MODSET[3] SCRIPT_EN_MODE — writes SRAM +0x10, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_set_script_en_mode_flag(int param_1, int param_2)

{
  write_pattern_to_offset_0x10((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), param_2);
  svc_ctrl_notify_debug_changed(param_1, 1);
}
