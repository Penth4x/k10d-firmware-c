/* @k10d read_state_at_offset_16 @ 0x104b7494
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"

uint32_t script_shutter_ctrl_get_word(int param_1,int r5_in)

{
  uint32_t uVar1;
  
  uVar1 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_1 + 0x10), r5_in);
  return uVar1;
}
