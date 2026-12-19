/* @k10d svc_set_sw_debug_menu_flag @ 0x1046d7d0
 * ServiceCtrl: MODSET[0x16] SW_DEBUG_MENU — writes SRAM +0x18 via debug_flag_writer_0x14, notifies +0x18 vtable[4](1).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_set_sw_debug_menu_flag(int param_1, int param_2)

{
  debug_flag_writer_0x14((int)(uintptr_t)svc_ctrl_get_debug_flags(param_1), param_2);
  svc_ctrl_notify_debug_changed(param_1, 1);
}
