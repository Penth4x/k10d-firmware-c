/* @k10d svc_is_write_cf_vndr_enabled @ 0x1046d77c
 * ServiceCtrl: MODSET[2] WRITE_CF_VNDR — reads SRAM +0x0c via check_magic_at_offset_0xc.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint svc_is_write_cf_vndr_enabled(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  return (uint)check_magic_at_offset_0xc(self->debug_flags);
}
