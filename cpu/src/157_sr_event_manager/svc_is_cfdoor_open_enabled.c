/* @k10d svc_is_cfdoor_open_enabled @ 0x1046d73a
 * ServiceCtrl: MODSET[1] CFDOOR_OPEN — reads SRAM +0x08 via debug_flag_reader_0x0c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint svc_is_cfdoor_open_enabled(int param_1)

{
  bool bVar1;
  
  bVar1 = debug_flag_reader_0x0c(*(void **)(param_1 + 0x1c));
  return (uint)bVar1;
}
