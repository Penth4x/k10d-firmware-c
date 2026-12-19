/* @k10d svc_is_write_cf_vndr_enabled @ 0x1046d77c
 * ServiceCtrl: MODSET[2] WRITE_CF_VNDR — reads SRAM +0x0c via check_magic_at_offset_0xc.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint svc_is_write_cf_vndr_enabled(int param_1)

{
  bool bVar1;
  
  bVar1 = check_magic_at_offset_0xc(*(void **)(param_1 + 0x1c));
  return (uint)bVar1;
}
