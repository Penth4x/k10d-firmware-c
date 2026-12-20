/* @k10d usb_host_channel_on_open_ack @ 0x10482df8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x14 in param_1 and if non-zero, calls three helper functions
 *   and returns 0, otherwise returns 0x80.
 * summary:
 *   The function reads an integer at offset 0x14 of the object pointed to by param_1. If
 *   this value is zero, it immediately returns 0x80. If the value is non-zero, it calls
 *   settings_snap_get_word with param_2 and 0, calls set_flg_obj on the
 *   pointer at offset 0x20 of param_1, and calls usb_host_channel_clear_pending with param_1,
 *   then returns 0. The specific roles of the callees and the object structure are not
 *   known from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

uint32_t usb_host_channel_on_open_ack(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (*(int *)((int)param_1 + 0x14) == 0) {
    uVar1 = 0x80;
  }
  else {
    set_flg_obj((uint32_t *)((int)param_1 + 0x20),
                settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_2), 0) == 0 ? 0x1 : 0x2);
    usb_host_channel_clear_pending((int)param_1);
    uVar1 = 0;
  }
  return uVar1;
}
