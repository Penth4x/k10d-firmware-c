/* @k10d cpucom_pkt_x_get_field @ 0x10460bb2
 * unit: 137_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_pkt_x_get_field(int param_1,int param_2)

{
  param_2 = param_2 * 8;
  return (int)(uint)(*(byte *)(*(int *)(param_2 + 0x105a684c/*ROM*/) + param_1 + 4) &
                    *(byte *)(param_2 + 0x105a6850/*ROM*/)) >> (*(byte *)(param_2 + 0x105a6851/*ROM*/) & 0x1f);
}
