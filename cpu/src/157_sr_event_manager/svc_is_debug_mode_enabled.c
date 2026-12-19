/* @k10d svc_is_debug_mode_enabled @ 0x1046d6f8
 * ServiceCtrl: MODSET[0] DEBUG_MODE — reads SRAM +0x1c via debug_flag_reader_0x08.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint svc_is_debug_mode_enabled(int param_1)

{
  bool bVar1;
  
  bVar1 = debug_flag_reader_0x08(*(void **)(param_1 + 0x1c));
  return (uint)bVar1;
}
