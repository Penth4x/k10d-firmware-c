/* @k10d svc_is_debug_mode_enabled @ 0x1046d6f8
 * ServiceCtrl: MODSET[0] DEBUG_MODE — reads SRAM +0x1c via debug_flag_reader_0x08.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint svc_is_debug_mode_enabled(int param_1)

{
  return (uint)debug_flag_reader_0x08(*(void **)(svc_ctrl_get_debug_flags(param_1)));
}
