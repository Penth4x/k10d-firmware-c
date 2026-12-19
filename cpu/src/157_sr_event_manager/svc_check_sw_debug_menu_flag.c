/* @k10d svc_check_sw_debug_menu_flag @ 0x1046d800
 * ServiceCtrl: MODSET[0x16] SW_DEBUG_MENU — calls debug_flag_writer_0x18 which actually READS SRAM +0x18!
 * NOTE: Despite the "writer" name, debug_flag_writer_0x18 is a READER (verified against ROM).
 * Keep exact void signature in funcs.h so ABI is unchanged.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_check_sw_debug_menu_flag(int param_1)

{
  debug_flag_writer_0x18(*(void **)(svc_ctrl_get_debug_flags(param_1)));
}
