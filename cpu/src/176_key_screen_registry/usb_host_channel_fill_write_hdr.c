/* @k10d usb_host_channel_fill_write_hdr @ 0x10482e40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

uint32_t usb_host_channel_fill_write_hdr(void *param_1,int param_2)

{
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0x14), 1);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0xc), 2);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0x10), 3);
  return 0;
}
